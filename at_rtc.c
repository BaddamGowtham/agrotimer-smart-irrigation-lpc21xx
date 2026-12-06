// at_rtc.c - PCLK-prescaled RTC driver with leap-year validation
#include "at_config.h"
#include "at_rtc.h"
static unsigned char rtc_ok = 0;
void RTC_Init(void) {
    PREINT  = (PCLK / 32768UL) - 1UL; // PCLK-based 1 Hz RTC prescaler
    PREFRAC = PCLK - ((PREINT + 1UL) * 32768UL);
    CCR = 1; // Enable RTC counter
    if(YEAR < 2024 || YEAR > 2099 || MONTH < 1 || MONTH > 12 || DOM < 1 || DOM > 31) {
        RTC_Time def = {50, 59, 5, 23, 11, 2026}; // Default startup date/time
        RTC_Set(&def);
    } else { rtc_ok = 1; }
}
void RTC_Set(const RTC_Time *t) {
    CCR = 0;
    SEC = t->sec; MIN = t->min; HOUR = t->hour;
    DOM = t->day; MONTH = t->month; YEAR = t->year;
    CCR = 1;
    rtc_ok = 1;
}
void RTC_Get(RTC_Time *t) {
    t->sec = (unsigned char)SEC;
    t->min = (unsigned char)MIN;
    t->hour = (unsigned char)HOUR;
    t->day = (unsigned char)DOM;
    t->month = (unsigned char)MONTH;
    t->year = (unsigned int)YEAR;
}
unsigned char RTC_Validate(const RTC_Time *t) {
    static const unsigned char dm[12] = {31,28,31,30,31,30,31,31,30,31,30,31};
    unsigned char maxd;
    if(t->year < 2000 || t->year > 2099 || t->month < 1 || t->month > 12)
        return 0;
    maxd = dm[t->month - 1];
    if(t->month == 2 && ((t->year % 400 == 0) || (t->year % 4 == 0 && t->year % 100 != 0))) // Leap-year check
        maxd = 29;
    if(t->day < 1 || t->day > maxd || t->hour > 23 || t->min > 59 || t->sec > 59)
        return 0;
    return 1;
}
unsigned char RTC_IsValid(void) {
    RTC_Time t;
    if(!rtc_ok) return 0;
    RTC_Get(&t);
    return RTC_Validate(&t);
}