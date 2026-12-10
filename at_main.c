// at_main.c - PLL0 clock init, startup sequence, and main control loop
#include "at_config.h"
#include "at_lcd.h"
#include "at_gpio.h"
#include "at_keypad.h"
#include "at_adc.h"
#include "at_rtc.h"
#include "at_delay.h"
#include "at_interrupt.h"
#include "at_uart.h"
#include "at_irrigation.h"
#include "at_menu.h"
AgroConfig g_cfg;
AgroState  g_st;
static void System_ClockInit(void) {
    PLL0CFG  = 0x24; // M=5, P=2 -> 60 MHz CCLK from 12 MHz XTAL
    PLL0CON  = 0x01;
    PLL0FEED = 0xAA;
    PLL0FEED = 0x55;
    while((PLL0STAT & (1UL << 10)) == 0); // Wait for PLL0 lock
    PLL0CON  = 0x03;
    PLL0FEED = 0xAA;
    PLL0FEED = 0x55;
    VPBDIV   = 0x00; // PCLK = CCLK / 4 = 15 MHz
}
static void lcd_2d(unsigned char v) {
    LCD_Data((unsigned char)('0' + (v / 10)));
    LCD_Data((unsigned char)('0' + (v % 10)));
}
static void show_status(const RTC_Time *now) {
    LCD_Command(0x80);
    if((Timer_GetSec() % 6UL) < 4UL) {
        LCD_String("SOIL:"); LCD_Int(g_st.soil_pct);
        LCD_String("% T:"); LCD_Float1(g_st.temp_tenths);
        LCD_String("C   ");
    } else {
        lcd_2d(now->day); LCD_Data('/'); lcd_2d(now->month); LCD_String("   ");
        lcd_2d(now->hour); LCD_Data(':'); lcd_2d(now->min); LCD_Data(':'); lcd_2d(now->sec);
    }
    LCD_Command(0xC0);
    if(g_st.mode == MODE_AUTO && g_st.pump_on) {
        LCD_String("AUTO P:ON ");
        LCD_Int((long)(Timer_GetSec() - g_st.pump_start_s));
        LCD_String("s    ");
    } else {
        LCD_String((g_st.mode == MODE_AUTO) ? "AUTO " : "MAN  ");
        LCD_String("PUMP:");
        LCD_String(g_st.pump_on ? "ON    " : "OFF   ");
    }
}
int main(void) {
    RTC_Time now;
    System_ClockInit();
    Timer_Init();
    LCD_Init();
    LCD_DisplayLine(0, "AGROTIMER");
    LCD_DisplayLine(1, "INITIALIZING...");
    GPIO_Init();
    Keypad_Init();
    ADC_Init();
    RTC_Init();
    Irrigation_Init();
    if(GPIO_EmergencyActive()) // Check P0.7 while still in GPIO mode
        g_emg_latched = 1;
    Interrupt_Init();
    UART0_Init();
    g_st.soil_pct = ADC_GetSoilPct();
    g_st.temp_tenths = ADC_GetTempTenths();
    g_st.last_sample_s = Timer_GetSec();
    RTC_Get(&now);
    UART0_TxString("AGROTIMER READY | ");
    UART0_LogDateTime(&now);
    UART0_TxString("\n");
    while(1) {
        RTC_Get(&now);
        if(g_emg_latched) { // Priority 1: latched emergency stop
            Irrigation_HandleEmergency(&now);
            continue;
        }
        if(g_cfg_req) { // Priority 2: EINT1 config menu
            unsigned char was_pump_on = g_st.pump_on;
            unsigned long cfg_start_s = Timer_GetSec();
            unsigned long off_s;
            g_cfg_req = 0;
            Irrigation_StopAndLock();
            Menu_Run();
            if(!g_emg_latched) {
                off_s = Timer_GetSec() - cfg_start_s;
                RTC_Get(&now);
                if(was_pump_on) {
                    UART0_LogTime(&now);
                    UART0_TxString(" PUMP OFF DURING CONFIG : ");
                    UART0_TxInt((long)off_s);
                    UART0_TxString("s\n");
                    LCD_DisplayLine(0, "PUMP OFF CONFIG");
                    LCD_DisplayLine(1, "TIME: ");
                    LCD_Command(0xC6);
                    LCD_Int((long)off_s);
                    LCD_String("s         ");
                    delay_ms(1200);
                    if(!g_emg_latched) {
                        g_st.pump_start_s += off_s; // Pause runtime during EINT1 config
                        g_st.manual_locked = GPIO_ManualPressed();
                        GPIO_PumpOn();
                    }
                }
                if(!g_emg_latched) {
                    g_st.soil_pct = ADC_GetSoilPct();
                    g_st.temp_tenths = ADC_GetTempTenths();
                    show_status(&now);
                }
            }
            continue;
        }
        if((Timer_GetSec() - g_st.last_sample_s) >= SAMPLE_SEC) { // Priority 3: 5s sensor log
            g_st.last_sample_s = Timer_GetSec();
            g_st.soil_pct = ADC_GetSoilPct();
            g_st.temp_tenths = ADC_GetTempTenths();
            UART0_LogSensors(&now, g_st.soil_pct, g_st.temp_tenths, g_st.pump_on);
        }
        Irrigation_Task(&now); // Priority 4: auto/manual pump control
        if((Timer_GetMs() - g_st.last_lcd_ms) >= 1000U) { // Priority 5: 1 s steady LCD refresh
            g_st.last_lcd_ms = Timer_GetMs();
            show_status(&now);
        }
    }
}
