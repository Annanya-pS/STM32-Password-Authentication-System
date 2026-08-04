/*
 * uart.c
 *
 *  Created on: Jul 23, 2026
 *      Author: Annanya P Sahoo
 */


/**
 ******************************************************************************
 * @file    uart.c
 * @brief   UART Communication Driver
 * @author  Annanya
 ******************************************************************************
 */

#include "uart.h"
#include "main.h"

extern UART_HandleTypeDef huart2;

#include <string.h>

/*----------------------------------------------------------------------------
 * Send a single character
 *---------------------------------------------------------------------------*/
void UART_SendChar(char ch)
{
    HAL_UART_Transmit(&huart2,
                      (uint8_t *)&ch,
                      1,
                      HAL_MAX_DELAY);
}

/*----------------------------------------------------------------------------
 * Send a null-terminated string
 *---------------------------------------------------------------------------*/
void UART_SendString(const char *str)
{
    HAL_UART_Transmit(&huart2,
                      (uint8_t *)str,
                      strlen(str),
                      HAL_MAX_DELAY);
}

/*----------------------------------------------------------------------------
 * Print a new line
 *---------------------------------------------------------------------------*/
void UART_NewLine(void)
{
    UART_SendString("\r\n");
}

/*----------------------------------------------------------------------------
 * Clear terminal using ANSI escape sequence
 *---------------------------------------------------------------------------*/
void UART_ClearScreen(void)
{
    UART_SendString("\033[2J");
    UART_SendString("\033[H");
}

/*----------------------------------------------------------------------------
 * Print project header
 *---------------------------------------------------------------------------*/
void UART_PrintHeader(void)
{
    UART_ClearScreen();

    UART_SendString("========================================\r\n");
    UART_SendString(" UART PASSWORD AUTHENTICATION SYSTEM\r\n");
    UART_SendString("========================================\r\n");
    UART_NewLine();
}

/*----------------------------------------------------------------------------
 * Receive one character
 *---------------------------------------------------------------------------*/
char UART_ReceiveChar(void)
{
    char ch;

    HAL_UART_Receive(&huart2,
                     (uint8_t *)&ch,
                     1,
                     HAL_MAX_DELAY);

    return ch;
}

/*----------------------------------------------------------------------------
 * Receive a complete string
 *---------------------------------------------------------------------------*/
void UART_ReceiveString(char *buffer, uint16_t maxLength)
{
    uint16_t index = 0;
    char ch;

    while (1)
    {
        ch = UART_ReceiveChar();

        /* ENTER key */
        if (ch == '\r' || ch == '\n')
        {
            UART_NewLine();
            break;
        }

        /* Backspace */
        if ((ch == '\b' || ch == 127) && index > 0)
        {
            index--;

            UART_SendString("\b \b");

            continue;
        }

        /* Ignore characters beyond buffer size */
        if (index >= (maxLength - 1))
        {
            continue;
        }

        buffer[index++] = ch;

        UART_SendChar(ch);
    }

    buffer[index] = '\0';
}
