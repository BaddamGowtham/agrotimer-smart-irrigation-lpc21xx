// at_uart.c - UART0 driver and timestamped event logging
#include "at_config.h"
#include "at_uart.h"
void UART0_Init(void) {
    unsigned long div = PCLK / (16UL * UART0_BAUD);
    PINSEL0 = (PINSEL0 & ~0x0FUL) | 0x05UL; // P0.0=TXD0, P0.1=RXD0
    U0LCR = 0x83; // Enable DLAB, 8N1
    U0DLL = (unsigned char)(div & 0xFF);
    U0DLM = (unsigned char)(div >> 8);
    U0LCR = 0x03; // Disable DLAB
    U0FCR = 0x07; // Enable and reset FIFOs
}
static void tx_char(char ch) { while((U0LSR & 0x20) == 0); U0THR = (unsigned char)ch; } // Wait THRE then send
void UART0_TxString(const char *str) {
    while(*str != '\0') {
        if(*str == '\n') tx_char('\r');
        tx_char(*str++);
    }
}
void UART0_TxInt(long val) {
    char buf[12];
    int i = 0;
    if(val < 0) { tx_char('-'); val = -val; }
    if(val == 0) { tx_char('0'); return; }
    while(val > 0) { buf[i++] = (char)('0' + (val % 10)); val /= 10; }
    while(i > 0) tx_char(buf[--i]);
}
static void tx_2d(unsigned char v) {
    tx_char((char)('0' + (v / 10)));
    tx_char((char)('0' + (v % 10)));
}
void UART0_LogTime(const RTC_Time *t) { tx_2d(t->hour); tx_char(':'); tx_2d(t->min); tx_char(':'); tx_2d(t->sec); }
void UART0_LogDateTime(const RTC_Time *t) {
    tx_2d(t->day); tx_char('/'); tx_2d(t->month); tx_char('/');
    UART0_TxInt(t->year); tx_char(' '); UART0_LogTime(t);
}
void UART0_LogSensors(const RTC_Time *t, unsigned char soil, long temp_t, unsigned char pump) {
    UART0_LogTime(t);
    UART0_TxString(" SOIL="); UART0_TxInt(soil);
    UART0_TxString("% TEMP="); UART0_TxInt(temp_t / 10);
    tx_char('.'); UART0_TxInt(temp_t % 10);
    UART0_TxString("C PUMP="); UART0_TxString(pump ? "ON\n" : "OFF\n");
}
void UART0_LogEvent(const RTC_Time *t, const char *msg) { UART0_LogTime(t); tx_char(' '); UART0_TxString(msg); tx_char('\n'); }
