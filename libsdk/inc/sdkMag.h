/**
* @file  SdkMag.h
* @brief Magnetic stripe card related control functions
* @author   zzx
* @date     2021-07-01
* @copyright Shenzhen Trendit Technology Co., LTD.
*/

#include "ddiglobal.h"

#ifndef _SDK_MAG_H_
#define _SDK_MAG_H_

#define SDK_MAG_OK                      0                           ///<MAG function returns success
#define SDK_MAG_ERR_BASE                -500                        ///<MAG function returns failure start error
#define SDK_MAG_ERR_INPUT               SDK_MAG_ERR_BASE - 1        ///<input parameter error
#define SDK_MAG_ERR_TIMEOUT             SDK_MAG_ERR_BASE - 2        ///<Timeout
#define SDK_MAG_ERR_NO_SWIPE            SDK_MAG_ERR_BASE - 3        ///<unswiped

/**
 * Magnetic stripe card data
 */
typedef struct
{
    char track1Data[79 + 1];       ///<1 track data
    uint32_t track1Len;              ///<1 Track data length
    char track2Data[40 + 1];       ///<2 track data
    uint32_t track2Len;              ///<2 Track data length
    char track3Data[107 + 1];      ///<3 track data
    uint32_t track3Len;              ///<3 Track data length
} SDK_MAG_CARD_DATA;

/**
 * Open Mag device
 * @return @ref SDK_MAG_OK success，others fail
 */
int32_t sdkMagOpen(void);

/**
 * Close Mag device
 * @return @ref SDK_MAG_OK success，others fail
 */
int32_t sdkMagClose(void);

/**
 * Clear the data cache in the card reader
 * @return @ref SDK_MAG_OK success，others fail
 */
int32_t sdkMagClear(void);

/**
 * Read magnetic stripe card data
 * @param[out] magCardData magnetic stripe card data
 * @return @ref SDK_MAG_OK success
 * @return @ref SDK_MAG_ERR_INPUT Parameter error
 * @return @ref SDK_MAG_ERR_NO_SWIPE unswiped
 */
int32_t sdkMagRead(SDK_MAG_CARD_DATA *magCardData);

/**
 * Extended functions, refer to the corresponding cmd use
 * @param[in] cmd command
 * @param[in] paramIn Input parameter, can be passed into the structure pointer address
 * @param[out] paramOut Output parameters, which can be passed into the structure pointer address
 * @return SDK_MAG_OK success，Others are error codes
 * @attention Subsequent expansion, not used yet
 */
int32_t sdkMagIoctl(uint8_t cmd, uintptr_t paramIn, uintptr_t paramOut);

#endif