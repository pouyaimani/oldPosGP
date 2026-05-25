/**
* @file  SdkTP.h
* @brief Touch screen related control functions
* @author   zzx
* @date     2021-08-13
* @copyright Shenzhen Trendit Technology Co., LTD.
*/

#include "ddiglobal.h"

#ifndef _SDK_TP_H_
#define _SDK_TP_H_

#define SDK_TP_OK                      0                                         ///<Touch screen function returns success
#define SDK_TP_ERR_BASE                -1600                                     ///<Touch screen function returns a failure start error
#define SDK_TP_ERR_INPUT               SDK_TP_ERR_BASE - 1             ///<Input parameter error
#define SDK_TP_ERR_TIMEOUT             SDK_TP_ERR_BASE - 2             ///<Timeout
#define SDK_TP_ERR_ESC                 SDK_TP_ERR_BASE - 3             ///<User Cancellation

typedef enum
{
    SDK_EVENT_TOUCH_BEGIN = EVENT_TOUCH_BEGIN,   ///<press
    SDK_EVENT_TOUCH_HOLD = EVENT_TOUCH_HOLD,     ///<hold
    SDK_EVENT_TOUCH_END = EVENT_TOUCH_END,       ///<release
} SDK_TP_EVENT_TYPE;

typedef struct
{                                               
    int x; ///<The displayed x coordinate
    int y; ///<The displayed y coordinate 
    SDK_TP_EVENT_TYPE type; ///<The touch status
} TpEvent;


/**
 * Open touch screen
 * @return @ref SDK_TP_OK success，others are corresponding error codes
 * @attention This function must be called before calling other touch screen functions
 */
int32_t sdkTPOpen(void);

/**
 * Close the touch screen
 * @return @ref SDK_TP_OK success，others are corresponding error codes
 */
int32_t sdkTPClose(void);

/**
 * Check if the touch screen is calibrated
 * @return \a true Calibrated
 * @return \a false Uncalibrated
 * @attention if touch screen is not calibrated, call @ref sdkTPCalibrate to calibrate
 */
bool sdkTPHasCalibrated(void);

/**
 * Start Touch Screen Calibration
 * @param [in] timeOut Timeout return time, in ms
 * @return @ref SDK_TP_OK Calibration success，others are corresponding error codes
 * @attention If the touch screen is not calibrated, call this function to calibrate
 */
 int32_t sdkTPCalibrate(uint32_t timeOut);

/**
 * Read a touch event
 * @param [out] event a touch event
 * @return @ref SDK_TP_OK success，others are corresponding error codes
 */
int32_t sdkTPRead(TpEvent *event);

/**
 * Clear the cached touch point info
 * @return @ref SDK_TP_OK success，others are corresponding error codes
 */
int32_t sdkTPFlush(void);

/**
 * Extended function, refer to the corresponding cmd to use
 * @param[in] cmd command
 * @param[in] paramIn Input parameter, you can pass in the address of the structure pointer
 * @param[out] paramOut Output parameter, you can pass in the address of the structure pointer
 * @return SDK_TP_OK success，others are error codes
 * @attention Subsequent expansion, not used yet
 */
int32_t sdkTPIoctl(uint8_t cmd, uintptr_t paramIn, uintptr_t paramOut);

#endif
