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

## Keil µVision Build Stepsw
1. Create a new Keil µVision project targeting **NXP LPC2148** and allow Keil to add `Startup.s`.
2. Add all 11 `at_*.c` files to **Source Group 1** (keep all 11 `at_*.h` files in the same folder).
3. Set **Xtal = 12.0 MHz** and enable **Create HEX File** under **Options for Target → Output**, then press **F7** to build.
<img width="1344" height="756" alt="image" src="https://github.com/user-attachments/assets/c3a8bb64-ba43-4948-99c1-a3b30e00d485" />
<img width="1152" height="864" alt="image" src="https://github.com/user-attachments/assets/edac9ce9-9cae-429d-8dfd-2e7193e9e4d8" />
1)It shows the main menu with pump on
<img width="1040" height="553" alt="WhatsApp Image 2026-12-16 at 9 46 29 AM" src="https://github.com/user-attachments/assets/6085bca5-ec84-49db-9e79-f481d4a7bc3b" />
2)It shows the main menu with pump off
<img width="1040" height="624" alt="WhatsApp Image 2026-12-16 at 9 46 27 AM" src="https://github.com/user-attachments/assets/dc8925d5-c291-45e1-b407-95f9fd5db4f3" />
3)It shows the configuration menu when we press ENT
<img width="1040" height="579" alt="WhatsApp Image 2026-12-16 at 9 46 31 AM" src="https://github.com/user-attachments/assets/a24e5280-47d4-4758-b743-01e0e162a795" />
4)It shows the EMERGENCY SHUT DOWN when we press ENT
<img width="1040" height="537" alt="WhatsApp Image 2026-12-16 at 9 46 26 AM" src="https://github.com/user-attachments/assets/38d9778e-2b74-427f-b1f2-bd34545905d8" />





