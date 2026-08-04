/**
 ******************************************************************************
 * @file    auth.h
 * @brief   Authentication Module Header File
 * @author  Annanya
 ******************************************************************************
 */

#ifndef __AUTH_H
#define __AUTH_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "database.h"

/* Maximum Input Length ------------------------------------------------------*/
#define MAX_USERNAME_LENGTH    32
#define MAX_PASSWORD_LENGTH    32

/* Authentication States -----------------------------------------------------*/
typedef enum
{
    AUTH_STATE_MENU = 0,
    AUTH_STATE_LOGIN,
    AUTH_STATE_REGISTER,
    AUTH_STATE_SUCCESS,
    AUTH_STATE_FAILURE

} AUTH_State_t;

/* Public Functions ----------------------------------------------------------*/

/**
 * @brief Initialize authentication module.
 */
void AUTH_Init(void);

/**
 * @brief Execute authentication task.
 *
 * Displays the menu and performs Login/Register
 * operations based on user selection.
 */
void AUTH_Task(void);

#ifdef __cplusplus
}
#endif

#endif /* __AUTH_H */
