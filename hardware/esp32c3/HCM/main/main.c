/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: ert_main.c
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
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include <stdio.h>
#include "esp_system.h"
#include "driver/uart.h"
#include "string.h"
#include <stddef.h>
#include <stdio.h>                     /* This example main program uses printf/fflush */
#include "HevP2PowertrainController.h" /* Model header file */
/*
 * Associating rt_OneStep with a real-time clock or interrupt service routine
 * is what makes the generated code "real-time".  The function rt_OneStep is
 * always associated with the base rate of the model.  Subrates are managed
 * by the base rate from inside the generated code.  Enabling/disabling
 * interrupts and floating point context switches are target specific.  This
 * example code indicates where these should take place relative to executing
 * the generated code step function.  Overrun behavior should be tailored to
 * your application needs.  This example simply sets an error status in the
 * real-time model and returns from rt_OneStep.
 */

/* globals */
static const char *TAG = "HCM_MAIN";
const int time_delay_ms = 10;

// uart configuration
#define UART_PORT UART_NUM_0
#define BUF_SIZE 1024
const char *APP_READY = "APP_READY";
const char *newline = "\n";

// Uart constants 
char START_MARKER = 0xAA;                                     // start marker
char END_MARKER = 0xFF;                                       // end marker
float f[13];
SemaphoreHandle_t rxDone, modelDone;


/* Model input and output declarations */
extern ExtU rtU;
extern ExtY rtY;

void rt_OneStep(void)
{
  static boolean_T OverrunFlag = false;

  /* Disable interrupts here */

  /* Check for overrun */
  if (OverrunFlag)
  {
    rtmSetErrorStatus(rtM, "Overrun");
    return;
  }

  OverrunFlag = true;

  /* Save FPU context here (if necessary) */
  /* Re-enable timer or interrupt here */
  /* Set model inputs here */

  /* Step the model */
  HevP2PowertrainController_step();

  /* Get model outputs here */

  /* Indicate task complete */
  OverrunFlag = false;

  /* Disable interrupts here */
  /* Restore FPU context here (if necessary) */
  /* Enable interrupts here */
}

/*
 * The example main function illustrates what is required by your
 * application code to initialize, execute, and terminate the generated code.
 * Attaching rt_OneStep to a real-time clock is target specific. This example
 * illustrates how you do this relative to initializing the model.
 */

/* model task */
void model_task(void *pvParameters)

  /* Attach rt_OneStep to a timer or interrupt service routine with
   * period 0.01 seconds (base rate of the model) here.
   * The call syntax for rt_OneStep is
   *
   *  rt_OneStep();
   */
{
  while (1)
  {
    //ESP_LOGI(TAG, "Executing model step TASK..."); 
    //printf("Executing model step TASK...");
    if (xSemaphoreTake(rxDone, portMAX_DELAY) == pdTRUE) {
      rt_OneStep(); 
      xSemaphoreGive(modelDone);             // signal TX
  }
    //vTaskDelay(time_delay_ms / portTICK_PERIOD_MS);
  }
}

void uart_read_task(void *pvParameters)
{
  uint8_t *MARKER = (uint8_t *)malloc(sizeof(uint8_t)); 
  uint8_t rxData[54];                                           // six floats = 6 * 4 bytes + 2 start and end markers

  
  //ESP_LOGI(TAG, "Executing UART task...");
  while (1)
  {
      //ESP_LOGI(TAG, "Received data from UART")
    
    int len = uart_read_bytes(UART_PORT, rxData, sizeof(rxData), 20 / portTICK_PERIOD_MS);

    if (len == 54)
    {
      if (rxData[0] != START_MARKER || rxData[53] != END_MARKER) {
        //ESP_LOGE(TAG, "Invalid start or end marker");
        continue;
      }
      memcpy(&f, &rxData[1], sizeof(f));
      xSemaphoreGive(rxDone);         // signal to model task
    } 
} 
}

void uart_write_task(void *pvParameters) {

  while(1) {
      if (xSemaphoreTake(modelDone, portMAX_DELAY) == pdTRUE) {
        uart_write_bytes(UART_PORT, (const char *)&START_MARKER, sizeof(char));
        uart_write_bytes(UART_PORT, (const char*)f, sizeof(f));
        // uart_write_bytes(UART_PORT, rxData, len);
        uart_write_bytes(UART_PORT, (const char *)&END_MARKER, sizeof(char));
      }
  }



}


void app_main(void)
{

  // Configure UART0
  const uart_config_t uart_config = {
      .baud_rate = 115200,
      .data_bits = UART_DATA_8_BITS,
      .parity = UART_PARITY_DISABLE,
      .stop_bits = UART_STOP_BITS_1,
      .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
  };
  uart_param_config(UART_PORT, &uart_config);
  uart_driver_install(UART_PORT, BUF_SIZE, BUF_SIZE, 0, NULL, 0);

  // semaphore for data ready
  rxDone = xSemaphoreCreateBinary();
  modelDone = xSemaphoreCreateBinary();

  /* Initialize model */
  HevP2PowertrainController_initialize();

//   printf("Warning: The simulation will run forever. "
//         "Generated ERT main won't simulate model step behavior. "
//         "To change this behavior select the 'MAT-file logging' option.\n");
//          fflush((NULL));
         /*Run the model task*/
    uart_write_bytes(UART_PORT, APP_READY, strlen(APP_READY));
    uart_write_bytes(UART_PORT, newline, strlen(newline));
    uart_write_bytes(UART_PORT, APP_READY, strlen(APP_READY));

  xTaskCreate(model_task, "model_task", 2048, NULL, 5, NULL);
  xTaskCreate(uart_read_task, "uart_read_task", 4096, NULL, 10, NULL);
  xTaskCreate(uart_write_task, "uart_write_task", 4096, NULL, 10, NULL);
}
