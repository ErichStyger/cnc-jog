/*
 * Copyright (c) 2026, Erich Styger
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

 #ifndef _LED_MATRIX_H__
 #define _LED_MATRIX_H__

 #include <stdint.h>
 #include "buttons.h"

int8_t LedMatrix_GetLedPos(BTN_Buttons_e button);

uint32_t LedMatrix_GetButtonColor(BTN_Buttons_e button);

void LedMatrix_SetButtonColor(BTN_Buttons_e button, uint32_t color);

void LedMatrix_SetWheelColor(uint32_t color);

bool LedMatrix_GetWheelColor(size_t index, uint32_t *color, int *ledPos);

void LedMatrix_SetRotationWheelColor(uint32_t color, uint32_t pos);

bool LedMatrix_GetRotationWheelColor(size_t index, uint32_t *color, int *ledPos);


 #endif /* _LED_MATRIX_H__ */