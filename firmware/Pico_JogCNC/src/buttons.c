/*!
 * Copyright (c) 2022-2026, Erich Styger
 *
 * SPDX-License-Identifier: BSD-3-Clause
 * \file
 * \brief Buttons module implementation.
 */

#include "platform.h"
#if PL_CONFIG_USE_BUTTONS
#include "buttons.h"
#include "buttons_config.h"
#include <assert.h>
#include "McuButton.h"
#include "McuUtility.h"
#include "McuRTOS.h"
#include "McuLED.h"
#include "McuLog.h"
#include "leds.h"
#include "debounce.h"
#if configUSE_SEGGER_SYSTEM_VIEWER_HOOKS
  #include "McuSystemView.h"
#endif
#include "keyMatrix.h"

typedef struct BTN_Desc_t {
  McuBtn_Handle_t handle; /* handle of button pin */
} BTN_Desc_t;

static BTN_Desc_t BTN_Infos[1]; /* only for wheel-center button */

bool BTN_IsPressed(BTN_Buttons_e btn) {
  assert(btn<BTN_NOF_BUTTONS);
  return McuBtn_IsOn(BTN_Infos[btn].handle);
}

uint32_t BTN_GetButtons(void) {
  uint32_t val = 0;
  uint8_t row, col;

  if (BTN_IsPressed(BTN_WHEEL_CENTER)) {
    val |= 1<<BTN_WHEEL_CENTER;
  }
  if (KeyMatrix_Scan(&row, &col)) {
    val |= KeyMatrix_RowColToButtonBit(row, col);
  }
  return val;
}


#if McuLib_CONFIG_CPU_IS_RPxxxx && PL_CONFIG_USE_BUTTONS_IRQ
static void gpio_IsrCallback(uint gpio, uint32_t events) {
  uint32_t button = 0; /* init */
  BaseType_t xHigherPriorityTaskWoken = false;

  switch(gpio) {
    case BUTTONS_PINS_WHEEL_CENTER_PIN:
      button = 1<<BTN_WHEEL_CENTER;
      break;
     default:
      button = 0;
      break;
  }
  if (button!=0) {
    Debounce_StartDebounceFromISR(button, &xHigherPriorityTaskWoken);
  }
}
#endif

static const char *buttonTexts[BTN_NOF_BUTTONS] = 
{
  BUTTONS_CONFIG_BUTTON_TEXT
};

void BTN_AddButtonText(uint32_t buttonBits, char *buf, size_t bufSize) {
  for(BTN_Buttons_e b=0; b<BTN_NOF_BUTTONS; b++) {
    if (buttonBits&(1<<b)) {
      McuUtility_strcat(buf, bufSize, (unsigned char*)buttonTexts[b]);
    }
  }
}

#if PL_CONFIG_USE_SHELL
static uint8_t PrintStatus(McuShell_ConstStdIOType *io) {
  uint8_t buf[64];

  McuShell_SendStatusStr((const unsigned char*)"button", (const unsigned char*)"button status\r\n", io->stdOut);
  McuBtn_GetPinStatusString(BTN_Infos[BTN_WHEEL_CENTER].handle, buf, sizeof(buf));
  McuUtility_strcat(buf, sizeof(buf), (unsigned char*)"\r\n");
  McuShell_SendStatusStr((const unsigned char*)"  wheel-center", (const unsigned char*)buf, io->stdOut);
  return ERR_OK;
}

static uint8_t PrintHelp(McuShell_ConstStdIOType *io) {
  McuShell_SendHelpStr((unsigned char*)"button", (const unsigned char*)"Group of button commands\r\n", io->stdOut);
  McuShell_SendHelpStr((unsigned char*)"  help|status", (const unsigned char*)"Print help or status information\r\n", io->stdOut);
  return ERR_OK;
}

uint8_t BTN_ParseCommand(const uint8_t *cmd, bool *handled, McuShell_ConstStdIOType *io) {
  if (McuUtility_strcmp((char*)cmd, McuShell_CMD_HELP)==0 || McuUtility_strcmp((char*)cmd, "button help")==0) {
    *handled = TRUE;
    return PrintHelp(io);
  } else if ((McuUtility_strcmp((char*)cmd, McuShell_CMD_STATUS)==0) || (McuUtility_strcmp((char*)cmd, "button status")==0)) {
    *handled = TRUE;
    return PrintStatus(io);
  }
  return ERR_OK; /* no error */
}
#endif /* PL_CONFIG_USE_SHELL */

void BTN_Deinit(void) {
  for(int i=0; i<sizeof(BTN_Infos)/sizeof(BTN_Infos[0]); i++) {
    BTN_Infos[i].handle = McuBtn_DeinitButton(BTN_Infos[i].handle);
  }
}

void BTN_Init(void) {
  McuBtn_Config_t btnConfig;

  BUTTONS_ENABLE_CLOCK();
  McuBtn_GetDefaultConfig(&btnConfig);
  btnConfig.isLowActive = true;

  btnConfig.hw.pin = BUTTONS_PINS_WHEEL_CENTER_PIN;
  btnConfig.hw.pull = McuGPIO_PULL_UP;
  BTN_Infos[BTN_WHEEL_CENTER].handle = McuBtn_InitButton(&btnConfig);

  #if PL_CONFIG_USE_BUTTONS_IRQ
    gpio_set_irq_enabled_with_callback(BUTTONS_PINS_WHEEL_CENTER_PIN, GPIO_IRQ_EDGE_FALL, true, &gpio_IsrCallback);
  #endif
}

#endif /* PL_CONFIG_USE_BUTTONS */
