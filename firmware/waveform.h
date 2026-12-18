#ifndef WAVEFORM_H
#define	WAVEFORM_H

#define SAMPLES_PER_CYCLE 256

extern volatile uint8_t decimalPlaces;
extern volatile uint8_t bufferReady;        // Flag for when ADC 256-element buffer is filled and computations can be made using that
extern volatile uint8_t activeBuf;

//extern volatile 

void processWaveformSamples(void);

void getWaveAverages(uint32_t *voltAvgScaled, uint32_t *currAvgScaled);

uint16_t getWaveRawAvg(uint16_t waveArray[SAMPLES_PER_CYCLE]);

uint16_t getStableRawVoltage(void);

uint16_t getStableRawCurrent(void);

uint32_t getWaveRMS(uint8_t v_c_channel);

uint32_t isqrt(uint32_t num);

uint32_t getApparentPower(uint32_t vrms, uint32_t irms);

int32_t getRealPower(void);

int32_t getPowerFactor(int32_t P, int32_t S);

int32_t getReactivePower(int32_t P, int32_t S);

uint64_t isqrt64(uint64_t num);

uint16_t getCrestFactor(uint8_t v_c_channel);

#endif	/* WAVEFORM_H */

