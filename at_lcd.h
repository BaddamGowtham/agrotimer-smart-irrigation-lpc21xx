/* at_lcd.h - 8-bit 16x2 LCD driver prototypes (P0.8-P0.17) */

/* Prevent multiple inclusion of this header file */
#ifndef AGRO_LCD_H
/* Define header guard macro */
#define AGRO_LCD_H
/* Bitmask for 8-bit LCD data bus pins D0-D7 mapped to P0.8-P0.15 */
#define LCD_DATA_MASK   (0xFFUL << 8)
/* Pin mask for LCD Register Select (RS) mapped to P0.16 */
#define LCD_RS          (1UL << 16)
/* Pin mask for LCD Enable strobe (EN) mapped to P0.17 */
#define LCD_EN          (1UL << 17)
/* Prototype to initialize the 16x2 LCD in 8-bit, 2-line mode */
void LCD_Init(void);
/* Prototype to send a command byte to the LCD */
void LCD_Command(unsigned char cmd);
/* Prototype to send a single ASCII character byte to the LCD */
void LCD_Data(unsigned char ch);
/* Prototype to display a null-terminated string on the LCD */
void LCD_String(const char *str);
/* Prototype to display a signed long integer on the LCD */
void LCD_Int(long val);
/* Prototype to display a tenths fixed-point number (X.Y) on the LCD */
void LCD_Float1(long tenths);
/* Prototype to write and space-pad a full 16-character LCD row */
void LCD_DisplayLine(unsigned char row, const char *str);
/* End of header guard */
#endif
