/*!
 * buttons_config.h
 *
 * Copyright (c) 2021-2023, Erich Styger
 *
 * SPDX-License-Identifier: BSD-3-Clause
 * \file
 * \brief Board-specific button pin configuration.
 */

#ifndef BUTTONS_CONFIG_H_
#define BUTTONS_CONFIG_H_

#include "McuLib.h"
#include "platform.h"

#define BUTTONS_PINS_WHEEL_CENTER_PIN         5u

#define BUTTONS_ENABLE_CLOCK() /* nothing */

typedef enum {
  BTN_WHEEL_LEFT,
  BTN_WHEEL_RIGHT,
  BTN_WHEEL_UP,
  BTN_WHEEL_DOWN,
  BTN_WHEEL_CENTER,
  BTN_KEY_CURSOR_UP,
  BTN_KEY_CURSOR_DOWN,
  BTN_KEY_CURSOR_LEFT,
  BTN_KEY_CURSOR_RIGHT,
  BTN_KEY_SPEED_CHANGE,
  BTN_KEY_AXIS_X,
  BTN_KEY_AXIS_Y,
  BTN_KEY_AXIS_Z,
  BTN_KEY_PAGE_UP,
  BTN_KEY_PAGE_DOWN,
  BTN_KEY_PAUSE,
  BTN_KEY_PLAY,
  BTN_NOF_BUTTONS  /* sentinel, must be last in list! */
} BTN_Buttons_e;

#define BUTTONS_CONFIG_BUTTON_TEXT \
  [BTN_WHEEL_CENTER]      = "wheel-center", \
  [BTN_WHEEL_LEFT]        = "wheel-left", \
  [BTN_WHEEL_RIGHT]       = "whell-right", \
  [BTN_WHEEL_UP]          = "wheel-up", \
  [BTN_WHEEL_DOWN]        = "wheel-down", \
  [BTN_KEY_AXIS_X]        = "axis-x", \
  [BTN_KEY_AXIS_Y]        = "axis-y", \
  [BTN_KEY_AXIS_Z]        = "axis-z", \
  [BTN_KEY_CURSOR_UP]     = "cursor-up", \
  [BTN_KEY_CURSOR_LEFT]   = "cursor-left", \
  [BTN_KEY_CURSOR_RIGHT]  = "cursor-right", \
  [BTN_KEY_CURSOR_DOWN]   = "cursor-up", \
  [BTN_KEY_SPEED_CHANGE]  = "speed-change", \
  [BTN_KEY_PAGE_UP]       = "page-up", \
  [BTN_KEY_PAGE_DOWN]     = "page-down", \
  [BTN_KEY_PAUSE]         = "pause", \
  [BTN_KEY_PLAY]          = "play",

#endif /* BUTTONS_CONFIG_H_ */
