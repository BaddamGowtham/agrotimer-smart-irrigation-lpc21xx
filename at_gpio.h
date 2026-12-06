// at_gpio.h - Pump driver and debounced switch prototypes
#ifndef AGRO_GPIO_H
#define AGRO_GPIO_H
void GPIO_Init(void);
void GPIO_PumpOn(void);
void GPIO_PumpOff(void);
unsigned char GPIO_ReadMode(void);
unsigned char GPIO_ManualPressed(void);
unsigned char GPIO_EmergencyActive(void);
#endif
