# Automotive Power Supply Monitoring & Fault Detection

Independent electrical engineering project by Cristian S. Tanase | December 2026

A low-voltage bench prototype demonstrating analog power supply design, embedded voltage monitoring, fault classification, controlled load switching and hardware validation. This is not an automotive-qualified module.

## Results

| Test | Result |
|---|---|
| P01 DC regulation | 5.05 V output from 9.61 V battery |
| P02 Voltage divider | 0.376 V unloaded; 0.370 V connected to ADC |
| P03 ADC calibration | 8.01 count offset; 0.041828 V/count rail coefficient |
| P04 Fault monitoring | 8 interruptions, 7 completed recoveries, 17 non-normal state transitions |
| P05 Load switching | 0.03 V ON / 5.05 V OFF collector; estimated 10.68 mA load |
| P06 Transients | Qualitative evidence of bulk capacitor suppression; quantitative result inconclusive |

[Evidence index](documentation/Evidence_Index.md) · [Engineering validation report (PDF)](documentation/Power_Supply_Validation_Report.pdf) · [Revision addendum (PDF)](documentation/Validation_Report_Addendum.pdf) · [Final schematic (PDF)](schematic/Automotive_Power_Supply_Monitor.pdf) · [ERC report](schematic/ERC_Report.rpt)

## Architecture

```mermaid
flowchart LR
 B[9 V battery] --> D[1N4001] --> R[7805CV] --> V[5 V rail]
 V --> S[27k / 2.2k divider + 10 nF] --> A[ESP8266 A0]
 A --> F[ADC calibration and fault classification]
 V --> L[470 ohm load] --> Q[2N3904] --> G[Common ground]
 E[ESP8266 D5 / GPIO14] --> X[1k base resistor] --> Q
```

The ESP8266 is powered separately through USB, with common ground. Input capacitors: 10 uF and 100 nF; output capacitors: 100 uF and 100 nF. The supplied schematic places the 10 kΩ pull-down on the GPIO side of the 1 kΩ resistor; confirm against the physical build. In that configuration estimated base current is 2.49 mA and forced gain is 4.29. The original report gives the alternative base-side calculation conditionally; see the revision addendum for the final schematic calculation.

## Design calculations

- Divider: V_sense = V_out × R2/(R1 + R2). Nominal 0.3805 V at 5.05 V; approximately 0.347–0.417 V with independent ±5% resistor tolerances.
- Measured resistances: 26.6 kΩ and 2.15 kΩ; predicted unloaded sense voltage 0.3777 V.
- ADC calibration: V_out = max(0, (ADC − 8.01) × 0.041828). Two-point calibration is not a linearity or absolute accuracy validation.
- Load current estimate: (5.05 − 0.03)/470 = 10.68 mA. Resistor dissipation approximately 53.6 mW.

## Firmware

Three standalone Arduino sketches are provided: ADC calibration, fault monitor and controlled load test. Select NodeMCU 1.0 (ESP-12E Module) in Arduino IDE with the ESP8266 board package. Serial baud rate: 115200. Open each sketch separately. The load test uses a 10-second switching interval. The original user-supplied sketches are preserved byte-for-byte; folder and file names were normalized for Arduino IDE. No compilation or hardware retest was performed for this package.

| State | Rail voltage |
|---|---|
| Power loss | Below 1.00 V |
| Undervoltage | 1.00 V to below 4.75 V |
| Normal | 4.75–5.25 V inclusive |
| Overvoltage | Above 5.25 V |

Fault count increments on transitions into a non-normal state, including transitions between distinct fault states. Thresholds are prototype choices, not vehicle specifications.

## Validation procedure

1. Verify regulator output and divider voltage using a multimeter before connecting A0.
2. Connect ESP8266 ground to circuit ground and power the board through USB. Calibrate with battery disconnected and connected; recalibrate for another board.
3. Run the fault monitor and interrupt battery power while leaving USB connected. Observe state transitions and recovery.
4. Run the load test; verify GPIO, base, emitter and collector voltages.
5. Use CH1 on collector (DC, 10X) and CH2 on regulator output (AC, 1X), common ground, 100 us/div and CH2 50 mV/div. Compare switching edges with and without the 100 uF capacitor, retaining 100 nF. Disconnect battery and USB before changing components.

Never connect the battery or 5 V rail directly to A0. This setup is intended only for the documented low-voltage bench source.

## Troubleshooting and limitations

A missing common ground and disconnected battery invalidated initial ADC troubleshooting readings. Corrected wiring restored the original board's response. A subsequent transistor wiring correction restored a grounded emitter and saturated collector. Scope interference and inconsistent automatic readings prevented reliable transient amplitude or settling-time measurements. The visible switching-correlated spikes without bulk capacitance are qualitative evidence only; pickup cannot be excluded.

Sustained undervoltage and overvoltage were not independently tested. The approximately 354 ms reporting interval cannot resolve fast transients. No hysteresis, debounce, automotive environmental testing, load dump or full worst-case system analysis was performed. The final schematic passed enabled ERC checks (0 errors, 0 warnings; 4 ignored checks). ERC is not physical validation.

## Repository contents

- `firmware/`: three standalone Arduino sketches.
- `documentation/`: original engineering validation report, revision addendum, and evidence index.
- `measurements/serial/`: original available ADC screenshots and fault log.
- `measurements/oscilloscope/`: seven original scope photographs, including all four final comparison captures.
- `schematic/`: final KiCad source, project settings, PDF and saved ERC report.

## Transient comparison photographs

| Load transition | 100 µF installed | 100 µF removed |
|---|---|---|
| ON | [P06A](measurements/oscilloscope/P06A_Load_ON_100uF.jpg) | [P06C](measurements/oscilloscope/P06C_Load_ON_NoBulkCap.jpg) |
| OFF | [P06B](measurements/oscilloscope/P06B_Load_OFF_100uF.jpg) | [P06D](measurements/oscilloscope/P06D_Load_OFF_NoBulkCap.jpg) |

Original grounded-probe diagnostic photograph and corrected P05 serial log are not included in the supplied archive. Their reported observations remain in the report, not independently verified here.

## Final schematic verification

ERC report records zero errors and zero warnings. Four checks were ignored: global label appears once, four connection points joined, SPICE model issue, and footprint filter mismatch. J1 maps pin 1 to A0, pin 2 to D5/GPIO14 and pin 3 to common GND; the board is separately USB powered. The final schematic uses matching local +5V labels for regulator and load. The original report predates ERC completion; the addendum supersedes its ERC status and clarifies the pull-down calculation.
