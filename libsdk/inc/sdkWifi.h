/**
* @file  SdkWifi.h
* @brief wifi related control functions
* @author   zzx
* @date     2021-07-06
* @copyright Shenzhen Trendit Technology Co., LTD.
*/

#include "ddiglobal.h"

#ifndef _SDK_WIFI_H_
#define _SDK_WIFI_H_

#define SDK_WIFI_OK                      0                            ///<WIFI function returns success
#define SDK_WIFI_ERR_BASE                -1100                       ///<WIFI function returns failure start error
#define SDK_WIFI_ERR_INPUT               SDK_WIFI_ERR_BASE - 1       ///<input parameter error
#define SDK_WIFI_ERR_TIMEOUT             SDK_WIFI_ERR_BASE - 2       ///<Timeout


/**
 * AP safe mode
 */
typedef enum
{
    WIFI_SEC_UNSEC,                     ///<no encryption
    WIFI_SEC_WPA_WPA2,                  ///<WPA/WPA2 encryption
    WIFI_SEC_WPAPSK_WPA2PSK,            ///<WPA-PSK/WPA2-PSK encryption
} WIFI_AP_SEC_MODE;
/**
 * Password information required to connect to wifi hotspot
 */
typedef struct
{
    WIFI_AP_SEC_MODE mSecMode;               ///<AP safe mode
    char mWpaPassword[32];                   ///<wpa encrypted key
} WifiAPPasswordInfo;

/**
 * wifi Hot spot infor
 */
typedef struct
{
    uint32_t mSecMode;                  ///<ap safe mode
    char mSsid[64];                     ///<ap ssid
    int32_t mRssi;                      ///<ap signal strength
    char mMac[18];                      ///<ap mac
    int32_t mChannel;                   ///<router channel
    int32_t mFreqOffset;                ///<
    int32_t mFreqCali;                  ///<
    int32_t mPairwiseCipher;            ///<
    int32_t mGroupCipher;               ///<
    int32_t mBgn;                       ///<Supported b/g/n protocols
    int32_t mWps;                       ///<
} WifiAPInfo;

/**
 * wifi scan AP hotspot status
 */
typedef enum
{
    WIFI_SCAN_AP_ING,                   ///<Scanning for AP hotspots
    WIFI_SCAN_AP_SUCCESS,               ///<Scanning AP hotspots successfully
    WIFI_SCAN_AP_ERR,                   ///<Failed to scan for AP hotspots
} WIFI_SCAN_AP_STATUS;

/**
 * wifi connection AP hotspot status
 */
typedef enum
{
    WIFI_CONNECT_AP_ING,                ///<AP hotspot being connected
    WIFI_CONNECT_AP_SUCCESS,            ///<Connect AP hotspot successfully
    WIFI_CONNECT_AP_ERR,                ///<Failed to connect to AP hotspot
} WIFI_CONNECT_AP_STATUS;

/**
 * wifi connection AP hotspot status
 */
typedef enum
{
    WIFI_CONNECT_AP_AUTO,                ///<When the wifi is disconnected, automatically switch the saved AP, default mode is AUTO
    WIFI_CONNECT_AP_MANUAL,              ///<Do not switch AP
} WIFI_CONNECT_AP_MODE;

/**
 * open wifi
 * @return @ref SDK_WIFI_OK success，others are failure error codes
 * @attention This function must be called before calling other WiFi operation functions
 */
int32_t sdkWifiOpen(void);

/**
 * close wifi
 * @return @ref SDK_WIFI_OK success，others are failure error codes
 */
int32_t sdkWifiClose(void);

/**
 * Start scanning for wifi hotspots
 * @param[out] apArray wifi hotspot array
 * @param[in] apArrayNum wifi size of hotspot array
 * @return @ref SDK_WIFI_OK success，others are failure error codes
 */
int32_t sdkWifiStartScanAP(WifiAPInfo *apArray, uint32_t apArrayNum);

