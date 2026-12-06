// at_adc.h - 10-bit ADC0 prototypes for soil moisture and LM35
#ifndef AGRO_ADC_H
#define AGRO_ADC_H
#define ADC_CH_SOIL     1U
#define ADC_CH_LM35     2U
void ADC_Init(void);
unsigned int ADC_Read(unsigned char ch);
unsigned char ADC_GetSoilPct(void);
long ADC_GetTempTenths(void);
#endif
