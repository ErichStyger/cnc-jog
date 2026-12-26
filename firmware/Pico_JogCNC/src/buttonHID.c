/*!
 * Copyright (c) 2026, Erich Styger
 *
 * SPDX-License-Identifier: BSD-3-Clause
 * \file
 * \brief Button to HID keys implementation.
 */

#include "buttonHID.h"
#include "tusb.h"
#include "buttons.h"
#include "McuLog.h"

typedef struct buttonHidCode_t {
  uint8_t key; /* e.g. HID_KEY_A */
  hid_keyboard_modifier_bm_t modifier; /* e.g. KEYBOARD_MODIFIER_LEFTCTRL */
  const char *txt; /* descriptive text for it */
} buttonHidCode_t;

static ButtonHID_SpeedMode_e currSpeed = ButtonHID_SpeedMode_Fast;
static char currJogAxis = 'X'; /* X, Y or Z */

static const buttonHidCode_t buttonToKey[BTN_NOF_BUTTONS] = {
  [BTN_WHEEL_CENTER].key = HID_KEY_NONE,
  [BTN_WHEEL_CENTER].modifier = 0,
  [BTN_WHEEL_CENTER].txt = "a",
  [BTN_WHEEL_LEFT].key = HID_KEY_ARROW_LEFT,
  [BTN_WHEEL_LEFT].modifier = 0,
  [BTN_WHEEL_LEFT].txt = "arrow-left",
  [BTN_WHEEL_RIGHT].key = HID_KEY_ARROW_RIGHT,
  [BTN_WHEEL_RIGHT].modifier = 0,
  [BTN_WHEEL_RIGHT].txt = "arrow-right",
  [BTN_WHEEL_UP].key = HID_KEY_ARROW_UP,
  [BTN_WHEEL_UP].modifier = 0,
  [BTN_WHEEL_UP].txt = "arrow-up",
  [BTN_WHEEL_DOWN].key = HID_KEY_ARROW_DOWN,
  [BTN_WHEEL_DOWN].modifier = 0,
  [BTN_WHEEL_DOWN].txt = "arrow-down",
  [BTN_KEY_AXIS_X].key = HID_KEY_NONE,
  [BTN_KEY_AXIS_X].modifier = 0,
  [BTN_KEY_AXIS_X].txt = "axis-x",
  [BTN_KEY_PAGE_UP].key = HID_KEY_PAGE_UP,
  [BTN_KEY_PAGE_UP].modifier = 0,
  [BTN_KEY_PAGE_UP].txt = "page-up",
  [BTN_KEY_CURSOR_UP].key = HID_KEY_ARROW_UP,
  [BTN_KEY_CURSOR_UP].modifier = 0,
  [BTN_KEY_CURSOR_UP].txt = "arrow-up",
  [BTN_KEY_AXIS_Y].key = HID_KEY_NONE,
  [BTN_KEY_AXIS_Y].modifier = 0,
  [BTN_KEY_AXIS_Y].txt = "axis-y",
  [BTN_KEY_CURSOR_RIGHT].key = HID_KEY_ARROW_RIGHT,
  [BTN_KEY_CURSOR_RIGHT].modifier = 0,
  [BTN_KEY_CURSOR_RIGHT].txt = "arrow-right",
  [BTN_KEY_SPEED_CHANGE].key = HID_KEY_NONE,
  [BTN_KEY_SPEED_CHANGE].modifier = 0,
  [BTN_KEY_SPEED_CHANGE].txt = "speed-change",
  [BTN_KEY_CURSOR_LEFT].key = HID_KEY_ARROW_LEFT,
  [BTN_KEY_CURSOR_LEFT].modifier = 0,
  [BTN_KEY_CURSOR_LEFT].txt = "arrow-left",
  [BTN_KEY_AXIS_Z].key = HID_KEY_NONE,
  [BTN_KEY_AXIS_Z].modifier = 0,
  [BTN_KEY_AXIS_Z].txt = "axis-z",
  [BTN_KEY_PAGE_DOWN].key = HID_KEY_PAGE_DOWN,
  [BTN_KEY_PAGE_DOWN].modifier = 0,
  [BTN_KEY_PAGE_DOWN].txt = "page-down",
  [BTN_KEY_CURSOR_DOWN].key = HID_KEY_ARROW_DOWN,
  [BTN_KEY_CURSOR_DOWN].modifier = 0,
  [BTN_KEY_CURSOR_DOWN].txt = "arrow-down",
  [BTN_KEY_PAUSE].key = HID_KEY_SPACE,
  [BTN_KEY_PAUSE].modifier = 0,
  [BTN_KEY_PAUSE].txt = "pause",
  [BTN_KEY_PLAY].key = HID_KEY_SPACE,
  [BTN_KEY_PLAY].modifier = 0,
  [BTN_KEY_PLAY].txt = "play",
};

static buttonHidCode_t ButtonHID_GetHidForButton(BTN_Buttons_e button) {
  return buttonToKey[button];
}

void ButtonHID_SendHidKey(buttonHidCode_t hid, bool pressed) {
  uint8_t keycode[6] = {0};

  if (!tud_hid_ready()) {
    return;
  }
  if (hid.key!=HID_KEY_NONE) {
    //McuLog_trace("sending HID: '%s', %s", hid.txt, pressed?"pressed":"released");
    if (pressed) {
      keycode[0] = hid.key;
      (void)tud_hid_keyboard_report(0, hid.modifier, keycode); /* key press with optional modifier */
    } else {
      (void)tud_hid_keyboard_report(0, 0, NULL); /* key release */
    }
  }
}

