/* at_rtc.c - PCLK-prescaled RTC driver with leap-year validation */

/* Include clock macros, RTC_Time struct, and LPC214x register definitions */
#include "at_config.h"
/* Include RTC driver function prototypes */
#include "at_rtc.h"
/* Internal flag indicating whether RTC holds a valid initialized date/time */
static unsigned char rtc_ok = 0;

/* Initialize internal RTC using PCLK prescaler and load default date/time if invalid */
void RTC_Init(void) {
    /* Set integer prescaler divider from PCLK to generate 32.768 kHz RTC clock */
    PREINT  = (PCLK / 32768UL) - 1UL;
    /* Set fractional prescaler remainder for accurate 1 Hz timekeeping */
    PREFRAC = PCLK - ((PREINT + 1UL) * 32768UL);
    /* Enable RTC clock counter (CLKEN bit 0) using PCLK prescaler */
    CCR = 1;
    /* Check if current RTC registers contain out-of-range startup values */
    if(YEAR < 2024 || YEAR > 2099 || MONTH < 1 || MONTH > 12 || DOM < 1 || DOM > 31) {
        /* Default startup date and time: 23/11/2026 05:59:50 */
        RTC_Time def = {50, 59, 5, 23, 11, 2026};
        /* Write default date and time into RTC registers */
        RTC_Set(&def);
    /* Mark RTC valid if existing register values are already in range */
    } else { rtc_ok = 1; }
}

/* Safely update all RTC time and date registers */
void RTC_Set(const RTC_Time *t) {
    /* Disable RTC counter briefly while updating registers */
    CCR = 0;
    /* Write seconds, minutes, and hours registers */
    SEC = t->sec; MIN = t->min; HOUR = t->hour;
    /* Write day-of-month, month, and year registers */
    DOM = t->day; MONTH = t->month; YEAR = t->year;
    /* Re-enable RTC counter after update */
    CCR = 1;
    /* Mark RTC as initialized and valid */
    rtc_ok = 1;
}

/* Read current date and time from RTC registers into caller's struct */
void RTC_Get(RTC_Time *t) {
    /* Read current seconds (0-59) */
    t->sec = (unsigned char)SEC;
    /* Read current minutes (0-59) */
    t->min = (unsigned char)MIN;
    /* Read current hours (0-23) */
    t->hour = (unsigned char)HOUR;
    /* Read current day of month (1-31) */
    t->day = (unsigned char)DOM;
    /* Read current month (1-12) */
    t->month = (unsigned char)MONTH;
    /* Read current year (e.g., 2026) */
    t->year = (unsigned int)YEAR;
}

/* Validate calendar date and time bounds including leap years */
unsigned char RTC_Validate(const RTC_Time *t) {
    /* Number of days in each month for a non-leap year */
    static const unsigned char dm[12] = {31,28,31,30,31,30,31,31,30,31,30,31};
    /* Maximum valid day number for the given month */
    unsigned char maxd;
    /* Reject invalid year (outside 2000-2099) or month (outside 1-12) */
    if(t->year < 2000 || t->year > 2099 || t->month < 1 || t->month > 12)
        /* Return 0 for invalid date */
        return 0;
    /* Look up standard day count for this month */
    maxd = dm[t->month - 1];
    /* Allow 29 days in February during leap years */
    if(t->month == 2 && ((t->year % 400 == 0) || (t->year % 4 == 0 && t->year % 100 != 0)))
        /* Set February limit to 29 days */
        maxd = 29;
    /* Reject invalid day, hour, minute, or second values */
    if(t->day < 1 || t->day > maxd || t->hour > 23 || t->min > 59 || t->sec > 59)
        /* Return 0 for invalid date/time */
        return 0;
    /* Return 1 when all fields are valid */
    return 1;
}

/* Check whether RTC was initialized and currently holds a valid date/time */
unsigned char RTC_IsValid(void) {
    /* Temporary struct for reading current RTC registers */
    RTC_Time t;
    /* Return 0 immediately if RTC has not been initialized as valid */
    if(!rtc_ok) return 0;
    /* Read current RTC date and time */
    RTC_Get(&t);
    /* Validate and return result */
    return RTC_Validate(&t);
}
