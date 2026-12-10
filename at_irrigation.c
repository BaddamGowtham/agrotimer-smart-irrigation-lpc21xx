// at_irrigation.c - Auto schedule/hysteresis, manual mode, timeout, and EINT2 ack
#include "at_config.h"
#include "at_irrigation.h"
#include "at_gpio.h"
#include "at_delay.h"
#include "at_uart.h"
#include "at_lcd.h"
#include "at_keypad.h"
#include "at_rtc.h"
#include "at_interrupt.h"
void Irrigation_Init(void) {
    g_cfg.dry_pct = DEF_DRY_PCT;
    g_cfg.target_pct = DEF_TARGET_PCT;
    g_cfg.s1_hh = DEF_S1_HH; g_cfg.s1_mm = DEF_S1_MM;
    g_cfg.s2_hh = DEF_S2_HH; g_cfg.s2_mm = DEF_S2_MM;
    g_cfg.max_s = DEF_MAX_PUMP_S;
    g_st.mode = MODE_AUTO;
    g_st.pump_on = 0;
    g_st.manual_locked = 0;
    g_st.emg_logged = 0;
    g_st.s1_key = 0; g_st.s2_key = 0;
    g_st.last_sample_s = 0; g_st.last_lcd_ms = 0;
    g_st.pump_on_rtc.hour = 0; g_st.pump_on_rtc.min = 0; g_st.pump_on_rtc.sec = 0;
}
void Irrigation_StopAndLock(void) {
    GPIO_PumpOff();
    g_st.manual_locked = 1;
}
static unsigned long make_date_key(const RTC_Time *t) { return ((unsigned long)t->year * 10000UL) + ((unsigned long)t->month * 100UL) + t->day; }
static void start_pump(const RTC_Time *now) {
    g_st.pump_start_s = Timer_GetSec();
    g_st.pump_on_rtc = *now;
    GPIO_PumpOn();
}
static void log_auto_stop(const RTC_Time *now, const char *reason) {
    unsigned long dur_s = Timer_GetSec() - g_st.pump_start_s;
    UART0_LogTime(now);
    UART0_TxString(" ");
    UART0_TxString(reason);
    UART0_TxString(" | ON=");
    UART0_LogTime(&g_st.pump_on_rtc);
    UART0_TxString(" OFF=");
    UART0_LogTime(now);
    UART0_TxString(" DUR=");
    UART0_TxInt((long)dur_s);
    UART0_TxString("s\n");
    LCD_DisplayLine(0, "AUTO PUMP OFF");
    LCD_DisplayLine(1, "RUN TIME: ");
    LCD_Command(0xCA);
    LCD_Int((long)dur_s);
    LCD_String("s     ");
    delay_ms(1200);
}
void Irrigation_Task(const RTC_Time *now) {
    unsigned char mode_now;
    unsigned long sec = Timer_GetSec();
    if(g_emg_latched || g_cfg_active) { // Safety: keep pump OFF in emergency/menu
        GPIO_PumpOff();
        return;
    }
    mode_now = GPIO_ReadMode();
    if(mode_now != g_st.mode) {
        GPIO_PumpOff();
        g_st.mode = mode_now;
        g_st.manual_locked = GPIO_ManualPressed();
        UART0_LogEvent(now, (mode_now == MODE_AUTO) ? "MODE | AUTO" : "MODE | MANUAL");
    }
    if(g_st.pump_on && (sec - g_st.pump_start_s) >= g_cfg.max_s) { // Enforce max runtime limit
        unsigned long dk = make_date_key(now);
        if(now->hour == g_cfg.s1_hh && now->min == g_cfg.s1_mm) g_st.s1_key = dk;
        if(now->hour == g_cfg.s2_hh && now->min == g_cfg.s2_mm) g_st.s2_key = dk;
        GPIO_PumpOff();
        g_st.manual_locked = 1;
        if(g_st.mode == MODE_AUTO) log_auto_stop(now, "TIMEOUT | PUMP=OFF");
        else UART0_LogEvent(now, "TIMEOUT | PUMP=OFF");
        return;
    }
    if(g_st.mode == MODE_MANUAL) {
        unsigned char sw = GPIO_ManualPressed();
        if(!sw) {
            g_st.manual_locked = 0; // Released: ready for next press
        } else if(!g_st.manual_locked) { // Toggle pump once per fresh press
            g_st.manual_locked = 1;
            if(g_st.pump_on) {
                GPIO_PumpOff();
                UART0_LogEvent(now, "MANUAL STOP | PUMP=OFF");
            } else {
                start_pump(now);
                UART0_LogEvent(now, "MANUAL START | PUMP=ON");
            }
        }
    } else if(g_st.pump_on) {
        if(g_st.soil_pct >= g_cfg.target_pct) {
            unsigned long dk = make_date_key(now);
            if(now->hour == g_cfg.s1_hh && now->min == g_cfg.s1_mm) g_st.s1_key = dk;
            if(now->hour == g_cfg.s2_hh && now->min == g_cfg.s2_mm) g_st.s2_key = dk;
            GPIO_PumpOff();
            log_auto_stop(now, "TARGET REACHED | PUMP=OFF");
        }
    } else if(RTC_IsValid()) {
        unsigned long dk = make_date_key(now);
        unsigned char h1 = (now->hour == g_cfg.s1_hh && now->min == g_cfg.s1_mm && g_st.s1_key != dk);
        unsigned char h2 = (now->hour == g_cfg.s2_hh && now->min == g_cfg.s2_mm && g_st.s2_key != dk);
        if((h1 || h2) && g_st.soil_pct < g_cfg.dry_pct) { // Start once per schedule if soil dry
            start_pump(now);
            UART0_LogEvent(now, "SCHEDULE | PUMP=ON");
        }
    }
}
void Irrigation_HandleEmergency(const RTC_Time *now) {
    static unsigned char d_seen = 0;
    char key;
    GPIO_PumpOff();
    if(!g_st.emg_logged) {
        g_st.emg_logged = 1;
        UART0_LogEvent(now, "EINT2 EMERGENCY STOP | PUMP=OFF | LATCHED");
        LCD_DisplayLine(0, "EMERGENCY STOP!");
        LCD_DisplayLine(1, "PUMP:OFF LATCHED");
    }
    key = Keypad_GetKey();
    if(key == 'D') { d_seen = 1; } else if(key == '#' && d_seen) { // Clear emergency latch on D then #
        d_seen = 0;
        g_emg_latched = 0;
        g_st.emg_logged = 0;
        g_st.manual_locked = GPIO_ManualPressed();
        LCD_Command(0x01);
        UART0_LogEvent(now, "EMERGENCY ACK | STANDBY");
    } else if(key != 0) { d_seen = 0; }
}
