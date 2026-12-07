# dspic33ck256mp505-3kw-bldc-driver v1.0.0
### Release Highlights
- Initial release of the motor control firmware for the 3kW BLDC Motor Driver board with the dsPIC33CK256MP505 DSC.
- Sensorless Field Oriented Control (FOC) of a BLDC (PMSM) hub motor using the PLL estimator of the Motor Control Application Framework (MCAF R9).
- Firmware generated with MCC Melody and motorBench® Development Suite v2.55.0; tested with MPLAB® X IDE v6.30, MPLAB® XC-DSC Compiler v3.21 and dsPIC33CK-MP_DFP v1.15.423.

### Features Added\Updated
- Sensorless FOC with velocity (speed) outer loop, classic open-loop startup and transition to closed-loop operation.
- Three-shunt phase current measurement using the on-chip operational amplifiers.
- 20 kHz PWM with 1 µs dead time.
- Hardware overcurrent protection on all three phases (CMP1, CMP2 and CMP3 combined in CLC1; CLC1 selected as the PWM fault source in the board file; 243 A trip). Overcurrent faults are reported reliably through MCAF, and the tripped phase is recorded in the `ocFault` diagnostic structure.
- Operation over an 18 V to 85 V DC input (48 V nominal); motor parameters tuned for the EV-Hub-1.5kW hub motor profile (84 RPM to 750 RPM).
- Motor start/stop and speed control through the X2C-Scope plug-in over UART at 115200 baud; optional speed reference from the potentiometer analog input.
