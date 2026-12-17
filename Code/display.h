#ifndef DISPLAY_H
#define	DISPLAY_H

typedef enum {
    LINE_AN0_RAW = 0,
    LINE_AN1_RAW,
    LINE_VOLT_AVG,
    LINE_CURR_AVG,
    LINE_VOLT_RMS,
    LINE_CURR_RMS,
    LINE_APPARENT_POWER,
    LINE_REAL_POWER,
    LINE_POWER_FACTOR,
    LINE_REACTIVE_POWER,
    LINE_V_CREST_FACTOR,
    LINE_C_CREST_FACTOR,
    // LINE_FREQ,
    
    NUM_DISPLAY_LINES
} DisplayLineId;

void InitDisplay(void);

void Display_UpdateAll(const int32_t *values, const uint8_t *decimalPlaces);

#endif	/* DISPLAY_H */

