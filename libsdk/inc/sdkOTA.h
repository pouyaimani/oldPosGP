/**
* @file  SdkOTA.h
* @brief TMS upgrade related functions
* @author   lzm
* @date     2021-06-30
* @copyright Shenzhen Trendit Technology Co., LTD.
*/
#if 0
#ifndef _SDKOTA_H
#define _SDKOTA_H

#define SDK_OTA_OK                      0                            ///<OTA function returns success
#define SDK_OTA_ERR_BASE                -1100                        ///<OTA function returns failure start error
#define SDK_OTA_ERR_INPUT               SDK_OTA_ERR_BASE - 1         ///<input parameter error
#define SDK_OTA_ERR_TIMEOUT             SDK_OTA_ERR_BASE - 2         ///<time out
#define SDK_OTA_ERR_NET                 SDK_OTA_ERR_BASE - 3         ///<Network Error
#define SDK_OTA_ERR_REPEAT_TASK         SDK_OTA_ERR_BASE - 4         ///<repetitive tasks
#define SDK_OTA_ERR_NO_SUCH_TASK        SDK_OTA_ERR_BASE - 5         ///<task does not exist
#define SDK_OTA_ERR_DOWNLOAD            SDK_OTA_ERR_BASE - 6         ///<Error downloading data
#define SDK_OTA_ERR_NO_VERSION          SDK_OTA_ERR_BASE - 7         ///<no new version
#define SDK_OTA_ERR_NOT_SUPPORT_OTA     SDK_OTA_ERR_BASE - 8         ///<not support ota

/**
 * upgrade type
 */
typedef enum
{
    OTA_TYPE_APP = 0,               ///<App upgrade
    OTA_TYPE_SYSTEM,                ///<System Upgrade
    OTA_TYPE_MODULE,                ///<Wireless module upgrade
} OTA_TYPE;

/**
 * task status
 */
typedef enum
{
    OTA_TASK_IDLE = 0,            ///<free
    OTA_TASK_DOWNLOADING,         ///<downloading
    OTA_TASK_COMPELETE,           ///<download completed
    OTA_TASK_FAIL,                ///<task failed
} OTA_TASK_STATUS;

/**
 * Create an OTA task
 * @param[in] OTA_TYPE Upgrade Type：@ref OTA_TYPE_APP Application Upgrade, @ref OTA_TYPE_SYSTEM System Upgrade, @ref OTA_TYPE_MODULE Wireless Module Upgrade
 * @param[in] ip TMS server ip
 * @param[in] port TMS server port
 * @return >=0 the task is ID
 * @attention Only one task of the same type can exist at the same time
 * @details When a new version is detected, this function will start a thread to download it
 * @details Via @ref sdkOTAQueryTaskStatus function to query the download status of a task
 */
int32_t sdkOTACreatTask(OTA_TYPE type, char *ip, uint16_t port);

/**
 * Query Task Status
 * @param[in] taskID @ref sdkOTACreatTask Created Task ID
 * @param[out] status task status,refer to @ref OTA_TASK_STATUS definition,Restart device update when status is @ref OTA_TASK_COMPELETE
 * @param[out] progress Download Progress
 * @return @ref SDK_OTA_OK succcess
 * @return @ref SDK_OTA_ERR_NO_SUCH_TASK no such task
 */
int32_t sdkOTAQueryTaskStatus(uint32_t taskID, uint32_t *status, uint8_t *progress);

/**
 * Clear all tasks and download cache
 * @return @ref SDK_OTA_OK success，others are failure error codes
 */
int32_t sdkOTAClearCache(void);

/**
 * Set the current app version
 * @param[in] version current version
 * @return @ref SDK_OTA_OK success
 * @attention Before updating, you need to call this function to set the current application version, and it will be updated when it is detected that the version of the background configuration is greater than the current version
 */
int32_t sdkOTASetCurrentAppVersion(char *version);

/**
 * Set the AppID
 * @param id 4-byte string, eg. HWCS
 * @return @ref SDK_OTA_OK success
 */
int32_t sdkOTASetAppID(char *appID);

#endif
#endif