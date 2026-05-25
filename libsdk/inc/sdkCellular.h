/**
* @file  SdkCellular.h
* @brief Wireless module related control functions
* @author   zzx
* @date     2021-07-06
* @copyright Shenzhen Trendit Technology Co., LTD.
*/

#include "ddiglobal.h"

#ifndef _SDK_CELLULAR_H_
#define _SDK_CELLULAR_H_

#define SDK_CELLULAR_OK                      0                               ///<CELLULAR Function returns success
#define SDK_CELLULAR_SEARCHING               SDK_CELLULAR_OK + 1             ///<searching network, poll again
#define SDK_CELLULAR_ERR_BASE                -1200                           ///<CELLULAR Function return failure start error
#define SDK_CELLULAR_ERR_INPUT               SDK_CELLULAR_ERR_BASE - 1       ///<Input parameter error
#define SDK_CELLULAR_ERR_TIMEOUT             SDK_CELLULAR_ERR_BASE - 2       ///<Timeout
#define SDK_CELLULAR_ERR_SIM                 SDK_CELLULAR_ERR_BASE - 3       ///<Detect SIM card error
#define SDK_CELLULAR_ERR_APN                 SDK_CELLULAR_ERR_BASE - 4       ///<Set APN error

/**
 * cellular ioctl cmd
 */
#define SDK_CELLULAR_CTL_CHECKSIM            DDI_GPRS_CTL_CHECKSIM           ///<Check if SIM card is inserted
#define SDK_CELLULAR_CHANGE_SIM_CARD_ID      DDI_GPRS_CHANGE_SIM_CARD_ID     ///<Switch the SIM ID to use
#define SDK_CELLULAR_CHECK_SIM_CARD_ID       DDI_GPRS_CHECK_SIM_CARD_ID      ///<Check current used SIM ID
#define SDK_CELLULAR_SIM_CARD_STATUS         DDI_GPRS_SIM_CARD_STATUS        ///<1-Double 0-Single
#define SDK_CELLULAR_SUPPORT_OTA             DDI_GPRS_SUPPORT_OTA
#define SDK_CELLULAR_EXC_OTA                 DDI_GPRS_EXC_OTA
#define SDK_CELLULAR_GET_OTA_PROCESS         DDI_GPRS_GET_OTA_PROCESS
#define SDK_CELLULAR_EXC_OTA_UPGRADE         DDI_GPRS_EXC_OTA_UPGRADE
#define SDK_CELLULAR_EXC_OTA_STOP            DDI_GPRS_EXC_OTA_STOP
/**
 * Wireless Dialing Result
 */
typedef enum
{
    CELLULAR_PPP_INIT = 0,
    CELLULAR_PPP_ING,
    CELLULAR_PPP_READY = 3,
    CELLULAR_PPP_SUCCESS = 5,
    CELLULAR_PPP_FAIL = 6,
} CELLULAR_PPP_STATUS;

/**
 * sim card info
 */
typedef struct
{
    char mIccid[32 + 1];    ///<sim card ICCID
    char mImsi[32 + 1];     ///<imsi No.
} SimInfo;

/**
 * Base Station Info
 */
typedef struct
{
    char mLac[5 + 1];    ///<Location Area Code
    char mCi[10 + 1];    ///<Base station code
    char mMcc[3 + 1];    ///<Mobile Country Code
    char mMnc[2 + 1];    ///<Mobile network number
    char mBsic[5 + 1];   ///<Base station identification code
} BaseStationInfo;

/**
 * Module Info
 */
typedef struct
{
    char mImei[32 + 1];           ///<Module imei No.
    char mModuleCode[32 + 1];     ///<module code
    char mModuleVersion[32 + 1];  ///<Module Version
} ModuleInfo;

/**
 * Network format infor
 */
typedef enum
{
    CELLULAR_NET_2G,
    CELLULAR_NET_3G,
    CELLULAR_NET_4G,
} CELLULAR_NET_TYPE;

/**
 * Turn on the wireless module
 * @param[in] simPin sim card password，it can be NULL
 * @return @ref SDK_CELLULAR_OK success
 * @attention This function must be called before calling other wireless module operation functions
 */
int32_t sdkCellularOpen(const char *simPin);

/**
 * Turn off wireless module
 * @return @ref SDK_CELLULAR_OK success
 */
int32_t sdkCellularClose(void);

