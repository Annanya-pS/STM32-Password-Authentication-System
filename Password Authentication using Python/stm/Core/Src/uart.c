#include "uart.h"
#include <string.h>

extern UART_HandleTypeDef huart1;

void UART_Send(char *msg)
{
    HAL_UART_Transmit(&huart1,
                      (uint8_t *)msg,
                      strlen(msg),
                      HAL_MAX_DELAY);
}

void UART_ReceiveChar(char *ch)
{
    HAL_UART_Receive(&huart1,
                     (uint8_t *)ch,
                     1,
                     HAL_MAX_DELAY);
}

void UART_ReceiveString(char *buffer)
{
    char ch;
    int i = 0;

    while (1)
    {
        UART_ReceiveChar(&ch);

        if (ch == '\r')
        {
            UART_ReceiveChar(&ch);     // Consume '\n'
            break;
        }

        if (i < 99)
        {
            buffer[i++] = ch;
        }
    }

    buffer[i] = '\0';
}
