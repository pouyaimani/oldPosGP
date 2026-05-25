/**
* @file  SdkSys.h
* @brief System basic functions are the functions used to control the POS system, such as clock, buzzer, terminal information and other control functions
* @author   zzx
* @date     2021-06-30
* @copyright Shenzhen Trendit Technology Co., LTD.
*/

#include "ddiglobal.h"

#ifndef _SDKSYS_H_
#define _SDKSYS_H_

#define SDK_SYS_OK                      0                           ///<SYS function returns success
#define SDK_SYS_ERR_BASE                -100                        ///<The SYS function returns a failed start error
#define SDK_SYS_ERR_INPUT               SDK_SYS_ERR_BASE - 1        ///<input parameter error
#define SDK_SYS_ERR_TIMEOUT             SDK_SYS_ERR_BASE - 2        ///<time out

/**
 * Trigger state enumeration
 */
typedef enum
{
    SYS_STATUS_TRIGGER = 0,     ///<Triggered
    SYS_STATUS_TRIGGERING = 1,  ///<Triggering
    SYS_STATUS_NORMAL = 2,      ///<no trigger
} SDK_TRIGGER_STATUS;

/**
 * Device trigger information
 */
typedef struct
{
    uint32_t mTriggerValue;               ///<Register value when triggered
    uint32_t mCurrentTriggerValue;        ///<Current trigger register value
    uint32_t mTriggerTimes;               ///<Trigger times
} TriggerInfos;

/**
 * System volume type enumeration
 */
typedef enum
{
    SYS_VOLUME_TYPE_KEY = 0,                ///<key volume
    SYS_VOLUME_TYPE_AUDIO                   ///<Speaker volume
} SDK_SYS_VOLUME_TYPE;

/**
 * System device module enumeration
 */
typedef enum
{
    SYS_DEVICE_IC = 0,                  ///<Contact IC Card
    SYS_DEVICE_MAG,                     ///<Magnetic stripe cards
    SYS_DEVICE_RF,                      ///<Contactless IC Card
    SYS_DEVICE_TOUCH_SCREEN,            ///<touch screen
    SYS_DEVICE_BLUETOOTH,               ///<Bluetooth
    SYS_DEVICE_WIRELESS,                ///<wireless module
    SYS_DEVICE_MODULE,                  ///<modem
    SYS_DEVICE_WIFI,                    ///<wifi
    SYS_DEVICE_ETHERNET,                ///<wired network
    SYS_DEVICE_GPS,                     ///<GPS
    SYS_DEVICE_SD,                      ///<SD card
    SYS_DEVICE_BAR_GUN,                 ///<code scanning gun
    SYS_DEVICE_FINGERPRINT,             ///<fingerprint
    SYS_DEVICE_CAMERA,                  ///<camera
    SYS_DEVICE_PRINTER,                 ///<printer
    SYS_DEVICE_LED,                     ///<led
    SYS_DEVICE_BEEP,                    ///<buzzer
    SYS_DEVICE_AUDIO,                   ///<Speaker
    SYS_DEVICE_RFBITMAP,                ///<Is there a non-connection icon printed on the housing, if not, the application consumption interface needs to show the non-connection
    SYS_DEVICE_SPMCU,                   //从CPU判断
    SYS_DEVICE_LCD,                     //LCD类型
    SYS_DEVICE_ISDOUBLESIM              //是否支持双卡
} SDK_SYS_DEVICE_TYPE;

/**
 * System buzzer frequency level enumeration
 */
typedef enum
{
    SYS_BEEP_FREQUENCY_LEVEL_LOW = 0,           ///<Low frequency
    SYS_BEEP_FREQUENCY_LEVEL_MID,               ///<Medium frequency
    SYS_BEEP_FREQUENCY_LEVEL_HIGH,              ///<High frequency
} SDK_SYS_BEEP_FREQUENCY_LEVEL;

/**
 * Battery level enumeration
 */
typedef enum
{
    SYS_BATTERY_LEVEL_NULL = 0,             ///<Low battery, about to shut down
    SYS_BATTERY_LEVEL_0,                    ///<Battery 0 cells, it is recommended that this state do not trade, printing, wireless communication, etc., it should be charged in time to avoid the loss of data due to low voltage shutdown
    SYS_BATTERY_LEVEL_1,                    ///<Battery 1 cell
    SYS_BATTERY_LEVEL_2,                    ///<Battery 2 cell
    SYS_BATTERY_LEVEL_3,                    ///<Battery 3 cell
    SYS_BATTERY_LEVEL_4,                    ///<Battery 4 cell
    SYS_BATTERY_LEVEL_5,                    ///<Battery 5 cell
} SDK_SYS_BATTERY_LEVEL;

