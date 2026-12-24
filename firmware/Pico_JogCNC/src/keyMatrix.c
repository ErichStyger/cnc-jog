/*
 * Copyright (c) 2026, Erich Styger
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */


#include "keyMatrix.h"
#include "McuRTOS.h"
#include "McuLog.h"
#include "McuGPIO.h"
#include "buttons.h"

#define KEY_MATRIX_NOF_COLS  (4)
#define KEY_MATRIX_NOF_ROWS  (4)

static McuGPIO_Handle_t cols[KEY_MATRIX_NOF_COLS];
static McuGPIO_Handle_t rows[KEY_MATRIX_NOF_ROWS];

static const uint8_t col_pins[KEY_MATRIX_NOF_COLS] = {10, 11, 12, 13}; /* GPIO pin numbers */
static const uint8_t row_pins[KEY_MATRIX_NOF_ROWS] = {6, 7, 8, 9}; /* GPIO pin numbers */

static void InitPins(void) {
  McuGPIO_Config_t config;

  McuGPIO_GetDefaultConfig(&config);
  config.isInput = true;
  config.isHighOnInit = false;
  config.hw.pull = McuGPIO_PULL_UP;
  for(int i=0; i<KEY_MATRIX_NOF_COLS; i++) {
    config.hw.pin = col_pins[i];
    cols[i] = McuGPIO_InitGPIO(&config);
    if (cols[i]==NULL) {
      McuLog_fatal("cannot initialize pin");
      for(;;){}
    }
  }
  config.isInput = true;
  config.isHighOnInit = false;
  config.hw.pull = McuGPIO_PULL_DISABLE; /* will use pin as input with pull-up */
  for(int i=0; i<KEY_MATRIX_NOF_ROWS; i++) {
    config.hw.pin = row_pins[i];
    rows[i] = McuGPIO_InitGPIO(&config);
    if (rows[i]==NULL) {
      McuLog_fatal("cannot initialize pin");
      for(;;){}
    }
  }
}

static const uint32_t buttonBitMatrix[KEY_MATRIX_NOF_ROWS][KEY_MATRIX_NOF_COLS] = {
  [0][0]=1<<BTN_KEY_AXIS_Z,
  [0][1]=1<<BTN_KEY_PAGE_DOWN,
  [0][2]=1<<BTN_KEY_CURSOR_DOWN,
  [0][3]=1<<BTN_KEY_PAUSE,
  [1][0]=1<<BTN_KEY_AXIS_Y,
  [1][1]=1<<BTN_KEY_CURSOR_LEFT,
  [1][2]=1<<BTN_KEY_SPEED_CHANGE,
  [1][3]=1<<BTN_KEY_CURSOR_RIGHT,
  [2][0]=1<<BTN_KEY_AXIS_X,
  [2][1]=1<<BTN_KEY_PAGE_UP,
  [2][2]=1<<BTN_KEY_CURSOR_UP,
  [2][3]=1<<BTN_KEY_PLAY,
  [3][0]=1<<BTN_WHEEL_UP,
  [3][1]=1<<BTN_WHEEL_LEFT,
  [3][2]=1<<BTN_WHEEL_DOWN,
  [3][3]=1<<BTN_WHEEL_RIGHT,
};

uint32_t KeyMatrix_RowColToButtonBit(uint8_t row, uint8_t column) {
  return buttonBitMatrix[row][column];
}

bool KeyMatrix_Scan(uint8_t *rowp, uint8_t *columnp) {
  bool pressed =  false;

  for(uint8_t row=0; row<KEY_MATRIX_NOF_ROWS; row++) {
    McuGPIO_SetAsOutput(rows[row], false); /* set as output pin with output LOW */
    for(uint8_t column=0; column<KEY_MATRIX_NOF_COLS; column++) {
      if (McuGPIO_IsLow(cols[column])) {
        *rowp = row;
        *columnp = column;
        pressed = true;
        //McuLog_info("key pressed: row:%d col:%d", row, column);
        break;
      }
    }
    McuGPIO_SetAsInput(rows[row]); /* set back to high-impedance (input) */
    if (pressed) {
      break;
    }
  }
  return pressed;
}

void KeyMatrix_Init(void) {
  InitPins();
}
