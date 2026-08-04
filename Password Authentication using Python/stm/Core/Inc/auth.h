#ifndef __AUTH_H
#define __AUTH_H

#include "main.h"


typedef enum
{
    STATE_IDLE,

    STATE_WAIT_USERNAME,
    STATE_WAIT_PASSWORD,
    STATE_WAIT_PASSWORD_RESPONSE,

    STATE_WAIT_REGISTER_USERNAME,
    STATE_WAIT_REGISTER_PASSWORD,
    STATE_WAIT_REGISTER_RESPONSE,
    STATE_WAIT_REGISTER_CONFIRMATION

} AuthState;


extern AuthState currentState;

void HandleState(char *command);

#endif
