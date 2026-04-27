/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: HevP2PowertrainController.c
 *
 * Code generated for Simulink model 'HevP2PowertrainController'.
 *
 * Model version                  : 16.6
 * Simulink Coder version         : 25.2 (R2025b) 28-Jul-2025
 * C/C++ source code generated on : Sat Apr 25 12:11:57 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: RISC-V->RV32I
 * Code generation objectives:
 *    1. Execution efficiency
 *    2. RAM efficiency
 * Validation result: Not run
 */

#include "HevP2PowertrainController.h"
#include "rtwtypes.h"
#include <math.h>
#include <stddef.h>

/* Named constants for Chart: '<S147>/Timer' */
#define IN_NO_ACTIVE_CHILD             ((uint8_T)0U)
#define IN_StartTimer                  ((uint8_T)1U)
#define IN_TimerDone                   ((uint8_T)2U)
#define IN_Wait                        ((uint8_T)3U)

/* Named constants for Chart: '<Root>/P2 Supervisory Control' */
#define IN_Charging                    ((uint8_T)1U)
#define IN_CheckPark                   ((uint8_T)1U)
#define IN_CloseCltch                  ((uint8_T)1U)
#define IN_Driving                     ((uint8_T)1U)
#define IN_Driving_o                   ((uint8_T)2U)
#define IN_EV                          ((uint8_T)1U)
#define IN_EngBrake                    ((uint8_T)1U)
#define IN_EngSpdMatch                 ((uint8_T)2U)
#define IN_Eng_Brake                   ((uint8_T)2U)
#define IN_Eng_Start                   ((uint8_T)3U)
#define IN_LowSOC_Start                ((uint8_T)1U)
#define IN_Mot_ChargingMode            ((uint8_T)1U)
#define IN_Mot_EV                      ((uint8_T)1U)
#define IN_Mot_PHEV                    ((uint8_T)2U)
#define IN_MotorStart                  ((uint8_T)2U)
#define IN_Off                         ((uint8_T)4U)
#define IN_Off_i                       ((uint8_T)2U)
#define IN_On                          ((uint8_T)3U)
#define IN_PHEV                        ((uint8_T)2U)
#define IN_PHEV_i                      ((uint8_T)1U)
#define IN_Start                       ((uint8_T)3U)
#define IN_Starting                    ((uint8_T)4U)
#define IN_Stationary                  ((uint8_T)3U)
#define IN_Stationary_Charging         ((uint8_T)2U)
#define IN_TractionModes               ((uint8_T)2U)
#define NumBitsPerChar                 8U

/* Block signals and states (default storage) */
DW rtDW;

/* External inputs (root inport signals with default storage) */
ExtU rtU;

/* External outputs (root outports fed by signals with default storage) */
ExtY rtY;

/* Real-time model */
static RT_MODEL rtM_;
RT_MODEL *const rtM = &rtM_;
extern real_T rt_powd_snf(real_T u0, real_T u1);
static real_T look1_binlca(real_T u0, const real_T bp0[], const real_T table[],
  uint32_T maxIndex);
static real_T look2_binlca(real_T u0, real_T u1, const real_T bp0[], const
  real_T bp1[], const real_T table[], const uint32_T maxIndex[], uint32_T stride);
static void Operating_ModesDrivingPHEVPHEV(real_T rtu_TrqCmd, real_T rtu_MotSpd,
  real_T rtu_PwrCmd, real_T rtu_EngTrqOut, real_T rtu_ChrgPwr, real_T
  rtu_BattPwrChrgLmt, real_T rtu_BattPwrDischrgLmt, real_T *rty_MotPwrCmd,
  real_T *rty_EngPwrCmd);
static real_T Operating_ModesStationary_ChargingChargingChargePowerCalc(real_T
  rtu_BattPwrChrgLmt);
static void Operating_ModesStationary_ChargingEngOnCalc_Stationary(real_T
  rtu_SOC, real_T *rty_EngOnReq,
  DW_Operating_ModesStationary_ChargingEngOnCalc_Stationary *localDW);
static real_T Motor_ControlTractionModesMot_PHEVMotTrqHEV(real_T rtu_MotPwrCmd,
  real_T rtu_MotSpd);
static void Motor_ControlMot_ChargingModeSpdControl_Reset
  (DW_Motor_ControlMot_ChargingModeSpdControl *localDW);
static void Motor_ControlMot_ChargingModeSpdControl_Enable
  (DW_Motor_ControlMot_ChargingModeSpdControl *localDW);
static real_T Motor_ControlMot_ChargingModeSpdControl(RT_MODEL * const rtM,
  real_T rtu_EngSpd, real_T rtu_EngSpdCmd,
  DW_Motor_ControlMot_ChargingModeSpdControl *localDW);
static void Engine_ControlStartingDrivingEngSpdMatchEngMatch_Reset
  (DW_Engine_ControlStartingDrivingEngSpdMatchEngMatch *localDW);
static void Engine_ControlStartingDrivingEngSpdMatchEngMatch_Enable
  (DW_Engine_ControlStartingDrivingEngSpdMatchEngMatch *localDW);
static void Engine_ControlStartingDrivingEngSpdMatchEngMatch(RT_MODEL * const
  rtM, real_T rtu_MotSpd, real_T rtu_EngSpd, real_T *rty_EngTrqCmd, boolean_T
  *rty_CloseCltch, DW_Engine_ControlStartingDrivingEngSpdMatchEngMatch *localDW);
static void Engine_ControlOnStationary_ChargingEngChrg(real_T rtu_EngPwrCmd,
  real_T *rty_EngTrqCmd, real_T *rty_EngSpdCmd);
static real_T Engine_ControlOnPHEVEngPHEV(real_T rtu_EngPwrCmd);

/* Forward declaration for local functions */
static void Engine_Control(const real_T *EngOnReq, const real_T *OpMode);
static real_T rtGetInf(void);
static real32_T rtGetInfF(void);
static real_T rtGetMinusInf(void);
static real32_T rtGetMinusInfF(void);
static real_T rtGetNaN(void);
static real32_T rtGetNaNF(void);

#define NOT_USING_NONFINITE_LITERALS   1

extern real_T rtInf;
extern real_T rtMinusInf;
extern real_T rtNaN;
extern real32_T rtInfF;
extern real32_T rtMinusInfF;
extern real32_T rtNaNF;
static void rt_InitInfAndNaN(size_t realSize);
static boolean_T rtIsInf(real_T value);
static boolean_T rtIsInfF(real32_T value);
static boolean_T rtIsNaN(real_T value);
static boolean_T rtIsNaNF(real32_T value);
typedef struct {
  struct {
    uint32_T wordH;
    uint32_T wordL;
  } words;
} BigEndianIEEEDouble;

typedef struct {
  struct {
    uint32_T wordL;
    uint32_T wordH;
  } words;
} LittleEndianIEEEDouble;

typedef struct {
  union {
    real32_T wordLreal;
    uint32_T wordLuint;
  } wordL;
} IEEESingle;

real_T rtInf;
real_T rtMinusInf;
real_T rtNaN;
real32_T rtInfF;
real32_T rtMinusInfF;
real32_T rtNaNF;

/*
 * Initialize rtInf needed by the generated code.
 * Inf is initialized as non-signaling. Assumes IEEE.
 */
static real_T rtGetInf(void)
{
  size_t bitsPerReal = sizeof(real_T) * (NumBitsPerChar);
  real_T inf = 0.0;
  if (bitsPerReal == 32U) {
    inf = rtGetInfF();
  } else {
    uint16_T one = 1U;
    enum {
      LittleEndian,
      BigEndian
    } machByteOrder = (*((uint8_T *) &one) == 1U) ? LittleEndian : BigEndian;
    switch (machByteOrder) {
     case LittleEndian:
      {
        union {
          LittleEndianIEEEDouble bitVal;
          real_T fltVal;
        } tmpVal;

        tmpVal.bitVal.words.wordH = 0x7FF00000U;
        tmpVal.bitVal.words.wordL = 0x00000000U;
        inf = tmpVal.fltVal;
        break;
      }

     case BigEndian:
      {
        union {
          BigEndianIEEEDouble bitVal;
          real_T fltVal;
        } tmpVal;

        tmpVal.bitVal.words.wordH = 0x7FF00000U;
        tmpVal.bitVal.words.wordL = 0x00000000U;
        inf = tmpVal.fltVal;
        break;
      }
    }
  }

  return inf;
}

/*
 * Initialize rtInfF needed by the generated code.
 * Inf is initialized as non-signaling. Assumes IEEE.
 */
static real32_T rtGetInfF(void)
{
  IEEESingle infF;
  infF.wordL.wordLuint = 0x7F800000U;
  return infF.wordL.wordLreal;
}

/*
 * Initialize rtMinusInf needed by the generated code.
 * Inf is initialized as non-signaling. Assumes IEEE.
 */
static real_T rtGetMinusInf(void)
{
  size_t bitsPerReal = sizeof(real_T) * (NumBitsPerChar);
  real_T minf = 0.0;
  if (bitsPerReal == 32U) {
    minf = rtGetMinusInfF();
  } else {
    uint16_T one = 1U;
    enum {
      LittleEndian,
      BigEndian
    } machByteOrder = (*((uint8_T *) &one) == 1U) ? LittleEndian : BigEndian;
    switch (machByteOrder) {
     case LittleEndian:
      {
        union {
          LittleEndianIEEEDouble bitVal;
          real_T fltVal;
        } tmpVal;

        tmpVal.bitVal.words.wordH = 0xFFF00000U;
        tmpVal.bitVal.words.wordL = 0x00000000U;
        minf = tmpVal.fltVal;
        break;
      }

     case BigEndian:
      {
        union {
          BigEndianIEEEDouble bitVal;
          real_T fltVal;
        } tmpVal;

        tmpVal.bitVal.words.wordH = 0xFFF00000U;
        tmpVal.bitVal.words.wordL = 0x00000000U;
        minf = tmpVal.fltVal;
        break;
      }
    }
  }

  return minf;
}

/*
 * Initialize rtMinusInfF needed by the generated code.
 * Inf is initialized as non-signaling. Assumes IEEE.
 */
static real32_T rtGetMinusInfF(void)
{
  IEEESingle minfF;
  minfF.wordL.wordLuint = 0xFF800000U;
  return minfF.wordL.wordLreal;
}

/*
 * Initialize rtNaN needed by the generated code.
 * NaN is initialized as non-signaling. Assumes IEEE.
 */
static real_T rtGetNaN(void)
{
  size_t bitsPerReal = sizeof(real_T) * (NumBitsPerChar);
  real_T nan = 0.0;
  if (bitsPerReal == 32U) {
    nan = rtGetNaNF();
  } else {
    uint16_T one = 1U;
    enum {
      LittleEndian,
      BigEndian
    } machByteOrder = (*((uint8_T *) &one) == 1U) ? LittleEndian : BigEndian;
    switch (machByteOrder) {
     case LittleEndian:
      {
        union {
          LittleEndianIEEEDouble bitVal;
          real_T fltVal;
        } tmpVal;

        tmpVal.bitVal.words.wordH = 0xFFF80000U;
        tmpVal.bitVal.words.wordL = 0x00000000U;
        nan = tmpVal.fltVal;
        break;
      }

     case BigEndian:
      {
        union {
          BigEndianIEEEDouble bitVal;
          real_T fltVal;
        } tmpVal;

        tmpVal.bitVal.words.wordH = 0x7FFFFFFFU;
        tmpVal.bitVal.words.wordL = 0xFFFFFFFFU;
        nan = tmpVal.fltVal;
        break;
      }
    }
  }

  return nan;
}

/*
 * Initialize rtNaNF needed by the generated code.
 * NaN is initialized as non-signaling. Assumes IEEE.
 */
