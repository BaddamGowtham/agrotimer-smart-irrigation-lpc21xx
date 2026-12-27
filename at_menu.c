/* at_menu.c - EINT1-only LCD/keypad parameter configuration and validation */

/* Include clock, pin mappings, limits, and shared structs */
#include "at_config.h"
/* Include menu function prototype */
#include "at_menu.h"
/* Include LCD display prototypes */
#include "at_lcd.h"
/* Include keypad scan prototype */
#include "at_keypad.h"
/* Include RTC get, set, and validation prototypes */
#include "at_rtc.h"
/* Include UART0 event logging prototype */
#include "at_uart.h"
/* Include pump-OFF control prototype */
#include "at_gpio.h"
/* Include interrupt flag declarations */
#include "at_interrupt.h"
/* Include delay_ms prototype */
#include "at_delay.h"

/* Read a numeric value from the keypad with min/max digit length checks */
static unsigned char read_num(const char *msg, unsigned char min_len, unsigned char max_len, unsigned long *out)
{
    /* Buffer storing entered ASCII digits plus null terminator */
    char buf[10];
    /* Current digit count (i) and loop index (j) */
    unsigned char i = 0, j;
    /* Accumulated converted numeric value */
    unsigned long val = 0;
    /* Latest debounced key pressed */
    char key;

    /* Show prompt title on LCD Row 0 */
    LCD_DisplayLine(0, msg);
    /* Briefly show key legend on LCD Row 1 */
    LCD_DisplayLine(1, "#=OK *=CLR D=EX");
    /* Wait 200 ms before switching to input prompt */
    delay_ms(200);
    /* Show confirm key hint on LCD Row 1 */
    LCD_DisplayLine(1, "#=OK");

    /* Poll keypad until confirmed, cancelled, or emergency stop triggers */
    while(!g_emg_latched)
    {
        /* Read next debounced key press */
        key = Keypad_GetKey();
        /* Append numeric digit if buffer has room */
        if(key >= '0' && key <= '9' && i < max_len) {
            /* Store pressed digit and advance index */
            buf[i++] = key;
            /* Keep buffer null-terminated */
            buf[i] = '\0';
            /* Move LCD cursor to start of Row 1 */
            LCD_Command(0xC0);
            /* Display current typed digits */
            LCD_String(buf);
            /* Display confirm hint and trailing spaces to clear leftovers */
            LCD_String(" #=OK          ");
        /* Backspace: delete last entered digit when 'C' is pressed */
        } else if(key == 'C' && i > 0) {
            /* Decrement digit count and terminate string */
            buf[--i] = '\0';
            /* Move LCD cursor to start of Row 1 */
            LCD_Command(0xC0);
            /* Redraw updated digits */
            LCD_String(buf);
            /* Display confirm hint and trailing spaces to clear removed digit */
            LCD_String(" #=OK          ");
        /* Clear entire entered value when '*' is pressed */
        } else if(key == '*') {
            /* Reset digit index to zero */
            i = 0;
            /* Clear buffer string */
            buf[0] = '\0';
            /* Reset Row 1 display back to confirm hint */
            LCD_DisplayLine(1, "#=OK");
        /* Cancel current entry and return 0 when 'D' is pressed */
        } else if(key == 'D') {
            /* Signal entry cancelled */
            return 0;
        /* Confirm and convert entered digits when '#' is pressed with valid length */
        } else if(key == '#' && i >= min_len && i <= max_len) {
            /* Convert ASCII digits to unsigned long integer */
            for(j = 0; j < i; j++)
                /* Shift previous result left by base 10 and add current digit */
                val = (val * 10UL) + (buf[j] - '0');
            /* Write converted number to caller's output pointer */
            *out = val;
            /* Signal entry confirmed successfully */
            return 1;
        }
    }
    /* Return 0 if aborted by emergency stop */
    return 0;
}

/* Display save confirmation or invalid-input message briefly on LCD Row 1 */
static void show_feedback(const char *msg, unsigned char ok)
{
    /* Display custom success message or INVALID INPUT! on Row 1 */
    LCD_DisplayLine(1, ok ? msg : "INVALID INPUT!");
    /* Pause 700 ms for valid save or 900 ms for invalid input */
    delay_ms(ok ? 700 : 900);
}

/* Run the EINT1 interactive configuration menu on LCD and keypad */
void Menu_Run(void)
{
    /* Local structs for new RTC value (t) and current log timestamp (now) */
    RTC_Time t, now;
    /* Temporary variables holding entered numeric fields */
    unsigned long a, b;
    /* Latest debounced menu selection key */
    char key;

    /* Mark configuration menu active so irrigation logic stays blocked */
    g_cfg_active = 1;
    /* Ensure pump is turned OFF immediately upon
