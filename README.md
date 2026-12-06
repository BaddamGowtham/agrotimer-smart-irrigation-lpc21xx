# AgroTimer — Intelligent Plant Monitoring & Automated Irrigation System (LPC2148)

An ARM7 (**NXP LPC2148**) smart irrigation controller written in modular register-level Embedded C for **Keil µVision** and verified in **Proteus** and on hardware.

## Features
- **Sensor Acquisition (`ADC0`)**: 10-bit soil moisture (`AD0.1 / P0.28`, YL-69/FC-28 with 4-sample averaging) and `LM35` ambient temperature (`AD0.2 / P0.29`).
- **Auto & Manual Irrigation**: RTC-scheduled automatic watering (`06:00` & `18:00`) with moisture hysteresis (`35%` dry start, `60%` target stop), plus press-to-toggle Manual mode (`P0.18` / `P0.19`).
- **Safety & VIC Interrupts**: Highest-priority `EINT2` (`P0.7`, VIC Slot 0) latched emergency shutdown (`D` → `#` acknowledge), monotonic `Timer0` runtime limit (`1–300 s`), and `P0.4` power-up OFF protection.
- **Local & Serial Interface**: `16×2` LCD (`P0.8–P0.17`), `4×4` keypad (`P1.16–P1.23`), `EINT1` (`P0.3`, VIC Slot 1) configuration menu, and `UART0` (`P0.0 / P0.1`, `9600 baud 8N1`) timestamped logs.

## Project Structure (22 Files)
- **System & Config**: `at_config.h`, `at_main.c`
- **Timers & Delays**: `at_delay.h`, `at_timer.c`
- **Peripheral Drivers**: `at_lcd.h/c`, `at_adc.h/c`, `at_gpio.h/c`, `at_keypad.h/c`, `at_rtc.h/c`, `at_interrupt.h/c`, `at_uart.h/c`
- **Control & UI**: `at_irrigation.h/c`, `at_menu.h/c`

## Keil µVision Build Steps
1. Create a new Keil µVision project targeting **NXP LPC2148** and allow Keil to add `Startup.s`.
2. Add all 11 `at_*.c` files to **Source Group 1** (keep all 11 `at_*.h` files in the same folder).
3. Set **Xtal = 12.0 MHz** and enable **Create HEX File** under **Options for Target → Output**, then press **F7** to build.
