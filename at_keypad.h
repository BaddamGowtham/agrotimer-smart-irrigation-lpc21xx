/* at_keypad.h - 4x4 matrix keypad prototypes */

/* Prevent multiple inclusion of this header file */
#ifndef AGRO_KEYPAD_H
/* Define header guard macro */
#define AGRO_KEYPAD_H
/* Prototype to configure Port 1 keypad row and column pins */
void Keypad_Init(void);
/* Prototype to return a debounced single key press or 0 */
char Keypad_GetKey(void);
/* End of header guard */
#endif
