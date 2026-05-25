/**
* @file  SdkES.h
* @brief Electronic signature related control functions
* @author   zzx
* @date     2021-08-13
* @copyright Shenzhen Trendit Technology Co., LTD.
*/

#include "ddiglobal.h"

#ifndef _SDK_ES_H_
#define _SDK_ES_H_

#define SDK_ES_OK                      0                                         ///<Electronic signature function returns success
#define SDK_ES_ERR_BASE                -1600                                     ///<Electronic signature function returns a failure start error
#define SDK_ES_ERR_INPUT               SDK_ES_ERR_BASE - 1             ///<Input parameter error
#define SDK_ES_ERR_TIMEOUT             SDK_ES_ERR_BASE - 2             ///<Timeout
#define SDK_ES_ERR_ESC                 SDK_ES_ERR_BASE - 3             ///<User Cancellation

/*
 * Feature Code Information
 */
typedef struct {
    uint32_t x;        ///<The displayed x coordinate (the upper left corner is the coordinate origin 0,0)
    uint32_t y;        ///<The displayed y coordinate (the upper left corner is the coordinate origin 0,0)
    char text[64];     ///<Display content
}SignBlock;

/**
 * Open signature area
 * @param [in] x The starting point of the x coordinate of the signature area (the upper left corner is the coordinate origin 0,0)
 * @param [in] y The starting point of the y-coordinate of the signature area (the upper left corner is the coordinate origin 0,0)
 * @param [in] w Signature area width
 * @param [in] h Height of signature area
 * @return @ref SDK_ES_OK success，others are corresponding error codes
 * @details After a successful call to this function, the user can sign in the screen area specified by x,y,w,h
 * @attention This function must be called before calling other electronic signature functions
 */
int32_t sdkESOpen(uint32_t x, uint32_t y, uint32_t w, uint32_t h);

/**
 * Close signature area
 * @return @ref SDK_ES_OK success，others are corresponding error codes
 */
int32_t sdkESClose(void);

/**
 * start signing
 * After calling this function, the signature can be written on the screen
 * The touchscreen cache data is cleared when this function is called
 * @param [in] signBlock Signature signature to display
 * @return @ref SDK_ES_OK success，others are corresponding error codes
 * @attention The touch screen must be calibrated. If the touch screen is not calibrated, call @ref sdkTPCalibrate to calibrate
 */
int32_t sdkESStart(SignBlock signBlock);

/**
 * stop signing
 * @return @ref SDK_ES_OK success，others are corresponding error codes
 * @details Turn off the touch screen and exit the signature mode without affecting the screen display
 */
int32_t sdkESStop(void);

/**
 * Read signature image
 * @param [out] out Signature image data
 * @param [out] len Returns the actual image size on success
 * @param [in] len Image data buffer size
 * @return @ref SDK_ES_OK success，others are corresponding error codes
 */
int32_t sdkESRead(uint8_t *out, uint32_t *len);

/**
 * Extended function, refer to the corresponding cmd to use
 * @param[in] cmd command
 * @param[in] paramIn Input parameter, you can pass in the address of the structure pointer
 * @param[out] paramOut Output parameter, you can pass in the address of the structure pointer
 * @return SDK_ES_OK success，others are error codes
 * @attention Subsequent expansion, not used yet
 */
int32_t sdkESIoctl(uint8_t cmd, uintptr_t paramIn, uintptr_t paramOut);

#endif

