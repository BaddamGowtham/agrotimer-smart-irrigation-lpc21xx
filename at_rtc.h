/* at_rtc.h - Internal RTC date/time and validation prototypes */

/* Prevent multiple inclusion of this header file */
#ifndef AGRO_RTC_H
/* Include shared configuration and RTC_Time struct definition */
#include "at_config.h"
/* Define header guard macro */
#define AGRO_RTC_H
/* Prototype to initialize the internal RTC and set default time if invalid */
void RTC_Init(void);
/* Prototype to write a date/time structure to the RTC registers */
void RTC_Set(const RTC_Time *t);
/* Prototype to read current date/time from the RTC registers */
void RTC_Get(RTC_Time *t);
/* Prototype to validate date/time ranges including leap years */
unsigned char RTC_Validate(const RTC_Time *t);
/* Prototype to verify the RTC is initialized and currently valid */
unsigned char RTC_IsValid(void);
/* End of header guard */
#endif
