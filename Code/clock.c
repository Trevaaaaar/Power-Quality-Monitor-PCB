#include <xc.h>
#include "clock.h"

void InitOscillator(void) {
    // Unlock and configure PLL for Fosc = 40 MHz (Fcy = 20 MIPS)
    // Fosc = FRC * M / N1 / N2
    // FRC = 8MHz internal oscillator
    CLKDIVbits.PLLPRE = 0;      // N1 = PLLPRE + 2 = 2      // Pre-divider
    PLLFBDbits.PLLFBDIV = 100;  // M = 100                  // Multiplier
    PLLDIVbits.POST1DIV = 5;    //                          // Post-divider 1
    PLLDIVbits.POST2DIV = 2;    // N2 = POST1 * POST2 = 10  // Post-divider 2
    // Wait for PLL to lock (meaning it stabilized))
    while (OSCCONbits.LOCK != 1);
}
