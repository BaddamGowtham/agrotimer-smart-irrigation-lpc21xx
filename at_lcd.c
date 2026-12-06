// at_lcd.c - 8-bit 16x2 LCD command, string, integer, and float routines
#include "at_config.h"
#include "at_lcd.h"
#include "at_delay.h"
static void lcd_write(unsigned char val, unsigned char is_data) {
    if(is_data)
        IOSET0 = LCD_RS;
    else
        IOCLR0 = LCD_RS;
    IOCLR0 = LCD_DATA_MASK; // Clear D0-D7 (P0.8-P0.15)
    IOSET0 = ((unsigned long)val << 8);
    IOSET0 = LCD_EN; // Pulse EN (P0.17) to latch byte
    delay_us(2);
    IOCLR0 = LCD_EN;
    delay_us(50);
}
void LCD_Command(unsigned char cmd) { lcd_write(cmd, 0); if(cmd <= 2) delay_ms(2); }
void LCD_Data(unsigned char ch) { lcd_write(ch, 1); }
void LCD_String(const char *str) {
    while(*str != '\0') {
        LCD_Data((unsigned char)*str);
        str++;
    }
}
void LCD_Int(long val) {
    char buf[12];
    int i = 0;
    if(val < 0) {
        LCD_Data('-');
        val = -val;
    }
    if(val == 0) {
        LCD_Data('0');
        return;
    }
    while(val > 0) {
        buf[i++] = (char)('0' + (val % 10));
        val /= 10;
    }
    while(i > 0) { LCD_Data((unsigned char)buf[--i]); }
}
void LCD_Float1(long tenths) {
    if(tenths < 0) {
        LCD_Data('-');
        tenths = -tenths;
    }
    LCD_Int(tenths / 10);
    LCD_Data('.');
    LCD_Data((unsigned char)('0' + (tenths % 10)));
}
void LCD_DisplayLine(unsigned char row, const char *str) {
    unsigned char i = 0;
    LCD_Command(row ? 0xC0 : 0x80);
    while(i < 16 && str[i] != '\0') {
        LCD_Data((unsigned char)str[i]);
        i++;
    }
    while(i < 16) {
        LCD_Data(' ');
        i++;
    }
}
void LCD_Init(void) {
    IODIR0 |= (LCD_DATA_MASK | LCD_RS | LCD_EN); // P0.8-P0.17 as outputs
    IOCLR0  = (LCD_DATA_MASK | LCD_RS | LCD_EN);
    delay_ms(20);
    LCD_Command(0x38); // 8-bit mode, 2 lines
    delay_ms(5);
    LCD_Command(0x38);
    delay_us(150);
    LCD_Command(0x38);
    LCD_Command(0x0C); // Display ON, cursor OFF
    LCD_Command(0x06);
    LCD_Command(0x01);
}
