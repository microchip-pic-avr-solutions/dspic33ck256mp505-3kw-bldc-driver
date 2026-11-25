/*
© [2026] Microchip Technology Inc. and its subsidiaries.

    Subject to your compliance with these terms, you may use Microchip 
    software and any derivatives exclusively with Microchip products. 
    You are responsible for complying with 3rd party license terms  
    applicable to your use of 3rd party software (including open source  
    software) that may accompany Microchip software. SOFTWARE IS ?AS IS.? 
    NO WARRANTIES, WHETHER EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS 
    SOFTWARE, INCLUDING ANY IMPLIED WARRANTIES OF NON-INFRINGEMENT,  
    MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE. IN NO EVENT 
    WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE, 
    INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY 
    KIND WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED, EVEN IF 
    MICROCHIP HAS BEEN ADVISED OF THE POSSIBILITY OR THE DAMAGES ARE 
    FORESEEABLE. TO THE FULLEST EXTENT ALLOWED BY LAW, MICROCHIP?S 
    TOTAL LIABILITY ON ALL CLAIMS RELATED TO THE SOFTWARE WILL NOT 
    EXCEED AMOUNT OF FEES, IF ANY, YOU PAID DIRECTLY TO MICROCHIP FOR 
    THIS SOFTWARE.
*/
#include "mcc_generated_files/motorBench/mcaf_main.h"
#include "mcc_generated_files/system/system.h"
#include "mcc_generated_files/motorBench/mcapi.h"
#include "mcc_generated_files/motorBench/system_state.h"
#include "mcc_generated_files/motorBench/ui.h"
#include "mcc_generated_files/motorBench/error_codes.h"

/* Phase overcurrent protection: CMP1 (Phase A, CMP1A), CMP2 (Phase C, CMP2D)
 * and CMP3 (Phase B, CMP3B) are OR-ed in CLC1 (OR-XOR mode, Gate 1 only).
 * Route the latched Fault PCI of all three PWM generators to CLC1, so an
 * overcurrent on any phase shuts down PWM1, PWM2 and PWM3 in hardware.
 * Must run after SYSTEM_Initialize() (which writes PSS = Comparator 1)
 * and before MCAF_MainInit() turns the PWM on. */
#define PWM_PCI_SOURCE_CLC1   0x1FU   /* PSS<4:0> = 11111 = CLC1 */

/* Phase-current hardware overcurrent threshold (CMP1 = A, CMP3 = B, CMP2 = C)
 * Scaling: 270 A fullscale = 1.65 V above the 1.65 V zero-current bias.
 * DAC usable range is 5..95% of AVDD (205..3890 counts) -> max trip ~243 A. */
#define OC_CURRENT_FULLSCALE_A   270.0
#define OC_ZERO_CURRENT_COUNTS   2048.0
#define OC_TRIP_CURRENT_A        100.0    /* 100 A -> 2807 counts */
#define OC_DAC_COUNTS  ((uint16_t)(OC_ZERO_CURRENT_COUNTS + \
                      (OC_TRIP_CURRENT_A * 2048.0 / OC_CURRENT_FULLSCALE_A) + 0.5)) 

#define DAC_IRQM_RISING_EDGE  1U      /* IRQM<1:0> = 01: CMPxIF set on rising edge */
#define CLC1_ISR_PRIORITY     7U      /* above MCAF ADC ISR (6): capture before current decays */

/* Overcurrent fault display bits (ocFault.phaseMask) */
#define OC_PHASE_A   0x01U   /* CMP1 */
#define OC_PHASE_B   0x02U   /* CMP3 */
#define OC_PHASE_C   0x04U   /* CMP2 */

/* Overcurrent fault status: put "ocFault" in the Watch window or X2Cscope.
 * Captured in hardware/ISR context, so it does not depend on MCAF timing. */
typedef struct
{
    uint16_t tripCount;      /* CLC1 rising edges (hardware OC trips) since reset */
    uint16_t latched;        /* 1 = trip seen and not yet cleared by the user */
    uint16_t phaseMask;      /* OC_PHASE_x that tripped (CMPxIF latched on edge) */
    uint16_t pwmFaultMask;   /* bit0..2 = PG1..3 FLTACT at trip: PWMs actually shut down */
    uint16_t mcafFaultFlags; /* MCAPI_FaultStatusGet(): 0x01 = overcurrent */
    uint16_t mcafErrorCode;  /* MCAF error code: 18 = ERR_HW_OVERCURRENT */
    uint16_t motorState;     /* MCAPI_MOTOR_STATE: 5 = MCAPI_MOTOR_FAULT */
    uint16_t mcafMissed;     /* 1 = hardware tripped but MCAF did not flag overcurrent */
} OC_FAULT_STATUS;

volatile OC_FAULT_STATUS ocFault;
extern MCAF_MOTOR_DATA motor;

