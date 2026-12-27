/* at_irrigation.c - Auto schedule/hysteresis, manual mode, timeout, and EINT2 ack */

/* Include clock, pin mappings, and shared structs */
#include "at_config.h"
/* Include irrigation control function prototypes */
#include "at_irrigation.h"
/* Include pump control and debounced switch functions */
#include "at_gpio.h"
/* Include Timer_GetSec and delay_ms prototypes */
#include "at_delay.h"
/* Include UART0 logging prototypes */
#include "at_uart.h"
/* Include LCD display prototypes */
#include "at_lcd.h"
/* Include keypad scan prototype for emergency acknowledgement */
#include "at_keypad.h"
/* Include RTC validity check prototype */
#include "at_rtc.h"
/* Include emergency and configuration interrupt flags */
#include "at_interrupt.h"

/* Load default configuration and reset irrigation runtime state */
void Irrigation_Init(void) {
    /* Set default dry moisture start threshold (%) */
    g_cfg.dry_pct = DEF_DRY_PCT;
    /* Set default target moisture stop threshold (%) */
    g_cfg.target_pct = DEF_TARGET_PCT;
    /* Set default schedule 1 time (06:00) */
    g_cfg.s1_hh = DEF_S1_HH; g_cfg.s1_mm = DEF_S1_MM;
    /* Set default schedule 2 time (18:00) */
    g_cfg.s2_hh = DEF_S2_HH; g_cfg.s2_mm = DEF_S2_MM;
    /* Set default maximum pump runtime limit in seconds */
    g_cfg.max_s = DEF_MAX_PUMP_S;
    /* Initialize operating mode to AUTO */
    g_st.mode = MODE_AUTO;
    /* Initialize pump state flag to OFF */
    g_st.pump_on = 0;
    /* Clear manual switch press lockout flag */
    g_st.manual_locked = 0;
    /* Clear emergency message logged flag */
    g_st.emg_logged = 0;
    /* Clear daily execution keys for schedule 1 and schedule 2 */
    g_st.s1_key = 0; g_st.s2_key = 0;
    /* Reset sensor sampling and LCD refresh timestamps */
    g_st.last_sample_s = 0; g_st.last_lcd_ms = 0;
    /* Initialize stored pump-ON RTC timestamp to 00:00:00 */
    g_st.pump_on_rtc.hour = 0; g_st.pump_on_rtc.min = 0; g_st.pump_on_rtc.sec = 0;
}

/* Turn pump OFF and lock manual switch until released */
void Irrigation_StopAndLock(void) {
    /* Drive pump pin LOW immediately */
    GPIO_PumpOff();
    /* Lock manual switch so held press does not re-trigger pump */
    g_st.manual_locked = 1;
}

/* Pack year, month, and day into a unique YYYYMMDD integer key */
static unsigned long make_date_key(const RTC_Time *t) { return ((unsigned long)t->year * 10000UL) + ((unsigned long)t->month * 100UL) + t->day; }

/* Record start timestamps and safely turn the pump ON */
static void start_pump(const RTC_Time *now) {
    /* Save monotonic second count when pump started */
    g_st.pump_start_s = Timer_GetSec();
    /* Save RTC clock timestamp when pump started */
    g_st.pump_on_rtc = *now;
    /* Safely energize the pump via GPIO_PumpOn */
    GPIO_PumpOn();
}

/* Log AUTO mode stop reason, ON/OFF times, and duration on UART0 and LCD */
static void log_auto_stop(const RTC_Time *now, const char *reason) {
    /* Calculate total pump run duration in seconds */
    unsigned long dur_s = Timer_GetSec() - g_st.pump_start_s;
    /* Send current stop timestamp to UART0 */
    UART0_LogTime(now);
    /* Send separating space to UART0 */
    UART0_TxString(" ");
    /* Send stop reason string (TARGET REACHED or TIMEOUT) */
    UART0_TxString(reason);
    /* Send ON timestamp label */
    UART0_TxString(" | ON=");
    /* Send recorded pump-ON RTC time */
    UART0_LogTime(&g_st.pump_on_rtc);
    /* Send OFF timestamp label */
    UART0_TxString(" OFF=");
    /* Send current pump-OFF RTC time */
    UART0_LogTime(now);
    /* Send duration label */
    UART0_TxString(" DUR=");
    /* Send total runtime in seconds */
    UART0_TxInt((long)dur_s);
    /* Send unit suffix and newline */
    UART0_TxString("s\n");
    /* Show AUTO stop header on LCD Row 0 */
    LCD_DisplayLine(0, "AUTO PUMP OFF");
    /* Show run time label on LCD Row 1 */
    LCD_DisplayLine(1, "RUN TIME: ");
    /* Move LCD cursor to Row 1 column 10 */
    LCD_Command(0xCA);
    /* Display total run duration value on LCD */
    LCD_Int((long)dur_s);
    /* Display unit suffix and trailing spaces to clear old characters */
    LCD_String("s     ");
    /* Hold summary message on LCD for 1.2 seconds */
    delay_ms(1200);
}

/* Main irrigation control state machine called repeatedly from main loop */
void Irrigation_Task(const RTC_Time *now) {
    /* Holds newly sampled debounced mode switch state */
    unsigned char mode_now;
    /* Snapshot current monotonic uptime in seconds */
    unsigned long sec = Timer_GetSec();
    /* Keep pump OFF and exit if emergency stop or config menu is active */
    if(g_emg_latched || g_cfg_active) {
        /* Force pump OFF for safety */
        GPIO_PumpOff();
        /* Return without running control logic */
        return;
    }
    /* Read debounced AUTO/MANUAL mode switch on P0.
