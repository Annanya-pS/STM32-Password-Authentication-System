/**
 ******************************************************************************
 * @file    led.h
 * @brief   LED Driver Header File
 ******************************************************************************
 */

#ifndef __LED_H
#define __LED_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

/* Public Functions ----------------------------------------------------------*/

void LED_On(void);
void LED_Off(void);
void LED_Toggle(void);
void LED_Blink(uint8_t times, uint32_t delay_ms);

#ifdef __cplusplus
}
#endif

#endif /* __LED_H */
