// at_lcd.h - 8-bit 16x2 LCD driver prototypes (P0.8-P0.17)
#ifndef AGRO_LCD_H
#define AGRO_LCD_H
#define LCD_DATA_MASK   (0xFFUL << 8)
#define LCD_RS          (1UL << 16)
#define LCD_EN          (1UL << 17)
void LCD_Init(void);
void LCD_Command(unsigned char cmd);
void LCD_Data(unsigned char ch);
void LCD_String(const char *str);
void LCD_Int(long val);
void LCD_Float1(long tenths);
void LCD_DisplayLine(unsigned char row, const char *str);
#endif
