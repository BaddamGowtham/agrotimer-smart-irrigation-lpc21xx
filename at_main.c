/* at_main.c - PLL0 clock init, startup sequence, and main control loop */

/* Include clock, ADC calibration, pin mappings, and shared structs */
#include "at_config.h"
/* Include 16x2 LCD driver prototypes */
#include "at_lcd.h"
/* Include pump driver and debounced switch prototypes */
#include "at_gpio.h"
/* Include 4x4 matrix keypad prototypes */
#include "at_keypad.h"
/* Include 10-bit ADC0 sensor prototypes */
#include "at_adc.h"
/* Include internal RTC prototypes */
#include "at_rtc.h"
/* Include Timer0 clock and Timer1 delay prototypes */
#include "at_delay.h"
/* Include VIC interrupt setup and shared flags */
#include "at_interrupt.h"
/* Include UART0 serial logging prototypes */
#include "at_uart.h"
/* Include irrigation control and emergency handler prototypes */
#include "at_irrigation.h"
/* Include EINT1 configuration menu prototype */
#include "at_menu.h"
/* Global configuration structure holding thresholds, schedules, and max runtime */
AgroConfig g_cfg;
/* Global runtime state structure holding sensor values, mode, and pump state */
AgroState  g_st;

/* Configure PLL0 to generate 60 MHz CCLK and 15 MHz PCLK from 12 MHz XTAL */
static void System_ClockInit(void) {
    /* Set PLL0 multiplier M=5 (MSEL=4) and divider P=2 (PSEL=1) for 60 MHz CCLK */
    PLL0CFG  = 0x24;
    /* Enable PLL0 (bit 0 = PLLE) */
    PLL0CON  = 0x01;
    /* Write first required PLL0 feed sequence byte */
    PLL0FEED = 0xAA;
    /* Write second required PLL0 feed sequence byte */
    PLL0FEED = 0x55;
    /* Wait until PLL0 lock status bit (bit 10) becomes 1 */
    while((PLL0STAT & (1UL << 10)) == 0);
    /* Enable and connect PLL0 as the CPU clock source (bits 0 and 1) */
    PLL0CON  = 0x03;
    /* Write first required PLL0 feed sequence byte */
    PLL0FEED = 0xAA;
    /* Write second required PLL0 feed sequence byte */
    PLL0FEED = 0x55;
    /* Set peripheral clock divider so PCLK = CCLK / 4 = 15 MHz */
    VPBDIV   = 0x00;
}

/* Print a 2-digit zero-padded number (00-99) to the LCD */
static void lcd_2d(unsigned char v) {
    /* Output the tens digit as an ASCII character */
    LCD_Data((unsigned char)('0' + (v / 10)));
    /* Output the ones digit as an ASCII character */
    LCD_Data((unsigned char)('0' + (v % 10)));
}

/* Refresh normal runtime status on LCD Row 0 and Row 1 */
static void show_status(const RTC_Time *now) {
    /* Move cursor to start of LCD Row 0 */
    LCD_Command(0x80);
    /* Show soil moisture and temperature for 4 out of every 6 seconds */
    if((Timer_GetSec() % 6UL) < 4UL) {
        /* Display soil label and moisture percentage */
        LCD_String("SOIL:"); LCD_Int(g_st.soil_pct);
        /* Display temperature label and value in X.Y format */
        LCD_String("% T:"); LCD_Float1(g_st.temp_tenths);
