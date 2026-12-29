# STM32 and 8051 Programming Tasks

A collection of educational projects and laboratory assignments implemented on the STM32F411RE microcontroller (Nucleo family), along with low-level assembly language programs for the 8051 architecture.

## Table of Contents

### STM32 Projects (C / HAL)
Projects developed in the STM32CubeIDE environment using the HAL (Hardware Abstraction Layer) library.

*   a2d_displaying - Reading voltage via an ADC (Analog-to-Digital Converter) and dynamically displaying the value on a 4-digit, 7-segment display.
*   SPI - Communication with a LIS35DE accelerometer via the SPI bus. The program reads acceleration across three axes (X, Y, Z), converts the values ​​into *g* units, and transmits the results via UART.
*   serial - Advanced UART serial port handling using the DMA (Direct Memory Access) mechanism, enabling efficient transmission and reception of data frames.
*   puls_exercise - A project designed for heart rate measurement. It utilizes an ADC with DMA to sample an analog signal, displays the result locally, and sends diagnostic data to a PC.
*   timer_7_seg - Implementation of a clock/stopwatch. It uses hardware timers for timekeeping (minutes/seconds) and for multiplexing the display.
*   diodes_toggling - A classic "Blinky" project demonstrating basic GPIO configuration and time delays.
*   timer_basic - A demonstration of timer operation using interrupts.
*   eth_prj - STM32F407VET6 + LAN8720 over RMII w/ lwIP, ping & framed udp echo. CMake project, uses embedkit as a git submodule, see [eth_prj/README.md](eth_prj/README.md).
*   can_prj - STM32F407VET6 + SN65HVD230 over CAN, framed echo. CMake project, uses embedkit as a git submodule, see [can_prj/README.md](can_prj/README.md).
*   counter_modified - An event counter with additional control logic. ### Assembler (8051) Projects
Located in the `assembler/` folder, these projects focus on the classic 8051 architecture.
*   servo_control - basic prg 4 controling servo w/ timer and pulse generation.
*   LED Blinking - Controlling pin P0.0 using Timer 0 interrupts (counting cycles to achieve a 1-second period).
*   7-Segment Counter - A program that displays digits on a 7-segment display using a character code lookup table and the `MOVC` instruction.

## Technologies Used
*   Microcontrollers: STM32F411RETX (Cortex-M4), Intel 8051.
*   Interfaces: SPI, UART (with DMA), ADC, I2C.
*   Peripherals: LIS35DE accelerometer, 7-segment displays, hardware timers.
*   Tools: STM32CubeIDE, STM32CubeMX, 8051 Assembler.

## Getting Started
1. For STM32: Import the selected folder into STM32CubeIDE as an existing project. Configure your programmer (ST-Link) and flash the code onto the Nucleo-F411RE board.
2. For 8051: The `.asm` files can be compiled using any standard 8051-compatible assembler (e.g., Keil or online simulators).
3. For eth_prj & can_prj: `git submodule update --init`, then follow [eth_prj/README.md](eth_prj/README.md) or [can_prj/README.md](can_prj/README.md).

---
This project was created 4 educational purposes :)

Built with ❤️ using C/HAL NO LICENSE  / FREE 2 USE © 2022