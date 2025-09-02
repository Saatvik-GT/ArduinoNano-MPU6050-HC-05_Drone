# Arduino Nano Drone (MPU6050 + Bluetooth Control)

This is a DIY quadcopter flight controller built with Arduino Nano and MPU6050 for pitch/roll stabilization.  
The drone is controlled via HC-05 Bluetooth module and a mobile app (Bluetooth terminal).

---

## Features
- Reads gyro + accelerometer data from MPU6050  
- Implements a simple PID controller for pitch & roll  
- Controls 4 brushless motors via ESCs  
- Supports Bluetooth commands for throttle and movement  

---

## Hardware Required
- Arduino Nano (ATmega328P)  
- MPU6050 (Gyroscope + Accelerometer)  
- 4 × Brushless motors + ESCs  
- HC-05 Bluetooth module  
- LiPo Battery  
- Drone frame + propellers  

---

## Wiring Connections

### MPU6050 → Arduino Nano
| MPU6050 Pin | Arduino Nano Pin |
|-------------|------------------|
| VCC         | 5V               |
| GND         | GND              |
| SCL         | A5               |
| SDA         | A4               |

### HC-05 Bluetooth → Arduino Nano
| HC-05 Pin | Arduino Nano Pin |
|-----------|------------------|
| VCC       | 5V               |
| GND       | GND              |
| TXD       | RX (D0)\*        |
| RXD       | TX (D1)\* (via voltage divider) |

Note: Use a voltage divider (2 × resistors, e.g. 1k + 2k) on the Nano → HC-05 TX line (because HC-05 RX works at 3.3V).  

### ESCs → Arduino Nano
| ESC Signal Wire | Arduino Nano Pin |
|-----------------|------------------|
| Front Left      | D3               |
| Front Right     | D5               |
| Rear Left       | D6               |
| Rear Right      | D9               |

(ESC power wires go directly to the LiPo battery)

---

## Bluetooth Controls
Using any Bluetooth terminal app:
- `U` → Increase throttle (Up)  
- `D` → Decrease throttle (Down)  
- `F` → Forward  
- `B` → Backward  
- `L` → Left  
- `R` → Right  
- `S` → Stabilize / Hover  

---

## Safety Notes
- Always remove propellers while testing indoors.  
- Calibrate ESCs before flight.  
- Tune PID values (Kp, Ki, Kd) for stability.  
- Fly in an open area with safety precautions.  

---

## License
This project is open-source for educational use.  
Not intended for commercial drone flight without further development.
