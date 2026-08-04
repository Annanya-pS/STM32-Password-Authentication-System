/*
 * led.c
 *
 *  Created on: Jul 23, 2026
 *      Author: Annanya P Sahoo
 */


/**
 ******************************************************************************
 * @file    led.c
 * @brief   LED Driver Source File
 ******************************************************************************
 */

#include "led.h"

/******************************************************************************
 * IMPORTANT
 *
 * Replace LED_PORT and LED_PIN with the actual onboard LED GPIO
 * of the MCBSTM32F400 Evaluation Board.
 *
 * These are temporary placeholders.
 ******************************************************************************/

#define LED_PORT    GPIOA
#define LED_PIN     GPIO_PIN_5

/******************************************************************************
 * Turn LED ON
 ******************************************************************************/
void LED_On(void)
{
    HAL_GPIO_WritePin(LED_PORT, LED_PIN, GPIO_PIN_SET);
}

/******************************************************************************
 * Turn LED OFF
 ******************************************************************************/
void LED_Off(void)
{
    HAL_GPIO_WritePin(LED_PORT, LED_PIN, GPIO_PIN_RESET);
}

/******************************************************************************
 * Toggle LED
 ******************************************************************************/
void LED_Toggle(void)
{
    HAL_GPIO_TogglePin(LED_PORT, LED_PIN);
}

/******************************************************************************
 * Blink LED
 ******************************************************************************/
void LED_Blink(uint8_t times, uint32_t delay_ms)
{
    for(uint8_t i = 0; i < times; i++)
    {
        LED_On();
        HAL_Delay(delay_ms);

        LED_Off();
        HAL_Delay(delay_ms);
    }
}
