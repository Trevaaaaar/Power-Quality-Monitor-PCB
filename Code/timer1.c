#include <xc.h>
#include "timer1.h"

// Timer1 fires ever 1/15360s to sample 60Hz waveform 256 times every cycle
void InitTimer1(void) {
    T1CONbits.TON = 0;      // turn off during setup
    T1CONbits.TCS = 0;      // internal clock (Fosc/2) = 20MHz
    T1CONbits.TCKPS = 0b00;   // 1:1 prescaler
    TMR1 = 0;               // Reset timer to 0
    PR1 = 1301;             // PR1 = 20MHz / (1 x 15360 ) - 1 = 1301.1 = 1301
    IPC0bits.T1IP = 4;      // set high priority
    IFS0bits.T1IF = 0;      // clear flag
    IEC0bits.T1IE = 1;      // enable interrupt
    T1CONbits.TON = 1;      // start timer
}
