/* at_interrupt.c - EINT2 (Emergency Slot 0) and EINT1 (Config Slot 1) ISRs */

/* Include clock, pin mappings, and global state structures */
#include "at_config.h"
/* Include interrupt channel definitions and ISR prototypes */
#include "at_interrupt.h"
/* Include Timer0 ISR prototype */
#include "at_delay.h"
/* Flag set by EINT1 ISR to request opening the configuration menu */
volatile unsigned char g_cfg_req = 0;
/* Flag indicating the configuration menu is currently open */
volatile unsigned char g_cfg_active = 0;
/* Flag latched by EINT2 ISR (or startup check) during emergency stop */
volatile unsigned char g_emg_latched = 0;

/* Highest-priority interrupt service routine for EINT2 emergency stop */
void EINT2_ISR(void) __irq {
    /* Immediately drive P0.4 LOW to cut the pump OFF */
    IOCLR0 = (1UL << PUMP_PIN);
    /* Clear software pump running flag */
    g_st.pump_on = 0;
    /* Latch emergency stop state until user acknowledges via keypad */
    g_emg_latched = 1;
    /* Clear EINT2 external interrupt flag */
    EXTINT = (1UL << 2);
    /* Signal end of interrupt to the VIC */
    VICVectAddr = 0;
}

/* Interrupt service routine for EINT1 configuration menu request */
void EINT1_ISR(void) __irq {
    /* Accept config request only if emergency and config menu are inactive */
    if(!g_emg_latched && !g_cfg_active)
        /* Set pending configuration menu request flag */
        g_cfg_req = 1;
    /* Clear EINT1 external interrupt flag */
    EXTINT = (1UL << 1);
    /* Signal end of interrupt to the VIC */
    VICVectAddr = 0;
}

/* Configure EINT1, EINT2, and Timer0 interrupts in the VIC */
void Interrupt_Init(void) {
    /* Set EINT1 and EINT2 to edge-sensitive mode before switching PINSEL0 */
    EXTMODE  |=  ((1UL << 1) | (1UL << 2));
    /* Set EINT1 and EINT2 to trigger on falling edges (active-LOW) */
    EXTPOLAR &= ~((1UL << 1) | (1UL << 2));
    /* Clear PINSEL0 function select bits for P0.3 and P0.7 */
    PINSEL0 &= ~((3UL << 6) | (3UL << 14));
    /* Select alternate functions EINT1 on P0.3 and EINT2 on P0.7 */
    PINSEL0 |=  ((3UL << 6) | (3UL << 14));
    /* Clear any spurious pending EINT1 and EINT2 flags from startup */
    EXTINT   =  (1UL << 1) | (1UL << 2);
    /* Route EINT2, EINT1, and Timer0 interrupts as standard IRQs (not FIQ) */
    VICIntSelect &= ~((1UL << EINT2_VIC_CH) | (1UL << EINT1_VIC_CH) |
