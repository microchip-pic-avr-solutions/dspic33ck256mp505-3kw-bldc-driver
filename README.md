<picture>
    <source media="(prefers-color-scheme: dark)" srcset="images/microchip_logo_white_red.png">
    <source media="(prefers-color-scheme: light)" srcset="images/microchip_logo_black_red.png">
    <img alt="Microchip Logo." src="images/microchip_logo_black_red.png">
</picture>

## Sensorless FOC using PLL Estimator for a BLDC Hub Motor: 3kW BLDC Motor Driver

## 1. INTRODUCTION
This document describes the setup requirements for driving a three-phase BLDC (PMSM) hub motor with the [3kW BLDC Motor Driver](https://www.microchip.com/en-us/tools-resources/reference-designs/3kw-compact-bldc-motor-reference-design) reference design. The board is controlled by a **dsPIC33CK256MP505** Digital Signal Controller (DSC) and drives the motor through a three-phase MOSFET inverter rated for an **18 V to 85 V** DC input.

The firmware implements sensorless Field Oriented Control (FOC) using the **PLL estimator** of the Motor Control Application Framework (MCAF) to estimate rotor position and speed from the measured phase currents and applied voltages. Phase currents are sensed by three shunt resistors amplified by the on-chip operational amplifiers of the dsPIC33CK256MP505, and hardware overcurrent protection on all three phases is provided by the on-chip comparators, which shut down the PWM outputs (see Section [5.4](#54-hardware-overcurrent-protection)). The motor is started and its speed is commanded through the **X2C-Scope** plug-in of MPLAB X IDE over a UART link.

The firmware was generated with **motorBench® Development Suite** and **MPLAB® Code Configurator (MCC) Melody**. For details about MCAF, the PLL estimator and the generated parameters, refer to the motorBench® Development Suite documentation and to the project report generated at `mcc_generated_files/motorBench/aux-files/report.html`.

Enhance your embedded applications with Microchip's high-performance [dsPIC® Digital Signal Controllers (DSCs)](https://www.microchip.com/en-us/products/microcontrollers-and-microprocessors/dspic-dscs). Visit our [Motor Control and Drive page](https://www.microchip.com/en-us/solutions/technologies/motor-control-and-drive) to stay updated on the latest motor control solutions from Microchip.
</br>

## 2. SUGGESTED DEMONSTRATION REQUIREMENTS

### 2.1 Motor Control Application Firmware Required for the Demonstration
To clone or download this application firmware on GitHub,
- Navigate to the [main page of this repository](https://github.com/microchip-pic-avr-examples/dspic33ck256mp505-3kw-bldc-driver) and
- On the tab **<> Code**, above the list of files in the right-hand corner, click Code, then from the menu, click **Download ZIP** or copy the repository URL to **clone.**
> **Note:** </br>
>In this document, hereinafter this firmware package is referred as **firmware.** The firmware was generated with MCC Melody and motorBench® Development Suite (MCAF R9). The project contains a single build configuration, **default**.

The repository also contains the board description file **`3kW_BLDC_driver.yaml`**. Engineers who prefer to create their own motorBench® project instead of using the firmware can import this file into motorBench® Development Suite to set up the board's hardware configuration (see Section [5.5](#55-using-the-board-file-3kw_bldc_driveryaml-in-a-new-project)).

### 2.2 Software Tools Used for Testing the firmware
- MPLAB® X IDE **v6.30**
- Device Family Pack (DFP): **dsPIC33CK-MP_DFP v1.15.423**
- MPLAB® XC-DSC Compiler **v3.21**
- MPLAB® Code Configurator (MCC) **v5.7.0** (MCC Core v5.9.0, Melody library v2.10.1)
- motorBench® Development Suite **v2.55.0**
- MPLAB® X IDE Plugin: **X2C-Scope**
- MPLAB® PICkit™ 4 In-Circuit Debugger
> **Note:** </br>
>The software used for testing the firmware prior to release is listed above. It is recommended to use these or later versions of the tool for building the firmware. All previous versions of Device Family Packs (DFP) and Tool Packs can be downloaded from [Microchip Packs Repository.](https://packs.download.microchip.com/)

### 2.3 Hardware Tools Required for the Demonstration
- 3kW BLDC Motor Driver board
- MPLAB® PICkit™ 4 [(PG164140)](https://www.microchip.com/en-us/development-tool/pg164140) or PICkit™ 5 [(PG164150)](https://www.microchip.com/en-us/development-tool/pg164150)
- 3.3 V logic level USB-to-UART converter, such as the MCP2221A Breakout Module [(ADM00559)](https://www.microchip.com/en-us/development-tool/adm00559), for X2C-Scope communication
- Three-phase BLDC (PMSM) hub motor. The firmware is tuned for the motor profile **EV-Hub-1.5kW** with the following parameters:

    | Parameter | Value |
    |---|---|
    | Number of poles | 60 (30 pole pairs) |
    | Phase resistance | 0.11 Ω |
    | Phase inductance (Ld = Lq) | 205 µH |
    | Back-EMF constant (Ke) | 0.417 V/(rad/s) |
    | Rated current (continuous / peak) | 50 A / 65 A |
    | Nominal / maximum speed | 600 RPM / 750 RPM |

- DC power supply or battery, **18 V to 85 V** (48 V nominal), capable of supplying the current required by the motor, with an XT60 connector
> **Note:** </br>
> The programmer/debugger and communication interface boards for the demonstration are available at [microchip DIRECT](https://www.microchipdirect.com/)
</br>

## 3. HARDWARE SETUP
This section describes the hardware setup required for the demonstration.
> **Note:** </br>
>In this document, hereinafter the 3kW BLDC Motor Driver board is referred as **board**.

1. Connect the PICkit™ 4 or PICkit™ 5 programmer/debugger to the **PICkit™** programming header of the board. Align pin 1 of the programmer (marked by the arrow) with the arrow on the board silkscreen.
     <p align="left"><img src="images/programmer.png" width="500"></p>

2. Connect the USB-to-UART converter to the **UART** header of the board: converter TX to board **RX**, converter RX to board **TX**, and converter GND to board **GND**. Connect the converter to the host PC through a USB cable. The UART interface uses 3.3 V logic levels.
     <p align="left"><img src="images/uart.png" width="500"></p>

3. Connect the DC power supply to the **XT60** input connector of the board, observing the polarity marked on the board (**+** and **–**). The input voltage range is **+18 V to +85 V**. Do not turn on the power supply yet.
     <p align="left"><img src="images/power_supply.png" width="500"></p>

4. Connect the three phase wires of the motor to the phase terminals **A**, **B** and **C** of the board.
     <p align="left"><img src="images/motor.png" width="500"></p>

> **Note:** </br>
> The board carries high currents. Use wires and connectors rated for the motor current, tighten the phase terminals securely, and ensure the motor is mechanically secured before running it.
</br>

## 4. SOFTWARE SETUP AND RUN
### 4.1 Setup: MPLAB X IDE and MPLAB XC-DSC Compiler
Install **MPLAB X IDE** and **MPLAB XC-DSC Compiler** before using the firmware for the demonstration. Use the following links for the installation steps:
- [MPLAB® X IDE installation](https://developerhelp.microchip.com/xwiki/bin/view/software-tools/ides/x/install-guide/)
- [MPLAB® XC-DSC Compiler installation](https://developerhelp.microchip.com/xwiki/bin/view/software-tools/xc-dsc/install/)

> **Note:** </br>
>If the PICkit™ programmer/debugger is not detected by MPLAB X IDE, use the **MPLAB Driver Switcher** utility installed with MPLAB X IDE to select the appropriate driver for the tool.

### 4.2 Setup: X2C-SCOPE
X2C-Scope is an MPLAB X IDE plug-in that allows developers to interact with an application while it runs. X2C-Scope enables the user to read, write, and plot global variables (for motor control) in real time. It communicates with the target using the UART. To use X2C-Scope, the plug-in must be installed. To set up and use X2C-Scope, refer to the instructions provided on the [web page](https://x2cscope.github.io/docs/MPLABX_Plugin.html).

## 5.  BASIC DEMONSTRATION
### 5.1 Firmware Description
The firmware is developed for the dsPIC33CK256MP505 DSC and is generated with MCC Melody and motorBench® Development Suite. It runs the Motor Control Application Framework (MCAF R9) and implements sensorless FOC with a velocity (speed) outer loop.

Key characteristics of the firmware:
- **Estimator:** PLL estimator (the ATPLL estimator module is also included in the build).
- **Startup:** classic open-loop forced-commutation startup, followed by transition to closed-loop sensorless operation.
- **Current measurement:** three-shunt (triple-channel) measurement using the on-chip operational amplifiers OPA1, OPA2 and OPA3.
- **PWM:** 20 kHz switching frequency with 1 µs dead time. The current loop runs at the PWM rate (50 µs) and the velocity loop runs every 1 ms.
- **Protection:** per-phase hardware overcurrent protection through comparators CMP1 (phase A), CMP3 (phase B) and CMP2 (phase C), combined in CLC1 to shut down all PWM outputs (see Section [5.4](#54-hardware-overcurrent-protection)); DC link undervoltage/overvoltage detection.
- **Speed range:** 84 RPM to 750 RPM (mechanical), 600 RPM nominal.
- **Diagnostics:** X2C-Scope over UART1 (TX: RC8, RX: RC9) at **115200 baud**.
- **Speed reference:** when `app.hardwareUiEnabled` is `1` (default), the velocity reference is taken from the potentiometer analog input (AN17). When it is set to `0`, the velocity reference can be written directly through X2C-Scope.

> **Note:**</br>
> The project may not build correctly in Windows OS if the Maximum path length of any source file in the project is more than 260 characters. In case the absolute path exceeds or nears the maximum length, do any (or both) of the following:
> - Shorten the directory name containing the firmware used in this demonstration. If you renamed the directory, consider the new name while reading instructions provided in the upcoming sections of the document.
> - Place the firmware in a location such that the total path length of each file included in the projects does not exceed the Maximum Path length specified. </br>
> Refer to MPLAB X IDE help topic **"Path, File, and Folder Name Restrictions"** for details.

### 5.2 Firmware Setup
Follow the below instructions, step by step, to set up and run the motor control demo application:

1. Start **MPLAB X IDE** and open the project **dspic33ck_3kw_bldc_driver.X (File > Open Project)** with device selection **dsPIC33CK256MP505.**
    <p align="left">
       <img  src="images/idedeviceselection.png" width="700"></p>

2. Set the project **dspic33ck_3kw_bldc_driver.X** as the main project by right-clicking on the project name and selecting **Set as Main Project** as shown. The project **dspic33ck_3kw_bldc_driver.X** will then appear in **bold.**
    <p align="left">
     <img  src="images/ideprojectsetup.png" width="350"></p>

3. Ensure the build configuration **default** is selected in the toolbar.

4. Right-click on the project **dspic33ck_3kw_bldc_driver.X** and select **Properties** to open its **Project Properties** dialog. In the **Conf: [default]** category window:
    - Ensure the selected **Device** is **dsPIC33CK256MP505.**
    - Select the **Connected Hardware Tool** to be used for programming and debugging.
    - Select the specific Device Family Pack (DFP) from the available list of **Packs.** In this case, **dsPIC33CK-MP_DFP 1.15.423** is selected.
    - Select the specific **Compiler Toolchain** from the available list of **XC-DSC** compilers. In this case, **XC-DSC (v3.21)** is selected.
    - After selecting Hardware Tool and Compiler Toolchain, Device Pack, click the button **Apply**
    <p align="left">
     <img  src="images/configParam.png" width="700"></p>

5. To enable X2C-Scope to read the variable symbols, ensure that **"Load symbols when programming or building for production"** is checked in the **Loading** category of the Project Properties window, then click **OK**.
    <p align="left">
      <img  src="images/loadvariables.png" width="600""></p>

    Go to **Tools > Options**,
    <p align="left">
      <img  src="images/tools_options.png" width="650"></p>

    Open the **Embedded > Generic Settings** tab and ensure that the **ELF debugger memory model** is set to **Pre-processed (Legacy).**

6. Turn **ON** the DC power supply connected to the board.

7. Build the project **dspic33ck_3kw_bldc_driver.X** and program the device by clicking **Make and Program Device Main project** as shown.
    <p align="left">
      <img  src="images/deviceprogramming.png" width="600"></p>

8. If the device is successfully programmed, **Programming complete** message will be displayed in the output window. The motor remains stopped until a start request is issued through X2C-Scope (see Section 5.3).

>**Note:**</br>
>The motor speed limits are set by the motorBench® configuration (84 RPM to 750 RPM). Do not operate the motor beyond the manufacturer's specified voltage, current and speed ratings. Running at higher speeds or currents may require re-tuning the firmware with motorBench® Development Suite.

### 5.3  Data Visualization and Motor Operation through X2C-Scope Plug-in of MPLAB X

X2C-Scope is a third-party plug-in in MPLAB X, which helps in real-time diagnostics. The application firmware comes with the initialization required to interface the controller with the host PC to enable data visualization through the X2C-Scope plug-in. Ensure the X2C-Scope plug-in is installed. For more information on how to set up a plug-in, refer to either the [Microchip Developer Help page](https://microchipdeveloper.com/mplabx:tools-plugins-available) or the [web page.](https://x2cscope.github.io/docs/MPLABX_Plugin.html)

1. To establish serial communication with the host PC, connect the USB-to-UART converter to the UART header of the board (Section 3, Step 2) and to the host PC.

2. Ensure the application is configured and running as described under Section [5.2 Firmware Setup](#52-firmware-setup) by following steps 1 through 8.

3. Open the **X2C-Scope** window by selecting **Tools>Embedded>X2CScope.**

4. **In the X2C-Scope Configuration** window, open the **Connection Setup** tab and click **Select Project**. This opens the drop-down menu **Select Project** with a list of opened projects. Select the specific project **dspic33ck_3kw_bldc_driver** from the list of projects and click **OK.**
    <p align="left">
    <img  src="images/x2cprojectselection.png" width="350"></p>

5. To configure and establish the serial communication for **X2C-Scope**, open the **X2CScope Configuration** window, click on the **Connection Setup** tab and:
     - Set **Baudrate** as **115200**, which is configured in the firmware.
     - Click on the **Refresh** button to refresh and update the list of the available Serial COM ports connected to the host PC.
     - Select the specific **Serial port** detected when the USB-to-UART converter is interfaced with the host PC.
    <p align="left">
    <img  src="images/x2cconnectionsetup.png" width="350"></p>

6. Once the **Serial port** is detected, click on **Disconnected** and turn to **Connected**, to establish serial communication between the host PC and the board.
    <p align="left">
    <img  src="images/x2cconnectionbutton.png" width="350"></p>

7. Open the **Project Setup** tab in the **X2CScope Configuration** window and,
     - Set **Scope Sampletime** as the interval at which **X2CScope_Update()** is called. In this application, it is every **50 µs.**
     - Then, click **Set Values** to save the configuration.
    <p align="left">
      <img  src="images/x2cprojectsetup.png" width="350"></p>

8. Click on **Open Watch View** (in the **Data Views** tab of the **X2CScope Configuration** Window). This opens **X2CScope Watch** window.
     <p align="left">
      <img  src="images/x2cwatch.png" width="350"></p>

9. In the **X2CScope Watch** window, click on each variable cell to select the global variables from the list of available variables, and click the **+** button to add them. To remove a variable from the watch view, select it and click the **-** button. The following variables are used to operate the motor:

    | Variable | Description |
    |---|---|
    | `app.hardwareUiEnabled` | `1` (default): velocity reference from the potentiometer input (AN17). `0`: velocity reference written through X2C-Scope. |
    | `motor.apiData.runMotorRequest` | Write `1` to start the motor. The firmware clears it once the request is accepted. |
    | `motor.apiData.stopMotorRequest` | Write `1` to stop the motor. The firmware clears it once the request is accepted. |
    | `motor.apiData.velocityReference` | Velocity reference in internal units (32768 counts = 900 RPM mechanical; valid range 3058 to 27307 counts, that is 84 RPM to 750 RPM). |
    | `motor.apiData.motorStatus` | Motor state: 1 = stopped, 2 = starting, 3 = running, 4 = stopping, 5 = fault, 6 = diagnostic state. |
    | `motor.apiData.faultFlags` | Active MCAF faults: 0x01 = overcurrent, 0x02 = undervoltage, 0x04 = overvoltage, 0x08 = overtemperature, 0x8000 = other motor drive fault. |
    | `ocFault` | Hardware overcurrent fault record: tripped phase, PWM generators shut down, trip count (see Section [5.4.6](#546-overcurrent-fault-capture-and-display)). |

    <p align="left">
      <img  src="images/x2cwatchvariable.png" width="600"></p>

    To run the motor from X2C-Scope:
     - Set `app.hardwareUiEnabled` to `0`.
     - Set `motor.apiData.velocityReference` to the desired speed (for example, 3081 counts ≈ 85 RPM).
     - Set `motor.apiData.runMotorRequest` to `1` to start the motor. Change `motor.apiData.velocityReference` to vary the speed.
     - Set `motor.apiData.stopMotorRequest` to `1` to stop the motor.

    > **Note:** </br>
    > The push-button inputs of the MCAF sample application are not assigned to pins in this firmware, so a fault (`motor.apiData.motorStatus` = 5) cannot be cleared from the board. Remove the cause of the fault and reset the device (for example, by cycling the power supply) before running the motor again.

10. Click on **Open Scope View** (in the **Data Views** tab of the **X2CScope Configuration** Window); this opens **Scope Window.**
     <p align="left">
      <img  src="images/x2cscopeview.png" width="350"></p>

11. In the **Scope Window**, select the variables to be watched. To do this, click on the **Source** against each channel, and a window **Select Variables** opens on the screen. From the available list, the required variable can be chosen. Ensure the checkboxes **Enable** and **Visible** are checked for the variables to be plotted. For example, `motor.omegaElectrical` (estimated electrical speed), `app.motorVelocityCommand`, `motor.idq.q` (measured q-axis current) and `motor.idqCmd.q` (q-axis current command) can be plotted. To view data plots continuously, uncheck **Single-shot.** When **Single-shot** is checked, it captures the data once and stops. The **Sample time factor** value multiplied by **Sample time** decides the time difference between any two consecutive data points on the plot.
    <p align="left">
    <img  src="images/x2cdataselection.png" width="800"></p>

12. Click on **SAMPLE**, then the X2C-Scope window plots the selected variables in real time, which is updated automatically.
     <p align="left">
      <img  src="images/x2csample.png" width="850"></p>

13. Click on **ABORT** to stop.
     <p align="left">
      <img  src="images/x2cabort.png" width="850"></p>

### 5.4 Hardware Overcurrent Protection
The board has no DC bus current sensing, so overcurrent is detected on each phase current. motorBench® Development Suite provides hardware overcurrent protection on phase A only because DC bus current sensing is not present, through comparator CMP1. The firmware is added with the same protection to phases B and C with comparators CMP3 and CMP2. The outputs of the three comparators are combined in the Configurable Logic Cell CLC1, and the CLC1 output is the fault source of all three PWM generators. An overcurrent on any phase therefore shuts down all six PWM outputs in hardware, within nanoseconds and without CPU intervention. The firmware reports the fault through MCAF (fault state, `ERR_HW_OVERCURRENT`) and also records which phase tripped in a diagnostic structure, `ocFault`.

> **Note:** </br>
> All three inverter legs are switched off on any phase overcurrent. Switching off only the leg of the faulty phase does not stop the fault current, because the remaining legs keep driving current through the motor windings.

| Phase | Comparator | Comparator input | PWM generator |
|---|---|---|---|
| A | CMP1 | CMP1A | PG1 (PWM1H/PWM1L) |
| B | CMP3 | CMP3B | PG2 (PWM2H/PWM2L) |
| C | CMP2 | CMP2D | PG3 (PWM3H/PWM3L) |

The fault signal path is:

**Phase current amplifier output → CMP1 / CMP2 / CMP3 → CLC1 (CMP1 OR CMP2 OR CMP3) → Fault PCI of PG1, PG2 and PG3 → PWM outputs forced low (latched)**

#### 5.4.1 Comparator Configuration (MCC)
CMP2 and CMP3 are configured in MCC with the same settings as CMP1:

| Setting | CMP1 (phase A) | CMP2 (phase C) | CMP3 (phase B) |
|---|---|---|---|
| Input (INSEL) | CMP1A | CMP2D | CMP3B |
| Polarity | Non-inverted | Non-inverted | Non-inverted |
| Hysteresis | None | None | None |
| DAC | Enabled, output pin disabled | Enabled, output pin disabled | Enabled, output pin disabled |
| Interrupt | Disabled | Disabled | Disabled |
| Slope compensation | Disabled | Disabled | Disabled |

The comparator output goes high when the phase current signal rises above the DAC reference. The DAC reference (the trip threshold) is set at runtime by the firmware, as described in Section [5.4.4](#544-overcurrent-trip-threshold).

#### 5.4.2 Combining the Comparators in CLC1 (MCC)
The CLC module has no 4-input OR mode, so CLC1 is configured in **OR-XOR** mode with only Gate 1 in use:

`CLC1 output = (Gate1 + Gate2) XOR (Gate3 + Gate4) = (CMP1 + CMP2 + CMP3) XOR 0 = CMP1 + CMP2 + CMP3`

| Setting | Value |
|---|---|
| Logic Cell Mode | OR-XOR |
| Data input 1 | CLCINA input pin (not used) |
| Data input 2 | CMP1 output |
| Data input 3 | CMP2 output |
| Data input 4 | CMP3 output |
| Gate 1 | True (non-inverted) connections of data inputs 2, 3 and 4 |
| Gates 2, 3 and 4 | No inputs connected (logic 0) |
| Gate and output polarity | Non-inverted |
| Interrupts | Disabled |

<p align="left"><img src="images/clc.png" width="800"></p>

#### 5.4.3 PWM Fault Source
The PWM generators are configured by motorBench®, and the generated `PWM_Initialize()` uses Comparator 1 as the Fault PCI source of PG1, PG2 and PG3. The firmware overrides the source to CLC1 in `main.c`, after `SYSTEM_Initialize()` and before `MCAF_MainInit()` turns the PWM on. Making the change in `main.c` keeps it when the MCC code is regenerated. Only the PCI Source Selection bits (`PSS<4:0>` = `11111`, CLC1) are changed. The other Fault PCI settings generated by MCC are kept: latched acceptance, manual terminate and fault output data `FLTDAT` = 0 (PWMxH and PWMxL driven low).

```c
#define PWM_PCI_SOURCE_CLC1      0x1FU    /* PSS<4:0> = 11111 = CLC1 */

/* Phase-current hardware overcurrent threshold (CMP1 = A, CMP3 = B, CMP2 = C) */
#define OC_CURRENT_FULLSCALE_A   270.0
#define OC_ZERO_CURRENT_COUNTS   2048.0
#define OC_TRIP_CURRENT_A        100.0    /* 2x motor continuous current (50 A) */
#define OC_DAC_COUNTS  ((uint16_t)(OC_ZERO_CURRENT_COUNTS + \
                        (OC_TRIP_CURRENT_A * 2048.0 / OC_CURRENT_FULLSCALE_A) + 0.5))  /* = 2807 */

static void PWM_OvercurrentFaultSourceInit(void)
{
    /* Same trip level on all three phase comparators */
    DAC1DATHbits.DACDATH = OC_DAC_COUNTS;   /* Phase A */
    DAC2DATHbits.DACDATH = OC_DAC_COUNTS;   /* Phase C */
    DAC3DATHbits.DACDATH = OC_DAC_COUNTS;   /* Phase B */

    /* Any phase overcurrent (CLC1 = CMP1 | CMP2 | CMP3) faults all generators */
    PG1FPCILbits.PSS = PWM_PCI_SOURCE_CLC1;
    PG2FPCILbits.PSS = PWM_PCI_SOURCE_CLC1;
    PG3FPCILbits.PSS = PWM_PCI_SOURCE_CLC1;

    /* Fault capture setup (comparator flags, CLC1 interrupt): see Section 5.4.6 */
}

int main(void)
{
    SYSTEM_Initialize();
    PWM_OvercurrentFaultSourceInit();
    MCAF_MainInit();
    ...
}
```

#### 5.4.4 Overcurrent Trip Threshold
The phase current signal is centered at 1.65 V (half of the 3.3 V supply) at zero current. The board's current fullscale is 270 A, which moves the signal by 1.65 V. One DAC count (3.3 V / 4096) therefore corresponds to 270 A / 2048 ≈ 0.132 A. The DAC reference is calculated as:

`DACDATH = 2048 + I_trip × 2048 / 270`

The DAC output is limited to 5% to 95% of the 3.3 V supply (205 to 3890 counts), so the highest current that can be detected is about **243 A**.

| Trip current | DACDATH | DAC voltage | Comment |
|---|---|---|---|
| 65 A (motor peak) | 2541 | 2.05 V | Too close to normal operation; nuisance trips likely |
| 80 A | 2655 | 2.14 V | Tighter motor protection |
| **100 A (default)** | **2807** | **2.26 V** | 2 × continuous / about 1.5 × peak motor current |
| 243 A | 3890 | 3.13 V | Maximum allowed by the DAC; protects the board only |

The default trip current is **100 A**. It is above the motor ratings (50 A continuous, 65 A peak) and the motorBench® software current limits, with margin for current overshoot and switching noise, because the comparators have no filtering or leading-edge blanking. The hardware overcurrent protection is a backstop for short circuits and loss of control. Normal current limiting is done by the firmware. To change the threshold, edit `OC_TRIP_CURRENT_A` in `main.c`.

#### 5.4.5 Fault Detection and Recovery
1. **Shutdown (hardware):** when a phase current exceeds the threshold, CLC1's output goes high. PG1, PG2 and PG3 latch the fault and drive all PWM outputs low.
2. **Detection (firmware):** in the control ISR, `MCAF_FaultDetect()` reads the PWM fault status through `HAL_PWM_FaultStatus_Get()`, which reads the PG1 fault event flag (`PG1STATbits.FLTEVT`) and the PG1 fault active flag (`PG1STATbits.FLTACT`). All three generators share the CLC1 fault source, so a fault on any phase sets these flags. The motor state machine enters the fault state (`motor.apiData.motorStatus` = 5) and reports the error code `ERR_HW_OVERCURRENT`. It also sets the overcurrent bit in `motor.apiData.faultFlags` (0x01). In parallel, the CLC1 interrupt records which phase tripped (see Section [5.4.6](#546-overcurrent-fault-capture-and-display)).
3. **Recovery:** the PWM fault latch is cleared by the motorBench® state machine when the motor returns to the stopped state (`HAL_PWM_FaultClearBegin()` and `HAL_PWM_FaultStatus_Clear()` act on all three generators). If a comparator output is still high, the fault latch stays set, so the PWM outputs stay off while the overcurrent condition remains. Because the detection also checks `FLTACT`, MCAF returns to the fault state and reports `ERR_HW_OVERCURRENT` again, instead of reporting the motor as running. As noted in Section [5.3](#53--data-visualization-and-motor-operation-through-x2c-scope-plug-in-of-mplab-x), remove the cause of the fault and reset the device before running the motor again.

> **Important:** the motorBench® generated `HAL_PWM_FaultStatus_Get()` (in `mcc_generated_files/motorBench/hal/hardware_access_functions.h`) checks only `FLTEVT`, which is set on a rising edge of the PWM fault input. If the overcurrent is still present when the state machine clears the fault latch, the latch stays set and no new edge occurs. The state machine then clears `FLTEVT`, and the PWM outputs stay off (`FLTACT` = 1) while MCAF reports the motor as running (`motor.apiData.motorStatus` = 3) with no fault flags. The function in this firmware also checks `FLTACT`. **Re-apply this change after regenerating the code in motorBench®.**

> **Note:** </br>
> - Each comparator detects current in one direction only: the signal rising above the threshold. The three phase currents add up to zero, so a fault current of magnitude I flowing in the opposite direction on one phase produces at least I/2 in the detected direction on another phase. In the worst case, opposite-direction faults trip at up to twice the set threshold.
> - The 1.65 V zero-current level is nominal. Amplifier offsets shift the actual trip current by about 0.16 A per millivolt of offset (a 20 mV offset shifts the trip by about 3 A). For an accurate threshold, read the raw ADC value of each phase at zero current with X2C-Scope and use it instead of 2048.
> - To verify the protection, temporarily set `OC_TRIP_CURRENT_A` to a low value (for example, 20 A), run the motor at low current, and check that all six gate signals switch off and the fault is reported. Restore the default threshold afterwards.

#### 5.4.6 Overcurrent Fault Capture and Display
MCAF reports a hardware overcurrent as a single fault flag. It does not report which phase tripped. To show this, `main.c` adds a fault record, `ocFault`, which is filled in at the moment of the trip. This diagnostic code does not take part in the shutdown, which stays entirely in hardware.

- **Comparator flags:** the comparator interrupt mode is set to rising edge (`DACxCONLbits.IRQM` = `01`). Each comparator then latches its interrupt flag (`IFS4bits.CMPxIF`) when it trips, and the flag stays set after the current falls back below the threshold. The comparator interrupts themselves are not enabled.
- **CLC1 interrupt:** the CLC1 positive-edge interrupt is enabled (`CLC1CONLbits.INTP` = 1) at priority 7, above the MCAF control ISR (priority 6). The `_CLC1PInterrupt()` handler reads the `CMPxIF` flags and the PWM fault status (`PGxSTATbits.FLTACT`), stores them in `ocFault` and clears the flags.
- **Main loop:** `OC_FaultStatusUpdate()` copies the MCAF fault status (`MCAPI_FaultStatusGet()`, `MCAPI_OperatingStatusGet()` and the MCAF error code) into `ocFault`. This puts the hardware record and the MCAF report side by side.

Add `ocFault` to the X2C-Scope Watch window (or the MPLAB X Watch window) to read the record:

| Field | Description | Expected after a trip |
|---|---|---|
| `tripCount` | Number of hardware overcurrent trips since reset | Increments on each trip |
| `latched` | `1` when a trip has been recorded and the motor has not yet restarted | `1` |
| `phaseMask` | Phases that tripped: 0x01 = A (CMP1), 0x02 = B (CMP3), 0x04 = C (CMP2) | Faulty phase(s) |
| `pwmFaultMask` | PWM generators in fault: bit 0 = PG1, bit 1 = PG2, bit 2 = PG3 | `0x07` (all six outputs off) |
| `mcafFaultFlags` | Copy of `motor.apiData.faultFlags` | `0x01` (overcurrent) |
| `mcafErrorCode` | MCAF error code | `18` (`ERR_HW_OVERCURRENT`) |
| `motorState` | Copy of `motor.apiData.motorStatus` | `5` (fault) |
| `mcafMissed` | `1` when the hardware tripped but MCAF did not report an overcurrent | `0` |

> **Note:** `motor.apiData.faultFlags` holds the MCAF fault flags. The board service data structure has a separate `faultFlags` member, which holds gate driver faults. Do not confuse the two when debugging.

#### 5.4.7 Test Results
The protection was tested on the bench with the 3kW BLDC Motor Driver board:
- **Normal operation:** the motor was run at several speeds across the operating range with the default 100 A trip threshold, and no false trips occurred.
- **Intentional fault:** the trip threshold was temporarily lowered so the fault would occur during operation. On each trip:
  - All six PWM outputs switched off.
  - MCAF entered the fault state (`motor.apiData.motorStatus` = 5) with `motor.apiData.faultFlags` = 0x01 and error code 18 (`ERR_HW_OVERCURRENT`).
  - `ocFault` showed the tripped phase, with `pwmFaultMask` = 0x07 and `mcafMissed` = 0.

### 5.5 Using the Board File (3kW_BLDC_driver.yaml) in a New Project
The board description file **`3kW_BLDC_driver.yaml`**, in the root of the repository, is provided for engineers who want to create their own motorBench® project for this board instead of using the firmware. The file describes the board hardware to motorBench® Development Suite, so the board does not need to be configured manually:

| Category | Contents of `3kW_BLDC_driver.yaml` |
|---|---|
| Identification | Board ID `ev-3kW`, "3kW Compact BLDC Motor Reference Design", device dsPIC33CK256MP505 |
| Voltage sensing | Phase and DC link voltage fullscale 116.05 V; DC link range 18 V to 85 V, 48 V default |
| Current sensing | Phase and DC link current fullscale 270 A; 50 A maximum continuous |
| PWM | 1 kHz to 100 kHz (20 kHz default); dead time 0.67 µs to 6 µs (1 µs default); active-high outputs; phases A, B and C on PWM generators 1, 2 and 3 |
| ADC channels | Phase currents A/B/C on AN0/AN4/AN1 (inverted, signed); DC link voltage on AN15; bridge temperature on AN12; potentiometer on AN17 |
| Analog peripherals | Op-amps OPA1, OPA2 and OPA3 enabled; overcurrent comparator CMP1 (input CMP1A, non-inverted, threshold 95%) as the PWM fault source |
| Other | Internal FRC oscillator (8 MHz); LED2 on RC11; Hall inputs on RC4, RC5 and RC10; UART1 RX/TX on RC9/RC8 |

To create a new project with the board file:
1. Download or clone the repository as described in Section [2.1](#21-motor-control-application-firmware-required-for-the-demonstration) to get `3kW_BLDC_driver.yaml`.
2. In MPLAB® X IDE, create a new project for the **dsPIC33CK256MP505** and open **MCC Melody**.
3. Add **motorBench® Development Suite** to the project from the MCC Content Manager.
4. In the board selection step of motorBench®, import the board file `3kW_BLDC_driver.yaml` as a custom board and select it.
5. Enter or select the motor parameters, complete the motorBench® workflow (motor parameter measurement and controller tuning), and generate the code.
6. Build the project and program the device as described in Section [5.2](#52-firmware-setup).

> **Note:** </br>
> The board file configures hardware overcurrent protection on **phase A only** (comparator CMP1, threshold at 95% of the DAC range, about 243 A). A project created from the board file does not include the phase B and phase C protection, the 100 A trip threshold, the fault capture (`ocFault`) or the `FLTACT` check in `HAL_PWM_FaultStatus_Get()`. To add them, configure CMP2, CMP3 and CLC1 in MCC, add the code from `main.c` and modify `hardware_access_functions.h`, as described in Section [5.4](#54-hardware-overcurrent-protection).

 ## 6. REFERENCES:
For additional information, refer following documents or links.
1. motorBench® Development Suite project report: `mcc_generated_files/motorBench/aux-files/report.html` (generated with the firmware)
2. [dsPIC33CK256MP505 product page](https://www.microchip.com/en-us/product/dsPIC33CK256MP505) and dsPIC33CK256MP508 Family Data Sheet
3. MPLAB® X IDE User’s Guide [(DS50002027)](https://ww1.microchip.com/downloads/en/DeviceDoc/50002027E.pdf)
4. [MPLAB® X IDE installation](https://developerhelp.microchip.com/xwiki/bin/view/software-tools/ides/x/install-guide/)
5. [MPLAB® XC-DSC Compiler installation](https://developerhelp.microchip.com/xwiki/bin/view/software-tools/xc-dsc/install/)
6. [Installation and setup of X2C-Scope plugin for MPLAB X](https://x2cscope.github.io/docs/MPLABX_Plugin.html)
7. [Microchip Packs Repository](https://packs.download.microchip.com/)
8. [3kW BLDC Motor Driver](https://www.microchip.com/en-us/tools-resources/reference-designs/3kw-compact-bldc-motor-reference-design)
