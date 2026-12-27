/* at_interrupt.h - VIC interrupt channels and ISR prototypes */

/* Prevent multiple inclusion of this header file */
#ifndef AGRO_INTERRUPT_H
/* Define header guard macro */
#define AGRO_INTERRUPT_H
/* VIC channel number for external interrupt EINT1 (P0.3) */
#define EINT1_VIC_CH    15UL
/* VIC channel number for external interrupt EINT2 (P0.7) */
#define EINT2_VIC_CH    16UL
/* VIC channel number for Timer0 interrupt */
#define TIMER0_VIC_CH   4UL
/* Shared flag set when EINT1 requests the configuration menu */
extern volatile unsigned char g_cfg_req;
/* Shared flag set while the configuration menu is active */
extern volatile unsigned char g_cfg_active;
/* Shared flag latched when EINT2 emergency stop is triggered */
extern volatile unsigned char g_emg_latched;
/* Prototype to configure external and Timer0 interrupts in the VIC */
void Interrupt_Init(void);
/* Prototype for EINT1 configuration request ISR */
void EINT1_ISR(void) __irq;
/* Prototype for EINT2 emergency stop ISR */
void EINT2_ISR(void) __irq;
/* End of header guard */
#endif
