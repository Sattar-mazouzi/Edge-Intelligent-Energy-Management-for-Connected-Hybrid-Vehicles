/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: HevP2PowertrainController.h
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

#ifndef HevP2PowertrainController_h_
#define HevP2PowertrainController_h_
#ifndef HevP2PowertrainController_COMMON_INCLUDES_
#define HevP2PowertrainController_COMMON_INCLUDES_
#include "rtwtypes.h"
#endif                          /* HevP2PowertrainController_COMMON_INCLUDES_ */

/* Macros for accessing real-time model data structure */
#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

#define HevP2PowertrainController_M    (rtM)

/* Forward declaration for rtModel */
typedef struct tag_RTM RT_MODEL;

/* Block signals and states (default storage) for system '<S6>/Operating_Modes.Stationary_Charging.EngOnCalc_Stationary' */
typedef struct {
  boolean_T Relay_Mode;                /* '<S32>/Relay' */
} DW_Operating_ModesStationary_ChargingEngOnCalc_Stationary;

/* Block signals and states (default storage) for system '<S6>/Motor_Control.Mot_ChargingMode.SpdControl' */
typedef struct {
  real_T Integrator_DSTATE;            /* '<S126>/Integrator' */
  real_T Filter_DSTATE;                /* '<S121>/Filter' */
  real_T Integrator_PREV_U;            /* '<S126>/Integrator' */
  real_T Filter_PREV_U;                /* '<S121>/Filter' */
  uint32_T Motor_ControlMot_ChargingModeSpdControl_PREV_T;
                          /* '<S6>/Motor_Control.Mot_ChargingMode.SpdControl' */
  uint8_T Integrator_SYSTEM_ENABLE;    /* '<S126>/Integrator' */
  uint8_T Filter_SYSTEM_ENABLE;        /* '<S121>/Filter' */
  boolean_T Motor_ControlMot_ChargingModeSpdControl_RESET_ELAPS_T;
                          /* '<S6>/Motor_Control.Mot_ChargingMode.SpdControl' */
} DW_Motor_ControlMot_ChargingModeSpdControl;

/* Block signals and states (default storage) for system '<S6>/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch' */
typedef struct {
  real_T Integrator_DSTATE;            /* '<S71>/Integrator' */
  real_T Filter_DSTATE;                /* '<S66>/Filter' */
  real_T Integrator_PREV_U;            /* '<S71>/Integrator' */
  real_T Filter_PREV_U;                /* '<S66>/Filter' */
  uint32_T Engine_ControlStartingDrivingEngSpdMatchEngMatch_PREV_T;
               /* '<S6>/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch' */
  uint8_T Integrator_SYSTEM_ENABLE;    /* '<S71>/Integrator' */
  uint8_T Filter_SYSTEM_ENABLE;        /* '<S66>/Filter' */
  boolean_T Engine_ControlStartingDrivingEngSpdMatchEngMatch_RESET_ELAPS_T;
               /* '<S6>/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch' */
} DW_Engine_ControlStartingDrivingEngSpdMatchEngMatch;

