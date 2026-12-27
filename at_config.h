/* at_config.h - Clock, ADC calibration, pin mappings, and shared structs */

/* Prevent multiple inclusion of this header file */
#ifndef AGRO_CONFIG_H
/* Define header guard macro */
#define AGRO_CONFIG_H
/* Include LPC2148 register definitions header */
#include <LPC214x.h>
/* External crystal oscillator frequency (12 MHz) */
#define FOSC 12000000UL
/* CPU core clock frequency after PLL0 multiplication (60 MHz) */
#define CCLK (5UL * FOSC)
/* Peripheral clock frequency (CCLK / 4 = 15 MHz) */
#define PCLK (CCLK / 4UL)
/* UART0 serial communication baud rate (9600 bps) */
#define UART0_BAUD 9600UL
/* Target ADC0 operating clock frequency (3 MHz) */
#define ADCLK 3000000UL
/* ADC0 clock divider value for AD0CR register */
#define ADC_CLKDIV ((PCLK / ADCLK) - 1UL)
/* Raw ADC reading representing dry soil for YL-69/FC-28 sensor (0%) */
#define SOIL_ADC_DRY 980U
/* Raw ADC reading representing wet soil for YL-69/FC-28 sensor (100%) */
#define SOIL_ADC_WET 350U
/* Default dry soil moisture threshold to start irrigation (%) */
#define DEF_DRY_PCT 35U
/* Default target soil moisture threshold to stop irrigation (%) */
#define DEF_TARGET_PCT 60U
/* Default schedule 1 hour (06:00 AM) */
#define DEF_S1_HH 6U
/* Default schedule 1 minute (06:00 AM) */
#define DEF_S1_MM 0U
/* Default schedule 2 hour (18:00 / 6:00 PM) */
#define DEF_S2_HH 18U
/* Default schedule 2 minute (18:00 / 6:00 PM) */
#define DEF_S2_MM 0U
/* Default maximum continuous pump runtime limit in seconds */
#define DEF_MAX_PUMP_S 120U
/* Maximum configurable pump runtime limit allowed in menu (seconds) */
#define MAX_PUMP_S 300U
/* Sensor sampling and UART0 logging interval in seconds */
#define SAMPLE_SEC 5U
/* GPIO pin number P0.4 connected to pump relay driver / LED */
#define PUMP_PIN 4U
/* GPIO pin number P0.18 connected to AUTO/MANUAL mode switch (SW1) */
#define MODE_SW_PIN 18U
/* GPIO pin number P0.19 connected to manual pump toggle switch (SW2) */
#define MANUAL_SW_PIN 19U
/* Pin number P0.3 mapped to EINT1 configuration menu interrupt (SW3) */
#define EINT1_PIN 3U
/* Pin number P0.7 mapped to EINT2 emergency stop interrupt (SW4) */
#define EINT2_PIN 7U
/* Operating mode value representing automatic scheduled irrigation */
#define MODE_AUTO 0
/* Operating mode value representing manual push-button pump control */
#define MODE_MANUAL 1
/* Structure to hold RTC date and time fields */
typedef struct { unsigned char sec, min, hour, day, month; unsigned int year; } RTC_Time;
/* Structure to hold user-configurable irrigation parameters */
typedef struct { unsigned char dry_pct, target_pct, s1_hh, s1_mm, s2_hh, s2_mm; unsigned int max_s; } AgroConfig;
/* Structure to hold live runtime state of the irrigation system */
typedef struct {
    /* Current mode, pump state, soil %, manual button lock, and emergency log flag */
    unsigned char mode, pump_on, soil_pct, manual_locked, emg_logged;
    /* Latest LM35 temperature reading in tenths of degree C */
    long temp_tenths;
    /* Timestamps for pump start, last sensor log, last LCD refresh, and schedule run keys */
    unsigned long pump_start_s, last_sample_s, last_lcd_ms, s1_key, s2_key;
    /* RTC timestamp recorded when the pump turned ON */
    RTC_Time pump_on_rtc;
} AgroState;
/* Global configuration structure defined in at_main.c */
extern AgroConfig g_cfg;
/* Global runtime state structure defined in at_main.c */
extern AgroState  g_st;
/* End of header guard */
#endif
