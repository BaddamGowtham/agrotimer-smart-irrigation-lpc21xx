/* at_gpio.h - Pump driver and debounced switch prototypes */

/* Prevent multiple inclusion of this header file */
#ifndef AGRO_GPIO_H
/* Define header guard macro */
#define AGRO_GPIO_H
/* Prototype to initialize pump output pin (OFF) and switch input pins */
void GPIO_Init(void);
/* Prototype to safely turn the pump ON when no safety latch is active */
void GPIO_PumpOn(void);
/* Prototype to immediately turn the pump OFF */
void GPIO_PumpOff(void);
/* Prototype to read debounced AUTO/MANUAL mode switch (P0.18) */
unsigned char GPIO_ReadMode(void);
/* Prototype to read debounced manual pump toggle switch (P0.19) */
unsigned char GPIO_ManualPressed(void);
/* Prototype to check raw active-LOW emergency stop switch (P0.7) */
unsigned char GPIO_EmergencyActive(void);
/* End of header guard */
#endif
