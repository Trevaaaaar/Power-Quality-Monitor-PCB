#include <xc.h>
#include "adc.h"

// ADC Configuration for RC0 (test)
void InitADC(void){
    ANSELAbits.ANSELA0 = 1;     // RA0 is analog
    TRISAbits.TRISA0 = 1;       // RA0 is input (current)
    
    ANSELBbits.ANSELB2 = 1;     // RB2 is analog 
    TRISBbits.TRISB2 = 1;       // RB2 is input (voltage)
    
    ADCON1Lbits.ADON = 0;       // Disable ADC module while configuring
    ADCON1Hbits.FORM = 0;       // Output format: unsigned int, right-justified
    ADCON1Hbits.SHRRES = 3;     // Shared ADC core resolution: 12 bits
    ADCON2Lbits.REFCIE = 0;     // Disable reference-change interrupt 
    
    // ADC voltage reference automatically set to AVDD = 3.3V and AVSS = 0V    
    ADCON2Hbits.SHRSAMC = 9;    // 0+1 = 1 
    ADCON3Hbits.CLKSEL = 1;     // ADC clock source is Fosc (40 MHz)
    ADCON3Hbits.CLKDIV = 0;     // Clock source divider is 0+1 = 1
    // TADCORE = 2 x (CLKDIV+1) / FCLK = 2 x (0+1) / 40MHz = 50ns = ADC clock period
    // TACQ = (SHRSAMC+1) x TADCORE = (0+1) x 50ns = 50ns = signal acquisition time
    // TCONV = 14 x TADCORE = 14 x 50ns = 700ns = conversion duration
    // Total time per ADC channel = TACQ + TCONV = 750ns
    // Total time for both ADC channels = 1.5us
    
    ADTRIG0Lbits.TRGSRC0 = 0b00001; // Set up common software trigger for AN0
    ADTRIG0Lbits.TRGSRC1 = 0b00001; // Set up common software trigger for AN1

    ADCON1Lbits.ADON = 1;       // Turn ADC on
    ADCON5Lbits.SHRPWR = 1;     // Enable shared ADC core power
    while (!ADCON5Lbits.SHRRDY);// Wait till shared core is fully powered on before proceeding
    ADCON3Hbits.SHREN = 1;      // Enable shared ADC core 
}

void Read_ADC (uint16_t *voltraw, uint16_t *currraw){
    ADCON3Lbits.SWCTRG = 1;         // Software-trigger a conversion
    while (ADCON3Lbits.SWCTRG);     // Wait for trigger bit to self-clear (signaling MCU receives the trigger)
    while (!ADSTATLbits.AN0RDY);   // Wait till AN12's ADC result is ready
    while (!ADSTATLbits.AN1RDY);   // Wait till AN12's ADC result is ready
    
    *currraw = ADCBUF0;         // Read AN0 (current)
    *voltraw = ADCBUF1;         // Read AN1 (voltage)
}

int32_t ADC_to_Scaled_Val(uint16_t rawADC, uint8_t decimalPlaces){
    uint32_t scaler = 1;
    for (uint8_t i = 0; i < decimalPlaces; i++){
        scaler *= 10;                           // Calculate decimal place scaler
    }
    return ((int32_t)rawADC * 33U * scaler) / (4095UL * 10UL); // need long identifier so math is performed correctly
}      

// Calibration for voltage ADC (RC0)
int32_t ADC_to_Voltage(uint16_t rawADC){
    
    // Result scaled by 10,000
    // Example: 1.2345 V is returned as 12345
    return (((int32_t)rawADC * 8109L) - 146660L) / 1000L;
}