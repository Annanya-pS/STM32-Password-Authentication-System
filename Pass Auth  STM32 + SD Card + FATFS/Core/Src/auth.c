/*
 * auth.c
 *
 *  Created on: Jul 23, 2026
 *      Author: Annanya P Sahoo
 */


/**
 ******************************************************************************
 * @file    auth.c
 * @brief   Authentication Module
 ******************************************************************************
 */

#include "auth.h"
#include "uart.h"
#include "database.h"
#include "led.h"

#include <stdio.h>
#include <string.h>

/*---------------------------------------------------------------------------
Private Variables
---------------------------------------------------------------------------*/

static AUTH_State_t currentState = AUTH_STATE_MENU;

static char username[MAX_USERNAME_LENGTH];
static char password[MAX_PASSWORD_LENGTH];
static char choice[5];

/*---------------------------------------------------------------------------
AUTH_Init()
---------------------------------------------------------------------------*/
void AUTH_Init(void)
{
    currentState = AUTH_STATE_MENU;

    LED_Off();

    if(Database_Init() != DB_OK)
    {
        UART_SendString("\r\n");
        UART_SendString("ERROR: Unable to initialize SD Card!\r\n");

        while(1)
        {
            LED_Blink(1, 500);
        }
    }
}

/******************************************************************************
 * Function Name : AUTH_Task
 ******************************************************************************/
void AUTH_Task(void)
{
    switch(currentState)
    {
        case AUTH_STATE_MENU:

            UART_ClearScreen();
            UART_PrintHeader();

            UART_SendString("1. Login\r\n");
            UART_SendString("2. Register\r\n");
            UART_SendString("\r\n");
            UART_SendString("Enter Choice : ");

            UART_ReceiveString(choice, sizeof(choice));

            if(strcmp(choice, "1") == 0)
            {
                currentState = AUTH_STATE_LOGIN;
            }
            else if(strcmp(choice, "2") == 0)
            {
                currentState = AUTH_STATE_REGISTER;
            }
            else
            {
                UART_SendString("\r\nInvalid Choice!\r\n");
                HAL_Delay(1000);
            }

            break;
        case AUTH_STATE_LOGIN:

            UART_ClearScreen();
            UART_PrintHeader();

            UART_SendString("LOGIN\r\n\r\n");

            UART_SendString("Username : ");
            UART_ReceiveString(username, sizeof(username));

            UART_SendString("Password : ");
            UART_ReceiveString(password, sizeof(password));

            switch(Database_VerifyUser(username, password))
            {
                case DB_OK:
                    currentState = AUTH_STATE_SUCCESS;
                    break;

                case DB_INVALID_PASSWORD:
                case DB_USER_NOT_FOUND:
                    currentState = AUTH_STATE_FAILURE;
                    break;

                default:
                    UART_SendString("\r\nDatabase Error!\r\n");
                    HAL_Delay(1500);
                    currentState = AUTH_STATE_MENU;
                    break;
            }

            break;
        case AUTH_STATE_REGISTER:

            UART_ClearScreen();
            UART_PrintHeader();

            UART_SendString("REGISTER\r\n\r\n");

            UART_SendString("New Username : ");
            UART_ReceiveString(username, sizeof(username));

            UART_SendString("New Password : ");
            UART_ReceiveString(password, sizeof(password));

            switch(Database_RegisterUser(username, password))
            {
                case DB_OK:

                    UART_SendString("\r\n");
                    UART_SendString("Registration Successful!\r\n");

                    HAL_Delay(1500);

                    currentState = AUTH_STATE_MENU;
                    break;

                case DB_USER_EXISTS:

                    UART_SendString("\r\n");
                    UART_SendString("Username already exists!\r\n");

                    HAL_Delay(1500);

                    currentState = AUTH_STATE_MENU;
                    break;

                default:

                    UART_SendString("\r\n");
                    UART_SendString("Database Error!\r\n");

                    HAL_Delay(1500);

                    currentState = AUTH_STATE_MENU;
                    break;
            }

            break;
        case AUTH_STATE_SUCCESS:

            UART_ClearScreen();
            UART_PrintHeader();

            UART_SendString("================================\r\n");
            UART_SendString("      ACCESS GRANTED\r\n");
            UART_SendString("================================\r\n\r\n");

            UART_SendString("Login Successful!\r\n");

            LED_On();

            HAL_Delay(3000);

            LED_Off();

            currentState = AUTH_STATE_MENU;

            break;
        case AUTH_STATE_FAILURE:

            UART_ClearScreen();
            UART_PrintHeader();

            UART_SendString("================================\r\n");
            UART_SendString("      ACCESS DENIED\r\n");
            UART_SendString("================================\r\n\r\n");

            UART_SendString("Invalid Username or Password!\r\n");

            LED_Blink(3, 200);

            HAL_Delay(1000);

            currentState = AUTH_STATE_MENU;

            break;
        default:

            currentState = AUTH_STATE_MENU;

            break;
    }
}
