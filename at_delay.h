/* at_delay.h - Timer0 monotonic clock and Timer1 delay prototypes */

/* Prevent multiple inclusion of this header file */
#ifndef AGRO_DELAY_H
/* Define header guard macro */
#define AGRO_DELAY_H
/* Prototype to initialize Timer0 (1 ms tick) and Timer1 (us/ms delays) */
void Timer_Init(void);
/* Prototype to return elapsed milliseconds since startup */
unsigned long Timer_GetMs(void);
/* Prototype to return elapsed seconds since startup */
unsigned long Timer_GetSec(void);
/* Prototype for blocking microsecond delay using Timer1 */
void delay_us(unsigned int us);
/* Prototype for blocking millisecond delay using Timer1 */
void delay_ms(unsigned int ms);
/* Prototype for Timer0 interrupt service routine */
void TIMER0_ISR(void) __irq;
/* End of header guard */
#endif
