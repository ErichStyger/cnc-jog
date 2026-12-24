/*
 * Copyright (c) 2026, Erich Styger
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "McuRTOS.h"
#include "NeoPixel.h"
#include "McuLog.h"
#include "buttons.h"
#include "ledMatrix.h"
#include "quadrature.h"

static void neoAppTask(void *pv) {
  uint8_t red=0, green=0, blue=0;
  uint32_t cntr = 0;
  uint32_t quadPos, quadOldPos;
  uint32_t color;
  int i, ledPos;
  bool isRotating;
  
  NEO_ClearAllPixel();
  NEO_TransferPixels();
  quadPos = quadOldPos = 0;
  for(;;) {
#if 0
    cntr++;
    if ((cntr%3)==0) {
      red += 2;
      if (red>200) {
        red = 0;
      }
    }
    if ((cntr%7)==0) {
      green += 2;
      if (green>200) {
        green = 0;
      }
    }
    if ((cntr%5)==0) {
      blue += 2;
      if (blue>200) {
        blue = 0;
      }
    }
    NEO_SetAllPixelColor(NEO_COMBINE_RGB(red, green, blue));
#else
#if 1
    for(BTN_Buttons_e b=0; b<BTN_NOF_BUTTONS; b++) {
      int pos = LedMatrix_GetLedPos(b);
      if (pos>=0) {
        uint32_t color = LedMatrix_GetButtonColor(b);
        NEO_SetPixelColor(NEO_LANE_START, pos, color);
      }
    }
#if 1
    i = 0;
    while(LedMatrix_GetWheelColor(i, &color, &ledPos)) {
      if (ledPos>=0) {
        NEO_SetPixelColor(NEO_LANE_START, ledPos, color);
      }
      i++;
    }
 #endif 
    quadPos = Quadrature_GetPos();
    if (quadPos>quadOldPos) {
      quadOldPos = quadPos;
      color = 0;
      (void)LedMatrix_GetWheelColor(0, &color, &ledPos);
      LedMatrix_SetRotationWheelColor(color, quadPos/4);
      isRotating = true;
    } else if (quadPos<quadOldPos) {
      quadOldPos = quadPos;
      color = 0;
      (void)LedMatrix_GetWheelColor(0, &color, &ledPos);
      LedMatrix_SetRotationWheelColor(color, quadPos/4);
      isRotating = true;
    } else {
      isRotating = false;
    }
    if (isRotating) {
      i = 0;
      while(LedMatrix_GetRotationWheelColor(i, &color, &ledPos)) {
        if (ledPos>=0) {
          NEO_SetPixelColor(NEO_LANE_START, ledPos, color);
        }
        i++;
      }
    }
#endif
#endif
    NEO_TransferPixels();
    vTaskDelay(pdMS_TO_TICKS(100));
  }
}

void NeoApp_Init(void) {
  BaseType_t res;
  res = xTaskCreate(neoAppTask, "neoAppTask", 1024/sizeof(StackType_t), NULL, tskIDLE_PRIORITY, NULL);
  if (res!=pdPASS) {
    McuLog_fatal("failed creating blinky!");
  }
}
