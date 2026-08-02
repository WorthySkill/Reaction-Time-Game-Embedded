# Two-Player Reaction Time Game


A bare-metal hardware-software system designed for the PIC16F877A microcontroller that evaluates user reaction speeds with millisecond-level precision. This project demonstrates low-level firmware engineering, register configuration, peripheral driver development, and hardware-software emulation.

## 🚀 System Architecture & Features
* **Precision Interval Timing:** Configured the internal 16-bit Timer1 module to trigger a high-priority peripheral interrupt exactly every 1.00 milliseconds at a $4\text{ MHz}$ oscillator frequency ($F_{osc}/4$ instruction cycle).
* **Cheat & False-Start Detection:** Designed a continuous loop monitoring system during the random staging window ($2\text{s} - 6\text{s}$) to catch immediate player fouls and penalize early button clicks before the green flash.
* **Peripheral Hardware Drivers:** Programmed custom operational interfaces for a character $16\times2$ Liquid Crystal Display (LCD) and a multi-channel LED/button matrix over dedicated GPIO banks.
* **Persistent Session Data:** Implemented local state variables tracking a rolling session high score to dynamically display runtime records on the secondary UI banner.

## 🎛️ Low-Level Register Configurations
* `T1CON = 0x00` - Initializes Timer1 with a 1:1 internal clock prescaler.
* `TMR1H = 0xFC`, `TMR1L = 0x18` - Preloads the 16-bit register value ($65536 - 1000 = 64536$) to generate an overflow flag exactly every $1000$ instruction cycles ($1\text{ ms}$).
* `INTCON.GIE = 1`, `INTCON.PEIE = 1` - Master global and peripheral interrupt flags enabling asynchronous context switches inside the ISR.

## 🛠️ Tech Stack & Tools
* **Language:** Embedded C / Bare-Metal Hardware Layout
* **Hardware Target:** PIC16F877A Microcontroller
* **IDE & Toolchain:** MikroC PRO for PIC / MPLAB X
* **Simulation & Verification:** Proteus Design Suite

## 📁 Repository Structure
* `EmbProject.c` - Complete source code file containing register initialization routines, the main state-machine loop, and the asynchronous Interrupt Service Routine (ISR).
* `Simulation/` - Structural project files and schematic layout models configured for Proteus verification.
