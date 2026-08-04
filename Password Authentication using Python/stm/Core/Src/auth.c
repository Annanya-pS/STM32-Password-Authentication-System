#include "auth.h"
#include "uart.h"
#include "led.h"

#include <string.h>
#include <stdio.h>

AuthState currentState = STATE_IDLE;

char username[20];
char password[20];

char txBuffer[100];

void HandleState(char *command)
{
    switch(currentState)
    {

        case STATE_IDLE:

            if(strcmp(command,"LOGIN")==0)
            {
                UART_Send("ENTER_USERNAME\r\n");

                currentState = STATE_WAIT_USERNAME;
            }

            else if(strcmp(command,"REGISTER")==0)
            {
                UART_Send("ENTER_USERNAME\r\n");

                currentState = STATE_WAIT_REGISTER_USERNAME;
            }

            break;

        case STATE_WAIT_REGISTER_USERNAME:

            if(strncmp(command, "USERNAME,", 9) == 0)
            {
                strcpy(username, command + 9);

                sprintf(txBuffer,
                        "CHECK_NEW_USER,%s\r\n",
                        username);

                UART_Send(txBuffer);

                currentState = STATE_WAIT_REGISTER_RESPONSE;
            }

            break;

        case STATE_WAIT_REGISTER_RESPONSE:

            if(strcmp(command, "USER_EXISTS") == 0)
            {
                UART_Send("USER_ALREADY_EXISTS\r\n");

                LED_Blink(5);

                currentState = STATE_IDLE;
            }

            else if(strcmp(command, "USER_NOT_FOUND") == 0)
            {
                UART_Send("ENTER_PASSWORD\r\n");

                currentState = STATE_WAIT_REGISTER_PASSWORD;
            }

            break;

        case STATE_WAIT_REGISTER_PASSWORD:

            if(strncmp(command, "PASSWORD,", 9) == 0)
            {
                strcpy(password, command + 9);

                sprintf(txBuffer,
                        "SAVE_USER,%s,%s\r\n",
                        username,
                        password);

                UART_Send(txBuffer);

                currentState = STATE_WAIT_REGISTER_CONFIRMATION;
            }

            break;

        case STATE_WAIT_REGISTER_CONFIRMATION:

            if(strcmp(command, "REGISTER_SUCCESS") == 0)
            {
                UART_Send("REGISTRATION_SUCCESSFUL\r\n");

                LED_Blink(2);

                currentState = STATE_IDLE;
            }

            break;

        case STATE_WAIT_USERNAME:

            if(strncmp(command,"USERNAME,",9)==0)
            {
                strcpy(username,command+9);

                UART_Send("ENTER_PASSWORD\r\n");

                currentState = STATE_WAIT_PASSWORD;
            }

            break;

        case STATE_WAIT_PASSWORD:

            if(strncmp(command,"PASSWORD,",9)==0)
            {
                strcpy(password,command+9);

                sprintf(txBuffer,
                        "VERIFY_LOGIN,%s,%s\r\n",
                        username,
                        password);

                UART_Send(txBuffer);

                currentState = STATE_WAIT_PASSWORD_RESPONSE;
            }

            break;

        case STATE_WAIT_PASSWORD_RESPONSE:

            if(strcmp(command,"AUTH_SUCCESS")==0)
            {
                UART_Send("ACCESS_GRANTED\r\n");

                LED_Success();

                currentState = STATE_IDLE;
            }

            else if(strcmp(command,"AUTH_FAIL")==0)
            {
                UART_Send("ACCESS_DENIED\r\n");

                LED_Fail();

                currentState = STATE_IDLE;
            }

            break;

        default:
            break;
    }
}