/**
 * Battery Status
 */
typedef struct
{
    bool mIsCharging;                        ///<Is charging?
    bool mIsLowerPower;                      ///<Is it in low battery?
    bool mIsBatteryErr;                      ///<Is the battery abnormal?
    SDK_SYS_BATTERY_LEVEL mBatteryLevel;        ///<Battery Level
    uint32_t mBatteryPercent;                   ///<Battery power percent
    uint32_t mBatteryVol;                       ///<Battery voltage
} BatteryStatus;

/**
 * Device SN Type Enumeration
 */
typedef enum
{
    SYS_SN_TYPE_MANUFACTURER,           ///<Manufacturer SN
    SYS_SN_TYPE_CUSTOM = 3,             ///<Customized SN
} SDK_SYS_SN_TYPE;

/**
 * Device Version Info
 */
typedef struct
{
    char mApBoot[32];         ///<Master BOOT Version
    char mApCore[32];         ///<Master Control CORE Version
    char mApViva[32];         ///<root fs Version
    char mApApp[32];          ///<Master control APP program
    char mSpBoot[32];         ///<Security Chip BOOT Version
    char mSpCore[32];         ///<Security Chip CORE Version 
    char mSpApp[32];          ///<Security Chip APP Version
    char mHardware[32];       ///<Hardware Version
} DeviceVersionInfo;

/**
 * Terminal type enumeration
 */
typedef enum
{
    SDK_TERMINAL_TYPE_ID_T30P = 0x06,          ///<T30P Project
} SDK_SYS_TERMINAL_TYPE;

/**
 * Terminal Information
 */
typedef struct
{
    char mTerminalCode[8];                ///<Terminal code
    char mTerminalName[8];                ///<Terminal name
    SDK_SYS_TERMINAL_TYPE mTerminalType;  ///<Terminal type
} TerminalInfo;

/**
 * System initialization, and by default open some necessary module devices, such as (wireless, screen, led, keyboard, audio devices, etc.)
 * @attention This function must be called once at the application entry function, if you do not call this function, but call other APIs may cause an exception error
 @verbatim
 example:
 int main(int argc, char **argv)
 {
     sdkSysInit();

     //your code
 }
@endverbatim
 */
void sdkSysInit(void);


void sdkSysDeInit(void);

/**
 * Hibernate (suspend execution) the currently executing thread for the specified number of milliseconds
 * @param[in] millis Number of milliseconds to hibernate
 */
void sdkSysSleep(uint32_t millis);

/**
 * Get system tick time - milliseconds
 * @return Number of milliseconds from power on to now
 */
uint32_t sdkSysGetTicks(void);

/**
 * Determine whether to time out
 * @param[in] ticks start tick time
 * @param[in] timeout overtime time
 * @return \a true Timeout
 * @return \a false No timeout
 */
bool sdkSysIsTimerEnd(uint32_t ticks, uint32_t timeout);

/**
 * Set the system date and time
 * @param[in] rtcTime "YYMMDDHHMMSS" BCD code, 6 Bytes
 * @return @ref SDK_SYS_OK success
 * @attention This function will first save the time to the security CPU, and then synchronize to the linux system, not directly call the linux system interface settings
 */
int32_t 
sdkSysSetRtcTime(const uint8_t *rtcTime);

/**
 * Get system date and time
 * @param[out] rtcTime "YYMMDDHHMMSS" BCD code, 6 Bytes
 */
void sdkSysGetRtcTime(uint8_t *rtcTime);

/**
 * Set device volume
 * @param[in] type @ref SYS_VOLUME_TYPE_KEY,@ref SYS_VOLUME_TYPE_AUDIO
 * @param[in] volume 0~6
 * @return @ref SDK_SYS_OK success
 */
int32_t sdkSysSetDeviceVolume(SDK_SYS_VOLUME_TYPE type, uint32_t volume);

/**
 * Get device volume
 * @param[in] type @ref SYS_VOLUME_TYPE_KEY,@ref SYS_VOLUME_TYPE_AUDIO
 * @return Device volume
 */
uint32_t sdkSysGetDeviceVolume(SDK_SYS_VOLUME_TYPE type);

/**
 * The buzzer sounds at the frequency and duration specified by the parameter
 * @param[in] level Frequency level, this parameter is currently invalid
 * @param[in] duration duration，milliseconds
 * @attention parameter \a level is now invalid
 */
void sdkSysBeep(SDK_SYS_BEEP_FREQUENCY_LEVEL level, uint32_t duration);

/**
 * Buzzer beeps
 */
void sdkSysBeepOnce(void);

