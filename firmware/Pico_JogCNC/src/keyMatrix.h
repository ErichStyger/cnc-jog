/*
 * Copyright (c) 2026, Erich Styger
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef __KEY_MATRIX_H__
#define __KEY_MATRIX_H__

#include <stdbool.h>
#include <stdint.h>

uint32_t KeyMatrix_RowColToButtonBit(uint8_t row, uint8_t column);

bool KeyMatrix_Scan(uint8_t *rowp, uint8_t *columnp);

void KeyMatrix_Init(void);

#endif /* __KEY_MATRIX_H__ */