uint16_t tripCurrentLevel;
static void PWM_OvercurrentFaultSourceInit(void)
{
    /* Same trip level on all three phase comparators */
    DAC1DATHbits.DACDATH = OC_DAC_COUNTS;   /* Phase A */
    DAC2DATHbits.DACDATH = OC_DAC_COUNTS;   /* Phase C */
    DAC3DATHbits.DACDATH = OC_DAC_COUNTS;   /* Phase B */
    
    /* Any phase overcurrent (CLC1 = CMP1|CMP2|CMP3) faults all generators */
    PG1FPCILbits.PSS = PWM_PCI_SOURCE_CLC1;   /* Phase A generator */
    PG2FPCILbits.PSS = PWM_PCI_SOURCE_CLC1;   /* Phase B generator */
    PG3FPCILbits.PSS = PWM_PCI_SOURCE_CLC1;   /* Phase C generator */

    /* Diagnostics only (PWM shutdown stays pure hardware):
     * latch which comparator fired in CMPxIF (no CMP interrupt enabled) */
    DAC1CONLbits.IRQM = DAC_IRQM_RISING_EDGE;
    DAC2CONLbits.IRQM = DAC_IRQM_RISING_EDGE;
    DAC3CONLbits.IRQM = DAC_IRQM_RISING_EDGE;
    IFS4bits.CMP1IF = 0;
    IFS4bits.CMP2IF = 0;
    IFS4bits.CMP3IF = 0;

    /* CLC1 rising edge (= any phase overcurrent) -> _CLC1PInterrupt */
    CLC1CONLbits.INTP = 1;
    IPC31bits.CLC1PEIP = CLC1_ISR_PRIORITY;
    IFS7bits.CLC1PIF = 0;
    IEC7bits.CLC1PIE = 1;
}

/* Runs on every hardware overcurrent trip: snapshot which phase and which
 * PWM generators faulted. Kept short; the PWM is already off by now. */
void __attribute__((__interrupt__, no_auto_psv)) _CLC1PInterrupt(void)
{
    uint16_t phases = 0U;
    uint16_t pwm = 0U;

    if (IFS4bits.CMP1IF || DAC1CONLbits.CMPSTAT) { phases |= OC_PHASE_A; }
    if (IFS4bits.CMP3IF || DAC3CONLbits.CMPSTAT) { phases |= OC_PHASE_B; }
    if (IFS4bits.CMP2IF || DAC2CONLbits.CMPSTAT) { phases |= OC_PHASE_C; }
    IFS4bits.CMP1IF = 0;
    IFS4bits.CMP2IF = 0;
    IFS4bits.CMP3IF = 0;

    if (PG1STATbits.FLTACT) { pwm |= 0x01U; }
    if (PG2STATbits.FLTACT) { pwm |= 0x02U; }
    if (PG3STATbits.FLTACT) { pwm |= 0x04U; }

    if (!ocFault.latched)
    {
        /* first trip of a new fault episode: start a fresh record */
        ocFault.phaseMask = 0U;
        ocFault.pwmFaultMask = 0U;
    }
    ocFault.latched = 1U;
    ocFault.phaseMask |= phases;
    ocFault.pwmFaultMask |= pwm;
    ocFault.tripCount++;

    IFS7bits.CLC1PIF = 0;
}

/* Called from the main loop: mirror what MCAF reports next to what the
 * hardware captured, and flag the case where MCAF missed the trip. */
static void OC_FaultStatusUpdate(void)
{
    volatile MCAPI_MOTOR_DATA *pApi = &motor.apiData;
    const uint16_t flags = MCAPI_FaultStatusGet(pApi);
    const uint16_t state = (uint16_t)MCAPI_OperatingStatusGet(pApi);

    ocFault.mcafFaultFlags = flags;
    ocFault.motorState = state;
    ocFault.mcafErrorCode = MCAF_UiGetErrorCode(&motor.ui.indicatorState);

    if (ocFault.latched)
    {
        if (flags & MCAPI_FAULT_FLAG_OVERCURRENT)
        {
            ocFault.mcafMissed = 0U;
        }
        else if (state != MCAPI_MOTOR_FAULT)
        {
            /* Trip captured but MCAF is not in FAULT with overcurrent:
             * either the user already cleared it (motor running again)
             * or MCAF never saw PG1STAT.FLTEVT. */
            if ((state == MCAPI_MOTOR_RUNNING) || (state == MCAPI_MOTOR_STARTING))
            {
                ocFault.latched = 0U;      /* fault cleared and restarted */
            }
            else
            {
                ocFault.mcafMissed = 1U;
            }
        }
        else
        {
            /* MCAF in FAULT for another reason; keep the record */
        }
    }
}

/*
    Main application
*/

int main(void)
{
    SYSTEM_Initialize();
    PWM_OvercurrentFaultSourceInit();
    MCAF_MainInit();
    tripCurrentLevel = OC_TRIP_CURRENT_A;
    /*For turning on the switch to gate driver supply +12V_SW*/
    _TRISC12 = 0;
    _LATC12 = 1;

    while(1)
    {
        MCAF_MainLoop();
        OC_FaultStatusUpdate();
    }    
}
