/* at_timer.c - Timer0 1ms monotonic tick ISR and Timer1 hardware delays */

/* Include clock macros (PCLK) and LPC214x register definitions */
#include "at_config.h"
/* Include timer and delay function prototypes */
#include "at_delay.h"
/* Monotonic millisecond counter incremented every 1 ms by Timer0 ISR */
static volatile unsigned long ms_ticks = 0;
/* Monotonic second counter incremented every 1000 ms by Timer0 ISR */
static volatile unsigned long sec_ticks = 0;
/* Sub-second millisecond counter (0-999) used to increment sec_ticks */
static volatile unsigned int  ms_sub = 0;

/* Timer0 interrupt service routine triggered every 1 ms on MR0 match */
void TIMER0_ISR(void) __irq {
    /* Clear Timer0 MR0 match interrupt flag (bit 0) */
    T0IR = 1;
    /* Increment total elapsed milliseconds since startup */
    ms_ticks++;
    /* Increment sub-second millisecond accumulator */
    ms_sub++;
    /* Roll over sub-second counter and increment seconds every 1000 ms */
    if(ms_sub >= 1000U) {
        /* Reset sub-second counter to 0 */
        ms_sub = 0;
        /* Increment total elapsed seconds since startup */
        sec_ticks++;
    }
    /* Acknowledge end of interrupt to the VIC */
    VICVectAddr = 0;
}

/* Initialize Timer0 for 1 ms periodic interrupts and Timer1 for free-running us delays */
void Timer_Init(void) {
    /* Reset and hold Timer0 counter and prescaler */
    T0TCR = 2;
    /* Set Timer0 prescaler for 1 us tick rate from PCLK */
    T0PR  = (PCLK / 1000000UL) - 1;
    /* Set Timer0 match register for 1000 us (1 ms) interrupt period */
    T0MR0 = 999;
    /* Configure MR0 to generate interrupt and reset TC on match (bits 0 and 1) */
    T0MCR = 3;
    /* Start Timer0 counting */
    T0TCR = 1;
    /* Reset and hold Timer1 counter and prescaler */
    T1TCR = 2;
    /* Set Timer1 prescaler for 1 us tick rate from PCLK */
    T1PR  = (PCLK / 1000000UL) - 1;
    /* Start Timer1 free-running counter */
    T1TCR = 1;
}

/* Return total elapsed milliseconds since startup */
unsigned long Timer_GetMs(void)  { return ms_ticks; }

/* Return total elapsed seconds since startup */
unsigned long Timer_GetSec(void) { return sec_ticks; }

/* Blocking microsecond delay using free-running Timer1 counter */
void delay_us(unsigned int us) { unsigned long start = T1TC; while((T1TC - start) < us); }

/* Blocking millisecond delay built from 1000 us steps */
void delay_ms(unsigned int ms) {
    /* Repeat 1000 us delay for the requested number of milliseconds */
    while(ms--) { delay_us(1000); }
}
