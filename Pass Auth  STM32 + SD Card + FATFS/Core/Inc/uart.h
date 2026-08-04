/**
 ******************************************************************************
 * @file           : uart.h
 * @brief          : UART Communication Driver
 * @author         : Annanya
 ******************************************************************************
 */

#ifndef __UART_H
#define __UART_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include <stdint.h>

/* Buffer Sizes --------------------------------------------------------------*/
#define UART_MAX_RX_LENGTH      50
#define UART_MAX_TX_LENGTH      200

/* Public Functions ----------------------------------------------------------*/

/**
 * @brief Send one character over UART.
 * @param ch Character to transmit.
 */
void UART_SendChar(char ch);

/**
 * @brief Send a string over UART.
 * @param str Null-terminated string.
 */
void UART_SendString(const char *str);

/**
 * @brief Send a new line.
 */
void UART_NewLine(void);

/**
 * @brief Clear terminal screen.
 */
void UART_ClearScreen(void);

/**
 * @brief Print application title.
 */
void UART_PrintHeader(void);

/**
 * @brief Receive a string from UART.
 *
 * User types characters until ENTER is pressed.
 * Backspace is supported.
 *
 * @param buffer Buffer to store received string.
 * @param maxLength Maximum allowed length.
 */
void UART_ReceiveString(char *buffer, uint16_t maxLength);

/**
 * @brief Receive a single character.
 *
 * @return Received character.
 */
char UART_ReceiveChar(void);

#ifdef __cplusplus
}
#endif

#endif
