/**
* @file  SdkScan.h
* @brief Sweep-related control functions
* @author   zzx
* @date     2021-07-01
* @copyright Shenzhen Trendit Technology Co., LTD.
*/

#include "ddiglobal.h"

#ifndef _SDK_SCAN_H_
#define _SDK_SCAN_H_

#define SDK_SCAN_OK                      0                            ///<SCAN function returns success
#define SDK_SCAN_ERR_BASE                -600                         ///<SCAN function returns a failure start error
#define SDK_SCAN_ERR_INPUT               SDK_SCAN_ERR_BASE - 1        ///<Input parameter error
#define SDK_SCAN_ERR_TIMEOUT             SDK_SCAN_ERR_BASE - 2        ///<Timeout
#define SDK_SCAN_ERR_NO_DATA             SDK_SCAN_ERR_BASE - 3        ///<No sweep data

/**
 * Sweep type, according to the scene set the corresponding mode, the effect will be better, do not set also fine.
 */
typedef enum
{
    SDK_SCAN_TYPE_SCREEN = 0,      ///<Scan Screen
    SDK_SCAN_TYPE_PAPER,           ///<Paper scan code for scenarios such as scanning paper refund codes
} SCAN_TYPE;

/**
 * Scan Mode
 */
typedef enum
{
    SDK_SCAN_MODE_CONTINUE = 0,            ///<Invalid, not used
    SDK_SCAN_MODE_ONCE = 1,                ///<Only sweep the code once, automatically exit after successful sweep
    SDK_SCAN_MODE_MOTIONDETECT = 2,        ///<Keep sweeping the code without quitting
    SDK_SCAN_MODE_ONED_ONLY = 3,           ///<Invalid, not used
    SDK_SCAN_MODE_MOTIONDETECT_MINI = 4,   ///<Invalid, not used
} SCAN_MODE;

/**
 * Sweep parameters
 */
typedef struct
{
    SCAN_TYPE mScanType;         ///<Scan code type, the default is to scan the screen two-dimensional code
    bool mOpenFlashLamp;         ///<Whether you need to open the flash, the default is off
    bool mOpenPreView;           ///<Whether to open the preview interface, the default is off
} ScanParam;

/**
 * Turn on the code scanning device
 * @param[in] scanParam Scan code parameters
 * @return @ref SDK_SCAN_OK success
 * @return @ref SDK_SCAN_ERR_INPUT Parameter error
 * @attention This function must be called before calling other scanning functions
 */
int32_t sdkScanOpen(const ScanParam *scanParam);

/**
 * start scanning
 * @param[in] scanMode Scan mode
 * @return @ref SDK_SCAN_OK success
 * @return @ref SDK_SCAN_ERR_INPUT Parameter error
 * @attention \a scanMode Currently only support @ref SDK_SCAN_MODE_ONCE,@ref SDK_SCAN_MODE_MOTIONDETECT
 */
int32_t sdkScanStart(SCAN_MODE scanMode);

/**
 * Turn off the scanning device
 * @return @ref SDK_SCAN_OK success
 */
int32_t sdkScanClose(void);

/**
 * Read scan data
 * @param[out] buf In the receiving buffer, if there are multiple barcode data at the same time, all of them will be returned. The format is 1 byte scan code number + (two bytes scan code data length (higher data first) + scan code data) + remaining scan code data
 * @param[in] bufSize receive buffer size
 * @return @ref SDK_SCAN_OK Barcode data successfully read
 * @return @ref SDK_SCAN_ERR_NO_DATA Scan data not obtained
 * @attention Before calling this function, you need to call @ref sdkScanStart
 */
int32_t sdkScanRead(uint8_t *buf, uint32_t bufSize);

/**
 * Extended function, refer to the corresponding cmd to use
 * @param[in] cmd command
 * @param[in] paramIn Input parameter, you can pass in the address of the structure pointer
 * @param[out] paramOut Output parameter, you can pass in the address of the structure pointer
 * @return SDK_SCAN_OK success，others are error codes
 * @attention subsequent expansion, not used yet
 */
int32_t sdkScanIoctl(uint8_t cmd, uintptr_t paramIn, uintptr_t paramOut);

#endif
