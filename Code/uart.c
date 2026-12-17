#include <xc.h>
#include "uart.h"

#define U1TX TRISCbits.TRISC10 
#define U1RX TRISCbits.TRISC11

void InitUART1(void){
    // On dsPIC33CK, you can assign peripheral functionality (like UART)
    // to pins of your choosing (called PPS Peripheral Pin Select)
    // I want to put U1TX to RC10
    __builtin_write_RPCON(0x0000);  // First unlock PPS for editing
    RPOR13bits.RP58R = 0x01;            // Assign RC10 (RP58) to U1TX (0x01) using RPOR13 register
    RPINR18bits.U1RXR = 59;         // Assign U1RX to RC11 (RP59) using register RPINR18
    __builtin_write_RPCON(0x0800);  // Now lock PPS so pin mappings don't accidentally change

    // Configure TX/RX pins as I/O
    U1TX = 0;   // RC10 is output
    U1RX = 1;   // RC11 is input

    // Configure UART settings
    // Goal is 9600 baud rate, 8 data bits, no parity, 1 stop bit
    U1MODEbits.UARTEN = 0;      // Disable UART while configuring
    U1MODEbits.BRGH = 0;        // 0 means baud clock = Fcy/16 (normal speed)
    U1MODEbits.MOD = 0;         // Asynchronous 8-bit UART, no parity
    U1MODEHbits.BCLKMOD = 0;    // Baud clock generation uses divide-by-x counter (referencing BRGH bit)
    U1MODEHbits.BCLKSEL = 0;    // Baud clock source is Fcy = 20MHz
    U1MODEHbits.STSEL = 0;      // 1 stop bit sent, 1 checked at receive

        // For baud rate clock:
        // U1BRG = (Fcy / (16 * desired baud)) - 1
        // U1BRG = (20MHz / (16 * 9600)) - 1 = 129.2 = 129
        // Since we rounded, we won't get exactly 9600 but 0.2% error is acceptable
    U1BRG = 129;

    U1MODEbits.UARTEN = 1;      // Enable UART module
    U1MODEbits.UTXEN = 1;       // Enable specifically UART transmit
    U1MODEbits.URXEN = 1;       // Enable specifically UART receive (send)

}
void U1_SendChar(char c){
    while (U1STAHbits.UTXBF){}; // wait while transmit finishes and the transmit register has room for more data
    U1TXREG = c;                // U1TXREG register transmits data
}
void U1_SendString(const char *string){ // pass string (pointer to set of characters)
    while (*string){            // loop through string's contents until reaching null terminator
        U1_SendChar(*string);   // send individual characters in the string
        string++;               // increment string "index" to send next character
    }
}

// Function to convert decimal number to ASCII
void U1_SendDecVal(int32_t raw, uint8_t decimalPlaces){
    uint8_t negative_flag = 0;
    uint8_t decnum_out[16];
    uint8_t index = 0;
    uint32_t whole, frac;
    uint32_t scaler = 1;
    
    for (char i = 0; i < decimalPlaces; i++){
        scaler *= 10;                           // Calculate decimal place scaler
    }
    
    // Detect if negative
    if (raw < 0) {
        negative_flag = 1;  // raise negative flag
        raw = -raw;         // remove negative sign from variable
    }
    
    // Separate decimals from whole numbers
    whole = raw / scaler;   // removes decimals
    frac = raw % scaler;    // removes whole numbers
    
    // Build decnum_out array backwards, smallest dec place first, then reverse it later
        // Process decimal numbers first and add decimal point to array
    for (char i = 0; i < decimalPlaces; i++){
        decnum_out[index++] = '0' + frac % 10;                      // need '0' for ASCII conversion (just adding 48)
        frac = frac / 10;                                         // remove rightmost digit
    }
    if (decimalPlaces > 0){
    decnum_out[index++] = '.';                                        // put decimal point next in array
    }
        // Process whole number digits
    if (whole == 0){
        decnum_out[index++] = '0';
    } else {
        while (whole > 0){
            decnum_out[index++] = '0' + whole % 10;
            whole = whole / 10;
        }
    }
        // Add negative sign
    if (negative_flag){
        decnum_out[index++] = '-'; 
    }
    
    decnum_out[index] = '\0'; // null terminate
    
    // Reverse array
    uint8_t start = 0;         // start of array
    uint8_t end = index - 1;   // end of array is index variable value minus 1
    while (start < end){
        char temp = decnum_out[start]; // store first array value
        decnum_out[start] = decnum_out[end];    // assign last to first
        decnum_out[end] = temp;                 // assign first to alst
        start ++;                               // squeeze start/end variables to meet in the middle
        end--;
    }
    
    U1_SendString(decnum_out);
}
