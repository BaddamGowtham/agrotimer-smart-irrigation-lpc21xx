/* at_adc.h - 10-bit ADC0 prototypes for soil moisture and LM35 */

/* Prevent multiple inclusion of this header file */
#ifndef AGRO_ADC_H
/* Define header guard macro */
#define AGRO_ADC_H
/* Select ADC0 channel 1 (P0.28 / AD0.1) for soil moisture sensor */
#define ADC_CH_SOIL     1U
/* Select ADC0 channel 2 (P0.29 / AD0.2) for LM35 temperature sensor */
#define ADC_CH_LM35     2U
/* Prototype to initialize ADC0 peripheral and analog input pins */
void ADC_Init(void);
/* Prototype to perform one 10-bit ADC conversion on the given channel */
unsigned int ADC_Read(unsigned char ch);
/* Prototype to read soil moisture and return percentage (0-100%) */
unsigned char ADC_GetSoilPct(void);
/* Prototype to read LM35 sensor and return temperature in 0.1 C units */
long ADC_GetTempTenths(void);
/* End of header guard */
#endif
