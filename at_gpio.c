// at_gpio.c - Safe pump control (P0.4) and debounced switch reads
#include "at_config.h"
#include "at_gpio.h"
#include "at_interrupt.h"
#include "at_delay.h"
void GPIO_Init(void) {
    // Force pump OFF before enabling output direction
    IOCLR0  = (1UL << PUMP_PIN);
    IODIR0 |= (1UL << PUMP_PIN);
    IOCLR0  = (1UL << PUMP_PIN);
    IODIR0 &= ~((1UL << MODE_SW_PIN) | (1UL << MANUAL_SW_PIN)); // P0.18, P0.19 as inputs
    g_st.pump_on = 0;
}
void GPIO_PumpOn(void) {
    VICIntEnClr = (1UL << EINT2_VIC_CH); // Mask EINT2 during latch check
    if(!g_emg_latched && !g_cfg_active) {
        IOSET0 = (1UL << PUMP_PIN);
        g_st.pump_on = 1;
    } else {
        IOCLR0 = (1UL << PUMP_PIN);
        g_st.pump_on = 0;
    }
    VICIntEnable = (1UL << EINT2_VIC_CH); // Re-enable EINT2
}
void GPIO_PumpOff(void) {
    IOCLR0 = (1UL << PUMP_PIN);
    g_st.pump_on = 0;
}
static unsigned char debounce_pin(unsigned char pin, unsigned char *state, unsigned long *t_ms) {
    unsigned char raw = ((IOPIN0 & (1UL << pin)) == 0) ? 1 : 0;
    if(raw != *state) {
        if((Timer_GetMs() - *t_ms) >= 30U) { // 30 ms switch debounce
            *state = raw;
            *t_ms = Timer_GetMs();
        }
    } else { *t_ms = Timer_GetMs(); }
    return *state;
}
unsigned char GPIO_ReadMode(void) {
    static unsigned char st = 0;
    static unsigned long t = 0;
    return debounce_pin(MODE_SW_PIN, &st, &t) ? MODE_MANUAL : MODE_AUTO;
}
unsigned char GPIO_ManualPressed(void) {
    static unsigned char st = 0;
    static unsigned long t = 0;
    return debounce_pin(MANUAL_SW_PIN, &st, &t);
}
unsigned char GPIO_EmergencyActive(void) { return ((IOPIN0 & (1UL << EINT2_PIN)) == 0) ? 1 : 0; }
