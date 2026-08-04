/*
 * database.c
 *
 *  Created on: Jul 23, 2026
 *      Author: Annanya P Sahoo
 */


/**
 ******************************************************************************
 * @file    database.c
 * @brief   User Database Management using FATFS
 ******************************************************************************
 */

#include "database.h"
#include "uart.h"

#include <stdio.h>
#include <string.h>

/*---------------------------------------------------------------------------
Local Variables
---------------------------------------------------------------------------*/

static FIL file;
static FRESULT fr;

static char line[100];
static char writeBuffer[100];

/*---------------------------------------------------------------------------
Database_Init()

Mount SD Card

Create users.txt if it doesn't exist
---------------------------------------------------------------------------*/
DB_Status_t Database_Init(void)
{
    fr = f_mount(&USERFatFS, USERPath, 1);

    if(fr != FR_OK)
    {
        return DB_ERROR;
    }

    fr = f_open(&file,
                DATABASE_FILE,
                FA_OPEN_ALWAYS | FA_READ | FA_WRITE);

    if(fr != FR_OK)
    {
        return DB_ERROR;
    }

    f_close(&file);

    return DB_OK;
}

/******************************************************************************
 * Function Name : Database_UserExists
 * Description   : Check whether the given username already exists
 ******************************************************************************/
DB_Status_t Database_UserExists(const char *username)
{
    char storedUsername[USERNAME_LENGTH];
    char storedPassword[PASSWORD_LENGTH];

    /* Open database file in read mode */
    fr = f_open(&file, DATABASE_FILE, FA_READ);

    if(fr != FR_OK)
    {
        return DB_ERROR;
    }

    /* Read one line at a time */
    while(f_gets(line, sizeof(line), &file) != NULL)
    {
        /* Remove '\r' and '\n' characters */
        line[strcspn(line, "\r\n")] = '\0';

        /* Extract username and password */
        if(sscanf(line,
                  "%31[^,],%31s",
                  storedUsername,
                  storedPassword) == 2)
        {
            if(strcmp(username, storedUsername) == 0)
            {
                f_close(&file);
                return DB_USER_EXISTS;
            }
        }
    }

    f_close(&file);

    return DB_USER_NOT_FOUND;
}

/******************************************************************************
 * Function Name : Database_VerifyUser
 * Description   : Verify username and password
 ******************************************************************************/
DB_Status_t Database_VerifyUser(const char *username,
                                const char *password)
{
    char storedUsername[USERNAME_LENGTH];
    char storedPassword[PASSWORD_LENGTH];

    /* Open users.txt in read mode */
    fr = f_open(&file, DATABASE_FILE, FA_READ);

    if(fr != FR_OK)
    {
        return DB_ERROR;
    }

    /* Read file line by line */
    while(f_gets(line, sizeof(line), &file) != NULL)
    {
        /* Remove '\r' and '\n' */
        line[strcspn(line, "\r\n")] = '\0';

        /* Read username,password */
        if(sscanf(line,
                  "%31[^,],%31s",
                  storedUsername,
                  storedPassword) == 2)
        {
            /* Username found */
            if(strcmp(username, storedUsername) == 0)
            {
                /* Password correct */
                if(strcmp(password, storedPassword) == 0)
                {
                    f_close(&file);
                    return DB_OK;
                }
                else
                {
                    f_close(&file);
                    return DB_INVALID_PASSWORD;
                }
            }
        }
    }

    f_close(&file);

    return DB_USER_NOT_FOUND;
}


/******************************************************************************
 * Function Name : Database_RegisterUser
 * Description   : Register a new user
 ******************************************************************************/
DB_Status_t Database_RegisterUser(const char *username,
                                  const char *password)
{
    UINT bytesWritten;

    /* Check if username already exists */
    if(Database_UserExists(username) == DB_USER_EXISTS)
    {
        return DB_USER_EXISTS;
    }

    /* Open file in append mode */
    fr = f_open(&file,
                DATABASE_FILE,
                FA_OPEN_APPEND | FA_WRITE);

    if(fr != FR_OK)
    {
        return DB_ERROR;
    }

    /* Create record:
       username,password\r\n
    */
    snprintf(writeBuffer,
             sizeof(writeBuffer),
             "%s,%s\r\n",
             username,
             password);

    /* Write record */
    fr = f_write(&file,
                 writeBuffer,
                 strlen(writeBuffer),
                 &bytesWritten);

    f_close(&file);

    if(fr != FR_OK)
    {
        return DB_ERROR;
    }

    return DB_OK;
}

