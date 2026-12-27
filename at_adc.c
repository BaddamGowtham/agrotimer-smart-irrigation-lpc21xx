/* at_adc.c - ADC0 acquisition and sensor scaling for soil and LM35 */

/* Include clock, ADC calibration, and pin configuration macros */
#include "at_config.h"
/* Include ADC function prototypes and channel definitions */
#include "at_adc.h"
/* Include microsecond delay function prototype */
#include "at_delay.h"

/* Initialize ADC0 peripheral and analog input pins */
void ADC_Init(void) {
    /* Clear function select bits for P0.28 and P0.29 */
    PINSEL1 &= ~((3UL << 24) | (3UL << 26));
    /* Set P0.28 as AD0.1 and P0.29 as AD0.2 */
    PINSEL1 |=  ((1UL << 24) | (1UL << 26));
    /* Power ON ADC0 (PDN bit 21) and set 3 MHz ADC clock divider */
    AD0CR = (1UL << 21) | (ADC_CLKDIV << 8);
}

/* Perform one 10-bit ADC conversion on the given channel */
unsigned int ADC_Read(unsigned char ch) {
    /* Clear previously selected ADC channel bits (SEL[7:0]) */
    AD0CR &= ~0xFFUL;
    /* Select target channel and start conversion now (START=001) */
    AD0CR |=  (1UL << ch) | (1UL << 24);
    /* Wait 3 us for ADC sample-and-hold settling */
    delay_us(3);
    /* Poll DONE bit (bit 31) until conversion finishes */
    while((AD0GDR & (1UL << 31)) == 0);
    /* Clear START bits to stop conversion */
    AD0CR &= ~(7UL << 24);
    /* Shift and mask bits [15:6] to return 10-bit result (0-1023) */
    return (unsigned int)((AD0GDR >> 6) & 0x3FFU);
}

/* Read and convert soil moisture ADC value to 0-100% */
unsigned char ADC_GetSoilPct(void) {
    /* Accumulator for summing multiple ADC readings */
    unsigned long sum = 0;
    /* Loop counter for sampling */
    unsigned char i;
    /* Averaged 10-bit raw soil ADC reading */
    unsigned int raw;
    /* Calculated soil moisture percentage */
    long pct;
    /* Take 4 readings and add them for YL-69 stability */
    for(i = 0; i < 4; i++) sum += ADC_Read(ADC_CH_SOIL);
    /* Divide sum by 4 (right-shift by 2) to get average */
    raw = (unsigned int)(sum >> 2);
    /* Return 0% if raw reading is at or above dry threshold */
    if(raw >= SOIL_ADC_DRY) return 0;
    /* Return 100% if raw reading is at or below wet threshold */
    if(raw <= SOIL_ADC_WET) return 100;
    /* Linearly map raw value between dry (0%) and wet (100%) */
    pct = ((long)(SOIL_ADC_DRY - raw) * 100L) / (long)(SOIL_ADC_DRY - SOIL_ADC_WET);
    /* Clamp lower bound to 0% */
    if(pct < 0) pct = 0;
    /* Clamp upper bound to 100% */
    if(pct > 100) pct = 100;
    /* Return final moisture percentage as 0-100 */
    return (unsigned char)pct;
}

/* Read LM35 sensor and return temperature in tenths of degree C */
long ADC_GetTempTenths(void) {
    /* Read 10-bit raw ADC value from LM35 channel (AD0.2) */
    unsigned int raw = ADC_Read(ADC_CH_LM35);
    /* Convert 3.3 V ADC reading to 0.1 C units (LM35 outputs 10 mV/C) */
    return ((long)raw * 3300L) / 1024L;
}