/**
 * Get the status of scanning wifi hotspots
 * @param[out] scanAPNum The number of hotspots scanned, and returned when the scan is successful
 * @return @ref WIFI_SCAN_AP_ING Scanning, need to continue polling
 * @return @ref WIFI_SCAN_AP_SUCCESS Scan successfully，\a scanAPNum Returns the number of hot spots
 * @return @ref WIFI_SCAN_AP_ERR Scan failed
 */
WIFI_SCAN_AP_STATUS sdkWifiGetScanAPStatus(uint32_t *scanAPNum);

/**
 * connect to wifi hotspot
 * @param[in] wifiApInfo Wi-Fi hotspot information that needs to be connected
 * @param[in] passwordInfo wifi hotspot password information
 * @return @ref SDK_WIFI_OK success，others are failure error codes
 * @attention According to information security requirements, connection to development hotspots is not allowed
 */
int32_t sdkWifiConnectAP(const WifiAPInfo *wifiApInfo, const WifiAPPasswordInfo *passwordInfo);

/**
 * Get connected AP status
 * @return @ref WIFI_CONNECT_AP_ING connecting,need to continue polling
 * @return @ref WIFI_CONNECT_AP_SUCCESS Connected successfully
 * @return @ref WIFI_CONNECT_AP_ERR Connected successfully
 */
WIFI_CONNECT_AP_STATUS sdkWifiGetConnectAPStatus(void);

/**
 * Disconnect wifi hotspot
 * @return @ref SDK_WIFI_OK success，others are failure error codes
 */
int32_t sdkWifiDisConnectAP(void);

/**
 * Get the signal strength of connected wifi hotspots
 * @param[out] rssi Signal strength
 * @return @ref SDK_WIFI_OK success，others are failure error codes
 * @details Return \a SDK_WIFI_OK when getting signal value by \a rssi
 * @details The application can display signal icons based on \a rssi values
@verbatim
    > -55：Strong signal
-55 ~ -70：Signal strength medium
-70 ~ -85：weak signal
   < -100：very weak signal
@endverbatim
 */
int32_t sdkWifiGetConnectAPRssi(int32_t *rssi);

/**
 * Get scanned wifi hotspots without duplicate names
 * @param[in] wifiApInfo scanned wifi hotspot array
 * @param[in] ap_num The number of after removing duplicate names
 * @return @ref SDK_WIFI_OK success，others are failure error codes
 */
int32_t sdkWifiGetScanApInfos(WifiAPInfo *wifiApInfo, uint32_t *ap_num);

/**
 * Set AP connect mode.
 * @return @ref SDK_WIFI_OK success，others are failure error codes
 */
int32_t sdkWifiSetConnectMode(WIFI_CONNECT_AP_MODE mode);

/**
 * Get AP connect mode.
 * @return @ref WIFI_CONNECT_AP_MODE
 */
int32_t sdkWifiGetConnectMode(void);

/**
 * Set to disconnect AP when system sleep.
 * @param[in] flag 1-disconnect, 0-keep connect
 * @return @ref SDK_WIFI_OK success，others are failure error codes
 */
int32_t sdkWifiSleepDisconnect(u8 flag);

/**
 * Extended functions, refer to the corresponding cmd use
 * @param[in] cmd command
 * @param[in] paramIn Input parameter, which can be passed into the structure pointer address
 * @param[out] paramOut Output parameters, which can be passed into the structure pointer address
 * @return SDK_WIFI_OK success，others are error codes
 */
int32_t sdkWifiIoctl(uint8_t cmd, uintptr_t paramIn, uintptr_t paramOut);

#define SDK_WIFI_IOCTL_GET_FIRMWARE_VER   WIFI_IOCTL_GET_FIRMWARE_VER    
#define SDK_WIFI_IOCTL_SUPPORT_OTA        WIFI_IOCTL_SUPPORT_OTA    
#define SDK_WIFI_IOCTL_EXC_OTA            WIFI_IOCTL_EXC_OTA        
#define SDK_WIFI_IOCTL_GET_OTA_PROCESS    WIFI_IOCTL_GET_OTA_PROCESS

#endif
