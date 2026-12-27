/* at_irrigation.h - Irrigation control and emergency acknowledgement prototypes */

/* Prevent multiple inclusion of this header file */
#ifndef AGRO_IRRIGATION_H
/* Include shared configuration and RTC_Time struct definition */
#include "at_config.h"
/* Define header guard macro */
#define AGRO_IRRIGATION_H
/* Prototype to load default irrigation config and reset runtime state */
void Irrigation_Init(void);
/* Prototype for main AUTO/MANUAL irrigation control state machine */
void Irrigation_Task(const RTC_Time *now);
/* Prototype to turn pump OFF and lock manual switch until released */
void Irrigation_StopAndLock(void);
/* Prototype to handle latched EINT2 emergency stop and keypad acknowledgement */
void Irrigation_HandleEmergency(const RTC_Time *now);
/* End of header guard */
#endif
