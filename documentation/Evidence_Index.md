# Validation evidence index

This index links the project claims to the archived source evidence. Measurements reported only in the engineering report are distinguished from retained raw records.

| Test | Recorded outcome | Supporting files | Evidence limitation |
|---|---|---|---|
| P01 — DC regulation | 9.61 V input; 5.05 V output | `Power_Supply_Validation_Report.pdf`; `../schematic/Automotive_Power_Supply_Monitor.pdf` | Reported bench measurement; no separate raw meter log retained. |
| P02 — divider | 0.376 V unloaded; 0.370 V at ADC | `Power_Supply_Validation_Report.pdf`; `../schematic/Automotive_Power_Supply_Monitor.kicad_sch` | Reported meter readings. |
| P03 — ADC calibration | Offset 8.01 counts; 0.041828 V/count | `../measurements/serial/ADC_Zero_Input.png`; `../measurements/serial/ADC_Regulated_Input.png`; `../firmware/Power_Supply_ADC_Calibration/Power_Supply_ADC_Calibration.ino` | Two-point calibration only. |
| P04 — interruption and recovery | 8 interruptions, 7 completed recoveries | `../measurements/serial/P04_Fault_Detection_Recovery.txt`; `../measurements/serial/P04A_Normal_Operation.png`; `../firmware/Power_Supply_Fault_Monitor/Power_Supply_Fault_Monitor.ino` | Sustained undervoltage/overvoltage not tested. |
| P05 — transistor load | Collector 0.03 V ON, 5.05 V OFF; estimated load current 10.68 mA | `Power_Supply_Validation_Report.pdf`; `Validation_Report_Addendum.pdf`; `../firmware/Power_Supply_Load_Test/Power_Supply_Load_Test.ino` | **Final corrected serial log was not retained.** Values are reported measurements, not independently corroborated by archived raw serial output. |
| P06 — bulk capacitor comparison | Qualitative switching transient differences | `../measurements/oscilloscope/P06A_Load_ON_100uF.jpg`, `P06B_Load_OFF_100uF.jpg`, `P06C_Load_ON_NoBulkCap.jpg`, `P06D_Load_OFF_NoBulkCap.jpg`; report | Scope interference prevents a reliable quantitative transient claim. |
| Schematic ERC | 0 errors, 0 warnings on enabled checks | `../schematic/ERC_Report.rpt`; `../schematic/Automotive_Power_Supply_Monitor.kicad_sch` | Four ERC categories ignored; ERC does not validate physical wiring. |

## Report revision note

`Power_Supply_Validation_Report.pdf` is the original report. `Validation_Report_Addendum.pdf` corrects the final schematic's pull-down/base-current interpretation and documents the later ERC status. Read them together. No historical measurement has been altered to fill missing evidence.

## Scope

This is a USB-powered ESP8266 and battery-powered **low-voltage bench prototype**, not an automotive-qualified or production-ready system. No sustained undervoltage/overvoltage testing, environmental qualification, or quantitative transient attenuation validation is claimed.
