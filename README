# ESP32 MQTT Door Access Control System

## Overview

This project is an IoT-based door access control system built with **ESP32**, **MQTT**, **Mosquitto**, and **Node.js**.

The system demonstrates bidirectional communication between an embedded device and a backend server using the MQTT publish/subscribe model.

The ESP32 can:

- Connect to WiFi
- Connect to an MQTT broker
- Subscribe to door control commands
- Publish access requests when a button is pressed
- Execute actions based on received MQTT messages

The backend can:

- Publish door commands
- Receive access requests from the ESP32
- Route messages through the Mosquitto broker

---

## Architecture

```text
┌─────────────┐
│   ESP32     │
└──────┬──────┘
       │
       │ Publish
       │ door/request
       ▼
┌─────────────┐
│ Mosquitto   │
│   Broker    │
└──────┬──────┘
       │
       │ Subscribe
       ▼
┌─────────────┐
│  Node.js    │
│  Backend    │
└──────┬──────┘
       │
       │ Publish
       │ door/command
       ▼
┌─────────────┐
│    ESP32    │
└─────────────┘
```

---

## Communication Flow

### Access Request

```text
Button Press
      ↓
ESP32
      ↓
Publish
door/request
      ↓
Mosquitto
      ↓
Node.js Backend
```

### Door Open Command

```text
Node.js Backend
       ↓
Publish
door/command
       ↓
Mosquitto
       ↓
ESP32
       ↓
LED ON (Door Open Simulation)
```

---

## MQTT Topics

### Request Topic

```text
door/request
```

Published by:

```text
ESP32
```

Payload:

```text
OPEN_REQUEST
```

---

### Command Topic

```text
door/command
```

Published by:

```text
Backend
```

Payload:

```text
OPEN_DOOR
```

---

## Hardware

- ESP32
- Push Button
- Green LED
- Red LED
- WiFi Network

---

## Pin Mapping

```text
GPIO23 -> Green LED

GPIO18 -> Red LED

GPIO25 -> Push Button
```

---

## Software Stack

### Embedded

- C++
- Arduino Framework
- PlatformIO
- ESP32

### Communication

- WiFi
- TCP/IP
- MQTT

### Backend

- Node.js
- Express.js
- MQTT.js

### Broker

- Mosquitto MQTT Broker

---

## Current Features

### Networking

- WiFi connectivity
- DHCP IP assignment
- TCP communication

### MQTT

- MQTT Broker communication
- Publish / Subscribe architecture
- MQTT callback handling
- Keep Alive (PINGREQ / PINGRESP)
- Automatic reconnection

### Hardware

- Push button input
- Falling-edge detection
- Software debounce
- Green LED control
- Event-driven behavior

### Security

- Externalized secrets configuration
- Credentials excluded from source control

---

## Firmware Workflow

### ESP32 Startup Sequence

```text
Power On
    ↓
Bootloader
    ↓
Firmware
    ↓
setup()
    ↓
WiFi Connection
    ↓
MQTT Connection
    ↓
Subscribe to door/command
    ↓
loop()
```

### Runtime Flow

```text
loop()
│
├─ Verify MQTT connection
│
├─ client.loop()
│   ├─ Process incoming MQTT messages
│   ├─ Process PINGREQ
│   └─ Process PINGRESP
│
└─ checkAccess()
    └─ Read button state
```

---

## Project Structure

```text
project/
│
├── src/
│   └── main.cpp
│
├── include/
│   ├── secrets.h
│   └── secrets.example.h
│
├── platformio.ini
│
└── README.md
```

---

## Configuration

Create:

```cpp
// include/secrets.h

#pragma once

#define WIFI_SSID "YOUR_WIFI_NAME"
#define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"
#define MQTT_SERVER "192.168.1.xxx"
```

Create:

```cpp
// include/secrets.example.h

#pragma once

#define WIFI_SSID ""
#define WIFI_PASSWORD ""
#define MQTT_SERVER ""
```

Add to `.gitignore`:

```text
include/secrets.h
```

---

## Concepts Learned

This project was designed as a practical learning platform for:

- Embedded Systems
- ESP32 Firmware Development
- Networking Fundamentals
- WiFi Communication
- DHCP
- TCP/IP
- MQTT Protocol
- Publish / Subscribe Architecture
- Event-Driven Systems
- IoT Architectures
- State Detection
- Software Debouncing
- Firmware and Bootloader Fundamentals

---

## Future Improvements

- JSON MQTT payloads
- Servo motor integration
- RFID authentication (RC522)
- Access control database
- MQTT authentication
- Device telemetry
- Door status reporting
- OTA firmware updates
- ESP-IDF migration
- FreeRTOS tasks

---

## Author

**Deivy Zurita**

Computer Engineering student focused on:

- Embedded Systems
- IoT Development
- Networking
- Backend Development
- MQTT-Based Architectures