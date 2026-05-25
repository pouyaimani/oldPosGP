/**
* @file  SdkKey.h
* @brief Device key-related control functions
* @author   zzx
* @date     2021-07-01
* @copyright Shenzhen Trendit Technology Co., LTD.
*/

#include "ddiglobal.h"

#ifndef _SDK_KEY_H
#define _SDK_KEY_H

#define SDK_KEY_OK                      0                           ///<KEY function returns success
#define SDK_KEY_ERR_BASE                -200                        ///<KEY function returns a failure start error
#define SDK_KEY_ERR_INPUT               SDK_KEY_ERR_BASE - 1        ///<Input parameter error
#define SDK_KEY_ERR_TIMEOUT             SDK_KEY_ERR_BASE - 2        ///<Timeout

/**
 * Key Value Enumeration
 */
typedef enum
{
    KEY_VALUE_0 = 0x30,              ///< '0'
    KEY_VALUE_1 = 0x31,              ///< '1'
    KEY_VALUE_2 = 0x32,              ///< '2'
    KEY_VALUE_3 = 0x33,              ///< '3'
    KEY_VALUE_4 = 0x34,              ///< '4'
    KEY_VALUE_5 = 0x35,              ///< '5'
    KEY_VALUE_6 = 0x36,              ///< '6'
    KEY_VALUE_7 = 0x37,              ///< '7'
    KEY_VALUE_8 = 0x38,              ///< '8'
    KEY_VALUE_9 = 0x39,              ///< '9'
    KEY_VALUE_ENTER = 0x01,          ///< 'enter'
    KEY_VALUE_ESC = 0x02,            ///< 'esc'
    KEY_VALUE_UP = 0x03,             ///< '↑'
    KEY_VALUE_DOWN = 0x04,           ///< '↓'
    KEY_VALUE_CLEAR = 0x05,          ///< 'clear'
    KEY_VALUE_ALPHA = 0x06,          ///< 'alpha'
    KEY_VALUE_FUNCTION = 0x07,       ///< 'function'
    KEY_VALUE_POWER = 0x08,          ///< 'power'
    KEY_VALUE_POWER_SHORT = 0x09,    ///< 'power'
} SDK_KEY_VALUE;

/**
 * Read device keys
 * @return No key, return 0
 * @return with keys，return @ref SDK_KEY_VALUE
 * @details This function has a delay,Prevent the calling thread from taking up CPU for a long time and blocking other threads
 * @see sdkKeyGetWithOutDelay
 */
int32_t sdkKeyGet(void);

/**
 * Read device keys without delay
 * @return No key, return 0
 * @return with keys，return @ref SDK_KEY_VALUE
 * @attention This function has no delay, but when called in a loop, it will occupy the CPU for a long time and block other threads
 * @see sdkKeyGet
 */
int32_t sdkKeyGetWithOutDelay(void);

/**
 * Clear key cache
 * @return @ref SDK_KEY_OK success，others fail
 * @details Clear device cache data
 */
int32_t sdkKeyClear(void);

/**
 * Extended functions, refer to the corresponding cmd use
 * @param[in] cmd command
 * @param[in] paramIn Input parameter, can be passed into the structure pointer address
 * @param[out] paramOut Output parameters, which can be passed into the structure pointer address
 * @return SDK_KEY_OK success，Others are error codes
 * @attention Subsequent extensions, not yet used
 */
int32_t sdkKeyIoctl(uint8_t cmd, uintptr_t paramIn, uintptr_t paramOut);

#endif