/* Block signals and states (default storage) for system '<Root>' */
typedef struct {
  DW_Engine_ControlStartingDrivingEngSpdMatchEngMatch
    Engine_ControlStartingDrivingEngSpdMatchEngMatch_n;
               /* '<S6>/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch' */
  DW_Motor_ControlMot_ChargingModeSpdControl
    Motor_ControlMot_ChargingModeSpdControl_b;
                          /* '<S6>/Motor_Control.Mot_ChargingMode.SpdControl' */
  DW_Operating_ModesStationary_ChargingEngOnCalc_Stationary
    Operating_ModesStationary_ChargingEngOnCalc_Stationary_e;
           /* '<S6>/Operating_Modes.Stationary_Charging.EngOnCalc_Stationary' */
  real_T EngPwrCmd;                    /* '<Root>/P2 Supervisory Control' */
  real_T MotPwrCmd;                    /* '<Root>/P2 Supervisory Control' */
  real_T EngSpdCmd;                    /* '<Root>/P2 Supervisory Control' */
  real_T Park;                         /* '<Root>/P2 Supervisory Control' */
  real_T Out;                          /* '<S148>/Timer' */
  real_T Out_l;                        /* '<S147>/Timer' */
  real_T FilterMotSpdtau01s_states;    /* '<S1>/Filter MotSpd - tau 0.1s' */
  real_T EngStarted;                   /* '<Root>/P2 Supervisory Control' */
  real_T CloseCltch;                   /* '<Root>/P2 Supervisory Control' */
  real_T Gain;                         /* '<S4>/Gain' */
  real_T rads_to_rpm;                  /* '<S15>/rads_to_rpm' */
  real_T Product_a;
  real_T Product1;
  real_T PwrCmd;
  real_T ChrgPwr;
  real_T OpMode;
  real_T Relay;
  real_T rpm_to_rads;
  int32_T i;
  uint32_T previousTicks;              /* '<S148>/Timer' */
  uint32_T previousTicks_o;            /* '<S147>/Timer' */
  uint32_T elapsedTicks_m;
  uint8_T is_active_c2_HevP2PowertrainController;/* '<Root>/P2 Supervisory Control' */
  uint8_T is_Operating_Modes;          /* '<Root>/P2 Supervisory Control' */
  uint8_T is_Driving;                  /* '<Root>/P2 Supervisory Control' */
  uint8_T is_Stationary_Charging;      /* '<Root>/P2 Supervisory Control' */
  uint8_T is_Motor_Control;            /* '<Root>/P2 Supervisory Control' */
  uint8_T is_TractionModes;            /* '<Root>/P2 Supervisory Control' */
  uint8_T is_Engine_Control;           /* '<Root>/P2 Supervisory Control' */
  uint8_T is_On;                       /* '<Root>/P2 Supervisory Control' */
  uint8_T is_Starting;                 /* '<Root>/P2 Supervisory Control' */
  uint8_T is_Driving_c;                /* '<Root>/P2 Supervisory Control' */
  uint8_T is_Stationary;               /* '<Root>/P2 Supervisory Control' */
  uint8_T is_active_c8_HevP2PowertrainController;/* '<S148>/Timer' */
  uint8_T is_c8_HevP2PowertrainController;/* '<S148>/Timer' */
  uint8_T temporalCounter_i1;          /* '<S148>/Timer' */
  uint8_T is_active_c1_HevP2PowertrainController;/* '<S147>/Timer' */
  uint8_T is_c1_HevP2PowertrainController;/* '<S147>/Timer' */
  uint8_T temporalCounter_i1_e;        /* '<S147>/Timer' */
  boolean_T UnitDelay_DSTATE;          /* '<S151>/Unit Delay' */
  boolean_T RelationalOperator1;       /* '<S147>/Relational Operator1' */
  boolean_T LogicalOperator;
  boolean_T Compare;
} DW;

/* Constant parameters (default storage) */
typedef struct {
  /* Expression: efficiency_table
   * Referenced by: '<S14>/Eff Map'
   */
  real_T EffMap_tableData[154];

  /* Pooled Parameter (Expression: w_eff_bp)
   * Referenced by:
   *   '<S1>/MaxMotTrqVsSpd'
   *   '<S156>/MaxMotTrqVsSpd'
   *   '<S14>/Eff Map'
   *   '<S15>/MaxMotTrqVsSpd'
   */
  real_T pooled6[14];

  /* Expression: T_eff_bp
   * Referenced by: '<S14>/Eff Map'
   */
  real_T EffMap_bp02Data[11];

  /* Pooled Parameter (Expression: [0 EngSpd])
   * Referenced by:
   *   '<S1>/OptimalEngineTorque'
   *   '<S24>/OptimalEngineSpeed'
   */
  real_T pooled18[20];

  /* Pooled Parameter (Expression: [0 EngTrq])
   * Referenced by:
   *   '<S1>/OptimalEngineTorque'
   *   '<S23>/OptimalEngineTorque'
   *   '<S24>/OptimalEngineTorque'
   */
  real_T pooled19[20];

  /* Pooled Parameter (Expression: [0 EngPwr])
   * Referenced by:
   *   '<S23>/OptimalEngineTorque'
   *   '<S24>/OptimalEngineSpeed'
   *   '<S24>/OptimalEngineTorque'
   */
  real_T pooled20[20];

  /* Expression: N
   * Referenced by: '<S4>/Trans Gear Ratios'
   */
  real_T TransGearRatios_Value[7];

  /* Pooled Parameter (Expression: MotTrq)
   * Referenced by:
   *   '<S1>/MaxMotTrqVsSpd'
   *   '<S156>/MaxMotTrqVsSpd'
   *   '<S15>/MaxMotTrqVsSpd'
   */
  real_T pooled22[14];

  /* Expression: [0 SOCChrgFctr]
   * Referenced by: '<Root>/ChargeFactor'
   */
  real_T ChargeFactor_tableData[2];

  /* Expression: SOCChrgFctr_VehSpd_bpt
   * Referenced by: '<Root>/ChargeFactor'
   */
  real_T ChargeFactor_bp01Data[2];

  /* Expression: DischrgLmt_bpt
   * Referenced by: '<S2>/DischrgLmt'
   */
  real_T DischrgLmt_tableData[11];

  /* Pooled Parameter (Expression: SOC_bpt)
   * Referenced by:
   *   '<S2>/ChrgLmt'
   *   '<S2>/DischrgLmt'
   *   '<S156>/ChrgLmt'
   */
  real_T pooled23[11];

  /* Pooled Parameter (Expression: ChrgLmt_bpt)
   * Referenced by:
   *   '<S2>/ChrgLmt'
   *   '<S156>/ChrgLmt'
   */
  real_T pooled24[11];

  /* Expression: RegenBrkCutOff
   * Referenced by: '<S156>/RegenBrakingCutoff'
   */
  real_T RegenBrakingCutoff_tableData[2];

  /* Expression: RegenBrkSpd_bpt
   * Referenced by: '<S156>/RegenBrakingCutoff'
   */
  real_T RegenBrakingCutoff_bp01Data[2];

  /* Computed Parameter: EffMap_maxIndex
   * Referenced by: '<S14>/Eff Map'
   */
  uint32_T EffMap_maxIndex[2];
} ConstP;

