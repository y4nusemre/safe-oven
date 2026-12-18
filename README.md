# Safe Oven (ESP32 Smart Kitchen Safety Monitor)

An ESP32-based kitchen safety prototype that monitors combustible gas (LPG), carbon monoxide (CO), ambient temperature, and open flames, triggering local visual/audible alarms and automated SMS alerts via the Twilio API when critical thresholds are exceeded.

## Features

- **Multi-Sensor Hazard Detection**
  - **MQ-5 (LPG / Gas):** Triggers critical alert at ≥ 300 ppm (mapped prototype threshold).
  - **MQ-7 (Carbon Monoxide):** Triggers critical alert at ≥ 100 ppm.
  - **Flame Sensor:** Digital detection of active flames.
  - **DHT22 (Temperature & Humidity):** Detects abnormal heat spikes at ≥ 60 °C.
- **Local & Remote Alerting**
  - Activates an onboard warning LED and active buzzer immediately upon hazard detection.
  - Sends an emergency SMS summary specifying the detected hazard(s) via Twilio REST API over Wi-Fi.

## Hardware Pin Mapping (ESP32)

| Component | ESP32 GPIO | Signal |
| :--- | :---: | :--- |
| DHT22 (Temp/Humidity) | `GPIO 26` | Digital |
| Status / Warning LED | `GPIO 27` | Output |
| Active Buzzer | `GPIO 25` | Output |
| MQ-5 Gas Sensor (LPG) | `GPIO 34` | Analog |
| MQ-7 Gas Sensor (CO) | `GPIO 35` | Analog |
| 5-Channel Flame Sensor | `GPIO 32` | Digital |

## Repository Contents

- `sketch_may4a.ino` — ESP32 Arduino firmware (sensor polling, threshold decision logic, local alarm, and Twilio SMS alert).
- `safeoven.fzz` — Main Fritzing circuit schematic.
- `*.fzpz` — Custom Fritzing component definitions (ESP32 DevKit, ESP-WROOM-32, MQ-5, 5-channel flame detector). Import these via **Parts → Import** in Fritzing before opening `safeoven.fzz`.

## Setup

1. Open `sketch_may4a.ino` in the Arduino IDE with ESP32 board support and the `DHT` library installed.
2. Replace the placeholder Wi-Fi credentials (`ssid`, `password`) and Twilio parameters (`twilio_account_sid`, `twilio_auth_token`, `twilio_phone_number`, `my_phone_number`) locally — do not commit real credentials.
3. Flash to an ESP32 board and open the Serial Monitor at `115200` baud.
