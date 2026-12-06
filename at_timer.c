// at_timer.c - Timer0 1ms monotonic tick ISR and Timer1 hardware delays
#include "at_config.h"
#include "at_delay.h"
static volatile unsigned long ms_ticks = 0;
static volatile unsigned long sec_ticks = 0;
static volatile unsigned int  ms_sub = 0;
void TIMER0_ISR(void) __irq {
    T0IR = 1; // Clear MR0 interrupt flag
    ms_ticks++;
    ms_sub++;
    if(ms_sub >= 1000U) {
        ms_sub = 0;
        sec_ticks++;
    }
    VICVectAddr = 0; // Acknowledge VIC
}
void Timer_Init(void) {
    T0TCR = 2;
    T0PR  = (PCLK / 1000000UL) - 1; // 1 us tick prescaler
    T0MR0 = 999; // 1 ms period
    T0MCR = 3; // Interrupt + reset on MR0
    T0TCR = 1;
    T1TCR = 2;
    T1PR  = (PCLK / 1000000UL) - 1;
    T1TCR = 1;
}
unsigned long Timer_GetMs(void)  { return ms_ticks; }
unsigned long Timer_GetSec(void) { return sec_ticks; }
void delay_us(unsigned int us) { unsigned long start = T1TC; while((T1TC - start) < us); }
void delay_ms(unsigned int ms) {
    while(ms--) { delay_us(1000); }
}
