#include <xc.h>
#include "display.h"
#include "uart.h"
 
// Order here must match DisplayLineId in display.h. Keep labels the same
// width so values line up on screen (extra spaces are fine).
static const char *lineLabels[NUM_DISPLAY_LINES] = {
    "AN0 raw:         ",
    "AN1 raw:         ",
    "Volt avg:         ",
    "Curr avg:         ",
    "Volt RMS:         ",
    "Curr RMS:         ",
    "App. power:       ",
    "Real power:       ",
    "Power factor:     ",
    "Reac. power:      ",
    "V Crest factor:   ",
    "C Crest factor:   ",
    // "Frequency:      ", 
    
};
 
void InitDisplay(void) {
    for (uint8_t i = 0; i < NUM_DISPLAY_LINES; i++) {
        U1_SendString(lineLabels[i]);
        U1_SendString("0.000\r\n");
    }
}
 
// Moves the cursor up to the top of the block, rewrites every line top to
// bottom, and lands back at the bottom automatically (each line ends in
// \r\n, same as before) - no separate "move back down" step needed.
void Display_UpdateAll(const int32_t *values, const uint8_t *decimalPlaces) {
    U1_SendString("\033[");
    U1_SendDecVal(NUM_DISPLAY_LINES, 0);
    U1_SendString("A\r");
 
    for (uint8_t i = 0; i < NUM_DISPLAY_LINES; i++) {
        U1_SendString(lineLabels[i]);
        U1_SendDecVal(values[i], decimalPlaces[i]);
        U1_SendString("\033[K\r\n");
    }
}