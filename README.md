# 📏 STM32F4 Ultrasonic Distance Measurement System (Bare-Metal)

![C Language](https://img.shields.io/badge/Language-C-00599C?style=for-the-badge&logo=c)
![STM32CubeIDE](https://img.shields.io/badge/IDE-STM32CubeIDE-009639?style=for-the-badge&logo=stmicroelectronics)
![UART](https://img.shields.io/badge/UART-Serial-FF6F00?style=for-the-badge)
![Ultrasonic Sensor](https://img.shields.io/badge/Sensor-Ultrasonic-0078D7?style=for-the-badge)

---

## 📌 Project Overview
This is a **bare-metal STM32F4 project** implementing a **real-time ultrasonic distance measurement system**. It uses **direct register-level programming** without HAL or middleware, providing precise control over GPIOs, timers, and UART.  

**Key Features:**
- Bare-metal STM32F4 programming (no HAL)  
- Microsecond-accurate distance measurement using TIM1  
- UART serial communication for live readings  
- Modular code structure for easy expansion   

**Applications:**
- Robotics obstacle detection  
- Parking sensors  
- Industrial proximity monitoring  

---

## 🧩 Hardware Components

| Component          | STM32 Pin / Connection | Description                           |
|-------------------|----------------------|---------------------------------------|
| Ultrasonic TRIG    | PA0                  | Output Trigger Pulse                  |
| Ultrasonic ECHO    | PA1                  | Input Echo Signal                     |
| USART1 TX          | PB6                  | Serial output for distance readings   |
| USART1 RX          | PB7                  | Serial input (optional)               |
| TIM1               | Internal Timer       | Microsecond pulse measurement         |
| SysTick            | Internal Timer       | Millisecond delay                      |
| Power Supply       | 3.3V / 5V            | MCU and sensor operation              |

---

## 🏗 System Architecture (Bare-Metal)

```text
        ┌───────────────┐
        │ Trigger Sensor│  PA0 (Bare-Metal GPIO)
        └───────┬───────┘
                │
                v
        ┌───────────────┐
        │ Echo Capture  │  PA1 / TIM1 (Bare-Metal Timer)
        └───────┬───────┘
                │
                v
        ┌───────────────┐
        │ Distance Calc │
        └───────┬───────┘
                │
                v
        ┌───────────────┐
        │ UART Output   │  PB6/TX (Bare-Metal USART)
        └───────────────┘
