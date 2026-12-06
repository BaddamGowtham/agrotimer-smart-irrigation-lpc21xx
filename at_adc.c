// at_adc.c - ADC0 acquisition and sensor scaling for soil and LM35
#include "at_config.h"
#include "at_adc.h"
#include "at_delay.h"
void ADC_Init(void) {
    // Configure P0.28 (AD0.1) and P0.29 (AD0.2)
    PINSEL1 &= ~((3UL << 24) | (3UL << 26));
    PINSEL1 |=  ((1UL << 24) | (1UL << 26));
    AD0CR = (1UL << 21) | (ADC_CLKDIV << 8); // Power ON ADC0, 3 MHz clock
}
unsigned int ADC_Read(unsigned char ch) {
    AD0CR &= ~0xFFUL;
    AD0CR |=  (1UL << ch) | (1UL << 24); // Select channel and start conversion
    delay_us(3);
    while((AD0GDR & (1UL << 31)) == 0); // Wait for DONE bit
    AD0CR &= ~(7UL << 24);
    return (unsigned int)((AD0GDR >> 6) & 0x3FFU); // Extract 10-bit result
}
unsigned char ADC_GetSoilPct(void) {
    unsigned long sum = 0;
    unsigned char i;
    unsigned int raw;
    long pct;
    for(i = 0; i < 4; i++) sum += ADC_Read(ADC_CH_SOIL); // 4-sample average for YL-69 stability
    raw = (unsigned int)(sum >> 2);
    if(raw >= SOIL_ADC_DRY) return 0;
    if(raw <= SOIL_ADC_WET) return 100;
    pct = ((long)(SOIL_ADC_DRY - raw) * 100L) / (long)(SOIL_ADC_DRY - SOIL_ADC_WET);
    if(pct < 0) pct = 0;
    if(pct > 100) pct = 100;
    return (unsigned char)pct;
}
long ADC_GetTempTenths(void) {
    unsigned int raw = ADC_Read(ADC_CH_LM35);
    return ((long)raw * 3300L) / 1024L; // LM35 10 mV/C -> 0.1 C units
}
