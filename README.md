# ESP32 Plant Humidity Detector

![Project photo](C9F48775-4A6D-4970-B9A2-A4C66DE01199-photo-57E6D1CC-15A1-450C-91CC-1589897BA9BB.jpg)

A home electronics project that measures soil humidity to know when my plants need watering, powered by an ESP32 microcontroller.

## Parts used
- ESP32 development board
- Soil humidity sensor (digital output)
- LED
- Breadboard and jumper wires

## How it works
When the soil is dry, the ESP32 blinks an LED and sends a phone notification (via ntfy) saying the plant needs watering. If it is still dry, it reminds me every 6 hours. Once the soil is wet again, the alert resets automatically.

## Programming
- Language: C++
- Environment: Arduino IDE (ESP32 Arduino core)

## What I learned
- Reading a digital sensor output
- Connecting a microcontroller to WiFi and sending HTTP notifications
- Using timers (millis) for blinking and reminders without blocking the program
- Applying electronics to a concrete everyday problem
- Programming a microcontroller in C++

## About this project
Built at home to learn electronics and embedded programming by practice. I used AI tools to help me understand the components, test ideas and solve problems during the build. I am a student in electrical engineering technology (automation and control) at Cégep Limoilou, aiming for a career in robotics.

Source code: [esp32-plant-humidity-detector.ino](esp32-plant-humidity-detector.ino) — WiFi credentials are replaced with placeholders (`wifi name` / `password`); put your own before uploading to the board.

*Wiring diagram coming soon.*
