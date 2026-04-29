# ⚡ SmartRoom: AI-Integrated IoT Energy Conservation System

### Turning Every Room into an Intelligent, Self-Governing Space Powered by Generative AI

---

## 📝 Project Overview

SmartRoom เป็นโปรเจกต์นวัตกรรมห้องอัจฉริยะที่ออกแบบมาเพื่อแก้ปัญหาการใช้พลังงานสิ้นเปลืองจากการ "ลืมปิดไฟ" โดยผสานเทคโนโลยี IoT (Internet of Things) เข้ากับ Generative AI (Google Gemini 1.5 Flash)

ระบบนี้ไม่ได้ทำงานแบบ Logic-based Automation ทั่วไป แต่สามารถวิเคราะห์บริบทของสภาพแวดล้อม ให้เหตุผล และตัดสินใจสั่งตัดไฟอัตโนมัติผ่านระบบ Cloud แบบ Real-Time

SmartRoom ทำให้พื้นที่ธรรมดากลายเป็น Intelligent Self-Governing Space ที่ตอบสนองต่อสภาพแวดล้อมได้ด้วยตนเอง

---

# ✨ Key Features

## Contextual Awareness
ตรวจจับข้อมูลหลายมิติ ได้แก่

- Motion Detection (PIR Sensor)
- Light Intensity Monitoring (LDR)
- Temperature Monitoring (DHT11)

เพื่อวิเคราะห์สภาวะ "ลืมปิดไฟ" ได้แม่นยำกว่าระบบเซนเซอร์เดี่ยว

---

## Fast-Response AI Intervention

เมื่อพบความผิดปกติ:

- Trigger Alarm
- สั่ง Relay OFF
- ส่งข้อมูลขึ้น Cloud
- AI วิเคราะห์เหตุผลแบบทันที

Response ระดับมิลลิวินาที

---

## AI Insight and Reasoning

ใช้ Gemini 1.5 Flash วิเคราะห์:

- สาเหตุการสิ้นเปลืองพลังงาน
- พฤติกรรมผู้ใช้
- Energy Saving Impact

พร้อมอธิบายผลลัพธ์ผ่าน Dashboard

---

## Rhythmic Alarm System

แจ้งเตือนด้วย Buzzer Pattern "จังหวะสามช่า"

ช่วยให้ผู้ใช้รับรู้สถานะ Alert ได้ทันที

---

## Real-time Telemetry Dashboard

Dashboard แสดงผลแบบ Real-time:

- Temperature Graph
- Light Intensity Graph
- Room Occupancy Status
- Relay Status
- AI Insight Panel

ใช้ Firebase Realtime Database เป็น Data Exchange Hub

---

## Fail-safe Logic

ESP32 มี Logic สำรองภายใน

กรณี Internet ขัดข้อง ระบบยังสามารถตัดสินใจตัดไฟได้เอง

---

# 🛠 System Architecture

## Hardware Components

| Component | Function | GPIO |
|----------|----------|------|
| ESP32 DevKit V1 | Main Controller | Center |
| DHT11 | Temperature / Humidity | GPIO 4 |
| PIR Sensor HC-SR501 | Motion Detection | GPIO 14 |
| LDR Module | Light Sensor | GPIO 34 |
| Active Buzzer | Alarm Output | GPIO 27 |
| Relay Module 1-CH | Power Control | GPIO 13 |
| OLED SSD1306 | Local Display | GPIO 21,22 |

---

## Software Stack

### Firmware
- C++ (Arduino IDE)
- Firebase_ESP_Client

### Cloud
- Firebase Realtime Database

### Frontend
- HTML5
- CSS3
- JavaScript
- Chart.js

### AI Core
- Google Gemini 1.5 Flash API

---

# ⚙ Logic Flow

## Step 1: Data Collection

ESP32 อ่านค่าจากเซนเซอร์ทุกตัว

Upload ไป Firebase ทุก 3 วินาที

---

## Step 2: Logic Trigger

Trigger Condition:

```text
IF
(No Motion > 15 seconds)
AND
(Light Intensity > Threshold)

THEN Trigger Alert
```

---

## Step 3: Action and Alarm

ระบบทำงานดังนี้

- Buzzer ดังจังหวะสามช่า
- Dashboard เรียก manualAskAI()
- Relay OFF
- Cloud Command Sync

---

## Step 4: AI Analysis

Gemini รับข้อมูล:

- Temperature
- LDR Value
- Absent Time

จากนั้นวิเคราะห์:

- เหตุผลการตัดไฟ
- พลังงานที่ประหยัดได้
- Energy Insight

---

# 🚀 Installation and Setup

## Software Requirements

Install:

- Arduino IDE
- ESP32 Board Package

Required Libraries:

```text
Firebase ESP Client
DHT Sensor Library
Adafruit SSD1306
Adafruit GFX
```

---

## Configuration

### Arduino Code

แก้ไขค่า:

```cpp
WIFI_SSID
WIFI_PASSWORD

API_KEY
DATABASE_URL
```

---

## Dashboard Configuration

แก้ไข:

```javascript
GEMINI_API_KEY

firebaseConfig
```

---

## Firebase Rules (Testing Mode)

```json
{
 "rules": {
   ".read": true,
   ".write": true
 }
}
```

---

# 📊 AI Model Integration Roadmap

ระบบรองรับ AI Expansion 5 มิติ

## 1. Usage Prediction
ทำนายค่าไฟล่วงหน้า

## 2. Behavior Clustering
วิเคราะห์และจัดกลุ่มพฤติกรรมผู้ใช้

## 3. What-if Simulator
จำลองผลลัพธ์การประหยัดพลังงาน

## 4. Anomaly Detection
ตรวจจับการใช้ไฟผิดปกติ

## 5. Savings Tracker
สรุป Carbon Footprint Reduction

---

# 🔋 Power Design (Brownout Prevention)

ระบบปรับปรุงโครงสร้างจ่ายไฟเพื่อลด Brownout

Power Separation:

```text
3.3V -> Sensors
5V   -> Output Devices (Relay, Buzzer)
```

ช่วยให้

- ลด Voltage Drop
- เพิ่มเสถียรภาพ ESP32
- ป้องกันระบบรีเซ็ต

---

# 📂 Project Structure

```text
SmartRoom/

├── Arduino_Firmware/
│   └── smartroom.ino

├── Dashboard/
│   ├── index.html
│   ├── style.css
│   └── app.js

├── docs/
│   └── architecture_diagram.png

└── README.md
```

---

# 👥 Team

Project Name:

SmartRoom

Concept:

Smart Room  
Smart Energy  
Smart Life

---

# 🌍 Future Development

Planned Enhancements

- Edge AI Inference on ESP32
- Predictive Energy Optimization
- Multi-Room Coordination
- Voice Assistant Integration
- Carbon Analytics Dashboard

---

## License

MIT License

---

## Author

Developed as an AI-Integrated IoT Energy Conservation Prototype using ESP32, Firebase and Google Gemini.
