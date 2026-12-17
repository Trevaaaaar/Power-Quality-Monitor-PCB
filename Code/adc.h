#ifndef ADC_H
#define	ADC_H

void InitADC(void);

void Read_ADC (uint16_t *voltraw, uint16_t *currraw);

int32_t ADC_to_Scaled_Val(uint16_t rawADC, uint8_t decimalPlaces);     

int32_t ADC_to_Voltage(uint16_t rawADC);

#endif	/* ADC_H */

