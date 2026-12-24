/*!
 * Copyright (c) 2023-2024, Erich Styger
 *
 * SPDX-License-Identifier: BSD-3-Clause
 * \file
 * \brief Quadrature encoder implementation.
 */

#include "quadrature.h"
#include "McuGPIO.h"
#include "McuLog.h"
#include "McuShell.h"
#include "McuUtility.h"

static uint32_t Quadrature_pos = 0;
static uint32_t Quadrature_errors = 0;

#define QUAD_ERR_STATE  			(-99) /* special error state, must not be -1, 0 or 1 */

/*
 * Table with prev, curr and resulting step. ERR_STATE is a special value for error (missing step)

  --+     +----
    |     |
    +-----+

  ----+     +----
      |     |
      +-----+

  11 01 00 10 11  ---> positive
*/
static const int8_t quadTable[4][4] =
{
  /* 00 -> 00 */ [0][0]=0,
  /* 00 -> 01 */ [0][1]=1,
  /* 00 -> 10 */ [0][2]=-1,
  /* 00 -> 11 */ [0][3]=QUAD_ERR_STATE,

  /* 01 -> 00 */ [1][0]=-1,
  /* 01 -> 01 */ [1][1]=0,
  /* 01 -> 10 */ [1][2]=QUAD_ERR_STATE,
  /* 01 -> 11 */ [1][3]=1,

  /* 10 -> 00 */ [2][0]=1,
  /* 10 -> 01 */ [2][1]=QUAD_ERR_STATE,
  /* 10 -> 10 */ [2][2]=0,
  /* 10 -> 11 */ [2][3]=-1,

  /* 11 -> 00 */ [3][0]=QUAD_ERR_STATE,
  /* 11 -> 01 */ [3][1]=-1,
  /* 11 -> 10 */ [3][2]=1,
  /* 11 -> 11 */ [3][3]=0,
};

static McuGPIO_Handle_t encPinA, encPinB;

void Quadrature_Scan(void) {
  static uint32_t cntr = 0; /* called at 1 kHz rate */
	static int prev = 0;

  cntr++;
  if ((cntr%5)!=0) { /* reduce scan rate to 200 Hz */
    return;
  }
	int curr = (McuGPIO_GetValue(encPinA)<<1) + McuGPIO_GetValue(encPinB);
	int newStep = quadTable[prev][curr];
	prev = curr;
	if (newStep==QUAD_ERR_STATE) { /* error */
		Quadrature_errors++;
    McuLog_error("nof errors: %d, Quadrature_errors");
	} else {
		Quadrature_pos += newStep;
    if (newStep!=0) {
      McuLog_trace("pos: %d", Quadrature_pos);
    }
	}
}

uint32_t Quadrature_GetErrors(void) {
	return Quadrature_errors;
}

uint32_t Quadrature_GetPos(void) {
	return Quadrature_pos;
}

void Quadrature_SetPos(uint32_t pos) {
	Quadrature_pos = pos;
}

static uint8_t PrintStatus(McuShell_ConstStdIOType *io) {
  uint8_t buf[32] = {};

  McuShell_SendStatusStr((unsigned char*)"quad", (const unsigned char*)"Status of quadrature counter\r\n", io->stdOut);
  McuUtility_strcatNum32u(buf, sizeof(buf), Quadrature_GetPos());
  McuUtility_strcat(buf, sizeof(buf), "\r\n");
  McuShell_SendStatusStr("  counter", buf, io->stdOut);
  return ERR_OK;
}

uint8_t Quadrature_ParseCommand(const unsigned char *cmd, bool *handled, const McuShell_StdIOType *io) {
  uint8_t res = ERR_OK;

  if (McuUtility_strcmp((char*)cmd, McuShell_CMD_HELP)==0 || McuUtility_strcmp((char*)cmd, "quad help")==0) {
    McuShell_SendHelpStr((unsigned char*)"quad", (const unsigned char*)"Group of quadrature counter commands\r\n", io->stdOut);
    McuShell_SendHelpStr((unsigned char*)"  help|status", (const unsigned char*)"Print help or status information\r\n", io->stdOut);
    *handled = true;
    return ERR_OK;
  } else if ((McuUtility_strcmp((char*)cmd, McuShell_CMD_STATUS)==0) || (McuUtility_strcmp((char*)cmd, "quad status")==0)) {
    *handled = true;
    return PrintStatus(io);
  }
  return ERR_OK;
}

static void initPins(void) {
  McuGPIO_Config_t config;

  McuGPIO_GetDefaultConfig(&config);
  config.isInput = true;
  config.isHighOnInit = false;
  config.hw.pull = McuGPIO_PULL_UP;
  config.hw.pin = 3; /* GPIO3 */
  encPinA = McuGPIO_InitGPIO(&config);
  if (encPinA==NULL) {
    McuLog_fatal("cannot initialize pin");
    for(;;){}
  }
  config.hw.pin = 4; /* GPIO4 */
  encPinB = McuGPIO_InitGPIO(&config);
  if (encPinB==NULL) {
    McuLog_fatal("cannot initialize pin");
    for(;;){}
  }
}

void Quadrature_Init(void) {
  Quadrature_pos = 0;
  Quadrature_errors = 0;
  initPins();
}