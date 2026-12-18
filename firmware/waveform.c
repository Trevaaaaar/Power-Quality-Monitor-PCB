#include <xc.h>
#include "waveform.h"
#include "adc.h"

// volatile variables are accessible anywhere in the pqmpcb project                  
// static variables are only accessible to this waveform.c page
static uint16_t voltBuf[SAMPLES_PER_CYCLE];
static uint16_t currBuf[SAMPLES_PER_CYCLE];    // Two 2-dimensional arrays to hold 256 voltage/current samples

static int16_t voltBufUnbiased[SAMPLES_PER_CYCLE];
static int16_t currBufUnbiased[SAMPLES_PER_CYCLE];

static uint8_t v_c_channel = 0;                   // Variable to differentiate voltage or current channel
#define VOLT_CHANNEL 0
#define CURR_CHANNEL 1

static uint16_t bufferIndex = 0;                  // Array index for voltage/current buffers
static uint16_t voltAvgRaw = 0;
static uint16_t currAvgRaw = 0;

static uint16_t voltCrestFactor = 0;
static uint16_t currCrestFactor = 0;

// constants to scale ADC measurements into CT clamp and voltage adapter values
#define V_DIVIDER     16L                    // (150k+10k)/10k
#define CT_A_PER_V    10L                    // clamp: 10 A -> 1 V
#define V_GAIN_MILLI  (81909L * V_DIVIDER)    // 129744 = (V x1e4 per count) x1000
#define I_GAIN_MILLI  (8059L * CT_A_PER_V)   //  80590 = (A x1e4 per count) x1000

void processWaveformSamples(void){
    Read_ADC(&voltBuf[bufferIndex], &currBuf[bufferIndex]);   // Read ADC and store it in corresponding array
    bufferIndex++;                                                                  // Increment buffer array index

    if (bufferIndex >= SAMPLES_PER_CYCLE){
        bufferIndex = 0;                    // reset bufferIndex to 0 when it reaches 256
        bufferReady = 1;                    // set buffer ready flag so main while loop can execute other periodic functions

        voltAvgRaw = getWaveRawAvg(voltBuf);
        currAvgRaw = getWaveRawAvg(currBuf);
        
        for (uint16_t i = 0; i < SAMPLES_PER_CYCLE; i++){
            voltBufUnbiased[i] = (int32_t)voltBuf[i] - (int32_t)voltAvgRaw;      // Need int32_t casting for unbiased, negative numbers
            currBufUnbiased[i] = (int32_t)currBuf[i] - (int32_t)currAvgRaw;            
        }
    }
}

void getWaveAverages(uint32_t *voltAvgScaled, uint32_t *currAvgScaled){
    *voltAvgScaled = ADC_to_Voltage(voltAvgRaw);
            //ADC_to_Scaled_Val(voltAvgRaw, decimalPlaces);  // scale average voltage/current value to 
    *currAvgScaled = ADC_to_Scaled_Val(currAvgRaw, decimalPlaces);
}

uint16_t getWaveRawAvg(uint16_t waveArray[SAMPLES_PER_CYCLE]){
    uint32_t sum = 0;
    for (uint16_t i = 0; i < SAMPLES_PER_CYCLE; i++){
        sum += waveArray[i];
    }
    
    return (uint16_t) (sum / SAMPLES_PER_CYCLE);
}


#define RAW_AVG_SIZE 16


// 16-sample moving average of raw ADCs
uint16_t getStableRawVoltage(void){
    
    static uint16_t rawBuffer[RAW_AVG_SIZE] = {0};
    static uint32_t rawSum = 0;
    static uint8_t rawIndex = 0;
    static uint8_t rawCount = 0;

    uint16_t newRaw = ADCBUF1;

    // Remove oldest sample and add newest sample
    rawSum -= rawBuffer[rawIndex];
    rawBuffer[rawIndex] = newRaw;
    rawSum += newRaw;

    rawIndex++;
    if (rawIndex >= RAW_AVG_SIZE) {
        rawIndex = 0;
    }

    if (rawCount < RAW_AVG_SIZE) {
        rawCount++;
    }

    return (uint16_t)(rawSum / rawCount);
}

uint16_t getStableRawCurrent(void){
    
    static uint16_t rawBuffer[RAW_AVG_SIZE] = {0};
    static uint32_t rawSum = 0;
    static uint8_t rawIndex = 0;
    static uint8_t rawCount = 0;

    uint16_t newRaw = ADCBUF0;

    // Remove oldest sample and add newest sample
    rawSum -= rawBuffer[rawIndex];
    rawBuffer[rawIndex] = newRaw;
    rawSum += newRaw;

    rawIndex++;
    if (rawIndex >= RAW_AVG_SIZE) {
        rawIndex = 0;
    }

    if (rawCount < RAW_AVG_SIZE) {
        rawCount++;
    }

    return (uint16_t)(rawSum / rawCount);
}

