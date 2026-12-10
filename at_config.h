// at_config.h - Clock, ADC calibration, pin mappings, and shared structs
#ifndef AGRO_CONFIG_H
#define AGRO_CONFIG_H
#include <LPC214x.h>
#define FOSC 12000000UL
#define CCLK (5UL * FOSC)
#define PCLK (CCLK / 4UL)
#define UART0_BAUD 9600UL
#define ADCLK 3000000UL
#define ADC_CLKDIV ((PCLK / ADCLK) - 1UL)
#define SOIL_ADC_DRY 980U // YL-69/FC-28 dry
#define SOIL_ADC_WET 350U // YL-69/FC-28 wet
#define DEF_DRY_PCT 35U
#define DEF_TARGET_PCT 60U
#define DEF_S1_HH 6U
#define DEF_S1_MM 0U
#define DEF_S2_HH 18U
#define DEF_S2_MM 0U
#define DEF_MAX_PUMP_S 120U
#define MAX_PUMP_S 300U
#define SAMPLE_SEC 5U
#define PUMP_PIN 4U
#define MODE_SW_PIN 18U
#define MANUAL_SW_PIN 19U
#define EINT1_PIN 3U
#define EINT2_PIN 7U
#define MODE_AUTO 0
#define MODE_MANUAL 1
typedef struct { unsigned char sec, min, hour, day, month; unsigned int year; } RTC_Time;
typedef struct { unsigned char dry_pct, target_pct, s1_hh, s1_mm, s2_hh, s2_mm; unsigned int max_s; } AgroConfig;
typedef struct {
    unsigned char mode, pump_on, soil_pct, manual_locked, emg_logged;
    long temp_tenths;
    unsigned long pump_start_s, last_sample_s, last_lcd_ms, s1_key, s2_key;
    RTC_Time pump_on_rtc;
} AgroState;
extern AgroConfig g_cfg;
extern AgroState  g_st;
#endif