static real32_T rtGetNaNF(void)
{
  IEEESingle nanF = { { 0.0F } };

  uint16_T one = 1U;
  enum {
    LittleEndian,
    BigEndian
  } machByteOrder = (*((uint8_T *) &one) == 1U) ? LittleEndian : BigEndian;
  switch (machByteOrder) {
   case LittleEndian:
    {
      nanF.wordL.wordLuint = 0xFFC00000U;
      break;
    }

   case BigEndian:
    {
      nanF.wordL.wordLuint = 0x7FFFFFFFU;
      break;
    }
  }

  return nanF.wordL.wordLreal;
}

/*
 * Initialize the rtInf, rtMinusInf, and rtNaN needed by the
 * generated code. NaN is initialized as non-signaling. Assumes IEEE.
 */
static void rt_InitInfAndNaN(size_t realSize)
{
  (void) (realSize);
  rtNaN = rtGetNaN();
  rtNaNF = rtGetNaNF();
  rtInf = rtGetInf();
  rtInfF = rtGetInfF();
  rtMinusInf = rtGetMinusInf();
  rtMinusInfF = rtGetMinusInfF();
}

/* Test if value is infinite */
static boolean_T rtIsInf(real_T value)
{
  return (boolean_T)((value==rtInf || value==rtMinusInf) ? 1U : 0U);
}

/* Test if single-precision value is infinite */
static boolean_T rtIsInfF(real32_T value)
{
  return (boolean_T)(((value)==rtInfF || (value)==rtMinusInfF) ? 1U : 0U);
}

/* Test if value is not a number */
static boolean_T rtIsNaN(real_T value)
{
  boolean_T result = (boolean_T) 0;
  size_t bitsPerReal = sizeof(real_T) * (NumBitsPerChar);
  if (bitsPerReal == 32U) {
    result = rtIsNaNF((real32_T)value);
  } else {
    uint16_T one = 1U;
    enum {
      LittleEndian,
      BigEndian
    } machByteOrder = (*((uint8_T *) &one) == 1U) ? LittleEndian : BigEndian;
    switch (machByteOrder) {
     case LittleEndian:
      {
        union {
          LittleEndianIEEEDouble bitVal;
          real_T fltVal;
        } tmpVal;

        tmpVal.fltVal = value;
        result = (boolean_T)((tmpVal.bitVal.words.wordH & 0x7FF00000) ==
                             0x7FF00000 &&
                             ( (tmpVal.bitVal.words.wordH & 0x000FFFFF) != 0 ||
                              (tmpVal.bitVal.words.wordL != 0) ));
        break;
      }

     case BigEndian:
      {
        union {
          BigEndianIEEEDouble bitVal;
          real_T fltVal;
        } tmpVal;

        tmpVal.fltVal = value;
        result = (boolean_T)((tmpVal.bitVal.words.wordH & 0x7FF00000) ==
                             0x7FF00000 &&
                             ( (tmpVal.bitVal.words.wordH & 0x000FFFFF) != 0 ||
                              (tmpVal.bitVal.words.wordL != 0) ));
        break;
      }
    }
  }

  return result;
}

/* Test if single-precision value is not a number */
static boolean_T rtIsNaNF(real32_T value)
{
  IEEESingle tmp;
  tmp.wordL.wordLreal = value;
  return (boolean_T)( (tmp.wordL.wordLuint & 0x7F800000) == 0x7F800000 &&
                     (tmp.wordL.wordLuint & 0x007FFFFF) != 0 );
}

static real_T look1_binlca(real_T u0, const real_T bp0[], const real_T table[],
  uint32_T maxIndex)
{
  real_T frac;
  real_T y;
  real_T yL_0d0;
  uint32_T bpIdx;
  uint32_T iLeft;
  uint32_T iRght;

  /* Column-major Lookup 1-D
     Search method: 'binary'
     Use previous index: 'off'
     Interpolation method: 'Linear point-slope'
     Extrapolation method: 'Clip'
     Use last breakpoint for index at or above upper limit: 'on'
     Remove protection against out-of-range input in generated code: 'off'
   */
  /* Prelookup - Index and Fraction
     Index Search method: 'binary'
     Extrapolation method: 'Clip'
     Use previous index: 'off'
     Use last breakpoint for index at or above upper limit: 'on'
     Remove protection against out-of-range input in generated code: 'off'
   */
  if (u0 <= bp0[0U]) {
    iLeft = 0U;
    frac = 0.0;
  } else if (u0 < bp0[maxIndex]) {
    /* Binary Search */
    bpIdx = maxIndex >> 1U;
    iLeft = 0U;
    iRght = maxIndex;
    while (iRght - iLeft > 1U) {
      if (u0 < bp0[bpIdx]) {
        iRght = bpIdx;
      } else {
        iLeft = bpIdx;
      }

      bpIdx = (iRght + iLeft) >> 1U;
    }

    frac = (u0 - bp0[iLeft]) / (bp0[iLeft + 1U] - bp0[iLeft]);
  } else {
    iLeft = maxIndex;
    frac = 0.0;
  }

  /* Column-major Interpolation 1-D
     Interpolation method: 'Linear point-slope'
     Use last breakpoint for index at or above upper limit: 'on'
     Overflow mode: 'wrapping'
   */
  if (iLeft == maxIndex) {
    y = table[iLeft];
  } else {
    yL_0d0 = table[iLeft];
    y = (table[iLeft + 1U] - yL_0d0) * frac + yL_0d0;
  }

  return y;
}

static real_T look2_binlca(real_T u0, real_T u1, const real_T bp0[], const
  real_T bp1[], const real_T table[], const uint32_T maxIndex[], uint32_T stride)
{
  real_T fractions[2];
  real_T frac;
  real_T y;
  real_T yL_0d0;
  uint32_T bpIndices[2];
  uint32_T bpIdx;
  uint32_T iLeft;
  uint32_T iRght;

  /* Column-major Lookup 2-D
     Search method: 'binary'
     Use previous index: 'off'
     Interpolation method: 'Linear point-slope'
     Extrapolation method: 'Clip'
     Use last breakpoint for index at or above upper limit: 'on'
     Remove protection against out-of-range input in generated code: 'off'
   */
  /* Prelookup - Index and Fraction
     Index Search method: 'binary'
     Extrapolation method: 'Clip'
     Use previous index: 'off'
     Use last breakpoint for index at or above upper limit: 'on'
     Remove protection against out-of-range input in generated code: 'off'
   */
  if (u0 <= bp0[0U]) {
    iLeft = 0U;
    frac = 0.0;
  } else if (u0 < bp0[maxIndex[0U]]) {
    /* Binary Search */
    bpIdx = maxIndex[0U] >> 1U;
    iLeft = 0U;
    iRght = maxIndex[0U];
    while (iRght - iLeft > 1U) {
      if (u0 < bp0[bpIdx]) {
        iRght = bpIdx;
      } else {
        iLeft = bpIdx;
      }

      bpIdx = (iRght + iLeft) >> 1U;
    }

    frac = (u0 - bp0[iLeft]) / (bp0[iLeft + 1U] - bp0[iLeft]);
  } else {
    iLeft = maxIndex[0U];
    frac = 0.0;
  }

  fractions[0U] = frac;
  bpIndices[0U] = iLeft;

  /* Prelookup - Index and Fraction
     Index Search method: 'binary'
     Extrapolation method: 'Clip'
     Use previous index: 'off'
     Use last breakpoint for index at or above upper limit: 'on'
     Remove protection against out-of-range input in generated code: 'off'
   */
  if (u1 <= bp1[0U]) {
    iLeft = 0U;
    frac = 0.0;
  } else if (u1 < bp1[maxIndex[1U]]) {
    /* Binary Search */
    bpIdx = maxIndex[1U] >> 1U;
    iLeft = 0U;
    iRght = maxIndex[1U];
    while (iRght - iLeft > 1U) {
      if (u1 < bp1[bpIdx]) {
        iRght = bpIdx;
      } else {
        iLeft = bpIdx;
      }

      bpIdx = (iRght + iLeft) >> 1U;
    }

    frac = (u1 - bp1[iLeft]) / (bp1[iLeft + 1U] - bp1[iLeft]);
  } else {
    iLeft = maxIndex[1U];
    frac = 0.0;
  }

  /* Column-major Interpolation 2-D
     Interpolation method: 'Linear point-slope'
     Use last breakpoint for index at or above upper limit: 'on'
     Overflow mode: 'wrapping'
   */
  bpIdx = iLeft * stride + bpIndices[0U];
  if (bpIndices[0U] == maxIndex[0U]) {
    y = table[bpIdx];
  } else {
    yL_0d0 = table[bpIdx];
    y = (table[bpIdx + 1U] - yL_0d0) * fractions[0U] + yL_0d0;
  }

  if (iLeft == maxIndex[1U]) {
  } else {
    bpIdx += stride;
    if (bpIndices[0U] == maxIndex[0U]) {
      yL_0d0 = table[bpIdx];
    } else {
      yL_0d0 = table[bpIdx];
      yL_0d0 += (table[bpIdx + 1U] - yL_0d0) * fractions[0U];
    }

    y += (yL_0d0 - y) * frac;
  }

  return y;
}

/* Output and update for function-call system: '<S6>/Operating_Modes.Driving.PHEV.PHEV' */
static void Operating_ModesDrivingPHEVPHEV(real_T rtu_TrqCmd, real_T rtu_MotSpd,
  real_T rtu_PwrCmd, real_T rtu_EngTrqOut, real_T rtu_ChrgPwr, real_T
  rtu_BattPwrChrgLmt, real_T rtu_BattPwrDischrgLmt, real_T *rty_MotPwrCmd,
  real_T *rty_EngPwrCmd)
{
  real_T rtb_Saturation;
  real_T rtb_Sum1;

  /* Saturate: '<S30>/Saturation2' */
  if (rtu_EngTrqOut <= 0.0) {
    rtb_Sum1 = 0.0;
  } else {
    rtb_Sum1 = rtu_EngTrqOut;
  }

  /* Sum: '<S30>/Sum2' incorporates:
   *  Saturate: '<S30>/Saturation2'
   */
  rtb_Saturation = rtu_TrqCmd - rtb_Sum1;

  /* Saturate: '<S30>/Saturation3' */
  if (rtb_Saturation <= 0.0) {
    rtb_Saturation = 0.0;
  }

  /* Product: '<S30>/Product1' incorporates:
   *  Saturate: '<S30>/Saturation3'
   */
  rtb_Saturation *= rtu_MotSpd;

  /* Saturate: '<S30>/Saturation' */
  if (rtb_Saturation <= 0.0) {
    rtb_Saturation = 0.0;
  }

  /* End of Saturate: '<S30>/Saturation' */

  /* Switch: '<S155>/Switch2' incorporates:
   *  RelationalOperator: '<S155>/LowerRelop1'
   *  RelationalOperator: '<S155>/UpperRelop'
   *  Switch: '<S155>/Switch'
   */
  if (rtu_ChrgPwr > rtu_BattPwrDischrgLmt) {
    rtb_Sum1 = rtu_BattPwrDischrgLmt;
  } else if (rtu_ChrgPwr < rtu_BattPwrChrgLmt) {
    /* Switch: '<S155>/Switch' */
    rtb_Sum1 = rtu_BattPwrChrgLmt;
  } else {
    rtb_Sum1 = rtu_ChrgPwr;
  }

  /* End of Switch: '<S155>/Switch2' */

  /* Sum: '<S30>/Sum4' */
  *rty_MotPwrCmd = rtb_Sum1 + rtb_Saturation;

  /* Sum: '<S30>/Sum1' */
  rtb_Sum1 = rtu_PwrCmd - rtb_Sum1;

  /* Saturate: '<S30>/Saturation1' */
  if (rtb_Sum1 > 90000.000000000058) {
    *rty_EngPwrCmd = 90000.000000000058;
  } else if (rtb_Sum1 < 1000.0) {
    *rty_EngPwrCmd = 1000.0;
  } else {
    *rty_EngPwrCmd = rtb_Sum1;
  }

  /* End of Saturate: '<S30>/Saturation1' */
}

