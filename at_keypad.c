/* at_keypad.c - Non-blocking 4x4 keypad scanner for KEYPAD-CALCULATOR */

/* Include clock, pin mappings, and LPC214x register definitions */
#include "at_config.h"
/* Include keypad function prototypes */
#include "at_keypad.h"
/* Include delay_us and Timer_GetMs prototypes */
#include "at_delay.h"
/* Lookup table mapping each 4x4 row/column intersection to its character */
static const char keymap[4][4] = {
    /* Row 0 keys: 7, 8, 9, A */
    {'7', '8', '9', 'A'},
    /* Row 1 keys: 4, 5, 6, B */
    {'4', '5', '6', 'B'},
    /* Row 2 keys: 1, 2, 3, C */
    {'1', '2', '3', 'C'},
    /* Row 3 keys: *, 0, #, D */
    {'*', '0', '#', 'D'}
};

/* Configure Port 1 pins for 4x4 matrix keypad scanning */
void Keypad_Init(void) {
    /* Set rows P1.16-P1.19 as outputs */
    IODIR1 |=  (0x0FUL << 16);
    /* Set columns P1.20-P1.23 as inputs */
    IODIR1 &= ~(0x0FUL << 20);
    /* Drive all row lines HIGH (idle state) */
    IOSET1  =  (0x0FUL << 16);
}

/* Scan the 4x4 matrix once and return the raw pressed key or 0 */
static char scan_raw(void) {
    /* Loop counters for row and column indices */
    unsigned char r, c;
    /* Iterate through each of the 4 rows */
    for(r = 0; r < 4; r++) {
        /* Set all row outputs HIGH before selecting the next row */
        IOSET1 = (0x0FUL << 16);
        /* Drive the current row LOW to detect pressed keys on this row */
        IOCLR1 = (1UL << (16 + r));
        /* Short 5 us settle delay for signal stability */
        delay_us(5);
        /* Check each of the 4 column inputs */
        for(c = 0; c < 4; c++) {
            /* If column input is pulled LOW, a key is pressed at (r, c) */
            if((IOPIN1 & (1UL << (20 + c))) == 0) {
                /* Restore all row outputs HIGH before returning */
                IOSET1 = (0x0FUL << 16);
                /* Return mapped key character from lookup table */
                return keymap[r][c];
            }
        }
    }
    /* Restore all row outputs HIGH when no key is pressed */
    IOSET1 = (0x0FUL << 16);
    /* Return 0 to indicate no key is currently pressed */
    return 0;
}

/* Return a debounced single key-press event (non-blocking) */
char Keypad_GetKey(void) {
    /* Stores the previous raw scan value */
    static char last_key = 0;
    /* Stores the key already reported to prevent repeat firing while held */
    static char reported = 0;
    /* Timestamp when the raw key state last changed */
    static unsigned long t_ms = 0;
    /* Read the current raw keypad state */
    char raw = scan_raw();
    /* Detect any change in raw key state */
    if(raw != last_key) {
        /* Save new raw key value */
        last_key = raw;
        /* Restart 25 ms debounce timer */
        t_ms = Timer_GetMs();
        /* Return 0 until the new key state stabilizes */
        return 0;
    }
    /* Check if the key state has remained stable for at least 25 ms */
    if((Timer_GetMs() - t_ms) >= 25U) {
        /* Report the key once when pressed and not yet reported */
        if(raw != 0 && reported == 0) {
            /* Mark this key as reported until released */
            reported = raw;
            /* Return the debounced key character */
            return raw;
        }
        /* Clear reported flag once all keys are released */
        if(raw == 0) { reported = 0; }
    }
    /* Return 0 if no new debounced key press event occurred */
    return 0;
}
