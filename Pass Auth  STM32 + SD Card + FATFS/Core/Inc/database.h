/*
 * database.h
 *
 *  Created on: Jul 23, 2026
 *      Author: Annanya P Sahoo
 */

#ifndef INC_DATABASE_H_
#define INC_DATABASE_H_



#endif /* INC_DATABASE_H_ *//**
 ******************************************************************************
 * @file    database.h
 * @brief   User Database Interface
 ******************************************************************************
 */

#ifndef DATABASE_H
#define DATABASE_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "fatfs.h"
#include "ff.h"
#include <stdbool.h>

/* Configuration -------------------------------------------------------------*/
#define USERNAME_LENGTH      32
#define PASSWORD_LENGTH      32

#define DATABASE_FILE        "users.txt"

/* Database Status -----------------------------------------------------------*/
typedef enum
{
    DB_OK = 0,
    DB_ERROR,
    DB_USER_EXISTS,
    DB_USER_NOT_FOUND,
    DB_INVALID_PASSWORD

} DB_Status_t;

/* Public Functions ----------------------------------------------------------*/

/**
 * @brief Initialize database.
 *
 * Mounts SD card and creates users.txt if it doesn't exist.
 */
DB_Status_t Database_Init(void);

/**
 * @brief Check whether username exists.
 */
DB_Status_t Database_UserExists(const char *username);

/**
 * @brief Verify login credentials.
 */
DB_Status_t Database_VerifyUser(const char *username,
                                const char *password);

/**
 * @brief Register a new user.
 */
DB_Status_t Database_RegisterUser(const char *username,
                                  const char *password);

#endif

#ifdef __cplusplus
}
#endif
