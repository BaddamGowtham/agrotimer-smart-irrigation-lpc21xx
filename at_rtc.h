// at_rtc.h - Internal RTC date/time and validation prototypes
#ifndef AGRO_RTC_H
#include "at_config.h"
#define AGRO_RTC_H
void RTC_Init(void);
void RTC_Set(const RTC_Time *t);
void RTC_Get(RTC_Time *t);
unsigned char RTC_Validate(const RTC_Time *t);
unsigned char RTC_IsValid(void);
#endif
