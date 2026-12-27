/* at_uart.h - UART0 9600-baud serial logging prototypes */

/* Prevent multiple inclusion of this header file */
#ifndef AGRO_UART_H
/* Include shared configuration and RTC_Time struct definition */
#include "at_config.h"
/* Define header guard macro */
#define AGRO_UART_H
/* Prototype to initialize UART0 at 9600 baud 8N1 */
void UART0_Init(void);
/* Prototype to transmit a null-terminated string over UART0 */
void UART0_TxString(const char *str);
/* Prototype to transmit a signed long integer over UART0 */
void UART0_TxInt(long val);
/* Prototype to transmit RTC time formatted as HH:MM:SS */
void UART0_LogTime(const RTC_Time *t);
/* Prototype to transmit RTC date and time as DD/MM/YYYY HH:MM:SS */
void UART0_LogDateTime(const RTC_Time *t);
/* Prototype to transmit periodic soil, temperature, and pump status log */
void UART0_LogSensors(const RTC_Time *t, unsigned char soil, long temp_t, unsigned char pump);
/* Prototype to transmit a timestamped event message line */
void UART0_LogEvent(const RTC_Time *t, const char *msg);
/* End of header guard */
#endif
