/*
 * uart.h
 *
 *  Created on: Jul 7, 2026
 *      Author: Annanya P Sahoo
 */
//
//#ifndef INC_UART_H_
//#define INC_UART_H_

#ifndef __UART_H
#define __UART_H

#include "main.h"

void UART_Send(char *msg);
void UART_ReceiveChar(char *ch);
void UART_ReceiveString(char *buffer);

#endif

//#endif /* INC_UART_H_ */