/* Output and update for function-call system: '<S6>/Operating_Modes.Stationary_Charging.Charging.ChargePowerCalc' */
static real_T Operating_ModesStationary_ChargingChargingChargePowerCalc(real_T
  rtu_BattPwrChrgLmt)
{
  /* Gain: '<S31>/Gain' incorporates:
   *  Abs: '<S31>/Abs'
   */
  return 0.66666666666666663 * fabs(rtu_BattPwrChrgLmt);
}

/* Output and update for function-call system: '<S6>/Operating_Modes.Stationary_Charging.EngOnCalc_Stationary' */
static void Operating_ModesStationary_ChargingEngOnCalc_Stationary(real_T
  rtu_SOC, real_T *rty_EngOnReq,
  DW_Operating_ModesStationary_ChargingEngOnCalc_Stationary *localDW)
{
  /* Relay: '<S32>/Relay' */
  localDW->Relay_Mode = ((rtu_SOC >= 60.0) || ((!(rtu_SOC <= 50.0)) &&
    localDW->Relay_Mode));
  *rty_EngOnReq = !localDW->Relay_Mode;
}

real_T rt_powd_snf(real_T u0, real_T u1)
{
  real_T tmp;
  real_T tmp_0;
  real_T y;
  if (rtIsNaN(u0) || rtIsNaN(u1)) {
    y = (rtNaN);
  } else {
    tmp = fabs(u0);
    tmp_0 = fabs(u1);
    if (rtIsInf(u1)) {
      if (tmp == 1.0) {
        y = 1.0;
      } else if (tmp > 1.0) {
        if (u1 > 0.0) {
          y = (rtInf);
        } else {
          y = 0.0;
        }
      } else if (u1 > 0.0) {
        y = 0.0;
      } else {
        y = (rtInf);
      }
    } else if (tmp_0 == 0.0) {
      y = 1.0;
    } else if (tmp_0 == 1.0) {
      if (u1 > 0.0) {
        y = u0;
      } else {
        y = 1.0 / u0;
      }
    } else if (u1 == 2.0) {
      y = u0 * u0;
    } else if ((u1 == 0.5) && (u0 >= 0.0)) {
      y = sqrt(u0);
    } else if ((u0 < 0.0) && (u1 > floor(u1))) {
      y = (rtNaN);
    } else {
      y = pow(u0, u1);
    }
  }

  return y;
}

/* Output and update for function-call system: '<S6>/Motor_Control.TractionModes.Mot_PHEV.MotTrqHEV' */
static real_T Motor_ControlTractionModesMot_PHEVMotTrqHEV(real_T rtu_MotPwrCmd,
  real_T rtu_MotSpd)
{
  real_T rty_MotTrqCmd_0;
  real_T rtb_Switch_k;

  /* Switch: '<S144>/Switch' incorporates:
   *  Abs: '<S144>/Abs'
   *  Constant: '<S145>/Constant'
   *  Constant: '<S146>/Constant'
   *  Fcn: '<S144>/Fcn'
   *  Logic: '<S144>/Logical Operator'
   *  RelationalOperator: '<S145>/Compare'
   *  RelationalOperator: '<S146>/Compare'
   */
  if ((rtu_MotSpd >= -2.0) && (rtu_MotSpd <= 2.0)) {
    rtb_Switch_k = 4.0 / (3.0 - rt_powd_snf(rtu_MotSpd / 2.0, 2.0));
  } else {
    rtb_Switch_k = fabs(rtu_MotSpd);
  }

  /* End of Switch: '<S144>/Switch' */

  /* Product: '<S28>/Elec_to_MechPwr1' */
  rty_MotTrqCmd_0 = rtu_MotPwrCmd / rtb_Switch_k;
  return rty_MotTrqCmd_0;
}

/* System reset for function-call system: '<S6>/Motor_Control.Mot_ChargingMode.SpdControl' */
static void Motor_ControlMot_ChargingModeSpdControl_Reset
  (DW_Motor_ControlMot_ChargingModeSpdControl *localDW)
{
  /* InitializeConditions for DiscreteIntegrator: '<S126>/Integrator' */
  localDW->Integrator_DSTATE = 0.0;
  localDW->Integrator_PREV_U = 0.0;

  /* InitializeConditions for DiscreteIntegrator: '<S121>/Filter' */
  localDW->Filter_DSTATE = 0.0;
  localDW->Filter_PREV_U = 0.0;
}

/* Enable for function-call system: '<S6>/Motor_Control.Mot_ChargingMode.SpdControl' */
static void Motor_ControlMot_ChargingModeSpdControl_Enable
  (DW_Motor_ControlMot_ChargingModeSpdControl *localDW)
{
  localDW->Motor_ControlMot_ChargingModeSpdControl_RESET_ELAPS_T = true;

  /* Enable for DiscreteIntegrator: '<S126>/Integrator' */
  localDW->Integrator_SYSTEM_ENABLE = 1U;

  /* Enable for DiscreteIntegrator: '<S121>/Filter' */
  localDW->Filter_SYSTEM_ENABLE = 1U;
}

/* Output and update for function-call system: '<S6>/Motor_Control.Mot_ChargingMode.SpdControl' */
static real_T Motor_ControlMot_ChargingModeSpdControl(RT_MODEL * const rtM,
  real_T rtu_EngSpd, real_T rtu_EngSpdCmd,
  DW_Motor_ControlMot_ChargingModeSpdControl *localDW)
{
  real_T rty_MotTrqCmd_0;
  real_T Filter;
  real_T Integrator;
  real_T rtb_DeadZone;
  real_T rtb_FilterCoefficient;
  real_T rtb_IntegralGain;
  uint32_T Motor_ControlMot_ChargingModeSpdControl_ELAPS_T;
  int8_T tmp;
  int8_T tmp_0;
  if (localDW->Motor_ControlMot_ChargingModeSpdControl_RESET_ELAPS_T) {
    Motor_ControlMot_ChargingModeSpdControl_ELAPS_T = 0U;
  } else {
    Motor_ControlMot_ChargingModeSpdControl_ELAPS_T = rtM->Timing.clockTick0 -
      localDW->Motor_ControlMot_ChargingModeSpdControl_PREV_T;
  }

  localDW->Motor_ControlMot_ChargingModeSpdControl_PREV_T =
    rtM->Timing.clockTick0;
  localDW->Motor_ControlMot_ChargingModeSpdControl_RESET_ELAPS_T = false;

  /* Sum: '<S26>/Subtract2' */
  rtb_IntegralGain = rtu_EngSpdCmd - rtu_EngSpd;

  /* DiscreteIntegrator: '<S126>/Integrator' */
  if (localDW->Integrator_SYSTEM_ENABLE != 0) {
    /* DiscreteIntegrator: '<S126>/Integrator' */
    Integrator = localDW->Integrator_DSTATE;
  } else {
    /* DiscreteIntegrator: '<S126>/Integrator' */
    Integrator = 0.01 * (real_T)Motor_ControlMot_ChargingModeSpdControl_ELAPS_T *
      localDW->Integrator_PREV_U + localDW->Integrator_DSTATE;
  }

  /* End of DiscreteIntegrator: '<S126>/Integrator' */

  /* DiscreteIntegrator: '<S121>/Filter' */
  if (localDW->Filter_SYSTEM_ENABLE != 0) {
    /* DiscreteIntegrator: '<S121>/Filter' */
    Filter = localDW->Filter_DSTATE;
  } else {
    /* DiscreteIntegrator: '<S121>/Filter' */
    Filter = 0.01 * (real_T)Motor_ControlMot_ChargingModeSpdControl_ELAPS_T
      * localDW->Filter_PREV_U + localDW->Filter_DSTATE;
  }

  /* End of DiscreteIntegrator: '<S121>/Filter' */

  /* Gain: '<S129>/Filter Coefficient' incorporates:
   *  Gain: '<S119>/Derivative Gain'
   *  Sum: '<S121>/SumD'
   */
  rtb_FilterCoefficient = (0.1 * rtb_IntegralGain - Filter) * 100.0;

  /* Sum: '<S135>/Sum' incorporates:
   *  Gain: '<S131>/Proportional Gain'
   */
  rtb_DeadZone = (2.0 * rtb_IntegralGain + Integrator) + rtb_FilterCoefficient;

  /* Saturate: '<S133>/Saturation' incorporates:
   *  DeadZone: '<S118>/DeadZone'
   */
  if (rtb_DeadZone > 169.559869104117) {
    rty_MotTrqCmd_0 = 169.559869104117;
    rtb_DeadZone -= 169.559869104117;
  } else {
    if (rtb_DeadZone < -169.559869104117) {
      rty_MotTrqCmd_0 = -169.559869104117;
    } else {
      rty_MotTrqCmd_0 = rtb_DeadZone;
    }

    if (rtb_DeadZone >= -169.559869104117) {
      rtb_DeadZone = 0.0;
    } else {
      rtb_DeadZone -= -169.559869104117;
    }
  }

  /* End of Saturate: '<S133>/Saturation' */

  /* Gain: '<S123>/Integral Gain' */
  rtb_IntegralGain *= 0.3;

  /* Update for DiscreteIntegrator: '<S126>/Integrator' */
  localDW->Integrator_SYSTEM_ENABLE = 0U;
  localDW->Integrator_DSTATE = Integrator;

  /* Switch: '<S116>/Switch1' incorporates:
   *  Constant: '<S116>/Clamping_zero'
   *  Constant: '<S116>/Constant'
   *  Constant: '<S116>/Constant2'
   *  RelationalOperator: '<S116>/fix for DT propagation issue'
   */
  if (rtb_DeadZone > 0.0) {
    tmp = 1;
  } else {
    tmp = -1;
  }

  /* Switch: '<S116>/Switch2' incorporates:
   *  Constant: '<S116>/Clamping_zero'
   *  Constant: '<S116>/Constant3'
   *  Constant: '<S116>/Constant4'
   *  RelationalOperator: '<S116>/fix for DT propagation issue1'
   */
  if (rtb_IntegralGain > 0.0) {
    tmp_0 = 1;
  } else {
    tmp_0 = -1;
  }

  /* Switch: '<S116>/Switch' incorporates:
   *  Constant: '<S116>/Clamping_zero'
   *  Logic: '<S116>/AND3'
   *  RelationalOperator: '<S116>/Equal1'
   *  RelationalOperator: '<S116>/Relational Operator'
   *  Switch: '<S116>/Switch1'
   *  Switch: '<S116>/Switch2'
   */
  if ((rtb_DeadZone != 0.0) && (tmp == tmp_0)) {
    /* Update for DiscreteIntegrator: '<S126>/Integrator' incorporates:
     *  Constant: '<S116>/Constant1'
     */
    localDW->Integrator_PREV_U = 0.0;
  } else {
    /* Update for DiscreteIntegrator: '<S126>/Integrator' */
    localDW->Integrator_PREV_U = rtb_IntegralGain;
  }

  /* End of Switch: '<S116>/Switch' */

  /* Update for DiscreteIntegrator: '<S121>/Filter' */
  localDW->Filter_SYSTEM_ENABLE = 0U;
  localDW->Filter_DSTATE = Filter;
  localDW->Filter_PREV_U = rtb_FilterCoefficient;
  return rty_MotTrqCmd_0;
}

/* System reset for function-call system: '<S6>/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch' */
static void Engine_ControlStartingDrivingEngSpdMatchEngMatch_Reset
  (DW_Engine_ControlStartingDrivingEngSpdMatchEngMatch *localDW)
{
  /* InitializeConditions for DiscreteIntegrator: '<S71>/Integrator' */
  localDW->Integrator_DSTATE = 0.0;
  localDW->Integrator_PREV_U = 0.0;

  /* InitializeConditions for DiscreteIntegrator: '<S66>/Filter' */
  localDW->Filter_DSTATE = 0.0;
  localDW->Filter_PREV_U = 0.0;
}

