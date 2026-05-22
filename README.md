# Kame Quadruped Robot

![Arduino](https://img.shields.io/badge/Arduino-00878A?style=for-the-badge&logo=arduino&logoColor=white)
![C++](https://img.shields.io/badge/C++-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white)
![ESP32](https://img.shields.io/badge/ESP32-E7352C?style=for-the-badge&logo=espressif&logoColor=white)
![Servo](https://img.shields.io/badge/Servo-8%20Channels-orange?style=for-the-badge)
![WiFi](https://img.shields.io/badge/WiFi-Controlled-blue?style=for-the-badge&logo=wifi&logoColor=white)

A four-legged walking robot (quadruped) built on the open-source **Kame** design, controlled via WiFi using an ESP32 microcontroller and 8 servo motors. The robot implements multiple gait patterns and responds to HTTP commands from a web interface.

---

## Hardware

| Component | Quantity | Purpose |
|---|---|---|
| ESP32 | 1 | Main controller + WiFi server |
| Servo motors | 8 | 4× shoulder joints + 4× knee/hip joints |
| 3D printed frame | — | Kame chassis |
| Power supply | — | LiPo battery |

---

## Firmware Structure

```
cam1/cam1.ino               # Camera module 1
cam2/cam2.ino               # Camera module 2
initial_position/           # Servo calibration and home position
movement1/                  # Gait pattern 1 — forward walk
movement2/                  # Gait pattern 2
movement3/                  # Gait pattern 3
movement4/                  # Gait pattern 4
```

---

## Gait Implementation

The robot uses diagonal leg pairs for stable locomotion:
- **Shoulder servos** control forward/backward swing angle
- **Knee/Hip servos** control lift height
- Timing parameters (`SWING_TIME`, `LIFT_ANGLE`, `STEP_FORWARD`) are tunable per gait

```cpp
void walkForward(int steps, int speed) {
  // Alternate diagonal leg pairs: (UpRight + DownLeft) and (UpLeft + DownRight)
}
```

---

## WiFi Control

The ESP32 hosts a lightweight HTTP server. Movement commands are sent as HTTP POST requests with a `steps` parameter:

```
POST / HTTP/1.1
Content-Type: application/x-www-form-urlencoded
steps=10
```

---

## Getting Started

1. Install the **ESP32 board package** in Arduino IDE
2. Install the `ESP32Servo` library
3. Set your WiFi credentials in the sketch
4. Upload `initial_position.ino` first to calibrate servo positions
5. Upload the desired movement sketch

---

## Documentation

- `Flow chart of Kame R.png` — system architecture and control flow
- `kame_project_budget.xlsx` — component costs and BOM
