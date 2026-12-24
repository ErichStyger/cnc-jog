/*!
 * Copyright (c) 2026, Erich Styger
 *
 * SPDX-License-Identifier: BSD-3-Clause
 * \file
 * \brief Button to HID keys interface.
 */

#ifndef __BUTTON_HID_H__
#define __BUTTON_HID_H__

#include <stdint.h>
#include <stdbool.h>

typedef enum ButtonHID_SpeedMode_e {
  ButtonHID_SpeedMode_Fast,       /* 4 */
  ButtonHID_SpeedMode_1mm,        /* 3 */
  ButtonHID_SpeedMode_0dot25mm,   /* 2 */
  ButtonHID_SpeedMode_0dot025mm,  /* 1 */
  ButtonHID_SpeedMode_NOF, /* sentinel */
} ButtonHID_SpeedMode_e;

const char *ButtonHID_SpeedToText(ButtonHID_SpeedMode_e speed);

ButtonHID_SpeedMode_e ButtonHID_GetCurrentSpeed(void);

void ButtonHID_SendButtonUsbHidKey(uint32_t buttonBits, bool pressed);

/* 'X', 'Y' or 'Z' */
char ButtonHID_GetCurrentJogAxis(void);

/* 'X', 'Y' or 'Z' */
void ButtonHID_SetCurrentJogAxis(char axis);

/* rotates the axis selection: X -> Y -> Z -> X ... */
void ButtonHID_AxisChange(void);

void ButtonHID_SendRotaryUsbHidKey(char axis, bool forward, bool pressed);

#endif /* __BUTTON_HID_H__ */
