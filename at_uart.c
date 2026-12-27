/* at_uart.c - UART0 driver and timestamped event logging */

/* Include clock macros (PCLK, UART0_BAUD) and LPC214x register definitions */
#include "at_config.h"
/* Include UART0 driver function prototypes */
#include "at_uart.h"

/* Initialize UART0 peripheral for 9600 baud, 8 data bits, no parity, 1 stop bit (8N1) */
void UART0_Init(void) {
    /* Compute UART0 baud rate divisor latch value from PCLK */
    unsigned long div = PCLK / (16UL * UART0_BAUD);
    /* Select TXD0 on P0.0 and RXD0 on P0.1 in PINSEL0 */
    PINSEL0 = (PINSEL0 & ~0x0FUL) | 0x05UL;
    /* Enable Divisor Latch Access Bit (DLAB=1) and set 8N1 frame format */
    U0LCR = 0x83;
    /* Write lower 8 bits of baud divisor into U0DLL */
    U0DLL = (unsigned char)(div & 0xFF);
    /* Write upper 8 bits of baud divisor into U0DLM */
    U0DLM = (unsigned char)(div >> 8);
    /* Clear DLAB bit to lock divisor and keep 8N1 mode */
    U0LCR = 0x03;
    /* Enable UART0 TX/RX FIFOs and reset both FIFOs */
    U0FCR = 0x07;
}

/* Transmit one character byte over UART0 after waiting for THR empty */
static void tx_char(char ch) { while((U0LSR & 0x20) == 0); U0THR = (unsigned char)ch; }

/* Transmit a null-terminated string over UART0, converting LF to CRLF */
void UART0_TxString(const char *str) {
    /* Loop until the null terminator is reached */
    while(*str != '\0') {
        /* Insert carriage return before newline for terminal compatibility */
        if(*str == '\n') tx_char('\r');
        /* Transmit current character and advance pointer */
        tx_char(*str++);
    }
}

/* Convert a signed long integer to ASCII decimal and transmit over UART0 */
void UART0_TxInt(long val) {
    /* Temporary buffer holding extracted digits in reverse order */
    char buf[12];
    /* Buffer digit index counter */
    int i = 0;
    /* Send minus sign and negate if value is negative */
    if(val < 0) { tx_char('-'); val = -val; }
    /* Special case: directly transmit '0' when value is zero */
    if(val == 0) { tx_char('0'); return; }
    /* Extract decimal digits from least significant to most significant */
    while(val > 0) { buf[i++] = (char)('0' + (val % 10)); val /= 10; }
    /* Transmit digits in reverse order (most significant first) */
    while(i > 0) tx_char(buf[--i]);
}

/* Transmit a 2-digit zero-padded number (00-99) over UART0 */
static void tx_2d(unsigned char v) {
    /* Transmit tens digit as ASCII */
    tx_char((char)('0' + (v / 10)));
    /* Transmit ones digit as ASCII */
    tx_char((char)('0' + (v % 10)));
}

/* Transmit RTC time formatted as HH:MM:SS */
void UART0_LogTime(const RTC_Time *t) { tx_2d(t->hour); tx_char(':'); tx_2d(t->min); tx_char(':'); tx_2d(t->sec); }

/* Transmit full RTC date and time formatted as DD/MM/YYYY HH:MM:SS */
void UART0_LogDateTime(const RTC_Time *t) {
    /* Transmit day and month separated by '/' */
    tx_2d(t->day); tx_char('/'); tx_2d(t->month); tx_char('/');
    /* Transmit year, space separator, and HH:MM:SS time */
    UART0_TxInt(t->year); tx_char(' '); UART0_LogTime(t);
}

/* Transmit periodic timestamped soil moisture, temperature, and pump status line */
void UART0_LogSensors(const RTC_Time *t, unsigned char soil, long temp_t, unsigned char pump) {
    /* Transmit HH:MM:SS timestamp prefix */
    UART0_LogTime(t);
    /* Transmit soil moisture label and percentage value */
    UART0_TxString(" SOIL="); UART0_TxInt(soil);
    /* Transmit temperature label and integer degrees part */
    UART0_TxString("% TEMP="); UART0_TxInt(temp_t / 10);
    /* Transmit decimal point and tenths-of-degree digit */
    tx_char('.'); UART0_TxInt(temp_t % 10);
    /* Transmit Celsius unit, pump label, ON/OFF state, and newline */
    UART0_TxString("C PUMP="); UART0_TxString(pump ? "ON\n" : "OFF\n");
}

/* Transmit a timestamped event message line over UART0 */
void UART0_LogEvent(const RTC_Time *t, const char *msg) { UART0_LogTime(t); tx_char(' '); UART0_TxString(msg); tx_char('\n'); }