/* Enable for function-call system: '<S6>/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch' */
static void Engine_ControlStartingDrivingEngSpdMatchEngMatch_Enable
  (DW_Engine_ControlStartingDrivingEngSpdMatchEngMatch *localDW)
{
  localDW->Engine_ControlStartingDrivingEngSpdMatchEngMatch_RESET_ELAPS_T = true;

  /* Enable for DiscreteIntegrator: '<S71>/Integrator' */
  localDW->Integrator_SYSTEM_ENABLE = 1U;

  /* Enable for DiscreteIntegrator: '<S66>/Filter' */
  localDW->Filter_SYSTEM_ENABLE = 1U;
}

/* Output and update for function-call system: '<S6>/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch' */
static void Engine_ControlStartingDrivingEngSpdMatchEngMatch(RT_MODEL * const
  rtM, real_T rtu_MotSpd, real_T rtu_EngSpd, real_T *rty_EngTrqCmd, boolean_T
  *rty_CloseCltch, DW_Engine_ControlStartingDrivingEngSpdMatchEngMatch *localDW)
{
  real_T Filter;
  real_T Integrator;
  real_T rtb_Abs_o;
  real_T rtb_FilterCoefficient;
  real_T rtb_IntegralGain;
  uint32_T Engine_ControlStartingDrivingEngSpdMatchEngMatch_ELAPS_T;
  int8_T rtb_Switch1_e;
  int8_T tmp;
  boolean_T rtb_RelationalOperator_i;
  if (localDW->Engine_ControlStartingDrivingEngSpdMatchEngMatch_RESET_ELAPS_T) {
    Engine_ControlStartingDrivingEngSpdMatchEngMatch_ELAPS_T = 0U;
  } else {
    Engine_ControlStartingDrivingEngSpdMatchEngMatch_ELAPS_T =
      rtM->Timing.clockTick0 -
      localDW->Engine_ControlStartingDrivingEngSpdMatchEngMatch_PREV_T;
  }

  localDW->Engine_ControlStartingDrivingEngSpdMatchEngMatch_PREV_T =
    rtM->Timing.clockTick0;
  localDW->Engine_ControlStartingDrivingEngSpdMatchEngMatch_RESET_ELAPS_T =
    false;

  /* Sum: '<S25>/Sum' */
  rtb_Abs_o = rtu_MotSpd - rtu_EngSpd;

  /* DiscreteIntegrator: '<S71>/Integrator' */
  if (localDW->Integrator_SYSTEM_ENABLE != 0) {
    /* DiscreteIntegrator: '<S71>/Integrator' */
    Integrator = localDW->Integrator_DSTATE;
  } else {
    /* DiscreteIntegrator: '<S71>/Integrator' */
    Integrator = 0.01 * (real_T)
      Engine_ControlStartingDrivingEngSpdMatchEngMatch_ELAPS_T
      * localDW->Integrator_PREV_U + localDW->Integrator_DSTATE;
  }

  /* End of DiscreteIntegrator: '<S71>/Integrator' */

  /* DiscreteIntegrator: '<S66>/Filter' */
  if (localDW->Filter_SYSTEM_ENABLE != 0) {
    /* DiscreteIntegrator: '<S66>/Filter' */
    Filter = localDW->Filter_DSTATE;
  } else {
    /* DiscreteIntegrator: '<S66>/Filter' */
    Filter = 0.01 * (real_T)
      Engine_ControlStartingDrivingEngSpdMatchEngMatch_ELAPS_T
      * localDW->Filter_PREV_U + localDW->Filter_DSTATE;
  }

  /* End of DiscreteIntegrator: '<S66>/Filter' */

  /* Gain: '<S74>/Filter Coefficient' incorporates:
   *  Gain: '<S64>/Derivative Gain'
   *  Sum: '<S66>/SumD'
   */
  rtb_FilterCoefficient = (0.1 * rtb_Abs_o - Filter) * 100.0;

  /* Sum: '<S80>/Sum' incorporates:
   *  Gain: '<S76>/Proportional Gain'
   */
  rtb_IntegralGain = (2.0 * rtb_Abs_o + Integrator) + rtb_FilterCoefficient;

  /* Saturate: '<S78>/Saturation' incorporates:
   *  DeadZone: '<S63>/DeadZone'
   */
  if (rtb_IntegralGain > 80.0) {
    *rty_EngTrqCmd = 80.0;
    rtb_IntegralGain -= 80.0;
  } else {
    if (rtb_IntegralGain < 0.0) {
      *rty_EngTrqCmd = 0.0;
    } else {
      *rty_EngTrqCmd = rtb_IntegralGain;
    }

    if (rtb_IntegralGain >= 0.0) {
      rtb_IntegralGain = 0.0;
    }
  }

  /* End of Saturate: '<S78>/Saturation' */

  /* RelationalOperator: '<S61>/Relational Operator' incorporates:
   *  Constant: '<S61>/Clamping_zero'
   */
  rtb_RelationalOperator_i = (rtb_IntegralGain != 0.0);

  /* Switch: '<S61>/Switch1' incorporates:
   *  Constant: '<S61>/Clamping_zero'
   *  Constant: '<S61>/Constant'
   *  Constant: '<S61>/Constant2'
   *  RelationalOperator: '<S61>/fix for DT propagation issue'
   */
  if (rtb_IntegralGain > 0.0) {
    rtb_Switch1_e = 1;
  } else {
    rtb_Switch1_e = -1;
  }

  /* End of Switch: '<S61>/Switch1' */

  /* Gain: '<S68>/Integral Gain' */
  rtb_IntegralGain = 0.3 * rtb_Abs_o;

  /* RelationalOperator: '<S33>/Compare' incorporates:
   *  Abs: '<S25>/Abs'
   *  Constant: '<S33>/Constant'
   */
  *rty_CloseCltch = (fabs(rtb_Abs_o) <= 10.0);

  /* Update for DiscreteIntegrator: '<S71>/Integrator' */
  localDW->Integrator_SYSTEM_ENABLE = 0U;
  localDW->Integrator_DSTATE = Integrator;

  /* Switch: '<S61>/Switch2' incorporates:
   *  Constant: '<S61>/Clamping_zero'
   *  Constant: '<S61>/Constant3'
   *  Constant: '<S61>/Constant4'
   *  RelationalOperator: '<S61>/fix for DT propagation issue1'
   */
  if (rtb_IntegralGain > 0.0) {
    tmp = 1;
  } else {
    tmp = -1;
  }

  /* Switch: '<S61>/Switch' incorporates:
   *  Logic: '<S61>/AND3'
   *  RelationalOperator: '<S61>/Equal1'
   *  Switch: '<S61>/Switch2'
   */
  if (rtb_RelationalOperator_i && (rtb_Switch1_e == tmp)) {
    /* Update for DiscreteIntegrator: '<S71>/Integrator' incorporates:
     *  Constant: '<S61>/Constant1'
     */
    localDW->Integrator_PREV_U = 0.0;
  } else {
    /* Update for DiscreteIntegrator: '<S71>/Integrator' */
    localDW->Integrator_PREV_U = rtb_IntegralGain;
  }

  /* End of Switch: '<S61>/Switch' */

  /* Update for DiscreteIntegrator: '<S66>/Filter' */
  localDW->Filter_SYSTEM_ENABLE = 0U;
  localDW->Filter_DSTATE = Filter;
  localDW->Filter_PREV_U = rtb_FilterCoefficient;
}

/* Output and update for function-call system: '<S6>/Engine_Control.On.Stationary_Charging.EngChrg' */
static void Engine_ControlOnStationary_ChargingEngChrg(real_T rtu_EngPwrCmd,
  real_T *rty_EngTrqCmd, real_T *rty_EngSpdCmd)
{
  /* Gain: '<S24>/rpm_to_rads' incorporates:
   *  Lookup_n-D: '<S24>/OptimalEngineSpeed'
   */
  *rty_EngSpdCmd = 0.10471975511965977 * look1_binlca(rtu_EngPwrCmd,
    rtConstP.pooled20, rtConstP.pooled18, 19U);

  /* Lookup_n-D: '<S24>/OptimalEngineTorque' */
  *rty_EngTrqCmd = look1_binlca(rtu_EngPwrCmd, rtConstP.pooled20,
    rtConstP.pooled19, 19U);
}

/* Output and update for function-call system: '<S6>/Engine_Control.On.PHEV.EngPHEV' */
static real_T Engine_ControlOnPHEVEngPHEV(real_T rtu_EngPwrCmd)
{
  /* Lookup_n-D: '<S23>/OptimalEngineTorque' */
  return look1_binlca(rtu_EngPwrCmd, rtConstP.pooled20, rtConstP.pooled19, 19U);
}

