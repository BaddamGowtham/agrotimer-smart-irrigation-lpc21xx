/* at_gpio.c - Safe pump control (P0.4) and debounced switch reads */

/* Include clock, pin mappings, and global state structures */
#include "at_config.h"
/* Include GPIO function prototypes */
#include "at_gpio.h"
/* Include interrupt flag declarations and VIC channel macros */
#include "at_interrupt.h"
/* Include Timer_GetMs prototype for switch debouncing */
#include "at_delay.h"

/* Initialize pump output pin (OFF) and switch input pins */
void GPIO_Init(void) {
    /* Force P0.4 output latch LOW before enabling output direction */
    IOCLR0  = (1UL << PUMP_PIN);
    /* Configure P0.4 (pump control pin) as an output */
    IODIR0 |= (1UL << PUMP_PIN);
    /* Clear P0.4 again to guarantee pump stays OFF at startup */
    IOCLR0  = (1UL << PUMP_PIN);
    /* Configure P0.18 (mode switch) and P0.19 (manual switch) as inputs */
    IODIR0 &= ~((1UL << MODE_SW_PIN) | (1UL << MANUAL_SW_PIN));
    /* Set software pump state flag to OFF */
    g_st.pump_on = 0;
}

/* Safely turn pump ON only if emergency stop and config menu are inactive */
void GPIO_PumpOn(void) {
    /* Temporarily disable EINT2 interrupt while checking safety flags */
    VICIntEnClr = (1UL << EINT2_VIC_CH);
    /* Check that neither emergency latch nor config menu is active */
    if(!g_emg_latched && !g_cfg_active) {
        /* Drive P0.4 HIGH to turn the pump ON */
        IOSET0 = (1UL << PUMP_PIN);
        /* Update software pump state flag to ON */
        g_st.pump_on = 1;
    /* Otherwise force pump OFF for safety */
    } else {
        /* Drive P0.4 LOW to keep the pump OFF */
        IOCLR0 = (1UL << PUMP_PIN);
        /* Update software pump state flag to OFF */
        g_st.pump_on = 0;
    }
    /* Re-enable EINT2 emergency interrupt */
    VICIntEnable = (1UL << EINT2_VIC_CH);
}

/* Immediately turn the pump OFF */
void GPIO_PumpOff(void) {
    /* Drive P0.4 LOW to turn the pump OFF */
    IOCLR0 = (1UL << PUMP_PIN);
    /* Update software pump state flag to OFF */
    g_st.pump_on = 0;
}

/* Non-blocking 30 ms active-LOW debounce helper for a GPIO input pin */
static unsigned char debounce_pin(unsigned char pin, unsigned char *state, unsigned long *t_ms) {
    /* Read raw active-LOW pin level (1 when pressed/LOW, 0 when HIGH) */
    unsigned char raw = ((IOPIN0 & (1UL << pin)) == 0) ? 1 : 0;
    /* Check if raw reading differs from last stable debounced state */
    if(raw != *state) {
        /* Accept new state only if input stayed changed for at least 30 ms */
        if((Timer_GetMs() - *t_ms) >= 30U) {
            /* Update stable debounced state */
            *state = raw;
            /* Record timestamp of accepted state change */
            *t_ms = Timer_GetMs();
        }
    /* Reset debounce timer when input matches current stable state */
    } else { *t_ms = Timer_GetMs(); }
    /* Return current debounced state */
    return *state;
}

/* Read debounced AUTO/MANUAL mode switch on P0.18 */
unsigned char GPIO_ReadMode(void) {
    /* Persistent debounced switch state */
    static unsigned char st = 0;
    /* Persistent debounce start timestamp in milliseconds */
    static unsigned long t = 0;
    /* Return MANUAL when P0.18 is LOW, AUTO when HIGH */
    return debounce_pin(MODE_SW_PIN, &st, &t) ? MODE_MANUAL : MODE_AUTO;
}

/* Read debounced manual pump toggle switch on P0.19 */
unsigned char GPIO_ManualPressed(void) {
    /* Persistent debounced switch state */
    static unsigned char st = 0;
    /* Persistent debounce start timestamp in milliseconds */
    static unsigned long t = 0;
    /* Return 1 when manual switch is pressed (LOW), 0 otherwise */
    return debounce_pin(MANUAL_SW_PIN, &st, &t);
}

/* Read raw active-LOW emergency stop switch level on P0.7 */
unsigned char GPIO_EmergencyActive(void) { return ((IOPIN0 & (1UL << EINT2_PIN)) == 0) ? 1 : 0; }
