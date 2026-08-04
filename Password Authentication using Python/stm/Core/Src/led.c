#include "led.h"

void LED_Success(void)
{
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET);
}

void LED_Fail(void)
{
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_SET);
}

void LED_Blink(int count)
{
    for(int i = 0; i < count; i++)
    {
        HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_13);

        HAL_Delay(200);

        HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_13);

        HAL_Delay(200);
    }
}
