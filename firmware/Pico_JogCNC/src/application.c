/*!
 * Copyright (c) 2023-2024, Erich Styger
 *
 * SPDX-License-Identifier: BSD-3-Clause
 * \file
 * \brief Application module implementation.
 */

#include "platform.h"
#if PL_CONFIG_USE_PICO_W
  #include "pico/cyw43_arch.h"
  #include "McuPicoWiFi.h"
#endif
#include "application.h"
#include "McuRTOS.h"
#include "McuLog.h"
#include "McuUtility.h"
#include "McuLED.h"
#include "leds.h"
#include "tusb.h"
#if PL_CONFIG_USE_BUTTONS && !PL_CONFIG_USE_BUTTONS_IRQ
  #include "buttons.h"
  #include "debounce.h"
#endif
#if PL_CONFIG_USE_OLED
  #include "oled.h"
#endif
#if PL_CONFIG_USE_GCOV
  #include "McuCoverage.h"
#endif
#if PL_CONFIG_USE_GPROF
  #include "profile_test.h"
#endif
#include <stdio.h>
#if MCU_MQTT_CLIENT_CONFIG_ENABLED
  #include "McuMqttClient.h"
#endif
#if PL_CONFIG_USE_SENSOR
  #include "mqtt_sensor.h"
  #include "sensor.h"
#endif
#if PL_CONFIG_USE_WATCHDOG
  #include "McuWatchdog.h"
#endif
#include "buttonHID.h"
#include "keyMatrix.h"
#include "NeoPixel.h"
#include "ledMatrix.h"
#include "quadrature.h"

#define COLOR_X_AXIS        0xffff00
#define COLOR_Y_AXIS        0xff00ff
#define COLOR_Z_AXIS        0x00ffff
#define COLOR_CHANGE_SPEED  0xffffff

#if PL_CONFIG_USE_BUTTONS
static void SetButtonColor(uint32_t buttonBits, uint32_t color) {
  uint32_t currColor;

  for(BTN_Buttons_e b=0; b<BTN_NOF_BUTTONS; b++) {
    if (buttonBits&(1<<b)) {
        LedMatrix_SetButtonColor(b, color);
    }
  }
}

static void UpdateOledJogAxis(void) {
  char buf[16];

  McuUtility_strcpy(buf, sizeof(buf), "jog: ");
  McuUtility_chcat(buf, sizeof(buf), ButtonHID_GetCurrentJogAxis());
  OLED_SendText(buf, 1);
}

static void UpdateOledSpeed(void) {
  OLED_SendText(ButtonHID_SpeedToText(ButtonHID_GetCurrentSpeed()), 0);
}

static void UpdateAxisLeds(void) {
  char axis = ButtonHID_GetCurrentJogAxis();
  uint32_t color;
  switch(axis) {
    case 'X':
      color = COLOR_X_AXIS;
      LedMatrix_SetButtonColor(BTN_KEY_AXIS_X, color);
      LedMatrix_SetButtonColor(BTN_KEY_AXIS_Y, 0);
      LedMatrix_SetButtonColor(BTN_KEY_AXIS_Z, 0);
      LedMatrix_SetWheelColor(NEO_BrightnessPercentColor(COLOR_X_AXIS, 40));
      break;
    case 'Y':
      color = COLOR_Y_AXIS;
      LedMatrix_SetButtonColor(BTN_KEY_AXIS_X, 0);
      LedMatrix_SetButtonColor(BTN_KEY_AXIS_Y, color);
      LedMatrix_SetButtonColor(BTN_KEY_AXIS_Z, 0);
      LedMatrix_SetWheelColor(NEO_BrightnessPercentColor(COLOR_Y_AXIS, 40));
      break;
    case 'Z':
      color = COLOR_Z_AXIS;
      LedMatrix_SetButtonColor(BTN_KEY_AXIS_X, 0);
      LedMatrix_SetButtonColor(BTN_KEY_AXIS_Y, 0);
      LedMatrix_SetButtonColor(BTN_KEY_AXIS_Z, color);
      LedMatrix_SetWheelColor(NEO_BrightnessPercentColor(COLOR_Z_AXIS, 40));
      break;
    default: break;
  }
}

void App_OnButtonEvent(uint32_t buttonBits, McuDbnc_EventKinds kind) {
  unsigned char buf[64];

  buf[0] = '\0';
  BTN_AddButtonText(buttonBits, buf, sizeof(buf));
  switch(kind) {
    case MCUDBNC_EVENT_PRESSED:             McuUtility_strcat(buf, sizeof(buf), (const unsigned char*)" pressed"); break;
    case MCUDBNC_EVENT_PRESSED_REPEAT:      McuUtility_strcat(buf, sizeof(buf), (const unsigned char*)" pressed repeat"); break;
    case MCUDBNC_EVENT_LONG_PRESSED:        McuUtility_strcat(buf, sizeof(buf), (const unsigned char*)" long pressed"); break;
    case MCUDBNC_EVENT_LONG_PRESSED_REPEAT: McuUtility_strcat(buf, sizeof(buf), (const unsigned char*)" long pressed repeat"); break;
    case MCUDBNC_EVENT_RELEASED:            McuUtility_strcat(buf, sizeof(buf), (const unsigned char*)" released"); break;
    case MCUDBNC_EVENT_LONG_RELEASED:       McuUtility_strcat(buf, sizeof(buf), (const unsigned char*)" long released"); break;
    case MCUDBNC_EVENT_END:                 McuUtility_strcat(buf, sizeof(buf), (const unsigned char*)" end"); break;
    default: break;
  } /* switch */
  if (buf[0]!='\0') {
    McuLog_info((char*)buf);
  #if PL_CONFIG_USE_OLED
    //OLED_SendText(buf, 0);
  #endif
  }
  if (kind==MCUDBNC_EVENT_PRESSED) {
    ButtonHID_SendButtonUsbHidKey(buttonBits, true);
  } else if (kind==MCUDBNC_EVENT_RELEASED || kind==MCUDBNC_EVENT_LONG_RELEASED || kind==MCUDBNC_EVENT_END) {
    ButtonHID_SendButtonUsbHidKey(buttonBits, false);
  }
  if (buttonBits&(1<<BTN_KEY_SPEED_CHANGE)) {
    if (kind==MCUDBNC_EVENT_PRESSED) {
      UpdateOledSpeed();
    }
  }
  if (buttonBits&(1<<BTN_WHEEL_CENTER)) {
    if (kind==MCUDBNC_EVENT_PRESSED) {
      ButtonHID_AxisChange();
      UpdateOledJogAxis();
      UpdateAxisLeds();
    }
  }
  if (buttonBits&((1<<BTN_KEY_AXIS_X)|(1<<BTN_KEY_AXIS_Y)|(1<<BTN_KEY_AXIS_Z))) {
    if (kind==MCUDBNC_EVENT_PRESSED) {
      UpdateOledJogAxis();
      UpdateAxisLeds();
    }
  } 
}
#endif