// RMS value
uint32_t getWaveRMS(uint8_t v_c_channel){
    int16_t *waveArray = voltBufUnbiased; 
    if (v_c_channel){
        waveArray = currBufUnbiased;
    }

    uint32_t squaresSum = 0;
    uint16_t peak = 0;   // Max deviation variable
    int16_t temp = 0;   // Temporary placeholder variable so that actual array isn't affected
    
    for (uint16_t i = 0; i < SAMPLES_PER_CYCLE; i++){
        int32_t diff = waveArray[i];
        squaresSum += (uint32_t)(diff * diff); // Square & accumulate RMS values
        
        if (waveArray[i] < 0){      // Find max value of wave
            temp = -waveArray[i];
        } else {
            temp = waveArray[i];
        }                           // Rectify the unbiased waveform samples
        
        if (temp > peak){
            peak = temp;             // Assign value of temp to peak if temp is greater than max
        }
    }
    
    // Divide by 256 for mean square
    uint32_t meanOfSquares = squaresSum / SAMPLES_PER_CYCLE;
    
    // Find integer square root
    uint16_t rmsRaw = (uint16_t) isqrt(meanOfSquares);
    
    uint16_t scale = 1;
    for (uint8_t i = 0; i < decimalPlaces; i++) scale *= 10;
    uint16_t crestFactor = 0;
    if (rmsRaw != 0){
        crestFactor = (uint32_t)peak * scale / rmsRaw;
    }
    
    if (v_c_channel){
        currCrestFactor = crestFactor;
    } else {
        voltCrestFactor = crestFactor;
    }

    // Multiply by calibration gain 
    uint32_t gain = v_c_channel ? I_GAIN_MILLI : V_GAIN_MILLI;
    return ((uint32_t)rmsRaw * gain) / 1000UL;   // max 2048 x 129744 fits in uint32
}

uint32_t isqrt(uint32_t num) {
    uint32_t res = 0;
    uint32_t bit = 1UL << 30;   // highest power-of-4 <= max uint32_t

    while (bit > num) {
        bit >>= 2;
    }

    while (bit != 0) {
        if (num >= res + bit) {
            num -= res + bit;
            res = (res >> 1) + bit;
        } else {
            res >>= 1;
        }
        bit >>= 2;
    }
    return res;   // floor(sqrt(num))
}

// Apparent power (S = Vrms x Irms)
uint32_t getApparentPower(uint32_t vrms, uint32_t irms){
    uint32_t scale = 1;
    for (uint8_t i = 0; i < decimalPlaces; i++) scale *= 10;
    return (uint32_t)(((uint64_t)vrms * irms) / scale);         // remove scaling because vrms and irms inputs are already scaled
}

// Real power (sum(v[k] * i[k]))
int32_t getRealPower(void){
    int64_t sum = 0;
    for (uint16_t i = 0; i < SAMPLES_PER_CYCLE; i++){
        sum += (int32_t)voltBufUnbiased[i] * (int32_t)currBufUnbiased[i];
    }
    int64_t rawAvg = sum / SAMPLES_PER_CYCLE;   // mean(v_raw * i_raw), signed raw-count^2 units

    // Scale by voltage gain and current gain (assuming 4 dec places)
    int64_t scaledPower = (rawAvg * V_GAIN_MILLI * I_GAIN_MILLI) / 10000000000LL;  // 1e3 x 1e3 x 1e4

    return (int32_t)scaledPower;
}

int32_t getPowerFactor(int32_t P, int32_t S){
    if (S == 0) return 0;               // guard against divide-by-zero
    int32_t scale = 1;
    for (uint8_t i = 0; i < decimalPlaces; i++) scale *= 10;
    return ((int64_t)P * scale) / S;    // widen to 64-bit to avoid overflow during scaling
}

int32_t getReactivePower(int32_t P, int32_t S){
    int64_t diff = ((int64_t)S * (int64_t)S) - ((int64_t)P * (int64_t)P);
    if (diff <= 0) return 0; 
    return (int32_t)isqrt64((uint64_t)diff);
}

uint64_t isqrt64(uint64_t num) {
    uint64_t res = 0;
    uint64_t bit = 1ULL << 62;
    while (bit > num) bit >>= 2;
    while (bit != 0) {
        if (num >= res + bit) { num -= res + bit; res = (res >> 1) + bit; }
        else res >>= 1;
        bit >>= 2;
    }
    return res;
}

uint16_t getCrestFactor(uint8_t v_c_channel){
    if (v_c_channel){
        return currCrestFactor;
    } else {
        return voltCrestFactor;
    }
}
