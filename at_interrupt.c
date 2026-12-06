// at_interrupt.c - EINT2 (Emergency Slot 0) and EINT1 (Config Slot 1) ISRs
#include "at_config.h"
#include "at_interrupt.h"
#include "at_delay.h"
volatile unsigned char g_cfg_req = 0;
volatile unsigned char g_cfg_active = 0;
volatile unsigned char g_emg_latched = 0;
void EINT2_ISR(void) __irq {
    IOCLR0 = (1UL << PUMP_PIN); // Cut pump OFF immediately
    g_st.pump_on = 0;
    g_emg_latched = 1; // Latch emergency state
    EXTINT = (1UL << 2); // Clear EINT2 flag
    VICVectAddr = 0;
}
void EINT1_ISR(void) __irq {
    if(!g_emg_latched && !g_cfg_active) // Ignore config if emergency active
        g_cfg_req = 1;
    EXTINT = (1UL << 1); // Clear EINT1 flag
    VICVectAddr = 0;
}
void Interrupt_Init(void) {
    // Configure falling-edge mode before switching PINSEL0
    EXTMODE  |=  ((1UL << 1) | (1UL << 2));
    EXTPOLAR &= ~((1UL << 1) | (1UL << 2));
    PINSEL0 &= ~((3UL << 6) | (3UL << 14));
    PINSEL0 |=  ((3UL << 6) | (3UL << 14));
    EXTINT   =  (1UL << 1) | (1UL << 2); // Clear any startup flags
    VICIntSelect &= ~((1UL << EINT2_VIC_CH) | (1UL << EINT1_VIC_CH) | (1UL << TIMER0_VIC_CH));
    // Slot 0 (Highest): EINT2 Emergency Stop
    VICVectCntl0 = (1UL << 5) | EINT2_VIC_CH;
    VICVectAddr0 = (unsigned long)EINT2_ISR;
    // Slot 1: EINT1 Configuration Request
    VICVectCntl1 = (1UL << 5) | EINT1_VIC_CH;
    VICVectAddr1 = (unsigned long)EINT1_ISR;
    // Slot 2: Timer0 1ms tick
    VICVectCntl2 = (1UL << 5) | TIMER0_VIC_CH;
    VICVectAddr2 = (unsigned long)TIMER0_ISR;
    VICIntEnable = (1UL << EINT2_VIC_CH) | (1UL << EINT1_VIC_CH) | (1UL << TIMER0_VIC_CH);
}