/**
 * Get the wireless network signal value
 * @param[out] signal
 * @return @ref SDK_CELLULAR_OK success
 * @return @ref SDK_CELLULAR_ERR_INPUT Parameter error
 * @details return SDK_CELLULAR_OK via \a signal to get the signal value
 * @details Based on \a signal value to display signal icons
@verbatim
0~5：very weak signal
5~10：weak signal
10~15：Medium signal 
15~32：Strong signal
>32：Invalid value
@endverbatim
 */
int32_t sdkCellularGetSignal(uint8_t *signal);

/**
 * Get sim card infor
 * @param[out] simInfo sim card infor
 * @return @ref SDK_CELLULAR_OK success
 * @return @ref SDK_CELLULAR_ERR_INPUT Parameter error
 * @details Get iccid imsi infor
 */
int32_t sdkCellularGetSimInfo(SimInfo *simInfo);

/**
 * Get module infor
 * @param[out] moduleInfo module Infor
 * @return @ref SDK_CELLULAR_OK success
 * @return @ref SDK_CELLULAR_ERR_INPUT Parameter error
 * @details Get the wireless module imei and other information
 */
int32_t sdkCellularGetModuleInfo(ModuleInfo *moduleInfo);

/**
 * Get the information of the base station to which the wireless module is currently attached
 * @param[out] baseStationInfo base station infor
 * @return @ref SDK_CELLULAR_OK success
 * @return @ref SDK_CELLULAR_ERR_INPUT Parameter error
 */
int32_t sdkCellularGetBaseStationInfo(BaseStationInfo *baseStationInfo);

/**
 * Start Dial
 * @param[in] apn Wireless Access Point Name
 * @param[in] user Username required for authentication
 * @param[in] password Password for authentication
 * @param[in] dailnum Dial number, pass NULL to use the default value
 * @return @ref SDK_CELLULAR_OK succcess，others fail
 */
int32_t sdkCellularStartPPPLogin(const char *apn, const char *user, const char *password, const char *dailnum);

/**
 * Get dialing status
 * @return @ref CELLULAR_PPP_ING Need to continue polling
 * @return @ref CELLULAR_PPP_SUCCESS Dial success
 * @return @ref CELLULAR_PPP_FAIL Dial failure
 */
int32_t sdkCellularGetPPPStatus(void);

/**
 * select the SIM card slot to use
 * @param[in] slot SIM card slot
 * @return @ref SDK_CELLULAR_OK succcess, others fail
 */
int32_t sdkCellularSelectSim(uint8_t slot);

/**
 * init ussd
 * @return @ref SDK_CELLULAR_OK succcess, others fail
 */
int32_t sdkCellularUSSDInit(void);

/**
 * send USSD request
 * @param[in] req Unstructured Supplementary Service Data (USSD) to be sent to the network
 * @param[in] dsc Integer type, 3GPP TS 23.038 Cell Broadcast Data Coding Scheme 
 * @return @ref SDK_CELLULAR_OK succcess, others fail
 */
int32_t sdkCellularUSSDSend(char *req, uint8_t dsc);

/**
 * receive USSD response, Maximum Response Time 120s
 * @param[out] buf Unstructured Supplementary Service Data (USSD) received from the network
 * @param[in] size \a buf size
 * @return @ref SDK_CELLULAR_OK succcess, others fail
 */
int32_t sdkCellularUSSDRecv(char *buf, uint32_t size);

/**
 * stop ussd
 * @return @ref SDK_CELLULAR_OK succcess, others fail
 */
int32_t sdkCellularUSSDStop(void);

/**
 * Get current USSD charset
 * @param[out] cs buffer to receive charset
 * @param[in] len \a cs buffer size
 * @return @ref SDK_CELLULAR_OK succcess, others fail
 */
int32_t sdkCellularUSSDGetCharset(char *cs, uint32_t len);

/**
 * set the USSD charset
 * @param[in] cs 
 * @return @ref SDK_CELLULAR_OK succcess, others fail
 */
int32_t sdkCellularUSSDSetCharset(char *cs);

/**
 * Get current network type
 * @return @see CELLULAR_NET_TYPE
 */
CELLULAR_NET_TYPE sdkCellularGetNetType(void);

/**
 * Extended functions, refer to the corresponding cmd use
 * @param[in] cmd command
 * @param[in] paramIn Input parameter, can be passed into the structure pointer address
 * @param[out] paramOut Output parameters, which can be passed into the structure pointer address
 * @return @ref SDK_CELLULAR_OK success，others fail
 */
int32_t sdkCellularIoctl(uint8_t cmd, uintptr_t paramIn, uintptr_t paramOut);

#endif
