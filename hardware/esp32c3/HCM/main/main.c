/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: main.c
 *
 * ESP32-C3 PIL/HIL wrapper for Simulink-generated 'HevP2PowertrainController'.
 *
 * Binary UART protocol (little-endian IEEE-754 float32):
 *   Host -> ESP32:
 *     RESET: [0xAA, 0x55, 0x02, 0xFF]                           (4 bytes)
 *     STEP : [0xAA, 0x55, 0x01, 13 x float32 (52 B), 0xFF]      (56 bytes)
 *
 *   ESP32 -> Host:
 *     RESET ACK: [0xAA, 0x55, 0x02, 0xFF]                       (4 bytes)
 *     STEP RESP: [0xAA, 0x55, 0x01, 6 x float32 (24 B), 0xFF]   (28 bytes)
 */

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "esp_log.h"
#include "esp_system.h"
#include "driver/uart.h"

#include "HevP2PowertrainController.h" /* Generated Simulink model header */

/* UART configuration */
#define UART_PORT       UART_NUM_0
#define UART_BAUD_RATE  921600
#define UART_BUF_SIZE   4096

/* Framing constants */
#define FRAME_HDR_0     ((uint8_t)0xAA)
#define FRAME_HDR_1     ((uint8_t)0x55)
#define FRAME_END       ((uint8_t)0xFF)

#define CMD_STEP        ((uint8_t)0x01)
#define CMD_RESET       ((uint8_t)0x02)

#define NUM_INPUTS      13
#define NUM_OUTPUTS     6
#define RX_PAYLOAD_SIZE (NUM_INPUTS * sizeof(float))   /* 52 bytes */
#define TX_PAYLOAD_SIZE (NUM_OUTPUTS * sizeof(float))  /* 24 bytes */
#define TX_STEP_LEN     (3 + TX_PAYLOAD_SIZE + 1)      /* 28 bytes */

typedef struct {
  uint8_t cmd;
  float inputs[NUM_INPUTS];
} rx_msg_t;

typedef struct {
  uint8_t cmd;
  float outputs[NUM_OUTPUTS];
} tx_msg_t;

static QueueHandle_t rxQueue = NULL;
static QueueHandle_t txQueue = NULL;

/* Model input, output, state, and timing declarations */
extern DW rtDW;
extern ExtU rtU;
extern ExtY rtY;
extern RT_MODEL *const rtM;

static void reset_controller(void)
{
  memset(&rtDW, 0, sizeof(rtDW));
  memset(&rtU, 0, sizeof(rtU));
  memset(&rtY, 0, sizeof(rtY));
  memset(rtM, 0, sizeof(*rtM));
  HevP2PowertrainController_initialize();
}

static bool uart_read_exact(uint8_t *dst, size_t len)
{
  size_t got = 0;
  while (got < len) {
    int n = uart_read_bytes(UART_PORT, dst + got, len - got, pdMS_TO_TICKS(100));
    if (n > 0) {
      got += (size_t)n;
    }
  }
  return true;
}

void rt_OneStep(void)
{
  static boolean_T OverrunFlag = false;

  if (OverrunFlag) {
    rtmSetErrorStatus(rtM, "Overrun");
    return;
  }

  OverrunFlag = true;
  HevP2PowertrainController_step();
  OverrunFlag = false;
}

/* Model execution task: owns rtDW, rtU, rtY exclusively (no race conditions) */
static void model_task(void *pvParameters)
{
  (void)pvParameters;
  rx_msg_t rx;
  tx_msg_t tx;

  while (1) {
    if (xQueueReceive(rxQueue, &rx, portMAX_DELAY) == pdTRUE) {
      tx.cmd = rx.cmd;

      if (rx.cmd == CMD_RESET) {
        reset_controller();
      } else if (rx.cmd == CMD_STEP) {
        rtU.AccelPdl    = (real_T)rx.inputs[0];
        rtU.DecelPdl    = (real_T)rx.inputs[1];
        rtU.VehSpd      = (real_T)rx.inputs[2];
        rtU.EngSpd      = (real_T)rx.inputs[3];
        rtU.SOC         = (real_T)rx.inputs[4];
        rtU.BattPwr     = (real_T)rx.inputs[5];
        rtU.MotSpd      = (real_T)rx.inputs[6];
        rtU.EngTrqOut   = (real_T)rx.inputs[7];
        rtU.Cltch1State = (boolean_T)(rx.inputs[8]  != 0.0f);
        rtU.Cltch2State = (boolean_T)(rx.inputs[9]  != 0.0f);
        rtU.Chrg        = (boolean_T)(rx.inputs[10] != 0.0f);
        rtU.BattV       = (real_T)rx.inputs[11];
        rtU.TransGear   = (real_T)rx.inputs[12];

        rt_OneStep();

        tx.outputs[0] = (float)rtY.EngTrqCmd;
        tx.outputs[1] = (float)rtY.MotTrqCmd;
        tx.outputs[2] = (float)rtY.BrkCmd;
        tx.outputs[3] = (float)rtY.Cltch1Cmd;
        tx.outputs[4] = (float)rtY.StartCmd;
        tx.outputs[5] = (float)rtY.Neutral;
      }

      xQueueSend(txQueue, &tx, portMAX_DELAY);
    }
  }
}