/* Function for Chart: '<Root>/P2 Supervisory Control' */
static void Engine_Control(const real_T *EngOnReq, const real_T *OpMode)
{
  boolean_T guard1;
  guard1 = false;
  switch (rtDW.is_Engine_Control) {
   case IN_EngBrake:
    /* Inport: '<Root>/EngSpdFdbk' */
    if (rtU.EngSpd < 1.0) {
      rtDW.is_Engine_Control = IN_Off_i;

      /* Outport: '<Root>/EngTrqCmd' */
      rtY.EngTrqCmd = 0.0;
      rtDW.EngSpdCmd = 0.0;

      /* Outport: '<Root>/StartCmd' */
      rtY.StartCmd = 0.0;
      rtDW.EngStarted = 0.0;

      /* Outport: '<Root>/Cltch1Cmd' */
      rtY.Cltch1Cmd = 0.0;
    } else {
      /* Outport: '<Root>/EngTrqCmd' */
      rtY.EngTrqCmd = 0.0;
      rtDW.EngSpdCmd = 0.0;
    }
    break;

   case IN_Off_i:
    if (*EngOnReq != 0.0) {
      rtDW.is_Engine_Control = IN_Starting;
      rtDW.is_Starting = IN_CheckPark;
    } else {
      /* Outport: '<Root>/EngTrqCmd' */
      rtY.EngTrqCmd = 0.0;
      rtDW.EngSpdCmd = 0.0;

      /* Outport: '<Root>/StartCmd' */
      rtY.StartCmd = 0.0;
      rtDW.EngStarted = 0.0;

      /* Outport: '<Root>/Cltch1Cmd' */
      rtY.Cltch1Cmd = 0.0;
    }
    break;

   case IN_On:
    if (!(*EngOnReq != 0.0)) {
      if (rtU.Chrg) {
        switch (rtDW.is_On) {
         case IN_PHEV_i:
          rtDW.is_On = IN_NO_ACTIVE_CHILD;
          break;

         case IN_Stationary_Charging:
          rtDW.is_On = IN_NO_ACTIVE_CHILD;
          break;
        }

        rtDW.is_Engine_Control = IN_EngBrake;

        /* Outport: '<Root>/EngTrqCmd' */
        rtY.EngTrqCmd = 0.0;
        rtDW.EngSpdCmd = 0.0;
      } else if (!rtU.Chrg) {
        switch (rtDW.is_On) {
         case IN_PHEV_i:
          rtDW.is_On = IN_NO_ACTIVE_CHILD;
          break;

         case IN_Stationary_Charging:
          rtDW.is_On = IN_NO_ACTIVE_CHILD;
          break;
        }

        rtDW.is_Engine_Control = IN_Off_i;

        /* Outport: '<Root>/EngTrqCmd' */
        rtY.EngTrqCmd = 0.0;
        rtDW.EngSpdCmd = 0.0;

        /* Outport: '<Root>/StartCmd' */
        rtY.StartCmd = 0.0;
        rtDW.EngStarted = 0.0;

        /* Outport: '<Root>/Cltch1Cmd' */
        rtY.Cltch1Cmd = 0.0;
      } else {
        guard1 = true;
      }
    } else {
      guard1 = true;
    }
    break;

   default:
    /* case IN_Starting: */
    if (!(*EngOnReq != 0.0)) {
      switch (rtDW.is_Starting) {
       case IN_Driving_o:
        rtDW.is_Driving_c = IN_NO_ACTIVE_CHILD;
        rtDW.is_Starting = IN_NO_ACTIVE_CHILD;
        break;

       case IN_Stationary:
        rtDW.is_Stationary = IN_NO_ACTIVE_CHILD;
        rtDW.is_Starting = IN_NO_ACTIVE_CHILD;
        break;

       default:
        rtDW.is_Starting = IN_NO_ACTIVE_CHILD;
        break;
      }

      rtDW.is_Engine_Control = IN_Off_i;

      /* Outport: '<Root>/EngTrqCmd' */
      rtY.EngTrqCmd = 0.0;
      rtDW.EngSpdCmd = 0.0;

      /* Outport: '<Root>/StartCmd' */
      rtY.StartCmd = 0.0;
      rtDW.EngStarted = 0.0;

      /* Outport: '<Root>/Cltch1Cmd' */
      rtY.Cltch1Cmd = 0.0;
    } else {
      switch (rtDW.is_Starting) {
       case IN_CheckPark:
        if (rtDW.Park != 0.0) {
          rtDW.is_Starting = IN_Stationary;
          rtDW.is_Stationary = IN_Start;

          /* Outport: '<Root>/Cltch1Cmd' */
          rtY.Cltch1Cmd = 1.0;
        } else if (!rtU.Cltch1State) {
          rtDW.is_Starting = IN_Driving_o;
          rtDW.is_Driving_c = IN_Start;

          /* Outport: '<Root>/EngTrqCmd' */
          rtY.EngTrqCmd = 0.0;
          rtDW.EngSpdCmd = 0.0;

          /* Outport: '<Root>/StartCmd' */
          rtY.StartCmd = 1.0;
        }
        break;

       case IN_Driving_o:
        switch (rtDW.is_Driving_c) {
         case IN_CloseCltch:
          /* Inport: '<Root>/EngSpdFdbk' incorporates:
           *  Constant: '<Root>/Constant6'
           *  Inport: '<Root>/Cltch1State'
           */
          if ((rtU.EngSpd > 20.0) && rtU.Cltch1State) {
            rtDW.is_Driving_c = IN_NO_ACTIVE_CHILD;
            rtDW.is_Starting = IN_NO_ACTIVE_CHILD;
            rtDW.is_Engine_Control = IN_On;
            rtDW.EngStarted = 1.0;
            rtDW.is_On = IN_Stationary_Charging;

            /* Outputs for Function Call SubSystem: '<S6>/Engine_Control.On.Stationary_Charging.EngChrg' */
            /* Outport: '<Root>/EngTrqCmd' */
            Engine_ControlOnStationary_ChargingEngChrg(rtDW.EngPwrCmd,
              &rtY.EngTrqCmd, &rtDW.EngSpdCmd);

            /* End of Outputs for SubSystem: '<S6>/Engine_Control.On.Stationary_Charging.EngChrg' */
          } else {
            /* Outport: '<Root>/EngTrqCmd' */
            rtY.EngTrqCmd = 0.0;

            /* Outport: '<Root>/Cltch1Cmd' */
            rtY.Cltch1Cmd = 1.0;
          }
          break;

         case IN_EngSpdMatch:
          if (rtDW.CloseCltch != 0.0) {
            rtDW.is_Driving_c = IN_CloseCltch;

            /* Outport: '<Root>/EngTrqCmd' */
            rtY.EngTrqCmd = 0.0;

            /* Outport: '<Root>/Cltch1Cmd' */
            rtY.Cltch1Cmd = 1.0;
          } else {
            /* Outputs for Function Call SubSystem: '<S6>/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch' */
            /* Outport: '<Root>/EngTrqCmd' incorporates:
             *  Inport: '<Root>/EngSpdFdbk'
             *  Inport: '<Root>/MotSpd'
             */
            Engine_ControlStartingDrivingEngSpdMatchEngMatch(rtM, rtU.MotSpd,
              rtU.EngSpd, &rtY.EngTrqCmd, &rtDW.Compare,
              &rtDW.Engine_ControlStartingDrivingEngSpdMatchEngMatch_n);

            /* End of Outputs for SubSystem: '<S6>/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch' */
            rtDW.CloseCltch = rtDW.Compare;
          }
          break;

         default:
          /* Inport: '<Root>/EngSpdFdbk' incorporates:
           *  Constant: '<Root>/Constant6'
           */
          /* case IN_Start: */
          if (rtU.EngSpd > 20.0) {
            /* Outport: '<Root>/StartCmd' */
            rtY.StartCmd = 0.0;
            rtDW.is_Driving_c = IN_EngSpdMatch;

            /* SystemReset for Function Call SubSystem: '<S6>/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch' */
            Engine_ControlStartingDrivingEngSpdMatchEngMatch_Reset
              (&rtDW.Engine_ControlStartingDrivingEngSpdMatchEngMatch_n);

            /* End of SystemReset for SubSystem: '<S6>/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch' */

            /* Enable for Function Call SubSystem: '<S6>/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch' */
            Engine_ControlStartingDrivingEngSpdMatchEngMatch_Enable
              (&rtDW.Engine_ControlStartingDrivingEngSpdMatchEngMatch_n);

            /* End of Enable for SubSystem: '<S6>/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch' */

            /* Outputs for Function Call SubSystem: '<S6>/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch' */
            /* Outport: '<Root>/EngTrqCmd' incorporates:
             *  Inport: '<Root>/MotSpd'
             */
            Engine_ControlStartingDrivingEngSpdMatchEngMatch(rtM, rtU.MotSpd,
              rtU.EngSpd, &rtY.EngTrqCmd, &rtDW.Compare,
              &rtDW.Engine_ControlStartingDrivingEngSpdMatchEngMatch_n);

            /* End of Outputs for SubSystem: '<S6>/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch' */
            rtDW.CloseCltch = rtDW.Compare;
          } else {
            /* Outport: '<Root>/EngTrqCmd' */
            rtY.EngTrqCmd = 0.0;
            rtDW.EngSpdCmd = 0.0;

            /* Outport: '<Root>/StartCmd' */
            rtY.StartCmd = 1.0;
          }
          break;
        }
        break;

       default:
        /* Inport: '<Root>/EngSpdFdbk' incorporates:
         *  Constant: '<Root>/Constant6'
         */
        /* case IN_Stationary: */
        if (rtU.EngSpd > 20.0) {
          switch (rtDW.is_Stationary) {
           case IN_LowSOC_Start:
            /* Outport: '<Root>/StartCmd' */
            rtY.StartCmd = 0.0;
            rtDW.is_Stationary = IN_NO_ACTIVE_CHILD;
            break;

           case IN_MotorStart:
            rtDW.is_Stationary = IN_NO_ACTIVE_CHILD;
            break;

           default:
            rtDW.is_Stationary = IN_NO_ACTIVE_CHILD;
            break;
          }

          rtDW.is_Starting = IN_NO_ACTIVE_CHILD;
          rtDW.is_Engine_Control = IN_On;
          rtDW.EngStarted = 1.0;
          rtDW.is_On = IN_Stationary_Charging;

          /* Outputs for Function Call SubSystem: '<S6>/Engine_Control.On.Stationary_Charging.EngChrg' */
          /* Outport: '<Root>/EngTrqCmd' */
          Engine_ControlOnStationary_ChargingEngChrg(rtDW.EngPwrCmd,
            &rtY.EngTrqCmd, &rtDW.rpm_to_rads);

          /* End of Outputs for SubSystem: '<S6>/Engine_Control.On.Stationary_Charging.EngChrg' */
          rtDW.EngSpdCmd = rtDW.rpm_to_rads;
        } else {
          switch (rtDW.is_Stationary) {
           case IN_LowSOC_Start:
           case IN_MotorStart:
            break;

           default:
            /* Inport: '<Root>/Cltch1State' incorporates:
             *  Inport: '<Root>/TransGear'
             */
            /* case IN_Start: */
            if (rtU.Cltch1State && (rtU.TransGear == 0.0)) {
              /* Inport: '<Root>/BattSoc' incorporates:
               *  Constant: '<Root>/Constant1'
               */
              if (rtU.SOC < 50.0) {
                rtDW.is_Stationary = IN_LowSOC_Start;

                /* Outport: '<Root>/EngTrqCmd' */
                rtY.EngTrqCmd = 0.0;
                rtDW.EngSpdCmd = 0.0;

                /* Outport: '<Root>/StartCmd' */
                rtY.StartCmd = 1.0;
              } else {
                rtDW.is_Stationary = IN_MotorStart;

                /* Outport: '<Root>/EngTrqCmd' */
                rtY.EngTrqCmd = 0.0;

                /* Constant: '<Root>/Constant4' */
                rtDW.EngSpdCmd = 78.539816339744831;
              }

              /* End of Inport: '<Root>/BattSoc' */
            }
            break;
          }
        }
        break;
      }
    }
    break;
  }

  if (guard1) {
    if (rtDW.is_On == IN_PHEV_i) {
      if ((rtDW.Park != 0.0) && (*OpMode == 9.0)) {
        rtDW.is_On = IN_Stationary_Charging;

        /* Outputs for Function Call SubSystem: '<S6>/Engine_Control.On.Stationary_Charging.EngChrg' */
        /* Outport: '<Root>/EngTrqCmd' */
        Engine_ControlOnStationary_ChargingEngChrg(rtDW.EngPwrCmd,
          &rtY.EngTrqCmd, &rtDW.EngSpdCmd);

        /* End of Outputs for SubSystem: '<S6>/Engine_Control.On.Stationary_Charging.EngChrg' */
      } else {
        /* Outputs for Function Call SubSystem: '<S6>/Engine_Control.On.PHEV.EngPHEV' */
        /* Outport: '<Root>/EngTrqCmd' */
        rtY.EngTrqCmd = Engine_ControlOnPHEVEngPHEV(rtDW.EngPwrCmd);

        /* End of Outputs for SubSystem: '<S6>/Engine_Control.On.PHEV.EngPHEV' */
      }

      /* case IN_Stationary_Charging: */
    } else if (!(rtDW.Park != 0.0)) {
      rtDW.is_On = IN_PHEV_i;

      /* Outputs for Function Call SubSystem: '<S6>/Engine_Control.On.PHEV.EngPHEV' */
      /* Outport: '<Root>/EngTrqCmd' */
      rtY.EngTrqCmd = Engine_ControlOnPHEVEngPHEV(rtDW.EngPwrCmd);

      /* End of Outputs for SubSystem: '<S6>/Engine_Control.On.PHEV.EngPHEV' */
    } else {
      /* Outputs for Function Call SubSystem: '<S6>/Engine_Control.On.Stationary_Charging.EngChrg' */
      /* Outport: '<Root>/EngTrqCmd' */
      Engine_ControlOnStationary_ChargingEngChrg(rtDW.EngPwrCmd, &rtY.EngTrqCmd,
        &rtDW.EngSpdCmd);

      /* End of Outputs for SubSystem: '<S6>/Engine_Control.On.Stationary_Charging.EngChrg' */
    }
  }
}

