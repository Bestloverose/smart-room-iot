#include <Arduino.h>
#include <WiFi.h>
#include <Firebase_ESP_Client.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

// 1. ตั้งค่า WiFi
#define WIFI_SSID "BABE"
#define WIFI_PASSWORD "best1234"

// 2. ตั้งค่า Firebase
#define API_KEY "ใส่key"
#define DATABASE_URL "ใส่key"

#include "addons/TokenHelper.h"
#include "addons/RTDBHelper.h"

// 3. กำหนดขาอุปกรณ์
#define PIR_PIN 14
#define DHT_PIN 4
#define LDR_PIN 34
#define BUZZER_PIN 27
#define RELAY_PIN 13 
#define DHTTYPE DHT11

Adafruit_SSD1306 display(128, 64, &Wire, -1);
DHT dht(DHT_PIN, DHTTYPE);

FirebaseData fbdo;
FirebaseData stream;
FirebaseAuth auth;
FirebaseConfig config;
bool signupOK = false;

unsigned long lastMotionTime = 0;
const unsigned long demoThreshold = 15000; 
const int ldrThreshold = 600;             
unsigned long lastUploadTime = 0;
String aiCommand = "ON";

void setup() {
  Serial.begin(115200);
  
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, HIGH); 
  
  pinMode(PIR_PIN, INPUT);
  pinMode(LDR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  dht.begin();
  
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 failed"));
  }
  display.clearDisplay();
  display.setTextColor(WHITE);
  display.setTextSize(1);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected!");

  config.api_key = API_KEY;
  config.database_url = DATABASE_URL;
  if (Firebase.signUp(&config, &auth, "", "")) {
    signupOK = true;
    Serial.println("Firebase Auth OK");
  }

  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);
  fbdo.setResponseSize(4096);

  Firebase.RTDB.beginStream(&stream, "/room/command");
}

void loop() {
  // 1. รับคำสั่ง Command
  if (Firebase.ready() && signupOK) {
    if (Firebase.RTDB.readStream(&stream)) {
      if (stream.streamAvailable()) {
        aiCommand = stream.stringData();
        Serial.println("AI Command: " + aiCommand);
      }
    }
  }

  // 2. อ่านค่าเซนเซอร์
  float t = dht.readTemperature();
  if (isnan(t)) t = 0; 
  
  int motion = digitalRead(PIR_PIN);
  int ldr = analogRead(LDR_PIN);
  unsigned long currentMillis = millis();

  if (motion == HIGH) {
    lastMotionTime = currentMillis;
  }
  unsigned long absentTime = currentMillis - lastMotionTime;
  
  bool alertCondition = (absentTime > demoThreshold) && (ldr > ldrThreshold);

  // 3. ควบคุม Relay
  if (aiCommand == "OFF") {
    digitalWrite(RELAY_PIN, HIGH); 
  } else {
    digitalWrite(RELAY_PIN, LOW);  
  }

  // 4. ระบบเสียงเตือน 3 ช่า
  if (alertCondition && aiCommand == "ON") {
    static unsigned long lastStepTime = 0;
    static int step = 0;
    int pattern[] = {150, 100, 150, 100, 150, 150, 80, 80, 80, 400};
    
    if (currentMillis - lastStepTime > pattern[step]) {
      lastStepTime = currentMillis;
      step = (step + 1) % 10;
      digitalWrite(BUZZER_PIN, (step % 2 == 0)); 
    }
  } else {
    digitalWrite(BUZZER_PIN, LOW);
  }

  // 5. แสดงผล OLED
  display.clearDisplay();
  display.setCursor(0, 0);  display.println("--- AI SMART ROOM ---");
  display.setCursor(0, 15); display.printf("Temp: %.1f C", t);
  display.setCursor(0, 25); display.printf("LDR: %d", ldr);
  display.setCursor(0, 35); display.printf("Absent: %lu s", absentTime / 1000);
  display.setCursor(0, 50); 
  display.print("CMD: "); display.print(aiCommand);
  if(alertCondition) display.print(" [ALERT!]");
  display.display();

  // 6. ส่งข้อมูลขึ้น Firebase
  if (Firebase.ready() && signupOK && (currentMillis - lastUploadTime > 3000)) {
    lastUploadTime = currentMillis;
    FirebaseJson json;
    json.set("temp", t);
    json.set("ldr", ldr);
    json.set("time_absent_sec", (int)(absentTime / 1000));
    json.set("alert_forgot_light", alertCondition ? 1 : 0);
    
    Firebase.RTDB.setJSON(&fbdo, "/room/status", &json);
  }
  
  delay(50);
} // <--- ตรวจสอบว่ามีปีกกาปิดอันนี้อยู่ที่บรรทัดสุดท้ายครับ