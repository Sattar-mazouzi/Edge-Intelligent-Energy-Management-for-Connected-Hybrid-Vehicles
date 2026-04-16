/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: HevP2PowertrainController_data.c
 *
 * Code generated for Simulink model 'HevP2PowertrainController'.
 *
 * Model version                  : 16.1
 * Simulink Coder version         : 25.2 (R2025b) 28-Jul-2025
 * C/C++ source code generated on : Thu Apr 16 13:48:25 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: RISC-V->RV32I
 * Emulation hardware selection:
 *    Differs from embedded hardware (MATLAB Host)
 * Code generation objectives:
 *    1. Execution efficiency
 *    2. RAM efficiency
 * Validation result: Not run
 */

#include "HevP2PowertrainController.h"

/* Constant parameters (default storage) */
const ConstP rtConstP = {
  /* Expression: efficiency_table
   * Referenced by: '<S14>/Eff Map'
   */
  { 52.0, 52.0, 52.0, 52.0, 52.0, 52.0, 52.0, 52.0, 52.0, 62.0, 66.0, 70.0, 70.0,
    72.0, 78.0, 78.0, 78.0, 80.0, 80.0, 80.0, 82.0, 82.0, 84.0, 86.0, 86.0, 86.0,
    86.0, 86.0, 80.0, 80.0, 84.0, 86.0, 86.0, 86.0, 88.0, 88.0, 90.0, 91.0, 91.0,
    92.0, 92.0, 91.0, 82.0, 82.0, 86.0, 86.0, 88.0, 88.0, 90.0, 91.0, 92.0, 93.0,
    93.0, 93.0, 93.0, 93.0, 82.0, 82.0, 86.0, 88.0, 88.0, 90.0, 91.0, 91.0, 92.0,
    93.0, 93.0, 93.0, 93.0, 93.0, 80.0, 80.0, 86.0, 88.0, 88.0, 90.0, 91.0, 92.0,
    93.0, 93.0, 93.0, 93.0, 93.0, 93.0, 78.0, 78.0, 86.0, 88.0, 88.0, 90.0, 92.0,
    93.0, 93.0, 93.0, 93.0, 93.0, 93.0, 93.0, 78.0, 78.0, 84.0, 86.0, 88.0, 90.0,
    92.0, 93.0, 93.0, 93.0, 93.0, 93.0, 93.0, 93.0, 76.0, 76.0, 84.0, 86.0, 86.0,
    88.0, 92.0, 93.0, 93.0, 93.0, 93.0, 93.0, 93.0, 93.0, 74.0, 74.0, 82.0, 84.0,
    86.0, 88.0, 91.0, 93.0, 93.0, 93.0, 93.0, 93.0, 93.0, 93.0, 70.0, 70.0, 82.0,
    84.0, 86.0, 88.0, 91.0, 93.0, 93.0, 93.0, 93.0, 93.0, 93.0, 93.0 },

  /* Pooled Parameter (Expression: w_eff_bp)
   * Referenced by:
   *   '<S1>/MaxMotTrqVsSpd'
   *   '<S156>/MaxMotTrqVsSpd'
   *   '<S14>/Eff Map'
   *   '<S15>/MaxMotTrqVsSpd'
   */
  { 0.0, 500.0, 1000.0, 1432.391138, 1500.0, 2000.0, 2500.0, 3000.0, 3500.0,
    4000.0, 4500.0, 5000.0, 5500.0, 6000.0 },

  /* Expression: T_eff_bp
   * Referenced by: '<S14>/Eff Map'
   */
  { 0.0, 20.0, 40.0, 60.0, 80.0, 100.0, 120.0, 140.0, 160.0, 180.0, 200.0 },

  /* Pooled Parameter (Expression: [0 EngSpd])
   * Referenced by:
   *   '<S1>/OptimalEngineTorque'
   *   '<S24>/OptimalEngineSpeed'
   */
  { 0.0, 1000.0, 1200.0, 1448.84862461444, 1712.99052669037, 1980.33600186936,
    2249.11555880061, 2517.55970613329, 2783.89895251659, 3046.36380659969,
    3303.18477703177, 3552.59237246202, 3792.81710153963, 4022.08947291377,
    4238.63999523363, 4440.6991771484, 4626.49752730725, 4794.26555435938,
    4942.23376695396, 5068.63267374018 },

  /* Pooled Parameter (Expression: [0 EngTrq])
   * Referenced by:
   *   '<S1>/OptimalEngineTorque'
   *   '<S23>/OptimalEngineTorque'
   *   '<S24>/OptimalEngineTorque'
   */
  { 0.0, 9.5492965855137211, 59.683103659460762, 99.2112225513482,
    110.025686650327, 117.759751016621, 123.575148909813, 128.166058939082,
    131.971967205057, 135.285068695882, 138.308475992613, 141.189676560169,
    144.040766790743, 146.951280713157, 149.996724300082, 153.244568751475,
    156.758744960147, 160.603298418994, 164.845657961175, 169.559869104117 },

  /* Pooled Parameter (Expression: [0 EngPwr])
   * Referenced by:
   *   '<S23>/OptimalEngineTorque'
   *   '<S24>/OptimalEngineSpeed'
   *   '<S24>/OptimalEngineTorque'
   */
  { 0.0, 1000.0, 7500.0, 15052.63157894735, 19736.8421052632, 24421.052631578819,
    29105.263157894751, 33789.473684210527, 38473.6842105263, 43157.89473684218,
    47842.105263158068, 52526.315789473643, 57210.526315789517,
    61894.736842105158, 66578.947368420922, 71263.157894736913,
    75947.36842105235, 80631.578947368209, 85315.789473684417,
    90000.000000000058 },

  /* Expression: N
   * Referenced by: '<S4>/Trans Gear Ratios'
   */
  { 1.0, 4.212, 2.637, 1.8, 1.386, 1.0, 0.772 },

  /* Pooled Parameter (Expression: MotTrq)
   * Referenced by:
   *   '<S1>/MaxMotTrqVsSpd'
   *   '<S156>/MaxMotTrqVsSpd'
   *   '<S15>/MaxMotTrqVsSpd'
   */
  { 200.0, 200.0, 200.0, 200.0, 190.9859317, 143.2394488, 114.591559,
    95.49296586, 81.85111359, 71.61972439, 63.66197724, 57.29577951, 52.08707228,
    47.74648293 },

  /* Expression: [0 SOCChrgFctr]
   * Referenced by: '<Root>/ChargeFactor'
   */
  { 0.0, 17969.0 },

  /* Expression: SOCChrgFctr_VehSpd_bpt
   * Referenced by: '<Root>/ChargeFactor'
   */
  { 2.2352, 10.0 },

  /* Expression: DischrgLmt_bpt
   * Referenced by: '<S2>/DischrgLmt'
   */
  { 0.0, 0.35, 0.7, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0 },

  /* Pooled Parameter (Expression: SOC_bpt)
   * Referenced by:
   *   '<S2>/ChrgLmt'
   *   '<S2>/DischrgLmt'
   *   '<S156>/ChrgLmt'
   */
  { 0.0, 10.0, 20.0, 30.0, 40.0, 50.0, 60.0, 70.0, 80.0, 90.0, 100.0 },

  /* Pooled Parameter (Expression: ChrgLmt_bpt)
   * Referenced by:
   *   '<S2>/ChrgLmt'
   *   '<S156>/ChrgLmt'
   */
  { 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 0.7, 0.35, 0.0 },

  /* Expression: RegenBrkCutOff
   * Referenced by: '<S156>/RegenBrakingCutoff'
   */
  { 0.0, 1.0 },

  /* Expression: RegenBrkSpd_bpt
   * Referenced by: '<S156>/RegenBrakingCutoff'
   */
  { 5.0, 9.0 },

  /* Computed Parameter: EffMap_maxIndex
   * Referenced by: '<S14>/Eff Map'
   */
  { 13U, 10U }
};

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
