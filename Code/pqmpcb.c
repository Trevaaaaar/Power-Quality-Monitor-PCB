#include <xc.h>
#include "dsPIC33CK_config_bits.h"
#include "clock.h"
#include "timer1.h"
#include "uart.h"
#include "display.h"
#include "adc.h"
#include "waveform.h"

volatile uint8_t decimalPlaces = 4;
volatile uint8_t bufferReady = 0;
volatile uint8_t timer1Done = 0;

int main(void) {
    InitOscillator();
       
    InitUART1();
    InitADC();
    InitDisplay();
    
    InitTimer1();       // Keep Timer1 initialization last so no time is wasted on subsequent instructions
    
    while (1) {
        if (timer1Done){                     // if Timer1 fires, store ADC values in buffer
            timer1Done = 0;
            processWaveformSamples();       // Collect 256 wave samples
            
            if (bufferReady){
                bufferReady = 0;            // reset buffer-ready flag
                
                // Generating wave measurements
                // Scaled Average
                uint32_t voltAvg, currAvg;
                getWaveAverages(&voltAvg, &currAvg);
                
                
                // Display measurements
                int32_t values[NUM_DISPLAY_LINES];
                uint8_t decimals[NUM_DISPLAY_LINES];
                
                values[LINE_AN0_RAW] = getStableRawVoltage();  decimals[LINE_AN0_RAW] = 0;
                values[LINE_AN1_RAW] = getStableRawCurrent();  decimals[LINE_AN1_RAW] = 0;
                
                values[LINE_VOLT_AVG] = voltAvg;                decimals[LINE_VOLT_AVG] = decimalPlaces;
                values[LINE_CURR_AVG] = currAvg;                decimals[LINE_CURR_AVG] = decimalPlaces;
                
                values[LINE_VOLT_RMS] = getWaveRMS(0);          decimals[LINE_VOLT_RMS] = decimalPlaces;
                values[LINE_CURR_RMS] = getWaveRMS(1);          decimals[LINE_CURR_RMS] = decimalPlaces;
                
                values[LINE_APPARENT_POWER] = getApparentPower(values[LINE_VOLT_RMS],values[LINE_CURR_RMS]);
                decimals[LINE_APPARENT_POWER] = decimalPlaces;
                
                values[LINE_REAL_POWER] = getRealPower();       decimals[LINE_REAL_POWER] = decimalPlaces;
                
                values[LINE_POWER_FACTOR] = getPowerFactor(values[LINE_REAL_POWER], values[LINE_APPARENT_POWER]);
                decimals[LINE_POWER_FACTOR] = decimalPlaces;
                
                values[LINE_REACTIVE_POWER] = getReactivePower(values[LINE_REAL_POWER], values[LINE_APPARENT_POWER]);
                decimals[LINE_REACTIVE_POWER] = decimalPlaces;
 
                values[LINE_V_CREST_FACTOR] = getCrestFactor(0);    decimals[LINE_V_CREST_FACTOR] = decimalPlaces;
                values[LINE_C_CREST_FACTOR] = getCrestFactor(1);    decimals[LINE_C_CREST_FACTOR] = decimalPlaces;
                
                Display_UpdateAll(values, decimals);
            }

        } 
    }
    return 0;
}
// ISR
void __attribute__((__interrupt__, auto_psv)) _T1Interrupt(void) {
    IFS0bits.T1IF = 0;      // clear flag
    timer1Done = 1;
    
}
