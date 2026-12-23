# Power Quality Monitor PCB
![PCB Angled Shot](docs/images/pcb_soldering/5_PCB_angle_shot.jpg)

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

![System Architecture](<docs/images/PQM PCB System Architecture.jpg>)

The system uses an isolated AC-AC adapter for voltage sensing and an SCT-013-010 current transformer for current sensing. Both signals are conditioned by the analog front end before being sampled by the dsPIC ADC.

The analog signal-conditioning paths include:

- Input scaling
- 1.5 V DC biasing
- RC anti-alias filtering
- Op-amp buffering
- ADC input protection

## Signal Flow

![Signal Flow](<docs/images/PQMPCB Signal Flow Diagram.png>)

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

## Main Hardware

| Function | Component |
|---|---|
| Microcontroller | dsPIC33CK64MC105 Curiosity Nano |
| Voltage reference | MCP1501-30E/SN, 3.0 V precision reference |
| Op amp | MCP6022-I/SN dual rail-to-rail op amp |
| Voltage sensor | 77DA-12-09 isolated AC-AC adapter |
| Current sensor | SCT-013-010, 10 A / 1 V CT clamp |
| ADC protection | 1 kΩ series resistors and BAT85 Schottky diodes |
| PCB design software | KiCad |

## Analog Front End

### Voltage-Sensing Path
The isolated AC-AC adapter reduces the mains voltage to a low-voltage AC waveform. A resistor divider scales the adapter output by approximately 1/16. The signal is then biased around 1.5 V, filtered, buffered, and protected before entering the dsPIC ADC.

### Current-Sensing Path
The SCT-013-010 current transformer measures current flowing through one conductor of the load. Its output is passed through a current-scaling network, biased around 1.5 V, filtered, buffered, and protected before entering the dsPIC ADC.

### ADC Bias and Protection
The analog signals are biased around 1.5 V so that their AC waveforms remain within the ADC's 0–3.3 V input range. Each ADC input also includes a series resistor and Schottky clamp diodes to limit excessive input current and voltage.

## Firmware

The firmware is located in [](firmware/).

The firmware includes separate modules for:
- ADC configuration and sampling
- Timer-based sampling control
- Waveform buffering
- Calibration
- RMS calculations
- Power calculations
- UART communication
- Display and measurement output
The ADC conversions use a common software trigger for AN0 and AN1. Timer1 schedules sampling at 15,360 samples per second.

## Testing and Validation

Testing and validation results are documented in [testing_and_validation.md](docs/testing_and_validation.md).

The project was tested incrementally using a breadboard prototype, oscilloscope, multimeter, isolated AC-AC adapter, CT clamp, and completed PCB.

Testing included:
- Voltage-divider scaling
- 1.5 V bias generation
- RC filtering
- Op-amp voltage buffering
- ADC input protection
- ADC channel selection
- CT current-sensor operation
- Precision voltage-reference operation
- Final PCB waveform and UART testing

## Hardware and Design Files

- [KiCad schematic](hardware/PQM%20PCB%20KiCad.kicad_sch)
- [KiCad PCB layout](hardware/PQM%20PCB%20KiCad.kicad_pcb)
- [Fabrication files](hardware/outputs/fab/)
- [PCB assembly files](hardware/outputs/assembly/)
- [Bill of materials](docs/bom/)
- [Component datasheets](docs/datasheets/)

## Repository Structure

```text
hardware/
├── KiCad schematic and PCB layout
├── custom symbols and footprints
└── fabrication and assembly outputs

firmware/
└── dsPIC33CK firmware source files

docs/
├── bom/
├── datasheets/
├── images/
├── firmware_development.md
└── testing_and_validation.md
```

## Additional Design Documentation

The GitHub repository contains the finalized hardware, firmware, testing results,
and essential project documentation.

For additional design notes, research, design iterations, and development
history, see the project's [Notion documentation database](https://trevorcheng.notion.site/Power-Quality-Monitor-PCB-dsPIC33CK-Summer-2026-Project-366e40c695a18097bd14d3b15c753510?source=copy_link).

## Limitations

This project is an educational prototype and is not a certified power-quality analyzer, utility meter, or safety-rated mains instrument.

The current implementation focuses on voltage, current, and basic power measurements. It does not currently provide certified accuracy, advanced harmonic analysis, or full power-quality compliance testing.

## Safety

The voltage-sensing path uses an isolated AC-AC adapter, and the current-sensing path uses a current transformer. The PCB must not be connected directly to mains voltage.

Mains-related testing should only be performed with appropriate insulation, supervision, and electrical safety procedures.

## Project Status

The PCB has been fabricated, assembled, and functionally tested. The analog front end, ADC sampling, waveform processing, power calculations, and UART output are operational.

Potential future improvements include:
- Improved calibration accuracy
- Frequency measurement
- More extensive validation across different loads
- Data logging
- Improved UART formatting
- Harmonic or THD analysis
