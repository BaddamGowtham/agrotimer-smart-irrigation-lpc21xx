# AgroTimer — Intelligent Plant Monitoring & Automated Irrigation System (LPC2148)

An ARM7 (**NXP LPC2148**) smart irrigation controller written in modular register-level Embedded C for **Keil µVision** and verified in **Proteus** and on hardware.

## Features

* **Sensor Acquisition (`ADC0`)**: 10-bit soil moisture (`AD0.1 / P0.28`, YL-69/FC-28 with 4-sample averaging) and `LM35` ambient temperature (`AD0.2 / P0.29`).
* **Auto & Manual Irrigation**: RTC-scheduled automatic watering (`06:00` & `18:00`) with moisture hysteresis (`35%` dry start, `60%` target stop), plus press-to-toggle Manual mode (`P0.18` / `P0.19`).
* **Safety & VIC Interrupts**: Highest-priority `EINT2` (`P0.7`, VIC Slot 0) latched emergency shutdown (`D` → `#` acknowledge), monotonic `Timer0` runtime limit (`1–300 s`), and `P0.4` power-up OFF protection.
* **Local & Serial Interface**: `16×2` LCD (`P0.8–P0.17`), `4×4` keypad (`P1.16–P1.23`), `EINT1` (`P0.3`, VIC Slot 1) configuration menu with `'C'` backspace, and `UART0` (`P0.0 / P0.1`, `9600 baud 8N1`) timestamped logs.

## Project Structure (22 Files)

* **System & Config**: `at_config.h`, `at_main.c`
* **Timers & Delays**: `at_delay.h`, `at_timer.c`
* **Peripheral Drivers**: `at_lcd.h/c`, `at_adc.h/c`, `at_gpio.h/c`, `at_keypad.h/c`, `at_rtc.h/c`, `at_interrupt.h/c`, `at_uart.h/c`
* **Control & UI**: `at_irrigation.h/c`, `at_menu.h/c`

## Pin Mapping

| Interface | LPC2148 Pin(s) | Purpose |
| :--- | :--- | :--- |
| Soil Moisture (`YL-69/FC-28`) | `P0.28 / AD0.1` | 10-bit ADC input (4-sample avg) |
| Temperature (`LM35`) | `P0.29 / AD0.2` | 10-bit ADC input (10 mV/°C) |
| Pump Output / Status LED | `P0.4` | Active-HIGH digital output |
| Mode Switch (`SW1`) | `P0.18` | `HIGH` = AUTO, `LOW` = MANUAL |
| Manual Toggle (`SW2`) | `P0.19` | Press-to-toggle pump (30 ms debounce) |
| Config Menu (`SW3`) | `P0.3 / EINT1` | Falling-edge IRQ (VIC Slot 1) |
| Emergency Stop (`SW4`) | `P0.7 / EINT2` | Falling-edge IRQ (VIC Slot 0, highest) |
| 4×4 Keypad Rows / Cols | `P1.16–P1.19` / `P1.20–P1.23` | Row outputs / Column inputs |
| 16×2 LCD Data / Ctrl | `P0.8–P0.15` / `P0.16–P0.17` | 8-bit data, `RS`, `EN` (`RW` = `GND`) |
| UART0 Serial | `P0.0 / P0.1` | `TXD0` / `RXD0` (9600 baud, 8N1) |

## Default Settings

| Parameter | Default Value |
| :--- | :--- |
| Dry Threshold (Start) | `35%` |
| Target Threshold (Stop) | `60%` |
| Daily Schedules | `06:00` and `18:00` |
| Maximum Pump Runtime | `120 s` (configurable `1–300 s`) |
| Sensor Logging Interval | `5 s` |
| UART0 Baud Rate | `9600 baud, 8N1` |
| Default RTC | `23/11/2026 05:59:50` |

## Keil µVision Build Steps

1. Create a new Keil µVision project targeting **NXP LPC2148** and allow Keil to add `Startup.s`.
2. Add all 11 `at_*.c` files to **Source Group 1** (keep all 11 `at_*.h` files in the same folder).
3. Set **Xtal = 12.0 MHz** and enable **Create HEX File** under **Options for Target → Output**, then press **F7** to build.

