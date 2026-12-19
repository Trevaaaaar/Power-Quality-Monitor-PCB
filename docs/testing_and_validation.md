# Testing and Validation

Testing was performed incrementally to verify the voltage-sensing path, current-sensing path, ADC protection, and final PCB operation.

## Voltage-Sensing Path

The isolated AC-AC adapter initially measured approximately 16 Vpk at 60 Hz. A 150 kΩ/10 kΩ voltage divider reduced this to approximately 1.1 V, which was suitable for the dsPIC ADC input.

![AC adapter voltage divider input and output comparison](images/testing/2_voltage_divider_input_output.png)

<sub>*Figure 1 - Oscilloscope capture of AC-AC adapter voltage (green) and voltage divider output*</sub>

A 12 kΩ/10 kΩ divider generated an approximately 1.5 V DC bias. Initial testing showed that the AC waveform could still dip below 0 V, so the bias network was changed to two 10 kΩ resistors. The corrected waveform was centered near 1.5–1.6 V and remained within the 0–3.3 V ADC input range.

An RC filter was added to the voltage path. The filtered waveform closely matched the voltage-divider output while reducing visible aliasing and high-frequency noise. Additional 10 µF and 0.1 µF capacitors improved the stability of the bias reference.

![1.5V-biased waveform](images/testing/3_1-5V_biased_waveform.bmp)

<sub>*Figure 2 - Oscilloscope capture of dsPIC 1.5V voltage reference output (yellow) and voltage-path RC-filtered signal output (green) safely between 0-3.3V ADC input range*</sub>

## Op-Amp and ADC Protection

The MCP6022 voltage follower was tested by comparing its input and output waveforms. Both signals had nearly identical amplitude, frequency, and DC bias, confirming correct buffer operation.

![Voltage follower input and output comparison](images/testing/4_voltage_follower_input_output.bmp)

<sub>*Figure 3 - Oscilloscope capture of op amp input (green) and output (yellow). Both signals are centered at ~1.5V with a voltage swing of ~1V and have the same frequency*</sub>

A 1 kΩ series resistor and Schottky diodes were added between the op-amp output and the dsPIC ADC input. Oscilloscope measurements showed that the protected ADC signal closely followed the op-amp output and remained within approximately 0.5–2.5 V.

![Op amp output and ADC input waveforms with ADC protection](images/testing/5_op_amp_output_and_ADC_input_with_diode_protection.bmp)

<sub>*Figure 4 - Oscilloscope capture of op amp output (green) and RB0 input signal (yellow)*</sub>

## ADC Channel Selection

The original ADC channel produced noticeable noise because the associated pins were also used by the oscillator circuit. The voltage signal was moved from RB0 to RC3, and the current signal was assigned to RC2. The RC3 waveform exhibited significantly less noise than the RB0 waveform.

![ADC channel transition from RB0 to RC3](images/testing/6_ADC_channel_reselection.png)

<sub>*Figure 5 - The RC3 waveform contains noticeably less noise than the RB0 waveform*</sub>

## Current-Sensing Path

The 10 A/1 V CT clamp was tested with an approximately 0.49 A AC load. The expected output across a 1 kΩ resistor was approximately 49 mV RMS; the measured result was approximately 50 mV RMS.

![10A-1V clamp setup](images/testing/7_10A-1V_clamp_setup.jpeg)

<sub>*Figure 6 - Test breadboard circuit with 19 330-ohm resistors in parallel (~17-ohm equivalently) between the power (red) and ground (blue) rail lines. Yellow wires carry the AC signal from the 10811 jack to the parallel resistors, and the 10A/1V CT clamp encloses the signal wire. Oscilloscope probes measure the original 9VAC input and the CT output voltage across the 1k resistor. Expected output is 9VAC/17-ohm = 0.5mA → 0.05V*</sub>

![10A-1V clamp input and output waveforms](images/testing/8_10A-1V_clamp_circuit_input_output.bmp)

<sub>*Figure 7 - Oscilloscope capture of CT output voltage (yellow) and original AC adapter voltage (green). RMS value of output voltage is ~50mV which was the expected value*</sub>

The 100 A/50 mA CT clamp was tested with a hairdryer. A 15 Ω burden resistor produced approximately 80 mV, while a 100 Ω burden resistor produced approximately 0.5 V. This scaling agreed with the expected relationship between burden resistance and output voltage.

## Precision Voltage Reference

The MCP1501-30E/SN produced approximately 3.0 V at its output. It was then used as the reference for the ADC bias network instead of relying on the dsPIC board’s 3.3 V supply. The resulting ADC waveform remained centered near 1.5 V.

## Initial PCB Functional Test

The assembled PCB successfully produced UART measurements with voltage and current inputs connected.

- With no signal input, the voltage and current averages were approximately 1.5 V, confirming operation of the bias network.
- With voltage input connected, the firmware detected an AC waveform.
- With the hairdryer operating at medium heat, the measured current RMS was approximately 0.16 A.
- Increasing the hairdryer setting produced a larger current measurement.
- The CT clamp orientation was reversed so that real power and power factor had the correct positive polarity.

![PCB and UART tests](images/testing/9_final_PCB_and_UART_input_output_tests.png)

<sub>*Figure 8 - UART outputs for various voltage and current inputs to PCB*</sub>
