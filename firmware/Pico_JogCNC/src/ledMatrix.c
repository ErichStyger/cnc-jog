/*
 * Copyright (c) 2026, Erich Styger
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "ledMatrix.h"
#include "buttons_config.h"

typedef struct ledPos_t {
    int8_t ledPos; /* position of LED for button */
} ledPos_t;

static const ledPos_t buttonToLedPos[BTN_NOF_BUTTONS] =
{
  [BTN_WHEEL_CENTER].ledPos = -1,
  [BTN_WHEEL_RIGHT].ledPos = 1,
  [BTN_WHEEL_LEFT].ledPos = 5,
  [BTN_WHEEL_DOWN].ledPos = 3,
  [BTN_WHEEL_UP].ledPos = 7,
  [BTN_KEY_AXIS_X].ledPos = 16,
  [BTN_KEY_AXIS_Y].ledPos = 12,
  [BTN_KEY_AXIS_Z].ledPos = 8,
  [BTN_KEY_CURSOR_UP].ledPos = 18,
  [BTN_KEY_CURSOR_DOWN].ledPos = 10,
  [BTN_KEY_CURSOR_LEFT].ledPos = 13,
  [BTN_KEY_CURSOR_RIGHT].ledPos = 15,
  [BTN_KEY_SPEED_CHANGE].ledPos = 14,
  [BTN_KEY_PAGE_UP].ledPos = 17,
  [BTN_KEY_PAGE_DOWN].ledPos = 9,
  [BTN_KEY_PAUSE].ledPos = 11,
  [BTN_KEY_PLAY].ledPos = 19,
};

typedef struct buttonInfo_t {
  uint32_t color; /* RGB color of button */
} buttonInfo_t;

static buttonInfo_t buttonInfo[BTN_NOF_BUTTONS];

typedef struct wheelInfo_t {
  int8_t ledPos;
  uint32_t color;
} wheelInfo_t;

static wheelInfo_t wheelInfo[] = {
  {0, 0},
  {2, 0},
  {4, 0},
  {6, 0}
};

void LedMatrix_SetWheelColor(uint32_t color) {
  for(int i=0; i<sizeof(wheelInfo)/sizeof(wheelInfo[0]); i++) {
    wheelInfo[i].color = color;
  }
}

bool LedMatrix_GetWheelColor(size_t index, uint32_t *color, int *ledPos) {
  if (index<sizeof(wheelInfo)/sizeof(wheelInfo[0])) {
    *color = wheelInfo[index].color;
    *ledPos = wheelInfo[index].ledPos;
    return true;
  }
  return false;
}

static wheelInfo_t wheelRotationInfo[] = {
  {0, 0},
  {1, 0},
  {2, 0},
  {3, 0},
  {4, 0},
  {5, 0},
  {6, 0},
  {7, 0},
};

void LedMatrix_SetRotationWheelColor(uint32_t color, uint32_t pos) {
  size_t nofPositions = sizeof(wheelRotationInfo)/sizeof(wheelRotationInfo[0]);
  for(int i=0; i<nofPositions; i++) {
    wheelRotationInfo[i].color = 0;
  }
  wheelRotationInfo[pos%nofPositions].color = color;
}

bool LedMatrix_GetRotationWheelColor(size_t index, uint32_t *color, int *ledPos) {
  if (index<sizeof(wheelRotationInfo)/sizeof(wheelRotationInfo[0])) {
    *color = wheelRotationInfo[index].color;
    *ledPos = wheelRotationInfo[index].ledPos;
    return true;
  }
  return false;
}


int8_t LedMatrix_GetLedPos(BTN_Buttons_e button) {
  return buttonToLedPos[button].ledPos;
}

uint32_t LedMatrix_GetButtonColor(BTN_Buttons_e button) {
  return buttonInfo[button].color;
}

void LedMatrix_SetButtonColor(BTN_Buttons_e button, uint32_t color) {
  buttonInfo[button].color = color;
}