## Working of AgroTimer

AgroTimer is an **LPC2148 (ARM7TDMI-S)** automated plant monitoring and smart irrigation controller that combines scheduled watering, soil moisture hysteresis, manual override, live configuration, and fail-safe emergency stop.

### 1. Startup & Initialization

1. **Clock Setup (`PLL0`)**: Generates a **60 MHz CPU clock (`CCLK`)** and **15 MHz peripheral clock (`PCLK`)** from the 12 MHz crystal.
2. **Peripherals**: Initializes `Timer0` (1 ms system tick), `Timer1` (us/ms delays), 8-bit **16×2 LCD**, safe pump GPIO (`P0.4` forced OFF first), debounced switches, **4×4 keypad**, **ADC0** (3 MHz clock), internal **RTC**, and **UART0** (9600 baud, 8N1).
3. **Safety Check**: Checks the emergency stop pin (`P0.7`) before switching it to interrupt mode. If held LOW at power-up, the system immediately latches into **EMERGENCY STOP**.
4. **VIC Interrupt Priority**:
   * **Slot 0 (Highest)**: `EINT2` (`P0.7`) — Emergency Stop (cuts pump OFF instantly in hardware ISR)
   * **Slot 1**: `EINT1` (`P0.3`) — Configuration Menu Request
   * **Slot 2**: `Timer0` — 1 ms monotonic tick counter

### 2. Sensor Monitoring & Display

* **Soil Moisture (`AD0.1 / P0.28`)**: Samples the YL-69/FC-28 sensor 4 times, averages the reading, and maps it linearly between `SOIL_ADC_DRY` (980 → 0%) and `SOIL_ADC_WET` (350 → 100%).
* **Temperature (`AD0.2 / P0.29`)**: Reads the LM35 sensor (10 mV/°C) and scales it to tenths of a degree Celsius.
* **UART0 Logging**: Logs timestamped `SOIL`, `TEMP`, and `PUMP` readings every **5 seconds** over 9600-baud serial (HyperTerminal / Virtual Terminal).
* **16×2 LCD (1 s refresh)**:
  * **Row 0**: Alternates between `SOIL:XX% T:XX.XC` (4 s) and `DD/MM   HH:MM:SS` (2 s).
  * **Row 1**: Shows current mode and pump state (`AUTO PUMP:ON/OFF`, `MAN PUMP:ON/OFF`, or live elapsed seconds `AUTO P:ON XXs`).

### 3. Control Loop Priorities

The main loop runs tasks strictly in priority order:

1. **Priority 1 — Emergency Stop (`EINT2` / `P0.7`)**: Keeps the pump latched OFF, shows `EMERGENCY STOP!` / `PUMP:OFF LATCHED`, and waits for the **`D` → `#`** keypad sequence to clear the latch and return to standby.
2. **Priority 2 — Configuration Menu (`EINT1` / `P0.3`)**:
   * Immediately turns the pump OFF for safety while inside the menu.
   * Allows editing **1. RTC (`DDMMYYYY` / `HHMMSS`)**, **2. Soil Thresholds (`Dry %` / `Target %`)**, **3. AM/PM Schedules (`HHMM`)**, and **4. Max Pump Timeout (`1–300 s`)**.
   * Keypad controls: **`C`** = Backspace, **`*`** = Clear, **`#`** = OK/Confirm, **`D`** = Exit/Cancel.
   * On exit (`D`), if the pump was running before `EINT1`, it displays and logs **`PUMP OFF DURING CONFIG : <time>s`**, shifts the runtime timer so paused time doesn't count against timeout, and automatically resumes the pump.
3. **Priority 3 — Periodic Sensor Logging**: Reads ADC0 and sends a formatted log line to UART0 every 5 seconds.
4. **Priority 4 — Irrigation Control (`AUTO` / `MANUAL`)**:
   * **AUTO Mode (`SW1 / P0.18` HIGH)**: Turns the pump ON once per scheduled time (`06:00` and `18:00` by default) if soil moisture is below the dry limit (`35%`). Turns the pump OFF when moisture reaches the target (`60%`) or hits the max runtime timeout (`120 s` default). Logs exact `ON`, `OFF`, and total `DUR` (seconds) on UART0 and briefly displays `RUN TIME` on the LCD.
   * **MANUAL Mode (`SW1 / P0.18` LOW)**: Press-to-toggle control via `SW2` (`P0.19`) — first press turns the pump ON, second press turns it OFF (with 30 ms debounce and max-runtime timeout protection).
