<div align="center">

# 🌿 Golkhune – Smart Greenhouse Control Middleware

**Automatic temperature and humidity control for your greenhouse using ESP8266 (NodeMCU / Wemos D1)**

![Platform](https://img.shields.io/badge/Platform-ESP8266-blue)
![License](https://img.shields.io/badge/License-MIT-green)
![Sensor](https://img.shields.io/badge/Sensor-DHT22-orange)
![Category](https://img.shields.io/badge/Category-IoT%20Automation-lightgrey)

</div>

---

## 📸 System Preview

<div align="center">

| Dashboard View | Control Panel |
|----------------|---------------|
| <img src="image/screenshot_1.jpg" width="250"> | <img src="image/screenshot_2.jpg" width="250"> |

</div>

---

## 🧠 Overview

**Golkhune** is a middleware that automatically controls the temperature and humidity of your greenhouse using the **DHT22** sensor. You can also check the amount of light inside the greenhouse and control the lighting and water pump directly from your phone.

This middleware can be installed on **NodeMCU** and **Wemos D1** development boards, allowing you to easily manage your greenhouse with minimal required equipment.

---

## ✨ Key Features

| Feature | Description |
|---------|-------------|
| 🌡️ Auto Temperature Control | Maintains ideal temperature range automatically |
| 💧 Auto Humidity Control | Keeps humidity within configured limits |
| 💡 Light Monitoring | Check light intensity using photocell sensor |
| 📱 Mobile Control | Control lighting and water pump from your phone |
| 🔌 Relay Management | Supports 2-channel and 4-channel relay modules |
| 📊 Serial Commands | Full control via serial monitor with simple commands |
| ⚙️ Configurable Settings | Adjust thresholds and parameters on the fly |
| 📈 Min/Max Tracking | Records temperature and humidity extremes |

---

## 🔧 Hardware Requirements

| Component | Description |
|-----------|-------------|
| Development Board | Wemos D1 or NodeMCU (ESP8266) |
| Temperature Sensor | DHT22 (AM2302) |
| Relay Module | 2-channel and 4-channel |
| Light Sensor | Photocell (LDR) |
| Resistor | 10kΩ (1/4 Watt) |
| Jumper Wires | Breadboard jumper wires |
| Power Supply | 5V USB or DC adapter |

---

## 🔌 Wiring Diagrams

### Wemos D1 Mini

<img src="image/wemos.jpg" alt="Wemos D1 Wiring">

### NodeMCU

<img src="image/nodemcu.jpg" alt="NodeMCU Wiring">

> **Note:** For devices with coils such as motors and relays, it is recommended to use a snubber circuit to prevent induced voltage damage.

### Snubber Circuit

<div align="center">

| Circuit Diagram | Actual Component |
|----------------|------------------|
| <img src="image/snubber.png" width="250"> | <img src="image/snubber.jpg" width="250"> |

</div>

---

## ⚙️ Installation

### Step 1: Clone the repository
\`\`\`bash
git clone https://github.com/yourusername/golkhune-esp8266.git
\`\`\`

### Step 2: Open in Arduino IDE
- Install ESP8266 board package (if not already installed)
- Select your board (NodeMCU 1.0 or Wemos D1 Mini) from Tools > Board menu

### Step 3: Install required libraries
- DHT sensor library by Adafruit
- ESP8266WiFi.h (built-in)

### Step 4: Upload the code
- Connect your board via USB
- Select the correct port
- Click Upload button

### Step 5: Power up
- After upload completes, the ESP8266 creates its own Wi-Fi network

---

## 🚀 Usage Guide

### Connect to the Access Point

| Setting | Value |
|---------|-------|
| SSID | Golkhune |
| Password | (none - open network) |

### Access the Web Interface

Open your browser and navigate to:

👉 **http://192.168.4.1**

### Control from Web Dashboard

From the web interface you can:
- View real-time temperature, humidity, and brightness
- Turn the bulb ON/OFF
- Turn the water pump ON/OFF
- Monitor system status

---

## 💻 Serial Monitor Commands

Connect to the board via Serial Monitor (baud rate: 115200) and use these commands:

### Status Command
Get current temperature, humidity and brightness:
\`\`\`
Golkhune> status
Temperature: 28°C
Humidity: 53%
Brightness: 67%
Uptime: 26H
Minimum temperature: 25°C
Maximum temperature: 31°C
Minimum humidity: 54%
Maximum humidity: 68%
\`\`\`

### Output Command
Check the status of all relays:
\`\`\`
Golkhune> output
Heater: ON
Cooler: OFF
Fog_maker: OFF
Fan: ON
Bulb: OFF
Water_pump: OFF
\`\`\`

### Control Command
Check status of bulb and water pump, then control them:
\`\`\`
Golkhune> control
bulb => OFF
water_pump => ON

Golkhune> bulb
bulb => ON

Golkhune> water_pump
water_pump => OFF
\`\`\`

### Settings Command
View all settings and modify them:
\`\`\`
Golkhune> settings
access_point_name: Golkhune
access_point_pass: 
set_min_temperature: 20
set_max_temperature: 30
set_min_humidity: 50
set_max_humidity: 70
delay_time: 10s
temperature_scale: celsius

Golkhune> access_point_name=Greenhouse
Access point name saved successfully.

Golkhune> delay_time=20
Delay time saved successfully.
\`\`\`

> **Note:** If you have forgotten the access point password, you can view it using the \`settings\` command in the serial monitor.

---

## 📊 Default Settings

| Setting | Default Value | Description |
|---------|---------------|-------------|
| Min Temperature | 20°C | Below this, heater turns ON |
| Max Temperature | 30°C | Above this, cooler turns ON |
| Min Humidity | 50% | Below this, fog maker turns ON |
| Max Humidity | 70% | Above this, fan turns ON |
| Delay Time | 10 seconds | Sensor reading interval |
| Temperature Scale | Celsius | Can be changed to Fahrenheit |

---

## 🛠️ Customization

### Change Wi-Fi SSID
Use serial command:
\`\`\`
Golkhune> access_point_name=MyGreenhouse
\`\`\`

### Change Temperature Thresholds
\`\`\`
Golkhune> set_min_temperature=18
Golkhune> set_max_temperature=32
\`\`\`

### Change Humidity Thresholds
\`\`\`
Golkhune> set_min_humidity=45
Golkhune> set_max_humidity=75
\`\`\`

---

## ⚠️ Disclaimer

This project is intended for testing, research, and educational purposes only. It is not licensed for commercial use. Performance and reliability in production environments are not guaranteed.

---

## 📄 License

This project is licensed under the MIT License. You are free to use, modify, and distribute this software with proper credit to the author.

---

<div align="center">

**Built with ❤️ using ESP8266 — Smart automation for modern greenhouses**

</div>