static const char *speedToText[ButtonHID_SpeedMode_NOF] =
{
  [ButtonHID_SpeedMode_Fast] = "fast",
  [ButtonHID_SpeedMode_1mm] = "1mm",
  [ButtonHID_SpeedMode_0dot25mm] = "0.25mm",
  [ButtonHID_SpeedMode_0dot025mm] = "0.025mm",
};

ButtonHID_SpeedMode_e ButtonHID_GetCurrentSpeed(void) {
  return currSpeed;
}

const char *ButtonHID_SpeedToText(ButtonHID_SpeedMode_e speed) {
  return speedToText[speed];
}

char ButtonHID_GetCurrentJogAxis(void) {
  return currJogAxis;
}

void ButtonHID_SetCurrentJogAxis(char axis) {
  currJogAxis = axis;
}

void ButtonHID_AxisChange(void) {
  switch(ButtonHID_GetCurrentJogAxis()) {
    case 'X': ButtonHID_SetCurrentJogAxis('Y'); break;
    case 'Y': ButtonHID_SetCurrentJogAxis('Z'); break;
    case 'Z': ButtonHID_SetCurrentJogAxis('X'); break;
    default: break;
  }
}

static const buttonHidCode_t speedToKey[ButtonHID_SpeedMode_NOF] = {
  [ButtonHID_SpeedMode_Fast].key = HID_KEY_4,
  [ButtonHID_SpeedMode_Fast].modifier = 0,
  [ButtonHID_SpeedMode_Fast].txt = "4-fast",
  [ButtonHID_SpeedMode_1mm].key = HID_KEY_3,
  [ButtonHID_SpeedMode_1mm].modifier = 0,
  [ButtonHID_SpeedMode_1mm].txt = "3-1mm",
  [ButtonHID_SpeedMode_0dot25mm].key = HID_KEY_2,
  [ButtonHID_SpeedMode_0dot25mm].modifier = 0,
  [ButtonHID_SpeedMode_0dot25mm].txt = "2-0.05mm",
  [ButtonHID_SpeedMode_0dot025mm].key = HID_KEY_1,
  [ButtonHID_SpeedMode_0dot025mm].modifier = 0,
  [ButtonHID_SpeedMode_0dot025mm].txt = "1-0.025mm",
};

void ButtonHID_SendSpeedUsbHidKey(ButtonHID_SpeedMode_e speed, bool pressed) {
  ButtonHID_SendHidKey(speedToKey[speed], pressed);
}

void ButtonHID_SpeedChange(bool pressed) {
  if (pressed) {
    currSpeed++;
    if (currSpeed==ButtonHID_SpeedMode_NOF) {
      currSpeed = ButtonHID_SpeedMode_Fast;
    }
    McuLog_info("jog speed is: %s", ButtonHID_SpeedToText(ButtonHID_GetCurrentSpeed()));
  }
  ButtonHID_SendSpeedUsbHidKey(currSpeed, pressed);
}

void ButtonHID_SendButtonUsbHidKey(uint32_t buttonBits, bool pressed) {
  for(BTN_Buttons_e b=0; b<BTN_NOF_BUTTONS; b++) { /* check all bits */
    if (b==BTN_KEY_SPEED_CHANGE && (buttonBits&(1<<BTN_KEY_SPEED_CHANGE))) { /* special case */
      ButtonHID_SpeedChange(pressed);
    } else if (b==BTN_KEY_AXIS_X && (buttonBits&(1<<BTN_KEY_AXIS_X))) {
      ButtonHID_SetCurrentJogAxis('X');
    } else if (b==BTN_KEY_AXIS_Y && (buttonBits&(1<<BTN_KEY_AXIS_Y))) {
      ButtonHID_SetCurrentJogAxis('Y');
    } else if (b==BTN_KEY_AXIS_Z && (buttonBits&(1<<BTN_KEY_AXIS_Z))) {
      ButtonHID_SetCurrentJogAxis('Z');
    } else if (buttonBits&(1<<b)) { /* button present in button bits */
      buttonHidCode_t hid = ButtonHID_GetHidForButton(b);
      ButtonHID_SendHidKey(hid, pressed);
    }
  } /* for */
}

void ButtonHID_SendRotaryUsbHidKey(char axis, bool forward, bool pressed) {
  buttonHidCode_t hid;
  if (forward) {
    switch(axis) {
      case 'X': hid = ButtonHID_GetHidForButton(BTN_KEY_CURSOR_RIGHT); break;
      case 'Y': hid = ButtonHID_GetHidForButton(BTN_KEY_CURSOR_UP); break;
      case 'Z': hid = ButtonHID_GetHidForButton(BTN_KEY_PAGE_UP); break;
      default:
        McuLog_fatal("wrong axis '%c'", axis); return;
    }
  } else {
    switch(axis) {
      case 'X': hid = ButtonHID_GetHidForButton(BTN_KEY_CURSOR_LEFT); break;
      case 'Y': hid = ButtonHID_GetHidForButton(BTN_KEY_CURSOR_DOWN); break;
      case 'Z': hid = ButtonHID_GetHidForButton(BTN_KEY_PAGE_DOWN); break;
      default:
        McuLog_fatal("wrong axis '%c'", axis); return;
    }
  }
  ButtonHID_SendHidKey(hid, pressed);
}
