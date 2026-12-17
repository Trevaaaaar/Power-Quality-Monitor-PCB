#ifndef UART_H
#define	UART_H

void InitUART1(void);
void U1_SendChar(char c);
void U1_SendString(const char *string);
void U1_SendDecVal(int32_t raw, uint8_t decimalPlaces);

#endif	/* UART_H */

