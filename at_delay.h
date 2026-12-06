// at_delay.h - Timer0 monotonic clock and Timer1 delay prototypes
#ifndef AGRO_DELAY_H
#define AGRO_DELAY_H
void Timer_Init(void);
unsigned long Timer_GetMs(void);
unsigned long Timer_GetSec(void);
void delay_us(unsigned int us);
void delay_ms(unsigned int ms);
void TIMER0_ISR(void) __irq;
#endif
