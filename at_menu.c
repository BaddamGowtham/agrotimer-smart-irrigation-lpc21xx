// at_menu.c - EINT1-only LCD/keypad parameter configuration and validation
#include "at_config.h"
#include "at_menu.h"
#include "at_lcd.h"
#include "at_keypad.h"
#include "at_rtc.h"
#include "at_uart.h"
#include "at_gpio.h"
#include "at_interrupt.h"
#include "at_delay.h"

static unsigned char read_num(const char *msg, unsigned char min_len, unsigned char max_len, unsigned long *out)
{
    char buf[10];
    unsigned char i = 0, j;
    unsigned long val = 0;
    char key;

    LCD_DisplayLine(0, msg);
    LCD_DisplayLine(1, "#=OK *=CLR D=EX");
    delay_ms(200);
    LCD_DisplayLine(1, "#=OK");

    while(!g_emg_latched)
    {
        key = Keypad_GetKey();
        if(key >= '0' && key <= '9' && i < max_len) { // Append numeric digit
            buf[i++] = key;
            buf[i] = '\0';
            LCD_Command(0xC0);
            LCD_String(buf);
            LCD_String(" #=OK          ");
        } else if(key == 'C' && i > 0) { // Backspace: remove last digit
            buf[--i] = '\0';
            LCD_Command(0xC0);
            LCD_String(buf);
            LCD_String(" #=OK          ");
        } else if(key == '*') { // Clear current input
            i = 0;
            buf[0] = '\0';
            LCD_DisplayLine(1, "#=OK");
        } else if(key == 'D') { // Cancel/exit entry
            return 0;
        } else if(key == '#' && i >= min_len && i <= max_len) { // Confirm valid length
            for(j = 0; j < i; j++)
                val = (val * 10UL) + (buf[j] - '0');
            *out = val;
            return 1;
        }
    }
    return 0;
}

static void show_feedback(const char *msg, unsigned char ok)
{
    LCD_DisplayLine(1, ok ? msg : "INVALID INPUT!");
    delay_ms(ok ? 700 : 900);
}

void Menu_Run(void)
{
    RTC_Time t, now;
    unsigned long a, b;
    char key;

    g_cfg_active = 1; // Block pump while in menu
    GPIO_PumpOff();
    RTC_Get(&now);
    UART0_LogEvent(&now, "EINT1 CONFIG | PUMP=OFF");

    LCD_DisplayLine(0, "1.RTC 2.SOIL");
    LCD_DisplayLine(1, "3.SCHED 4.TIME");

    while(!g_emg_latched)
    {
        key = Keypad_GetKey();
        if(key == '1' && read_num("SET DDMMYYYY", 8, 8, &a) && read_num("SET HHMMSS", 6, 6, &b)) {
            t.day = a / 1000000UL; t.month = (a / 10000UL) % 100; t.year = a % 10000UL;
            t.hour = b / 10000UL; t.min = (b / 100UL) % 100; t.sec = b % 100UL;
            if(RTC_Validate(&t)) {
                RTC_Set(&t);
                g_st.s1_key = 0; g_st.s2_key = 0;
                UART0_LogEvent(&t, "RTC UPDATED");
                show_feedback("RTC SAVED!", 1);
            } else show_feedback("", 0);
        } else if(key == '2' && read_num("DRY LIMIT %", 1, 2, &a) && read_num("TARGET %", 1, 3, &b)) {
            if(a < b && b <= 100) {
                g_cfg.dry_pct = (unsigned char)a;
                g_cfg.target_pct = (unsigned char)b;
                show_feedback("SOIL SAVED!", 1);
            } else show_feedback("", 0);
        } else if(key == '3' && read_num("AM SCHED HHMM", 4, 4, &a) && read_num("PM SCHED HHMM", 4, 4, &b)) {
            if(a/100 <= 23 && a%100 <= 59 && b/100 <= 23 && b%100 <= 59) {
                g_cfg.s1_hh = a/100; g_cfg.s1_mm = a%100;
                g_cfg.s2_hh = b/100; g_cfg.s2_mm = b%100;
                g_st.s1_key = 0; g_st.s2_key = 0;
                show_feedback("SCHED SAVED!", 1);
            } else show_feedback("", 0);
        } else if(key == '4' && read_num("MAX PUMP 1-300s", 1, 3, &a)) {
            if(a >= 1 && a <= MAX_PUMP_S) {
                g_cfg.max_s = (unsigned int)a;
                show_feedback("TIME SAVED!", 1);
            } else show_feedback("", 0);
        } else if(key == 'D') {
            break;
        }

        if(key >= '1' && key <= '4') {
            LCD_DisplayLine(0, "1.RTC 2.SOIL");
            LCD_DisplayLine(1, "3.SCHED 4.TIME");
        }
    }

    g_cfg_active = 0;
    g_cfg_req = 0;
    if(!g_emg_latched) {
        LCD_Command(0x01);
        RTC_Get(&now);
        UART0_LogEvent(&now, "CONFIG EXIT");
    }
}