/* Model step function */
void HevP2PowertrainController_step(void)
{
  /* Gain: '<S4>/Gain' incorporates:
   *  Constant: '<S4>/Trans Gear Ratios'
   *  Inport: '<Root>/TransGear'
   *  MultiPortSwitch: '<S4>/Multiport Switch'
   */
  rtDW.Gain = 3.32 * rtConstP.TransGearRatios_Value[(int32_T)rtU.TransGear];

  /* Product: '<S2>/Product' incorporates:
   *  Constant: '<S2>/MaxDischrg'
   *  Inport: '<Root>/BattSoc'
   *  Lookup_n-D: '<S2>/DischrgLmt'
   */
  rtDW.Product_a = look1_binlca(rtU.SOC, rtConstP.pooled23,
    rtConstP.DischrgLmt_tableData, 10U) * 46000.0;

  /* Product: '<S2>/Product1' incorporates:
   *  Constant: '<S2>/MaxChrg'
   *  Inport: '<Root>/BattSoc'
   *  Lookup_n-D: '<S2>/ChrgLmt'
   */
  rtDW.Product1 = look1_binlca(rtU.SOC, rtConstP.pooled23, rtConstP.pooled24,
    10U) * -30000.0;

  /* Gain: '<S1>/rads_to_rpm' incorporates:
   *  DiscreteTransferFcn: '<S1>/Filter MotSpd - tau 0.1s'
   */
  rtDW.rads_to_rpm = 0.09516 * rtDW.FilterMotSpdtau01s_states *
    9.5492965855137211;

  /* Product: '<S1>/Product1' incorporates:
   *  Gain: '<S15>/rads_to_rpm'
   *  Inport: '<Root>/AccelPdl'
   *  Lookup_n-D: '<S1>/MaxMotTrqVsSpd'
   *  Lookup_n-D: '<S1>/OptimalEngineTorque'
   *  Sum: '<S1>/Add'
   */
  rtDW.rads_to_rpm = (look1_binlca(rtDW.rads_to_rpm, rtConstP.pooled18,
    rtConstP.pooled19, 19U) + look1_binlca(rtDW.rads_to_rpm, rtConstP.pooled6,
    rtConstP.pooled22, 13U)) * rtU.AccelPdl;

  /* Chart: '<Root>/P2 Supervisory Control' incorporates:
   *  Constant: '<Root>/Constant5'
   *  Constant: '<Root>/Constant7'
   *  Constant: '<Root>/Constant8'
   *  Constant: '<S8>/BattCap_As'
   *  Gain: '<S8>/Gain1'
   *  Inport: '<Root>/BattSoc'
   *  Inport: '<Root>/BattV'
   *  Inport: '<Root>/Chrg'
   *  Inport: '<Root>/EngSpdFdbk'
   *  Inport: '<Root>/EngTrqOut'
   *  Inport: '<Root>/MotSpd'
   *  Inport: '<Root>/TransGear'
   *  Inport: '<Root>/VehSpdFdbk'
   *  Logic: '<S29>/Logical Operator'
   *  Lookup_n-D: '<Root>/ChargeFactor'
   *  Product: '<S8>/Product'
   */
  if (rtDW.is_active_c2_HevP2PowertrainController == 0) {
    rtDW.is_active_c2_HevP2PowertrainController = 1U;
    rtDW.is_Operating_Modes = IN_Driving;

    /* SystemReset for Function Call SubSystem: '<S6>/Operating_Modes.Driving.EngOnCalc_Drive' */
    /* InitializeConditions for UnitDelay: '<S151>/Unit Delay' */
    rtDW.UnitDelay_DSTATE = false;

    /* SystemReset for Chart: '<S147>/Timer' */
    rtDW.temporalCounter_i1_e = 0U;
    rtDW.Out_l = 0.0;
    rtDW.is_active_c1_HevP2PowertrainController = 0U;
    rtDW.is_c1_HevP2PowertrainController = IN_NO_ACTIVE_CHILD;

    /* SystemReset for Chart: '<S148>/Timer' */
    rtDW.temporalCounter_i1 = 0U;
    rtDW.Out = 0.0;
    rtDW.is_active_c8_HevP2PowertrainController = 0U;
    rtDW.is_c8_HevP2PowertrainController = IN_NO_ACTIVE_CHILD;

    /* End of SystemReset for SubSystem: '<S6>/Operating_Modes.Driving.EngOnCalc_Drive' */

    /* Enable for Function Call SubSystem: '<S6>/Operating_Modes.Driving.EngOnCalc_Drive' */
    /* Enable for Chart: '<S147>/Timer' */
    rtDW.previousTicks_o = rtM->Timing.clockTick0;

    /* Enable for Chart: '<S148>/Timer' */
    rtDW.previousTicks = rtM->Timing.clockTick0;

    /* End of Enable for SubSystem: '<S6>/Operating_Modes.Driving.EngOnCalc_Drive' */
    rtDW.is_Driving = IN_EV;
    rtDW.is_Motor_Control = IN_TractionModes;
    rtDW.is_TractionModes = IN_Mot_EV;
    rtDW.is_Engine_Control = IN_Off_i;

    /* Outport: '<Root>/EngTrqCmd' */
    rtY.EngTrqCmd = 0.0;
    rtDW.EngSpdCmd = 0.0;

    /* Outport: '<Root>/StartCmd' */
    rtY.StartCmd = 0.0;
    rtDW.EngStarted = 0.0;

    /* Outport: '<Root>/Cltch1Cmd' */
    rtY.Cltch1Cmd = 0.0;
  } else {
    rtDW.PwrCmd = rtDW.rads_to_rpm * rtU.MotSpd;

    /*  Total Pwr Cmd of actuators at pre-transmission location */
    rtDW.ChrgPwr = ((0.6 - 811.5 * rtU.VehSpd * rtU.VehSpd * 0.2337 / (19080.0 *
      rtU.BattV * (0.01 * rtU.SOC))) - rtU.SOC / 100.0) * -look1_binlca
      (rtU.VehSpd, rtConstP.ChargeFactor_bp01Data,
       rtConstP.ChargeFactor_tableData, 1U);

    /*  negative means Charging needed  */
    if (rtDW.is_Operating_Modes == IN_Driving) {
      if (rtU.Chrg) {
        if (rtDW.is_Driving == IN_PHEV) {
          rtDW.EngPwrCmd = 0.0;
          rtDW.MotPwrCmd = 0.0;
          rtDW.is_Driving = IN_NO_ACTIVE_CHILD;
        } else {
          rtDW.is_Driving = IN_NO_ACTIVE_CHILD;
        }

        /* Disable for Function Call SubSystem: '<S6>/Operating_Modes.Driving.EngOnCalc_Drive' */
        /* Disable for Chart: '<S147>/Timer' */
        rtDW.elapsedTicks_m = rtM->Timing.clockTick0 - rtDW.previousTicks_o;
        rtDW.previousTicks_o = rtM->Timing.clockTick0;
        if (rtDW.temporalCounter_i1_e + rtDW.elapsedTicks_m <= 63U) {
          rtDW.temporalCounter_i1_e = (uint8_T)(rtDW.temporalCounter_i1_e +
            rtDW.elapsedTicks_m);
        } else {
          rtDW.temporalCounter_i1_e = 63U;
        }

        /* End of Disable for Chart: '<S147>/Timer' */

        /* Disable for Chart: '<S148>/Timer' */
        rtDW.elapsedTicks_m = rtM->Timing.clockTick0 - rtDW.previousTicks;
        rtDW.previousTicks = rtM->Timing.clockTick0;
        if (rtDW.temporalCounter_i1 + rtDW.elapsedTicks_m <= 127U) {
          rtDW.temporalCounter_i1 = (uint8_T)(rtDW.temporalCounter_i1 +
            rtDW.elapsedTicks_m);
        } else {
          rtDW.temporalCounter_i1 = 127U;
        }

        /* End of Disable for Chart: '<S148>/Timer' */
        /* End of Disable for SubSystem: '<S6>/Operating_Modes.Driving.EngOnCalc_Drive' */
        rtDW.is_Operating_Modes = IN_Stationary_Charging;
        rtDW.Park = 1.0;

        /* Outport: '<Root>/Neutral' */
        rtY.Neutral = 1.0;

        /* Outputs for Function Call SubSystem: '<S6>/Operating_Modes.Stationary_Charging.EngOnCalc_Stationary' */
        Operating_ModesStationary_ChargingEngOnCalc_Stationary(rtU.SOC,
          &rtDW.Relay,
          &rtDW.Operating_ModesStationary_ChargingEngOnCalc_Stationary_e);

        /* End of Outputs for SubSystem: '<S6>/Operating_Modes.Stationary_Charging.EngOnCalc_Stationary' */
        rtDW.is_Stationary_Charging = IN_Off;
        rtDW.OpMode = 7.0;
      } else {
        /* Outputs for Function Call SubSystem: '<S6>/Operating_Modes.Driving.EngOnCalc_Drive' */
        /* RelationalOperator: '<S147>/Relational Operator1' incorporates:
         *  Inport: '<Root>/BattPwr'
         */
        rtDW.RelationalOperator1 = (rtU.BattPwr >= rtDW.Product_a);

        /* Chart: '<S147>/Timer' */
        rtDW.elapsedTicks_m = rtM->Timing.clockTick0 - rtDW.previousTicks_o;
        rtDW.previousTicks_o = rtM->Timing.clockTick0;
        if (rtDW.temporalCounter_i1_e + rtDW.elapsedTicks_m <= 63U) {
          rtDW.temporalCounter_i1_e = (uint8_T)(rtDW.temporalCounter_i1_e +
            rtDW.elapsedTicks_m);
        } else {
          rtDW.temporalCounter_i1_e = 63U;
        }

        if (rtDW.is_active_c1_HevP2PowertrainController == 0) {
          rtDW.is_active_c1_HevP2PowertrainController = 1U;
          rtDW.is_c1_HevP2PowertrainController = IN_StartTimer;
        } else {
          switch (rtDW.is_c1_HevP2PowertrainController) {
           case IN_StartTimer:
            if (rtDW.RelationalOperator1) {
              rtDW.temporalCounter_i1_e = 0U;
              rtDW.is_c1_HevP2PowertrainController = IN_Wait;
            } else {
              rtDW.Out_l = 0.0;
            }
            break;

           case IN_TimerDone:
            if (!rtDW.RelationalOperator1) {
              rtDW.is_c1_HevP2PowertrainController = IN_StartTimer;
            } else {
              rtDW.Out_l = 1.0;
            }
            break;

           default:
            /* case IN_Wait: */
            if (!rtDW.RelationalOperator1) {
              rtDW.is_c1_HevP2PowertrainController = IN_StartTimer;
            } else if (rtDW.temporalCounter_i1_e >= 50) {
              rtDW.is_c1_HevP2PowertrainController = IN_TimerDone;
            } else {
              rtDW.Out_l = 0.0;
            }
            break;
          }
        }

        /* End of Chart: '<S147>/Timer' */

        /* Switch: '<S149>/Switch2' incorporates:
         *  RelationalOperator: '<S149>/LowerRelop1'
         *  RelationalOperator: '<S149>/UpperRelop'
         *  Switch: '<S149>/Switch'
         */
        if (rtDW.ChrgPwr > rtDW.Product_a) {
          rtDW.Relay = rtDW.Product_a;
        } else if (rtDW.ChrgPwr < rtDW.Product1) {
          /* Switch: '<S149>/Switch' */
          rtDW.Relay = rtDW.Product1;
        } else {
          rtDW.Relay = rtDW.ChrgPwr;
        }

        /* Sum: '<S29>/Subtract' incorporates:
         *  Constant: '<S29>/Constant'
         *  Switch: '<S149>/Switch2'
         */
        rtDW.Relay = (rtDW.PwrCmd - rtDW.Relay) - 11408.0;

        /* Switch: '<S151>/Switch' incorporates:
         *  Constant: '<S151>/Upper Limit'
         *  Constant: '<S151>/on'
         *  Logic: '<S151>/Logical Operator'
         *  Logic: '<S151>/Logical Operator1'
         *  RelationalOperator: '<S151>/Relational Operator'
         *  RelationalOperator: '<S151>/Relational Operator1'
         *  RelationalOperator: '<S153>/Compare'
         *  RelationalOperator: '<S154>/Compare'
         *  UnitDelay: '<S151>/Unit Delay'
         */
        if ((rtDW.Relay > 0.0) && (!rtDW.UnitDelay_DSTATE)) {
          rtDW.RelationalOperator1 = true;
        } else {
          rtDW.RelationalOperator1 = (((!(rtDW.Relay <= -11408.0)) ||
            (!rtDW.UnitDelay_DSTATE)) && rtDW.UnitDelay_DSTATE);
        }

        /* End of Switch: '<S151>/Switch' */

        /* Chart: '<S148>/Timer' */
        rtDW.elapsedTicks_m = rtM->Timing.clockTick0 - rtDW.previousTicks;
        rtDW.previousTicks = rtM->Timing.clockTick0;
        if (rtDW.temporalCounter_i1 + rtDW.elapsedTicks_m <= 127U) {
          rtDW.temporalCounter_i1 = (uint8_T)(rtDW.temporalCounter_i1 +
            rtDW.elapsedTicks_m);
        } else {
          rtDW.temporalCounter_i1 = 127U;
        }

        if (rtDW.is_active_c8_HevP2PowertrainController == 0) {
          rtDW.is_active_c8_HevP2PowertrainController = 1U;
          rtDW.is_c8_HevP2PowertrainController = IN_StartTimer;
        } else {
          switch (rtDW.is_c8_HevP2PowertrainController) {
           case IN_StartTimer:
            if (rtDW.RelationalOperator1) {
              rtDW.temporalCounter_i1 = 0U;
              rtDW.is_c8_HevP2PowertrainController = IN_Wait;
            } else {
              rtDW.Out = 0.0;
            }
            break;

           case IN_TimerDone:
            if ((!rtDW.RelationalOperator1) && (rtDW.temporalCounter_i1 >= 100))
            {
              rtDW.is_c8_HevP2PowertrainController = IN_StartTimer;
            } else {
              rtDW.Out = 1.0;
            }
            break;

           default:
            /* case IN_Wait: */
            if (!rtDW.RelationalOperator1) {
              rtDW.is_c8_HevP2PowertrainController = IN_StartTimer;
            } else if (rtDW.temporalCounter_i1 >= 100) {
              rtDW.temporalCounter_i1 = 0U;
              rtDW.is_c8_HevP2PowertrainController = IN_TimerDone;
            } else {
              rtDW.Out = 0.0;
            }
            break;
          }
        }

        /* End of Chart: '<S148>/Timer' */

        /* Logic: '<S29>/Logical Operator' */
        rtDW.LogicalOperator = ((rtDW.Out != 0.0) || (rtDW.Out_l != 0.0));

        /* Update for UnitDelay: '<S151>/Unit Delay' */
        rtDW.UnitDelay_DSTATE = rtDW.RelationalOperator1;
        rtDW.Relay = ((rtDW.Out != 0.0) || (rtDW.Out_l != 0.0));

        /* End of Outputs for SubSystem: '<S6>/Operating_Modes.Driving.EngOnCalc_Drive' */
        switch (rtDW.is_Driving) {
         case IN_EV:
          if (rtDW.LogicalOperator) {
            rtDW.is_Driving = IN_Wait;
            rtDW.OpMode = 2.0;
          } else {
            rtDW.OpMode = 1.0;
          }
          break;

         case IN_PHEV:
          if (!rtDW.LogicalOperator) {
            rtDW.EngPwrCmd = 0.0;
            rtDW.MotPwrCmd = 0.0;
            rtDW.is_Driving = IN_EV;
            rtDW.OpMode = 1.0;
          } else {
            rtDW.OpMode = 3.0;

            /* Outputs for Function Call SubSystem: '<S6>/Operating_Modes.Driving.PHEV.PHEV' */
            Operating_ModesDrivingPHEVPHEV(rtDW.rads_to_rpm, rtU.MotSpd,
              rtDW.PwrCmd, rtU.EngTrqOut, rtDW.ChrgPwr, rtDW.Product1,
              rtDW.Product_a, &rtDW.MotPwrCmd, &rtDW.EngPwrCmd);

            /* End of Outputs for SubSystem: '<S6>/Operating_Modes.Driving.PHEV.PHEV' */
          }
          break;

         default:
          /* case IN_Wait: */
          if (rtDW.EngStarted != 0.0) {
            rtDW.is_Driving = IN_PHEV;
            rtDW.OpMode = 3.0;

            /* Outputs for Function Call SubSystem: '<S6>/Operating_Modes.Driving.PHEV.PHEV' */
            Operating_ModesDrivingPHEVPHEV(rtDW.rads_to_rpm, rtU.MotSpd,
              rtDW.PwrCmd, rtU.EngTrqOut, rtDW.ChrgPwr, rtDW.Product1,
              rtDW.Product_a, &rtDW.MotPwrCmd, &rtDW.EngPwrCmd);

            /* End of Outputs for SubSystem: '<S6>/Operating_Modes.Driving.PHEV.PHEV' */
          } else if (!rtDW.LogicalOperator) {
            rtDW.is_Driving = IN_EV;
            rtDW.OpMode = 1.0;
          } else {
            rtDW.OpMode = 2.0;
          }
          break;
        }
      }
    } else {
      /* case IN_Stationary_Charging: */
      rtDW.Park = 1.0;

      /* Outport: '<Root>/Neutral' */
      rtY.Neutral = 1.0;

      /* Outputs for Function Call SubSystem: '<S6>/Operating_Modes.Stationary_Charging.EngOnCalc_Stationary' */
      Operating_ModesStationary_ChargingEngOnCalc_Stationary(rtU.SOC,
        &rtDW.Relay,
        &rtDW.Operating_ModesStationary_ChargingEngOnCalc_Stationary_e);

      /* End of Outputs for SubSystem: '<S6>/Operating_Modes.Stationary_Charging.EngOnCalc_Stationary' */
      switch (rtDW.is_Stationary_Charging) {
       case IN_Charging:
        if (!(rtDW.Relay != 0.0)) {
          rtDW.EngPwrCmd = 0.0;
          rtDW.is_Stationary_Charging = IN_Eng_Brake;
          rtDW.OpMode = 10.0;
        } else {
          rtDW.OpMode = 9.0;

          /* Outputs for Function Call SubSystem: '<S6>/Operating_Modes.Stationary_Charging.Charging.ChargePowerCalc' */
          rtDW.EngPwrCmd =
            Operating_ModesStationary_ChargingChargingChargePowerCalc
            (rtDW.Product1);

          /* End of Outputs for SubSystem: '<S6>/Operating_Modes.Stationary_Charging.Charging.ChargePowerCalc' */
        }
        break;

       case IN_Eng_Brake:
        if (rtU.EngSpd < 1.0) {
          rtDW.is_Stationary_Charging = IN_Off;
          rtDW.OpMode = 7.0;
        } else {
          rtDW.OpMode = 10.0;
        }
        break;

       case IN_Eng_Start:
        if (rtDW.EngStarted != 0.0) {
          rtDW.is_Stationary_Charging = IN_Charging;
          rtDW.OpMode = 9.0;

          /* Outputs for Function Call SubSystem: '<S6>/Operating_Modes.Stationary_Charging.Charging.ChargePowerCalc' */
          rtDW.EngPwrCmd =
            Operating_ModesStationary_ChargingChargingChargePowerCalc
            (rtDW.Product1);

          /* End of Outputs for SubSystem: '<S6>/Operating_Modes.Stationary_Charging.Charging.ChargePowerCalc' */
        } else {
          rtDW.OpMode = 8.0;
        }
        break;

       default:
        /* case IN_Off: */
        if (!rtU.Chrg) {
          rtDW.is_Stationary_Charging = IN_NO_ACTIVE_CHILD;
          rtDW.Park = 0.0;

          /* Outport: '<Root>/Neutral' */
          rtY.Neutral = 0.0;
          rtDW.is_Operating_Modes = IN_Driving;

          /* SystemReset for Function Call SubSystem: '<S6>/Operating_Modes.Driving.EngOnCalc_Drive' */
          /* InitializeConditions for UnitDelay: '<S151>/Unit Delay' */
          rtDW.UnitDelay_DSTATE = false;

          /* SystemReset for Chart: '<S147>/Timer' */
          rtDW.temporalCounter_i1_e = 0U;
          rtDW.Out_l = 0.0;
          rtDW.is_active_c1_HevP2PowertrainController = 0U;
          rtDW.is_c1_HevP2PowertrainController = IN_NO_ACTIVE_CHILD;

          /* SystemReset for Chart: '<S148>/Timer' */
          rtDW.temporalCounter_i1 = 0U;
          rtDW.Out = 0.0;
          rtDW.is_active_c8_HevP2PowertrainController = 0U;
          rtDW.is_c8_HevP2PowertrainController = IN_NO_ACTIVE_CHILD;

          /* End of SystemReset for SubSystem: '<S6>/Operating_Modes.Driving.EngOnCalc_Drive' */

          /* Enable for Function Call SubSystem: '<S6>/Operating_Modes.Driving.EngOnCalc_Drive' */
          /* Enable for Chart: '<S147>/Timer' */
          rtDW.previousTicks_o = rtM->Timing.clockTick0;

          /* Enable for Chart: '<S148>/Timer' */
          rtDW.previousTicks = rtM->Timing.clockTick0;

          /* End of Enable for SubSystem: '<S6>/Operating_Modes.Driving.EngOnCalc_Drive' */
          rtDW.is_Driving = IN_EV;
          rtDW.OpMode = 1.0;
        } else if ((rtDW.Relay != 0.0) && (rtU.TransGear == 0.0)) {
          rtDW.is_Stationary_Charging = IN_Eng_Start;
          rtDW.OpMode = 8.0;
        } else {
          rtDW.OpMode = 7.0;
        }
        break;
      }
    }

    if (rtDW.is_Motor_Control == IN_Mot_ChargingMode) {
      if (rtDW.OpMode == 7.0) {
        rtDW.is_Motor_Control = IN_TractionModes;
        rtDW.is_TractionModes = IN_Mot_EV;
      } else {
        /* Outputs for Function Call SubSystem: '<S6>/Motor_Control.Mot_ChargingMode.SpdControl' */
        rtDW.rads_to_rpm = Motor_ControlMot_ChargingModeSpdControl(rtM,
          rtU.EngSpd, rtDW.EngSpdCmd,
          &rtDW.Motor_ControlMot_ChargingModeSpdControl_b);

        /* End of Outputs for SubSystem: '<S6>/Motor_Control.Mot_ChargingMode.SpdControl' */
      }

      /* case IN_TractionModes: */
    } else if (rtDW.OpMode == 8.0) {
      switch (rtDW.is_TractionModes) {
       case IN_Mot_EV:
        rtDW.is_TractionModes = IN_NO_ACTIVE_CHILD;
        break;

       case IN_Mot_PHEV:
        rtDW.is_TractionModes = IN_NO_ACTIVE_CHILD;
        break;
      }

      rtDW.is_Motor_Control = IN_Mot_ChargingMode;

      /* SystemReset for Function Call SubSystem: '<S6>/Motor_Control.Mot_ChargingMode.SpdControl' */
      Motor_ControlMot_ChargingModeSpdControl_Reset
        (&rtDW.Motor_ControlMot_ChargingModeSpdControl_b);

      /* End of SystemReset for SubSystem: '<S6>/Motor_Control.Mot_ChargingMode.SpdControl' */

      /* Enable for Function Call SubSystem: '<S6>/Motor_Control.Mot_ChargingMode.SpdControl' */
      Motor_ControlMot_ChargingModeSpdControl_Enable
        (&rtDW.Motor_ControlMot_ChargingModeSpdControl_b);

      /* End of Enable for SubSystem: '<S6>/Motor_Control.Mot_ChargingMode.SpdControl' */

      /* Outputs for Function Call SubSystem: '<S6>/Motor_Control.Mot_ChargingMode.SpdControl' */
      rtDW.rads_to_rpm = Motor_ControlMot_ChargingModeSpdControl(rtM, rtU.EngSpd,
        rtDW.EngSpdCmd, &rtDW.Motor_ControlMot_ChargingModeSpdControl_b);

      /* End of Outputs for SubSystem: '<S6>/Motor_Control.Mot_ChargingMode.SpdControl' */
    } else if (rtDW.is_TractionModes == IN_Mot_EV) {
      if (rtDW.OpMode == 3.0) {
        rtDW.is_TractionModes = IN_Mot_PHEV;

        /* Outputs for Function Call SubSystem: '<S6>/Motor_Control.TractionModes.Mot_PHEV.MotTrqHEV' */
        rtDW.rads_to_rpm = Motor_ControlTractionModesMot_PHEVMotTrqHEV
          (rtDW.MotPwrCmd, rtU.MotSpd);

        /* End of Outputs for SubSystem: '<S6>/Motor_Control.TractionModes.Mot_PHEV.MotTrqHEV' */
      }

      /* case IN_Mot_PHEV: */
    } else if ((rtDW.OpMode == 1.0) || (rtDW.OpMode == 2.0)) {
      rtDW.is_TractionModes = IN_Mot_EV;
    } else {
      /* Outputs for Function Call SubSystem: '<S6>/Motor_Control.TractionModes.Mot_PHEV.MotTrqHEV' */
      rtDW.rads_to_rpm = Motor_ControlTractionModesMot_PHEVMotTrqHEV
        (rtDW.MotPwrCmd, rtU.MotSpd);

      /* End of Outputs for SubSystem: '<S6>/Motor_Control.TractionModes.Mot_PHEV.MotTrqHEV' */
    }

    Engine_Control(&rtDW.Relay, &rtDW.OpMode);
  }

  /* End of Chart: '<Root>/P2 Supervisory Control' */

  /* Switch: '<S3>/Switch' incorporates:
   *  Constant: '<S3>/Constant1'
   *  Inport: '<Root>/DecelPdl'
   */
  if (rtDW.Park > 0.0) {
    rtDW.Relay = 1.0;
  } else {
    rtDW.Relay = rtU.DecelPdl;
  }

  /* Product: '<S156>/Product2' incorporates:
   *  Constant: '<S156>/Constant'
   *  Constant: '<S3>/Constant'
   *  Product: '<S3>/Product1'
   *  Switch: '<S3>/Switch'
   */
  rtDW.PwrCmd = rtDW.Relay * 8.3E+6 * 0.00082466807156732073;

  /* Product: '<S156>/MotTrq_to_WhlTrq' incorporates:
   *  Gain: '<S156>/rads_to_rpm'
   *  Inport: '<Root>/MotSpd'
   *  Lookup_n-D: '<S156>/MaxMotTrqVsSpd'
   */
  rtDW.ChrgPwr = look1_binlca(9.5492965855137211 * rtU.MotSpd, rtConstP.pooled6,
    rtConstP.pooled22, 13U) * rtDW.Gain;

  /* MinMax: '<S156>/MinMax' */
  if ((rtDW.PwrCmd <= rtDW.ChrgPwr) || rtIsNaN(rtDW.ChrgPwr)) {
    rtDW.ChrgPwr = rtDW.PwrCmd;
  }

  /* Product: '<S156>/Product3' incorporates:
   *  Inport: '<Root>/BattSoc'
   *  Inport: '<Root>/VehSpdFdbk'
   *  Lookup_n-D: '<S156>/ChrgLmt'
   *  Lookup_n-D: '<S156>/RegenBrakingCutoff'
   *  MinMax: '<S156>/MinMax'
   *  Product: '<S156>/Product1'
   */
  rtDW.ChrgPwr *= look1_binlca(rtU.VehSpd, rtConstP.RegenBrakingCutoff_bp01Data,
    rtConstP.RegenBrakingCutoff_tableData, 1U) * look1_binlca(rtU.SOC,
    rtConstP.pooled23, rtConstP.pooled24, 10U);

  /* Switch: '<S5>/Accel Decel Switch' incorporates:
   *  Constant: '<S11>/Constant'
   *  Constant: '<S9>/Constant'
   *  Gain: '<S156>/Gain'
   *  Inport: '<Root>/AccelPdl'
   *  Logic: '<S5>/Logical Operator'
   *  Product: '<S156>/Divide'
   *  RelationalOperator: '<S11>/Compare'
   *  RelationalOperator: '<S9>/Compare'
   */
  if ((!(rtU.AccelPdl > 0.0)) && (!(rtDW.Park == 1.0))) {
    rtDW.rads_to_rpm = -(rtDW.ChrgPwr / rtDW.Gain);
  }

  /* End of Switch: '<S5>/Accel Decel Switch' */

  /* Switch: '<S10>/Switch1' incorporates:
   *  Abs: '<S10>/Abs'
   *  Constant: '<S13>/Constant'
   *  Inport: '<Root>/MotSpd'
   *  RelationalOperator: '<S13>/Compare'
   */
  if (!(fabs(rtU.MotSpd) < 2.0)) {
    /* Switch: '<S14>/Switch2' incorporates:
     *  Constant: '<S14>/Constant1'
     *  Constant: '<S14>/Constant2'
     *  Product: '<S14>/Product'
     */
    if (rtU.MotSpd * rtDW.rads_to_rpm >= 0.0) {
      rtDW.i = -1;
    } else {
      rtDW.i = 1;
    }

    /* Math: '<S14>/Math Function' incorporates:
     *  Abs: '<S14>/Abs'
     *  Abs: '<S14>/Abs1'
     *  Gain: '<S14>/Gain1'
     *  Gain: '<S14>/rads_to_rpm'
     *  Lookup_n-D: '<S14>/Eff Map'
     *  Switch: '<S14>/Switch2'
     */
    rtDW.Gain = rt_powd_snf(look2_binlca(fabs(9.5492965855137211 * rtU.MotSpd),
      fabs(rtDW.rads_to_rpm), rtConstP.pooled6, rtConstP.EffMap_bp02Data,
      rtConstP.EffMap_tableData, rtConstP.EffMap_maxIndex, 14U) * 0.01, (real_T)
      rtDW.i);

    /* Product: '<S14>/Product4' incorporates:
     *  Product: '<S14>/Product3'
     */
    rtDW.Relay = rtU.MotSpd * rtDW.rads_to_rpm * rtDW.Gain;

    /* Switch: '<S10>/Switch' incorporates:
     *  Constant: '<S17>/Constant'
     *  Constant: '<S18>/Constant'
     *  Logic: '<S12>/Logical Operator'
     *  Product: '<S10>/ElecToMechPwr'
     *  Product: '<S10>/MechPwrToTrq'
     *  RelationalOperator: '<S17>/Compare'
     *  RelationalOperator: '<S18>/Compare'
     *  Sum: '<S12>/Subtract'
     *  Sum: '<S12>/Subtract1'
     */
    if ((!(rtDW.Product_a - rtDW.Relay >= 0.0)) || (!(rtDW.Product1 - rtDW.Relay
          <= 0.0))) {
      /* Switch: '<S16>/Switch' incorporates:
       *  Constant: '<S21>/Constant'
       *  Constant: '<S22>/Constant'
       *  Fcn: '<S16>/Fcn'
       *  Logic: '<S16>/Logical Operator'
       *  Product: '<S16>/Product'
       *  RelationalOperator: '<S21>/Compare'
       *  RelationalOperator: '<S22>/Compare'
       *  Switch: '<S16>/Switch1'
       */
      if ((rtU.MotSpd >= -2.0) && (rtU.MotSpd <= 2.0)) {
        /* Switch: '<S16>/Switch1' incorporates:
         *  Constant: '<S16>/Constant'
         */
        if (rtU.MotSpd >= 0.0) {
          rtDW.i = 1;
        } else {
          rtDW.i = -1;
        }

        rtDW.rads_to_rpm = 4.0 / (3.0 - rt_powd_snf(rtU.MotSpd / 2.0, 2.0)) *
          (real_T)rtDW.i;
      } else {
        rtDW.rads_to_rpm = rtU.MotSpd;
      }

      /* End of Switch: '<S16>/Switch' */

      /* Switch: '<S19>/Switch2' incorporates:
       *  RelationalOperator: '<S19>/LowerRelop1'
       */
      if (!(rtDW.Relay > rtDW.Product_a)) {
        /* Switch: '<S19>/Switch' incorporates:
         *  RelationalOperator: '<S19>/UpperRelop'
         */
        if (rtDW.Relay < rtDW.Product1) {
          rtDW.Product_a = rtDW.Product1;
        } else {
          rtDW.Product_a = rtDW.Relay;
        }

        /* End of Switch: '<S19>/Switch' */
      }

      /* End of Switch: '<S19>/Switch2' */
      rtDW.rads_to_rpm = rtDW.Product_a / rtDW.Gain / rtDW.rads_to_rpm;
    }

    /* End of Switch: '<S10>/Switch' */
  }

  /* End of Switch: '<S10>/Switch1' */

  /* Lookup_n-D: '<S15>/MaxMotTrqVsSpd' incorporates:
   *  Gain: '<S15>/rads_to_rpm'
   *  Inport: '<Root>/MotSpd'
   */
  rtDW.Product_a = look1_binlca(9.5492965855137211 * rtU.MotSpd,
    rtConstP.pooled6, rtConstP.pooled22, 13U);

  /* Switch: '<S20>/Switch2' incorporates:
   *  Gain: '<S15>/Gain'
   *  RelationalOperator: '<S20>/LowerRelop1'
   *  RelationalOperator: '<S20>/UpperRelop'
   *  Switch: '<S20>/Switch'
   */
  if (rtDW.rads_to_rpm > rtDW.Product_a) {
    /* Outport: '<Root>/MotTrqCmd' */
    rtY.MotTrqCmd = rtDW.Product_a;
  } else if (rtDW.rads_to_rpm < -rtDW.Product_a) {
    /* Switch: '<S20>/Switch' incorporates:
     *  Gain: '<S15>/Gain'
     *  Outport: '<Root>/MotTrqCmd'
     */
    rtY.MotTrqCmd = -rtDW.Product_a;
  } else {
    /* Outport: '<Root>/MotTrqCmd' incorporates:
     *  Switch: '<S20>/Switch'
     */
    rtY.MotTrqCmd = rtDW.rads_to_rpm;
  }

  /* End of Switch: '<S20>/Switch2' */

  /* Sum: '<S156>/Subtract' */
  rtDW.PwrCmd -= rtDW.ChrgPwr;

  /* Saturate: '<S156>/Negative 5' */
  if (rtDW.PwrCmd <= 0.0) {
    rtDW.PwrCmd = 0.0;
  }

  /* Outport: '<Root>/BrkCmd' incorporates:
   *  Constant: '<S156>/Constant1'
   *  Product: '<S156>/Product4'
   *  Saturate: '<S156>/Negative 5'
   */
  rtY.BrkCmd = rtDW.PwrCmd / 0.00082466807156732073;

  /* Update for DiscreteTransferFcn: '<S1>/Filter MotSpd - tau 0.1s' incorporates:
   *  Inport: '<Root>/MotSpd'
   */
  rtDW.FilterMotSpdtau01s_states = rtU.MotSpd - -0.9048 *
    rtDW.FilterMotSpdtau01s_states;

  /* Update absolute time for base rate */
  /* The "clockTick0" counts the number of times the code of this task has
   * been executed. The resolution of this integer timer is 0.01, which is the step size
   * of the task. Size of "clockTick0" ensures timer will not overflow during the
   * application lifespan selected.
   */
  rtM->Timing.clockTick0++;
}

/* Model initialize function */
void HevP2PowertrainController_initialize(void)
{
  /* Registration code */

  /* initialize non-finites */
  rt_InitInfAndNaN(sizeof(real_T));
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
