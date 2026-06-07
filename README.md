# PWM-Based DC Motor Speed Control
### STM32 Nucleo-F411RE — Bare-Metal Firmware

![Platform](https://img.shields.io/badge/Platform-STM32F411RE-blue)
![Language](https://img.shields.io/badge/Language-Bare--Metal%20C-green)
![PWM](https://img.shields.io/badge/PWM-1kHz%2050%25%20Duty%20Cycle-orange)
![Status](https://img.shields.io/badge/Status-Complete%20%26%20Verified-brightgreen)

---

## Project Overview

This repository contains bare-metal embedded C firmware for generating a PWM signal on the STM32 Nucleo-F411RE board. The firmware directly configures the STM32 hardware registers — no HAL, no Arduino libraries — to produce a precise 1kHz PWM output on pin PA5 via TIM2 Channel 1.

This project is the firmware implementation component of a broader motor control study conducted in the context of an industry-sponsored AGV (Automated Guided Vehicle) project by **Austech EnggFab Pvt. Ltd., Pune** — a manufacturing company working on farm mechanisation solutions for inter-cultivation work.

The companion simulation (Simulink PI Speed Controller) validates the control strategy; this firmware is what would drive the actual BLDC hub motor controllers in hardware.

---

## Real-World Context

**Industry Sponsor:** Austech EnggFab Pvt. Ltd. (Talegaon Industrial Area, Pune)

**Problem Statement:** Design a lightweight AGV capable of navigating between crop rows autonomously in a repeating S-pattern, as a low-cost alternative to tractors for agricultural inter-cultivation work.

**Proposed Hardware:**
- 2× 24V 250W BLDC Hub Motors (e-bike type)
- 2× e-bike motor controllers (PWM signal input)
- 24V 12Ah Li-ion battery
- STM32 microcontroller for motor control logic

**My Scope:** Motor control firmware — generating PWM signals that the motor controllers interpret as speed commands. This repository implements exactly that: a clean, verified PWM output that would connect directly to the motor controller signal wire.

---

## Firmware Details

### Hardware
| Item | Detail |
|------|--------|
| Board | STM32 Nucleo-F411RE |
| MCU | STM32F411RET6 (Cortex-M4, 100 MHz) |
| Programmer | Onboard ST-LINK/V2-1 |
| IDE | STM32CubeIDE |

### PWM Configuration
| Parameter | Value | How |
|-----------|-------|-----|
| System Clock | 100 MHz | Configured via CubeMX clock tree |
| Timer | TIM2 Channel 1 | APB1 bus peripheral |
| Output Pin | PA5 | Alternate Function AF1 |
| Prescaler (PSC) | 99 | 100 MHz ÷ 100 = 1 MHz timer clock |
| Auto-Reload (ARR) | 999 | 1 MHz ÷ 1000 = 1 kHz PWM frequency |
| PWM Frequency | 1 kHz | Standard for motor controllers |
| Duty Cycle | 50% | CCR1 = 500 (adjustable 0–999) |

### How to Change Motor Speed
To change the duty cycle, modify only this line in `Core/Src/main.c`:
```c
TIM2->CCR1 = 500;   // 500 = 50% | 900 = 90% | 100 = 10%
```
Range: 0 (0% — motor off) to 999 (99.9% — full speed)

---

## What the Code Does — Step by Step

```
1. Enable GPIOA clock     → RCC->AHB1ENR |= (1 << 0)
2. Enable TIM2 clock      → RCC->APB1ENR |= (1 << 0)
3. Set PA5 to AF mode     → GPIOA->MODER  = Alternate Function
4. Connect PA5 to TIM2    → GPIOA->AFR[0] = AF1
5. Set prescaler          → TIM2->PSC  = 99
6. Set PWM period         → TIM2->ARR  = 999
7. Set duty cycle         → TIM2->CCR1 = 500
8. Configure PWM Mode 1   → TIM2->CCMR1
9. Enable output          → TIM2->CCER
10. Start timer           → TIM2->CR1
```

No HAL functions. No abstractions. Every register write directly controls the silicon.

---

## Verification

PWM output was verified using the **onboard LD2 green LED** on the Nucleo board (PA5 = Arduino D13 = LD2):

| CCR1 Value | Duty Cycle | LED Brightness |
|------------|------------|----------------|
| 100 | 10% | Very dim |
| 500 | 50% | Medium (dim) |
| 900 | 90% | Bright |

At 1kHz the LED does not visibly flicker — it appears as a steady light whose brightness reflects the duty cycle. This confirms the PWM signal is active and correct.

---

## Project Structure

```
PWM_Motor_Control/
├── Core/
│   ├── Src/
│   │   └── main.c          ← All bare-metal PWM code lives here
│   └── Inc/
├── Drivers/
│   └── CMSIS/              ← Device header files (stm32f411xe.h)
├── STM32F411RETX_FLASH.ld  ← Linker script
└── README.md
```

---

## Companion Project — Simulink Simulation

This firmware is one of two deliverables in this motor control study:

| Deliverable | Description | Tool |
|-------------|-------------|------|
| **This repo** | Bare-metal PWM firmware | STM32CubeIDE, C |
| Simulink Model | Closed-loop PI speed controller simulation | MATLAB/Simulink |

The Simulink model validates the PI control strategy using a DC motor transfer function `G(s) = 1/(0.5s + 1)` with a PI controller (P=1, I=2). The step response confirms stable speed regulation with zero steady-state error.

---

## How to Build and Flash

1. Clone this repository
2. Open STM32CubeIDE → File → Open Projects from File System
3. Select the cloned folder
4. Press `Ctrl+B` to build
5. Connect Nucleo board via USB
6. Press `F11` to flash

---

## Author

**Dhruvesh Kambli**
Final Year E&TC Engineering Student
Bare-metal embedded systems | Motor control | STM32

---

*Firmware size: ~2.6 KB — lean, dependency-free bare-metal code.*
