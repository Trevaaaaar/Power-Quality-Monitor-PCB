# Firmware Development

## Overview

The firmware for this project was developed incrementally on the dsPIC33CK64MC105 Curiosity Nano. Development began with basic microcontroller bring-up and progressed toward simultaneous voltage/current sampling, signal processing, calibration, power calculations, and UART output.

The firmware was tested alongside the analog front-end prototype so that each software feature could be validated using real voltage and current waveforms.

## Development Progression

| Stage | Development | Purpose and Result |
|---|---|---|
| 1 | Microcontroller configuration | Added dsPIC33CK configuration bits, oscillator initialization, and basic peripheral setup. |
| 2 | Timer and LED test | Used Timer1 to blink an LED every 0.5 seconds, confirming that the clock and timer configuration were operating correctly. |
| 3 | UART communication | Added UART initialization and transmission functions for debugging and displaying measured values. |
| 4 | Decimal-to-ASCII conversion | Added a helper function to convert numerical values into text for UART output. |
| 5 | Single-channel ADC test | Configured the shared-core ADC to read a single DC voltage input. |
| 6 | Dual-channel ADC sampling | Added simultaneous voltage and current ADC measurements using two ADC channels. |
| 7 | ADC optimization | Improved the ADC configuration and sampling process to support more reliable waveform acquisition. |
| 8 | Modular firmware structure | Separated peripheral and processing code into modules to improve organization and maintainability. |
| 9 | ADC averaging | Added averaging of groups of ADC samples to reduce the effect of noise and improve measurement stability. |
| 10 | ADC calibration | Added calibration functions to convert raw ADC readings into scaled voltage and current values. |
| 11 | Waveform processing | Updated the waveform-processing functions to store and process voltage and current samples. |
| 12 | RMS calculations | Implemented RMS voltage and current calculations from sampled AC waveforms. |
| 13 | Power measurements | Added calculations for real power, apparent power, and power factor using the voltage and current measurements. |
| 14 | Final ADC channel mapping | Updated the firmware to use the final ADC channels, changing the voltage/current inputs from AN12/AN13 to AN0/AN1. |
| 15 | UART measurement output | Updated the UART output to display processed voltage, current, and power measurements. |

## Firmware Processing Flow

The firmware follows this general measurement pipeline:

```text
Analog voltage/current signals
        ↓
ADC sampling
        ↓
Voltage and current sample buffers
        ↓
ADC averaging and calibration
        ↓
RMS voltage/current calculations
        ↓
Power calculations
        ↓
UART output
```

## Current Firmware Capabilities
The current firmware can:
- Sample voltage and current signals using the dsPIC33CK ADC.
- Store sets of voltage and current samples for processing.
- Average ADC samples to reduce measurement noise.
- Convert raw ADC readings into calibrated values.
- Calculate RMS voltage and current.
- Calculate real power, apparent power, and power factor.
- Transmit measurement results through UART.
- Operate using the final ADC channel assignments.

## Design Decisions
The firmware was developed together with the analog front end. Changes to the analog hardware required corresponding firmware updates, especially when the ADC input channels changed.

The firmware was also divided into separate modules instead of keeping all functionality in one source file. This made it easier to debug the ADC, UART, waveform-processing, calibration, and power-measurement functions independently.

## Validation
Firmware measurements were validated using the analog prototype, oscilloscope measurements, multimeter measurements, and different operating conditions of a household hairdryer.

Additional hardware validation results are documented in [testing-and-validation.md](testing-and-validation.md).

## Future Firmware Work
Potential future improvements include:
- Improving calibration accuracy.
- Expanding the measurement test set.
- Adding waveform measurements like frequency
- Improving UART formatting and data logging.
- Further optimizing ADC sampling and waveform processing.