5. **Priority 5 — LCD Refresh**: Updates the display once per second for stable, flicker-free output.

## System Block Diagram

&lt;img width=&quot;1024&quot; height=&quot;635&quot; alt=&quot;AgroTimer System Architecture &amp; Block Diagram&quot; src=&quot;https://github.com/user-attachments/assets/7ecec931-c8a4-4561-99c4-3b957b176c97&quot; /&gt;

## Circuit Diagram

&lt;img width=&quot;1344&quot; height=&quot;756&quot; alt=&quot;AgroTimer Circuit Diagram&quot; src=&quot;https://github.com/user-attachments/assets/73ffd5a5-b8a0-481d-911c-970af57d49c5&quot; /&gt;

## Proteus Simulator Circuit Diagram

&lt;img width=&quot;985&quot; height=&quot;753&quot; alt=&quot;Proteus Simulator Circuit Diagram&quot; src=&quot;https://github.com/user-attachments/assets/fff9c40d-0178-48b2-ab6b-88bb187b00b8&quot; /&gt;

## Hardware Output Screenshots

**1. Main Screen — Pump ON**

&lt;img width=&quot;1040&quot; height=&quot;553&quot; alt=&quot;Main screen with pump ON&quot; src=&quot;https://github.com/user-attachments/assets/6085bca5-ec84-49db-9e79-f481d4a7bc3b&quot; /&gt;

**2. Main Screen — Pump OFF**

&lt;img width=&quot;1040&quot; height=&quot;624&quot; alt=&quot;Main screen with pump OFF&quot; src=&quot;https://github.com/user-attachments/assets/dc8925d5-c291-45e1-b407-95f9fd5db4f3&quot; /&gt;

**3. Configuration Menu (`EINT1` Pressed)**

&lt;img width=&quot;1040&quot; height=&quot;579&quot; alt=&quot;Configuration menu on EINT1&quot; src=&quot;https://github.com/user-attachments/assets/a24e5280-47d4-4758-b743-01e0e162a795&quot; /&gt;

**4. Emergency Shutdown (`EINT2` Pressed)**

&lt;img width=&quot;1040&quot; height=&quot;537&quot; alt=&quot;Emergency shutdown on EINT2&quot; src=&quot;https://github.com/user-attachments/assets/38d9778e-2b74-427f-b1f2-bd34545905d8&quot; /&gt;

## Sample UART0 Log (HyperTerminal)

See the full captured session in [CAPTURE.TXT](https://www.google.com/search?q=CAPTURE.TXT).

```text
AGROTIMER READY | 23/11/2026 05:59:50
05:59:55 SOIL=0% TEMP=26.7C PUMP=OFF
06:00:00 SCHEDULE | PUMP=ON
06:01:20 TARGET REACHED | PUMP=OFF | ON=06:00:00 OFF=06:01:20 DUR=81s
06:03:07 EINT1 CONFIG | PUMP=OFF
05:59:50 RTC UPDATED
05:59:51 CONFIG EXIT
06:03:02 EINT2 EMERGENCY STOP | PUMP=OFF | LATCHED
06:00:08 EMERGENCY ACK | STANDBY
```

## Hardware Notes

* On the **Vector India LPC2148 board**, connect `SW1–SW4` to the **`ACTIVE LOW` (`SW5–SW8`)** bank so switches pull the pins to `GND` when pressed.
* On the keypad header (`C0 C1 C2 C3 R0 R1 R2 R3`), wire **`R0–R3` → `P1.16–P1.19`** and **`C0–C3` → `P1.20–P1.23`**.
* `at_rtc.c` uses `CCR = 1` (`PCLK` prescaler) so Proteus and powered-on hardware tick identically. For battery-backed power-off timekeeping on hardware with a `32.768 kHz` crystal and `VBAT`, switch `CCR` to `0x11`.
