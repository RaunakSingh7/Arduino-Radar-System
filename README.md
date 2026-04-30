# 📡 Ultrasonic Radar System 

A real-time, hardware-software radar prototype built purely with C and an Arduino microcontroller. This project detects physical objects, calculates their proximity, and maps them dynamically to a custom-built Command Line Interface (CLI) dashboard.

## 🛠️ Tech Stack
* **Microcontroller:** Arduino Uno
* **Languages:** C / C++ (Arduino)
* **Hardware:** HC-SR04 Ultrasonic Sensor, SG90 Micro Servo Motor

## 🚀 Features
1. **Precise Object Detection:** Programmed the system logic in C to accurately calculate proximity using sound wave time-of-flight.
2. **Sweep Mechanism:** Servo motor automatically sweeps 180° to scan the environment in real-time.
3. **Pure C User Interface:** Created a dynamic Windows Command Line UI using the `<windows.h>` API to read Serial Port data and display an ASCII proximity dashboard, strictly avoiding Java/Processing.

## 🔌 Circuit / Wiring Diagram
| Component | Pin Connection | Arduino Pin |
| :--- | :--- | :--- |
| **HC-SR04** | VCC, GND | 5V, GND |
| | Trig | D10 |
| | Echo | D11 |
| **SG90 Servo** | Power, GND | 5V, GND |
| | Signal | D9 |

## ⚙️ How to Run
1. Upload the `Arduino_Radar.ino` code to your Arduino board.
2. Close the Arduino IDE Serial Monitor.
3. Open `radar_ui.c` and edit the `COM_PORT` definition to match your Arduino's port (e.g., `COM5`).
4. Compile the C code via GCC: `gcc radar_ui.c -o radar_ui`
5. Run the executable `./radar_ui` to view the live dashboard.