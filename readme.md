# 🎙️ Smart Announcement System using STM32 & ESP8266

## Overview:

The Smart Announcement System is an IoT-based embedded project designed to modernize traditional public announcement setups.
Unlike existing systems that rely on manual triggering or physical switches, this project integrates an ESP8266-hosted web dashboard that allows remote announcements and maintains a digital log of all messages broadcasted.

The concept was inspired by observing inefficiencies in our college’s conventional announcement system — prompting the creation of a smarter, automated, and connected alternative.

## Key Features :

- 🌐 Web Dashboard Control — Manage announcements remotely via ESP8266-hosted webpage

- 📜 Announcement Log — Keeps track of all broadcasted announcements with timestamps

- 🔊 STM32 Audio Control — Uses STM32 Nucleo-F401RE for playback control and coordination

- 🖥️ LCD Display — Displays announcement status and message title

- 🎛️ Amplified Audio Output — 1W speaker + amplifier for clear and audible announcements

- ⚡ Efficient Communication — Serial communication between STM32 and ESP8266

## 🧩 Hardware Components:

| Component                     | Description                                     |
| ----------------------------- | ----------------------------------------------- |
| **STM32 Nucleo-F401RE**       | Main microcontroller for system control         |
| **ESP8266 Wi-Fi Module**      | Hosts the web dashboard and logs announcements  |
| **16x2 LCD Display**          | Displays announcement details and system status |
| **1W Speaker + Amplifier**    | Outputs the audio announcements                 |
| **Breadboard & Jumper Wires** | Circuit assembly and prototyping                |

## 💻 Software Tools:

- STM32CubeIDE – For code development, debugging, and peripheral setup

- Keil µVision IDE – For additional testing and firmware validation

- Embedded C – Programming language used for STM32 firmware

- (Optional) Audacity / Audio Tools – For preparing audio clips

## ⚙️ Working Principle:

1. The ESP8266 hosts a local web server accessible via Wi-Fi.

2. A user logs into the web dashboard to trigger announcements remotely.

3. The STM32 Nucleo board receives command data from the ESP8266 via serial communication.

4. Upon receiving a command, the STM32 triggers the audio playback and updates the LCD display with relevant details.

5. The ESP8266 also logs each announcement on the web interface, making it easy to view past activity.

## System Block Diagram:

![alt text](image.png)

## 🔮 Future Improvements:

- Cloud integration for real-time remote access

- Voice-to-text announcements

- Scheduling and automated reminders

- Integration with IoT notification systems (e.g., MQTT or Firebase)

## 🙌 Credits:

Developed by **Adith**, **Karthik**, and **Pooja Shree**

A project built to bridge technology and communication — one smart announcement at a time.