/* UART RX task: resynchronizes on [0xAA, 0x55] header and validates end marker */
static void uart_read_task(void *pvParameters)
{
  (void)pvParameters;
  uint8_t byte = 0;
  uint8_t cmd = 0;
  uint8_t payload[RX_PAYLOAD_SIZE];
  uint8_t end_marker = 0;
  rx_msg_t msg;

  while (1) {
    /* Scan for 2-byte start header: 0xAA 0x55 */
    uart_read_exact(&byte, 1);
    if (byte != FRAME_HDR_0) {
      continue;
    }

    uart_read_exact(&byte, 1);
    if (byte != FRAME_HDR_1) {
      /* If the second byte was itself 0xAA, check if the next byte is 0x55 */
      while (byte == FRAME_HDR_0) {
        uart_read_exact(&byte, 1);
      }
      if (byte != FRAME_HDR_1) {
        continue;
      }
    }

    /* Read command byte */
    uart_read_exact(&cmd, 1);

    if (cmd == CMD_RESET) {
      uart_read_exact(&end_marker, 1);
      if (end_marker == FRAME_END) {
        msg.cmd = CMD_RESET;
        xQueueSend(rxQueue, &msg, portMAX_DELAY);
      }
    } else if (cmd == CMD_STEP) {
      uart_read_exact(payload, RX_PAYLOAD_SIZE);
      uart_read_exact(&end_marker, 1);
      if (end_marker == FRAME_END) {
        msg.cmd = CMD_STEP;
        memcpy(msg.inputs, payload, RX_PAYLOAD_SIZE);
        xQueueSend(rxQueue, &msg, portMAX_DELAY);
      }
    }
  }
}

/* UART TX task: sends each response in a single contiguous write */
static void uart_write_task(void *pvParameters)
{
  (void)pvParameters;
  tx_msg_t tx;
  uint8_t frame[TX_STEP_LEN];

  while (1) {
    if (xQueueReceive(txQueue, &tx, portMAX_DELAY) == pdTRUE) {
      if (tx.cmd == CMD_RESET) {
        frame[0] = FRAME_HDR_0;
        frame[1] = FRAME_HDR_1;
        frame[2] = CMD_RESET;
        frame[3] = FRAME_END;
        uart_write_bytes(UART_PORT, (const char *)frame, 4);
      } else if (tx.cmd == CMD_STEP) {
        frame[0] = FRAME_HDR_0;
        frame[1] = FRAME_HDR_1;
        frame[2] = CMD_STEP;
        memcpy(&frame[3], tx.outputs, TX_PAYLOAD_SIZE);
        frame[3 + TX_PAYLOAD_SIZE] = FRAME_END;
        uart_write_bytes(UART_PORT, (const char *)frame, TX_STEP_LEN);
      }
    }
  }
}

void app_main(void)
{
  /* Suppress ESP-IDF logs on UART0 so ASCII output cannot corrupt binary frames */
  esp_log_level_set("*", ESP_LOG_NONE);

  const uart_config_t uart_config = {
      .baud_rate  = UART_BAUD_RATE,
      .data_bits  = UART_DATA_8_BITS,
      .parity     = UART_PARITY_DISABLE,
      .stop_bits  = UART_STOP_BITS_1,
      .flow_ctrl  = UART_HW_FLOWCTRL_DISABLE,
      .source_clk = UART_SCLK_DEFAULT,
  };
  uart_driver_install(UART_PORT, UART_BUF_SIZE, UART_BUF_SIZE, 0, NULL, 0);
  uart_param_config(UART_PORT, &uart_config);
  uart_flush_input(UART_PORT);

  rxQueue = xQueueCreate(8, sizeof(rx_msg_t));
  txQueue = xQueueCreate(8, sizeof(tx_msg_t));

  /* Initialize Simulink model */
  reset_controller();

  xTaskCreate(model_task,      "model_task",      4096, NULL, 5,  NULL);
  xTaskCreate(uart_read_task,  "uart_read_task",  4096, NULL, 10, NULL);
  xTaskCreate(uart_write_task, "uart_write_task", 4096, NULL, 10, NULL);
}
