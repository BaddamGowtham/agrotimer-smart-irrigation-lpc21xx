// at_irrigation.h - Irrigation control and emergency acknowledgement prototypes
#ifndef AGRO_IRRIGATION_H
#include "at_config.h"
#define AGRO_IRRIGATION_H
void Irrigation_Init(void);
void Irrigation_Task(const RTC_Time *now);
void Irrigation_StopAndLock(void);
void Irrigation_HandleEmergency(const RTC_Time *now);
#endif