/**
 * Play audio files
 * @param[in] fileName Audio file name
 * @return SDK_SYS_OK success，other values are errors
 */
int32_t sdkSysPlayAudioFile(const char *fileName);

/**
 * Device shutdown
 */
void sdkSysDevicePowerOff(void);

/**
 * Device reboot
 * @details This function needs to be called to restart the upgrade after the remote download is completed
 */
void sdkSysDeviceReboot(void);

/**
 * Get random number
 * @param[out] random Pointer to the random number to be obtained, cannot pass NULL
 * @param[in] size The size of the random number to be obtained
 * @return @ref SDK_SYS_OK success
 * @return @ref SDK_SYS_ERR_INPUT Parameter error
 */
int32_t sdkSysGetRandom(uint8_t *random, uint32_t size);

/**
 * System hibernation into low-power mode
 * @return @ref SDK_SYS_OK success
 * @detail When not operating the POS for a long time, call this function to enter hibernation mode to reduce system power consumption to enhance the endurance time
 * @attention After waking up, the system continues to run from the breakpoint where it stopped running before hibernation, and all variables in memory remain the same as before hibernation.
 */
int32_t sdkSysEnterIdle(void);

/**
 * Check the terminal for the presence of the appropriate module
 * @param[in] deviceType module
 * @see SDK_SYS_DEVICE_TYPE
 * @return \a true:Existent
 * @return \a false:Non-existent
 */
bool sdkSysIsDeviceExist(SDK_SYS_DEVICE_TYPE deviceType);

/**
 * Get battery status
 * @param[out] batteryStatus battery status
 * @return @ref SDK_SYS_OK success
 */
int32_t sdkSysGetBatteryStatus(BatteryStatus *batteryStatus);

/**
 * Read device serial number
 * @param[in] snType Serial number type
 * @param[out] sn serial number
 * @param snLen \a sn length
 * @return @ref SDK_SYS_OK success
 */
int32_t sdkSysReadDeviceSN(SDK_SYS_SN_TYPE snType, char *sn, uint32_t snLen);

/**
 * Read device version information
 * @param[out] versionInfo device version information
 * @see  DeviceVersionInfo
 * @return @ref SDK_SYS_OK success
 */
int32_t sdkSysReadDeviceVersionInfo(DeviceVersionInfo *versionInfo);

/**
 * Read terminal information
 * @param[out] terminalInfo terminal information
 * @see TerminalInfo
 * @return @ref SDK_SYS_OK success
 */
int32_t sdkSysReadTerminalInfo(TerminalInfo *terminalInfo);

#ifdef POS_PLATFORM_LINUX
/**
 * get IDirectFB object
 * Applications can use this handle for screen display development, refer to the directfb official development manual
 * @param[out] dfb IDirectFB Object
 * @param[out] surface IDirectFBSurface Object
 * @return SDK_SYS_OK success，other values are errors
 */
int32_t sdkSysGetDFB(IDirectFB **dfb, IDirectFBSurface **surface);
#endif

/**
 * Read device trigger status
 * @param[out] triggerInfos Trigger message
 * @see TriggerInfos
 * @return @ref SYS_STATUS_TRIGGER Security is triggered
 * @return @ref SYS_STATUS_TRIGGERING Safety trigger in progress
 * @return @ref SYS_STATUS_NORMAL Security not triggered
 * @attention When the device status is @ref SYS_STATUS_TRIGGER or @ref SYS_STATUS_TRIGGERING, the user should be prohibited from making any transactions
 */
SDK_TRIGGER_STATUS sdkSysIsDeviceTrigger(TriggerInfos *triggerInfos);

/**
 * SDK version
 * @return a pointer to the version string constant.
 */
const char *sdkVersion(void);

/**
 * Malloc memory
 * @param[in] size size bytes to malloc
 * @return a pointer to memory, return NULL if error
 */
void *sdkSysGetMem(uint32_t size);

void *sdkSysRealloc(void *p, uint32_t new_size);
/**
 * Free memory
 * @param[in] p memory to free
 */
void sdkSysFreeMem(void *p);

/**
 * Extended functions, refer to the corresponding cmd use
 * @param[in] cmd command
 * @param[in] paramIn Input parameter, can be passed into the structure pointer address
 * @param[out] paramOut Output parameters, which can be passed into the structure pointer address
 * @return SDK_SYS_OK success，others are error codes
 * @attention subsequent extensions, not yet used
 */
int32_t sdkSysIoctl(uint8_t cmd, uintptr_t paramIn, uintptr_t paramOut);

int32_t sdkSysSetUpdateFlag(void);

s32 sdkSysVerifySign(s8 *fileName, u32 startPosition, u32 fileLen);
#endif
