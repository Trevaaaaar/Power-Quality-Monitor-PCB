# Power Quality Monitor PCB

An isolated, single-phase power-monitoring system built around a custom PCB and a Microchip dsPIC33CK64MC105 Curiosity Nano.

The system measures AC voltage and load current, samples both waveforms, and calculates RMS and power-related measurements. The project includes the analog front end, PCB design, embedded firmware, fabrication files, testing documentation, and validation results.

## Measurements

The current firmware calculates:

- RMS voltage
- RMS current
- Real power
- Apparent power
- Power factor
- Reactive power
- Voltage crest factor
- Current crest factor
- Raw ADC values

Measurement results are transmitted to a host PC through UART.

## System Architecture

![System Architecture](<docs/images/PQM PCB System Architecture.drawio.png>)

The system uses an isolated AC-AC adapter for voltage sensing and an SCT-013-010 current transformer for current sensing. Both signals are conditioned by the analog front end before being sampled by the dsPIC ADC.

The analog signal-conditioning paths include:

- Input scaling
- 1.5 V DC biasing
- RC anti-alias filtering
- Op-amp buffering
- ADC input protection

## Signal Flow

![Signal Flow](<docs/images/PQMPCB Signal Flow Diagram.pdf>)

The voltage and current signals are processed through separate analog front ends and then sampled by the microcontroller.

- Voltage input: `AN1 / RB2`
- Current input: `AN0 / RA0`
- ADC resolution: 12 bits
- ADC input range: 0–3.3 V
- Sampling rate: 15,360 samples per second
- Samples per 60 Hz cycle: 256

The digital processing sequence is:

```text
ADC sampling
    ↓
Voltage and current sample buffers
    ↓
DC-offset removal
    ↓
Calibration and scaling
    ↓
RMS calculations
    ↓
Power calculations
    ↓
UART output
```
