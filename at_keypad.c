// at_keypad.c - Non-blocking 4x4 keypad scanner for KEYPAD-CALCULATOR
#include "at_config.h"
#include "at_keypad.h"
#include "at_delay.h"
static const char keymap[4][4] = {
    {'7', '8', '9', 'A'},
    {'4', '5', '6', 'B'},
    {'1', '2', '3', 'C'},
    {'*', '0', '#', 'D'}
};
void Keypad_Init(void) {
    IODIR1 |=  (0x0FUL << 16); // Rows P1.16-P1.19 as outputs
    IODIR1 &= ~(0x0FUL << 20); // Columns P1.20-P1.23 as inputs
    IOSET1  =  (0x0FUL << 16);
}
static char scan_raw(void) {
    unsigned char r, c;
    for(r = 0; r < 4; r++) {
        IOSET1 = (0x0FUL << 16);
        IOCLR1 = (1UL << (16 + r)); // Drive one row LOW at a time
        delay_us(5);
        for(c = 0; c < 4; c++) {
            if((IOPIN1 & (1UL << (20 + c))) == 0) {
                IOSET1 = (0x0FUL << 16);
                return keymap[r][c];
            }
        }
    }
    IOSET1 = (0x0FUL << 16);
    return 0;
}
char Keypad_GetKey(void) {
    static char last_key = 0;
    static char reported = 0;
    static unsigned long t_ms = 0;
    char raw = scan_raw();
    if(raw != last_key) {
        last_key = raw;
        t_ms = Timer_GetMs();
        return 0;
    }
    if((Timer_GetMs() - t_ms) >= 25U) { // 25 ms keypad debounce
        if(raw != 0 && reported == 0) {
            reported = raw;
            return raw;
        }
        if(raw == 0) { reported = 0; }
    }
    return 0;
}
