// at_interrupt.h - VIC interrupt channels and ISR prototypes
#ifndef AGRO_INTERRUPT_H
#define AGRO_INTERRUPT_H
#define EINT1_VIC_CH    15UL
#define EINT2_VIC_CH    16UL
#define TIMER0_VIC_CH   4UL
extern volatile unsigned char g_cfg_req;
extern volatile unsigned char g_cfg_active;
extern volatile unsigned char g_emg_latched;
void Interrupt_Init(void);
void EINT1_ISR(void) __irq;
void EINT2_ISR(void) __irq;
#endif