/* External inputs (root inport signals with default storage) */
typedef struct {
  real_T AccelPdl;                     /* '<Root>/AccelPdl' */
  real_T DecelPdl;                     /* '<Root>/DecelPdl' */
  real_T VehSpd;                       /* '<Root>/VehSpdFdbk' */
  real_T EngSpd;                       /* '<Root>/EngSpdFdbk' */
  real_T SOC;                          /* '<Root>/BattSoc' */
  real_T BattPwr;                      /* '<Root>/BattPwr' */
  real_T MotSpd;                       /* '<Root>/MotSpd' */
  real_T EngTrqOut;                    /* '<Root>/EngTrqOut' */
  boolean_T Cltch1State;               /* '<Root>/Cltch1State' */
  boolean_T Cltch2State;               /* '<Root>/Cltch2State' */
  boolean_T Chrg;                      /* '<Root>/Chrg' */
  real_T BattV;                        /* '<Root>/BattV' */
  real_T TransGear;                    /* '<Root>/TransGear' */
} ExtU;

/* External outputs (root outports fed by signals with default storage) */
typedef struct {
  real_T EngTrqCmd;                    /* '<Root>/EngTrqCmd' */
  real_T MotTrqCmd;                    /* '<Root>/MotTrqCmd' */
  real_T BrkCmd;                       /* '<Root>/BrkCmd' */
  real_T Cltch1Cmd;                    /* '<Root>/Cltch1Cmd' */
  real_T StartCmd;                     /* '<Root>/StartCmd' */
  real_T Neutral;                      /* '<Root>/Neutral' */
} ExtY;

/* Real-time Model Data Structure */
struct tag_RTM {
  const char_T * volatile errorStatus;

  /*
   * Timing:
   * The following substructure contains information regarding
   * the timing information for the model.
   */
  struct {
    uint32_T clockTick0;
  } Timing;
};

/* Block signals and states (default storage) */
extern DW rtDW;

/* External inputs (root inport signals with default storage) */
extern ExtU rtU;

/* External outputs (root outports fed by signals with default storage) */
extern ExtY rtY;

/* Constant parameters (default storage) */
extern const ConstP rtConstP;

/* Model entry point functions */
extern void HevP2PowertrainController_initialize(void);
extern void HevP2PowertrainController_step(void);

/* Real-time Model object */
extern RT_MODEL *const rtM;

/*-
 * These blocks were eliminated from the model due to optimizations:
 *
 * Block '<Root>/Gain' : Unused code path elimination
 * Block '<S19>/Data Type Duplicate' : Unused code path elimination
 * Block '<S19>/Data Type Propagation' : Unused code path elimination
 * Block '<S20>/Data Type Duplicate' : Unused code path elimination
 * Block '<S20>/Data Type Propagation' : Unused code path elimination
 * Block '<S149>/Data Type Duplicate' : Unused code path elimination
 * Block '<S149>/Data Type Propagation' : Unused code path elimination
 * Block '<S155>/Data Type Duplicate' : Unused code path elimination
 * Block '<S155>/Data Type Propagation' : Unused code path elimination
 */

