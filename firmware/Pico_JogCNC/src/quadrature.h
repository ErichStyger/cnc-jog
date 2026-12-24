/*!
 * Copyright (c) 2023-2024, Erich Styger
 *
 * SPDX-License-Identifier: BSD-3-Clause
 * \file
 * \brief Quadrature encoder interface.
 */

#ifndef _QUADRATURE_H__
#define _QUADRATURE_H__

#include <stdint.h>
#include "McuShell.h"

/* call it as fast as possible to scan the pins */
void Quadrature_Scan(void);

/* returns the current position */
uint32_t Quadrature_GetPos(void);

/* set the current position */
void Quadrature_SetPos(uint32_t pos);

/* return the number of errors */
uint32_t Quadrature_GetErrors(void);

/*!
 * \brief Module command line parser
 * \param cmd Pointer to command string to be parsed
 * \param handled Set to TRUE if command has handled by parser
 * \param io Shell standard I/O handler
 * \return Error code, ERR_OK if everything was ok
 */
uint8_t Quadrature_ParseCommand(const unsigned char *cmd, bool *handled, const McuShell_StdIOType *io);

/* initialize driver module */
void Quadrature_Init(void);

#endif /* _QUADRATURE_H__ */