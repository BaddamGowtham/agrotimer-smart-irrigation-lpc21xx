/* at_lcd.c - 8-bit 16x2 LCD command, string, integer, and float routines */

/* Include clock, pin mappings, and LPC214x register definitions */
#include "at_config.h"
/* Include LCD pin masks and function prototypes */
#include "at_lcd.h"
/* Include delay_us and delay_ms prototypes */
#include "at_delay.h"

/* Write one byte to the LCD as either a command (is_data=0) or data (is_data=1) */
static void lcd_write(unsigned char val, unsigned char is_data) {
    /* Select data register if writing a character */
    if(is_data)
        /* Drive RS (P0.16) HIGH for character data */
        IOSET0 = LCD_RS;
    /* Select command register otherwise */
    else
        /* Drive RS (P0.16) LOW for LCD instruction */
        IOCLR0 = LCD_RS;
    /* Clear all 8 data bus pins D0-D7 (P0.8-P0.15) */
    IOCLR0 = LCD_DATA_MASK;
    /* Output the byte onto P0.8-P0.15 */
    IOSET0 = ((unsigned long)val << 8);
    /* Drive EN (P0.17) HIGH to start latching byte into LCD */
    IOSET0 = LCD_EN;
    /* Hold EN HIGH for 2 us to satisfy LCD timing */
    delay_us(2);
    /* Drive EN (P0.17) LOW on falling edge to latch byte */
    IOCLR0 = LCD_EN;
    /* Wait 50 us for LCD to finish processing the byte */
    delay_us(50);
}

/* Send an instruction command byte to the LCD (extra wait for clear/home) */
void LCD_Command(unsigned char cmd) { lcd_write(cmd, 0); if(cmd <= 2) delay_ms(2); }

/* Send a single ASCII character to the LCD */
void LCD_Data(unsigned char ch) { lcd_write(ch, 1); }

/* Write a null-terminated string to the LCD */
void LCD_String(const char *str) {
    /* Loop until the null terminator is reached */
    while(*str != '\0') {
        /* Display the current character on the LCD */
        LCD_Data((unsigned char)*str);
        /* Advance pointer to the next character */
        str++;
    }
}

/* Convert a signed long integer to ASCII digits and display it on the LCD */
void LCD_Int(long val) {
    /* Temporary buffer to hold digits in reverse order */
    char buf[12];
    /* Digit index counter */
    int i = 0;
    /* Print minus sign and negate if value is negative */
    if(val < 0) {
        /* Display '-' character */
        LCD_Data('-');
        /* Make value positive for digit extraction */
        val = -val;
    }
    /* Special case: directly print '0' if value is zero */
    if(val == 0) {
        /* Display '0' character */
        LCD_Data('0');
        /* Exit function */
        return;
    }
    /* Extract decimal digits from least significant to most significant */
    while(val > 0) {
        /* Convert remainder digit to ASCII and store in buffer */
        buf[i++] = (char)('0' + (val % 10));
        /* Drop the extracted least significant digit */
        val /= 10;
    }
    /* Print stored digits in reverse order (most significant first) */
    while(i > 0) { LCD_Data((unsigned char)buf[--i]); }
}

/* Display a fixed-point value in tenths as X.Y on the LCD */
void LCD_Float1(long tenths) {
    /* Print minus sign and negate if value is negative */
    if(tenths < 0) {
        /* Display '-' character */
        LCD_Data('-');
        /* Make value positive */
        tenths = -tenths;
    }
    /* Print integer part (divide by 10) */
    LCD_Int(tenths / 10);
    /* Print decimal point */
    LCD_Data('.');
    /* Print single fractional digit (remainder mod 10) */
    LCD_Data((unsigned char)('0' + (tenths % 10)));
}

/* Write a string to row 0 or row 1 and pad remaining columns with spaces */
void LCD_DisplayLine(unsigned char row, const char *str) {
    /* Column index counter (0 to 15) */
    unsigned char i = 0;
    /* Set DDRAM cursor address to start of row 0 (0x80) or row 1 (0xC0) */
    LCD_Command(row ? 0xC0 : 0x80);
    /* Print up to 16 characters until end of string */
    while(i < 16 && str[i] != '\0') {
        /* Display character at current column */
        LCD_Data((unsigned char)str[i]);
        /* Move to next column */
        i++;
    }
    /* Pad leftover columns with spaces to erase old text */
    while(i < 16)