/*-
 * The generated code includes comments that allow you to trace directly
 * back to the appropriate location in the model.  The basic format
 * is <system>/block_name, where system is the system number (uniquely
 * assigned by Simulink) and block_name is the name of the block.
 *
 * Use the MATLAB hilite_system command to trace the generated code back
 * to the model.  For example,
 *
 * hilite_system('<S3>')    - opens system 3
 * hilite_system('<S3>/Kp') - opens and selects block Kp which resides in S3
 *
 * Here is the system hierarchy for this model
 *
 * '<Root>' : 'HevP2PowertrainController'
 * '<S1>'   : 'HevP2PowertrainController/Accel Pedal to Traction Wheel Torque Request'
 * '<S2>'   : 'HevP2PowertrainController/Battery Management System'
 * '<S3>'   : 'HevP2PowertrainController/Brake Pedal to Total Braking Pressure Request'
 * '<S4>'   : 'HevP2PowertrainController/GearRatio'
 * '<S5>'   : 'HevP2PowertrainController/Motor Torque Arbitration and Power Management'
 * '<S6>'   : 'HevP2PowertrainController/P2 Supervisory Control'
 * '<S7>'   : 'HevP2PowertrainController/Regen Braking Control'
 * '<S8>'   : 'HevP2PowertrainController/Subsystem'
 * '<S9>'   : 'HevP2PowertrainController/Motor Torque Arbitration and Power Management/Compare To Constant'
 * '<S10>'  : 'HevP2PowertrainController/Motor Torque Arbitration and Power Management/Power Management'
 * '<S11>'  : 'HevP2PowertrainController/Motor Torque Arbitration and Power Management/Stationary Charging'
 * '<S12>'  : 'HevP2PowertrainController/Motor Torque Arbitration and Power Management/Power Management/Check Within Limits'
 * '<S13>'  : 'HevP2PowertrainController/Motor Torque Arbitration and Power Management/Power Management/Compare To Constant'
 * '<S14>'  : 'HevP2PowertrainController/Motor Torque Arbitration and Power Management/Power Management/Mech to Elec Power Estimate'
 * '<S15>'  : 'HevP2PowertrainController/Motor Torque Arbitration and Power Management/Power Management/Torque Limit'
 * '<S16>'  : 'HevP2PowertrainController/Motor Torque Arbitration and Power Management/Power Management/div0protect - poly'
 * '<S17>'  : 'HevP2PowertrainController/Motor Torque Arbitration and Power Management/Power Management/Check Within Limits/Compare To Zero'
 * '<S18>'  : 'HevP2PowertrainController/Motor Torque Arbitration and Power Management/Power Management/Check Within Limits/Compare To Zero1'
 * '<S19>'  : 'HevP2PowertrainController/Motor Torque Arbitration and Power Management/Power Management/Check Within Limits/Saturation Dynamic1'
 * '<S20>'  : 'HevP2PowertrainController/Motor Torque Arbitration and Power Management/Power Management/Torque Limit/Saturation Dynamic'
 * '<S21>'  : 'HevP2PowertrainController/Motor Torque Arbitration and Power Management/Power Management/div0protect - poly/Compare To Constant'
 * '<S22>'  : 'HevP2PowertrainController/Motor Torque Arbitration and Power Management/Power Management/div0protect - poly/Compare To Constant1'
 * '<S23>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.On.PHEV.EngPHEV'
 * '<S24>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.On.Stationary_Charging.EngChrg'
 * '<S25>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch'
 * '<S26>'  : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl'
 * '<S27>'  : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.TractionModes.Mot_EV.MotTrqEV'
 * '<S28>'  : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.TractionModes.Mot_PHEV.MotTrqHEV'
 * '<S29>'  : 'HevP2PowertrainController/P2 Supervisory Control/Operating_Modes.Driving.EngOnCalc_Drive'
 * '<S30>'  : 'HevP2PowertrainController/P2 Supervisory Control/Operating_Modes.Driving.PHEV.PHEV'
 * '<S31>'  : 'HevP2PowertrainController/P2 Supervisory Control/Operating_Modes.Stationary_Charging.Charging.ChargePowerCalc'
 * '<S32>'  : 'HevP2PowertrainController/P2 Supervisory Control/Operating_Modes.Stationary_Charging.EngOnCalc_Stationary'
 * '<S33>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Compare To Constant'
 * '<S34>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller'
 * '<S35>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/Anti-windup'
 * '<S36>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/D Gain'
 * '<S37>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/External Derivative'
 * '<S38>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/Filter'
 * '<S39>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/Filter ICs'
 * '<S40>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/I Gain'
 * '<S41>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/Ideal P Gain'
 * '<S42>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/Ideal P Gain Fdbk'
 * '<S43>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/Integrator'
 * '<S44>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/Integrator ICs'
 * '<S45>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/N Copy'
 * '<S46>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/N Gain'
 * '<S47>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/P Copy'
 * '<S48>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/Parallel P Gain'
 * '<S49>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/Reset Signal'
 * '<S50>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/Saturation'
 * '<S51>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/Saturation Fdbk'
 * '<S52>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/Sum'
 * '<S53>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/Sum Fdbk'
 * '<S54>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/Tracking Mode'
 * '<S55>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/Tracking Mode Sum'
 * '<S56>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/Tsamp - Integral'
 * '<S57>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/Tsamp - Ngain'
 * '<S58>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/postSat Signal'
 * '<S59>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/preInt Signal'
 * '<S60>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/preSat Signal'
 * '<S61>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/Anti-windup/Disc. Clamping Parallel'
 * '<S62>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/Anti-windup/Disc. Clamping Parallel/Dead Zone'
 * '<S63>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/Anti-windup/Disc. Clamping Parallel/Dead Zone/Enabled'
 * '<S64>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/D Gain/Internal Parameters'
 * '<S65>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/External Derivative/Error'
 * '<S66>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/Filter/Disc. Forward Euler Filter'
 * '<S67>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/Filter ICs/Internal IC - Filter'
 * '<S68>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/I Gain/Internal Parameters'
 * '<S69>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/Ideal P Gain/Passthrough'
 * '<S70>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/Ideal P Gain Fdbk/Disabled'
 * '<S71>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/Integrator/Discrete'
 * '<S72>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/Integrator ICs/Internal IC'
 * '<S73>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/N Copy/Disabled'
 * '<S74>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/N Gain/Internal Parameters'
 * '<S75>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/P Copy/Disabled'
 * '<S76>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/Parallel P Gain/Internal Parameters'
 * '<S77>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/Reset Signal/Disabled'
 * '<S78>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/Saturation/Enabled'
 * '<S79>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/Saturation Fdbk/Disabled'
 * '<S80>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/Sum/Sum_PID'
 * '<S81>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/Sum Fdbk/Disabled'
 * '<S82>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/Tracking Mode/Disabled'
 * '<S83>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/Tracking Mode Sum/Passthrough'
 * '<S84>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/Tsamp - Integral/TsSignalSpecification'
 * '<S85>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/Tsamp - Ngain/Passthrough'
 * '<S86>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/postSat Signal/Forward_Path'
 * '<S87>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/preInt Signal/Internal PreInt'
 * '<S88>'  : 'HevP2PowertrainController/P2 Supervisory Control/Engine_Control.Starting.Driving.EngSpdMatch.EngMatch/Discrete PID Controller/preSat Signal/Forward_Path'
 * '<S89>'  : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1'
 * '<S90>'  : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/Anti-windup'
 * '<S91>'  : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/D Gain'
 * '<S92>'  : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/External Derivative'
 * '<S93>'  : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/Filter'
 * '<S94>'  : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/Filter ICs'
 * '<S95>'  : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/I Gain'
 * '<S96>'  : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/Ideal P Gain'
 * '<S97>'  : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/Ideal P Gain Fdbk'
 * '<S98>'  : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/Integrator'
 * '<S99>'  : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/Integrator ICs'
 * '<S100>' : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/N Copy'
 * '<S101>' : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/N Gain'
 * '<S102>' : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/P Copy'
 * '<S103>' : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/Parallel P Gain'
 * '<S104>' : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/Reset Signal'
 * '<S105>' : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/Saturation'
 * '<S106>' : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/Saturation Fdbk'
 * '<S107>' : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/Sum'
 * '<S108>' : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/Sum Fdbk'
 * '<S109>' : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/Tracking Mode'
 * '<S110>' : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/Tracking Mode Sum'
 * '<S111>' : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/Tsamp - Integral'
 * '<S112>' : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/Tsamp - Ngain'
 * '<S113>' : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/postSat Signal'
 * '<S114>' : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/preInt Signal'
 * '<S115>' : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/preSat Signal'
 * '<S116>' : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/Anti-windup/Disc. Clamping Parallel'
 * '<S117>' : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/Anti-windup/Disc. Clamping Parallel/Dead Zone'
 * '<S118>' : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/Anti-windup/Disc. Clamping Parallel/Dead Zone/Enabled'
 * '<S119>' : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/D Gain/Internal Parameters'
 * '<S120>' : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/External Derivative/Error'
 * '<S121>' : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/Filter/Disc. Forward Euler Filter'
 * '<S122>' : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/Filter ICs/Internal IC - Filter'
 * '<S123>' : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/I Gain/Internal Parameters'
 * '<S124>' : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/Ideal P Gain/Passthrough'
 * '<S125>' : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/Ideal P Gain Fdbk/Disabled'
 * '<S126>' : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/Integrator/Discrete'
 * '<S127>' : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/Integrator ICs/Internal IC'
 * '<S128>' : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/N Copy/Disabled'
 * '<S129>' : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/N Gain/Internal Parameters'
 * '<S130>' : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/P Copy/Disabled'
 * '<S131>' : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/Parallel P Gain/Internal Parameters'
 * '<S132>' : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/Reset Signal/Disabled'
 * '<S133>' : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/Saturation/Enabled'
 * '<S134>' : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/Saturation Fdbk/Disabled'
 * '<S135>' : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/Sum/Sum_PID'
 * '<S136>' : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/Sum Fdbk/Disabled'
 * '<S137>' : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/Tracking Mode/Disabled'
 * '<S138>' : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/Tracking Mode Sum/Passthrough'
 * '<S139>' : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/Tsamp - Integral/TsSignalSpecification'
 * '<S140>' : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/Tsamp - Ngain/Passthrough'
 * '<S141>' : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/postSat Signal/Forward_Path'
 * '<S142>' : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/preInt Signal/Internal PreInt'
 * '<S143>' : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.Mot_ChargingMode.SpdControl/PID Controller1/preSat Signal/Forward_Path'
 * '<S144>' : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.TractionModes.Mot_PHEV.MotTrqHEV/div0protect - abs poly'
 * '<S145>' : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.TractionModes.Mot_PHEV.MotTrqHEV/div0protect - abs poly/Compare To Constant'
 * '<S146>' : 'HevP2PowertrainController/P2 Supervisory Control/Motor_Control.TractionModes.Mot_PHEV.MotTrqHEV/div0protect - abs poly/Compare To Constant1'
 * '<S147>' : 'HevP2PowertrainController/P2 Supervisory Control/Operating_Modes.Driving.EngOnCalc_Drive/Check Power'
 * '<S148>' : 'HevP2PowertrainController/P2 Supervisory Control/Operating_Modes.Driving.EngOnCalc_Drive/Check Power1'
 * '<S149>' : 'HevP2PowertrainController/P2 Supervisory Control/Operating_Modes.Driving.EngOnCalc_Drive/Saturation Dynamic3'
 * '<S150>' : 'HevP2PowertrainController/P2 Supervisory Control/Operating_Modes.Driving.EngOnCalc_Drive/Check Power/Timer'
 * '<S151>' : 'HevP2PowertrainController/P2 Supervisory Control/Operating_Modes.Driving.EngOnCalc_Drive/Check Power1/RelayDynLowLimit'
 * '<S152>' : 'HevP2PowertrainController/P2 Supervisory Control/Operating_Modes.Driving.EngOnCalc_Drive/Check Power1/Timer'
 * '<S153>' : 'HevP2PowertrainController/P2 Supervisory Control/Operating_Modes.Driving.EngOnCalc_Drive/Check Power1/RelayDynLowLimit/Compare To Constant'
 * '<S154>' : 'HevP2PowertrainController/P2 Supervisory Control/Operating_Modes.Driving.EngOnCalc_Drive/Check Power1/RelayDynLowLimit/Compare To Constant1'
 * '<S155>' : 'HevP2PowertrainController/P2 Supervisory Control/Operating_Modes.Driving.PHEV.PHEV/Saturation Dynamic3'
 * '<S156>' : 'HevP2PowertrainController/Regen Braking Control/Series Regen Braking'
 */
#endif                                 /* HevP2PowertrainController_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