#define ROTARY_STOP_TIMEOUT_MS  100

typedef enum {
  ROTARY_STOPPED,
  ROTARY_FORWARD,
  ROTARY_BACKWARD
} RotaryState_t;

void handleRotary(void) {
  static RotaryState_t state = ROTARY_STOPPED;
  static uint32_t lastPos;
  static TickType_t lastMoveTick;
  static bool initialized = false;

  uint32_t pos = Quadrature_GetPos();
  TickType_t now = xTaskGetTickCount();
  int32_t delta;
  RotaryState_t newState;

  if (!initialized) {
    lastPos = pos;
    initialized = true;
    return;
  }
  delta = (int32_t)(pos - lastPos);
  lastPos = pos;
  if (delta != 0) { /* encoder has moved */
    lastMoveTick = now;
    newState = delta > 0 ? ROTARY_FORWARD : ROTARY_BACKWARD;

    if (newState != state) {
      if (state != ROTARY_STOPPED) {
        /* direction change: stop previous movement */
        McuLog_info("counter has been stopped");
        ButtonHID_SendRotaryUsbHidKey(ButtonHID_GetCurrentJogAxis(), false /* don't care */, false);
      }
      if (newState == ROTARY_FORWARD) {
        McuLog_info("counter is going forward");
        ButtonHID_SendRotaryUsbHidKey(ButtonHID_GetCurrentJogAxis(), true, true);
      } else {
        McuLog_info("counter is going backward");
        ButtonHID_SendRotaryUsbHidKey(ButtonHID_GetCurrentJogAxis(), false, true);
      }
      state = newState;
    }
  } else if (state != ROTARY_STOPPED) {
    /* check for movement timeout */
    if ((TickType_t)(now - lastMoveTick) > pdMS_TO_TICKS(ROTARY_STOP_TIMEOUT_MS)) {
      McuLog_info("counter has been stopped");
      ButtonHID_SendRotaryUsbHidKey(ButtonHID_GetCurrentJogAxis(), false /* don't care */, false);
      state = ROTARY_STOPPED;
    }
  }
}

static void AppTask(void *pv) {
  uint8_t row, column;
  uint32_t pos = 0, oldPos = 0;
  bool forward = false;
  bool isMoving = false;
 
  LedMatrix_SetButtonColor(BTN_KEY_CURSOR_LEFT, COLOR_X_AXIS);
  LedMatrix_SetButtonColor(BTN_KEY_CURSOR_RIGHT, COLOR_X_AXIS);
  LedMatrix_SetButtonColor(BTN_KEY_CURSOR_UP, COLOR_Y_AXIS);
  LedMatrix_SetButtonColor(BTN_KEY_CURSOR_DOWN, COLOR_Y_AXIS);
  LedMatrix_SetButtonColor(BTN_KEY_PAGE_UP, COLOR_Z_AXIS);
  LedMatrix_SetButtonColor(BTN_KEY_PAGE_DOWN, COLOR_Z_AXIS);
  LedMatrix_SetButtonColor(BTN_KEY_SPEED_CHANGE, COLOR_CHANGE_SPEED);
  UpdateOledJogAxis();
  UpdateOledSpeed();
  UpdateAxisLeds();
  for(;;) {
  #if PL_CONFIG_USE_BUTTONS && !PL_CONFIG_USE_BUTTONS_IRQ
    uint32_t buttons;

    buttons = BTN_GetButtons();
    if (buttons!=0) { /* poll buttons */
      Debounce_StartDebounce(buttons);
    }
    handleRotary();
    vTaskDelay(pdMS_TO_TICKS(20));
  #else
    vTaskDelay(pdMS_TO_TICKS(1000));
  #endif
  }
}

void App_Init(void) {
#if PL_CONFIG_USE_APP_TASK
  if (xTaskCreate(
      AppTask,  /* pointer to the task */
      "App", /* task name for kernel awareness debugging */
      1500/sizeof(StackType_t), /* task stack size */
      (void*)NULL, /* optional task startup argument */
      tskIDLE_PRIORITY+2,  /* initial priority */
      (TaskHandle_t*)NULL /* optional task handle to create */
    ) != pdPASS)
  {
    McuLog_fatal("Failed creating task");         // GCOVR_EXCL_LINE
    for(;;){} /* error! probably out of memory */ // GCOVR_EXCL_L222222222222222222222221432222222222222222222222222222222222111111111111111111111111111144444444444INE
  }
#endif /* P                                                                                                                                          3222222222222222222222222222222222222L_CONFIG_USE_APP_TASK */
}
