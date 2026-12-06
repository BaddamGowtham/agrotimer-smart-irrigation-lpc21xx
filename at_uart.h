// at_uart.h - UART0 9600-baud serial logging prototypes
#ifndef AGRO_UART_H
#include "at_config.h"
#define AGRO_UART_H
void UART0_Init(void);
void UART0_TxString(const char *str);
void UART0_TxInt(long val);
void UART0_LogTime(const RTC_Time *t);
void UART0_LogDateTime(const RTC_Time *t);
void UART0_LogSensors(const RTC_Time *t, unsigned char soil, long temp_t, unsigned char pump);
void UART0_LogEvent(const RTC_Time *t, const char *msg);
#endif
