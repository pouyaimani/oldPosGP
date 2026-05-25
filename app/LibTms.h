#ifndef _LIB_TMS_H
#define _LIB_TMS_H

#include "typedefine.h"

#define MAX_TRANSPARENT_SIZE  (500)

#define MAX_FILE_NUM       5

#define FLASH_BLOCK (4096)
#define APUPDATE_HEADINFO_SIZE     FLASH_BLOCK
#define VERSION_FILE_SIZE  2048

#define ERR_TMS_MIN (-300)

#define APUPDATE_HEADER_LEN 4096

#define APPID        "FFFF"

#define APPVERSION   "330000001"

#define TMS_VERSION    "V1.0.0"

#define APUPDATE_FILE_PATH "/mtd2/apupdate"
#define TMS_VERSION_CACHE  "/userdata/tms/version"
#define CACHED_INFOS       "/userdata/tms/cached_infos"
#define APUPDATE           "/userdata/tms/apupdate"

#define SPUPDATE         "spupdate"
#define OEMFIRMWARE_ZIP  "oemfirmware.zip"
#define APPPACKAGE_ZIP   "apppackage.zip"
#define MODULE_CONFIG    "module.config"
#define UPDATE_IMG       "update.img"

#define  SDK_SYS_RET_OK_MIN          (100)
#define SDK_SYS_RET_ERR_MAX          (-100)


#define PROP_LANGUAGE                           "language"
#define PROP_PRINT_GREY_SCALE                   "print_grey_scale"
#define PROP_UPDATE_FLAG                        "update_flag"
#define PROP_CONNECT_MODE                       "connect_mode"
#define PROP_IS_OPEN_KEY_VOLUME                 "is_open_key_volume"
#define PROP_KEY_VOLUME                         "key_volume"
#define PROP_HAS_MARGIN                         "has_margin"
#define PROP_HAS_DOWNLOAD_TMK                   "has_download_tmk"
#define PROP_HAS_VERSION_FORCE_UPDATE           "has_version_force_update"
#define PROP_COMM_MODE                          "comm_mode"
#define PROP_TIMEOUT_SLEEP                      "timeout_sleep"
#define PROP_BRIGHTNESS                         "brightness"
#define PROP_LOGIN_OPERATOR                     "login_operator"
#define PROP_HAS_LOGIN_ONLINE                   "has_login_online"
#define PROP_LOGIN_DATE                         "login_date"
#define PROP_OPERATOR_PWD                       "operator_pwd"
#define PROP_99_PWD                             "pwd_99"
#define PROP_00_PWD                             "pwd_00"
#define PROP_SAFE_PWD                           "safe_pwd"
#define PROP_MERCHANT_NO                        "merchant_no"
#define PROP_TERMINAL_NO                        "terminal_no"
#define PROP_MERCHANT_NAME                      "merchant_name"
#define PROP_BATCH_NO                           "batch_no"
#define PROP_VOUCHER_NO                         "voucher_no"
#define PROP_CREATE_LINK_ATTR                   "create_link_attr"
#define PROP_WIFI_SSID                          "wifi_ssid"
#define PROP_WIFI_MAC                           "wifi_mac"
#define PROP_WIFI_ENC                           "wifi_enc"
#define PROP_WIFI_PWD                           "wifi_pwd"
#define PROP_TMS_CHECK_DATE                     "tms_check_date"
#define PROP_TIMEOUT_SHOW_ERR                   "timeout_show_err"
#define PROP_TIMEOUT_SHOW_TIP                   "timeout_show_tip"
#define PROP_CREATE_PPP_TIMEOUT                 "create_ppp_timeout"
#define PROP_TRANSMIT_ERR_TIPS_TIMEOUT          "err_transmit_tips_timeout"
#define PROP_RECV_DATA_TIMEOUT                  "recv_data_timeout"
#define PROP_APP_ID                             "app_id"

#define PROP_MAIN_SERVER_IP                     "main_server_ip"
#define PROP_MAIN_SERVER_PORT                   "main_port"
#define PROP_BACKUP_SERVER_IP                   "backup_server_ip"
#define PROP_BACKUP_SERVER_PORT                 "backup_server_port"
#define PROP_USE_BACKUP_FIRST                   "use_backup_first"
#define PROP_TMS_IP                             "tms_ip"
#define PROP_TMS_PORT                           "tms_port"
#define PROP_TMS_BACKUP_IP                      "tms_backup_ip"
#define PROP_TMS_BACKUP_PORT                    "tms_backup_port"

typedef enum
{
    ERR_TMS_ESC = (ERR_TMS_MIN - 1),                
    ERR_TMS_ERR = (ERR_TMS_MIN - 2),                
    ERR_TMS_SEND = (ERR_TMS_MIN - 3),               
    ERR_TMS_RECV = (ERR_TMS_MIN - 4),               
    ERR_TMS_CODE = (ERR_TMS_MIN - 5),               
    ERR_TMS_HTTPDATA = (ERR_TMS_MIN - 6),           
    ERR_TMS_TIME_OUT = (ERR_TMS_MIN - 7),           
    ERR_TMS_LINK = (ERR_TMS_MIN - 8),               
    ERR_TMS_CHECK = (ERR_TMS_MIN - 9),              
    ERR_TMS_WAVELOST = (ERR_TMS_MIN - 10),          
    ERR_TMS_WRITEFILE = (ERR_TMS_MIN - 11),         
    ERR_TMS_FILEMSG = (ERR_TMS_MIN - 12),           
    ERR_TMS_HTTPERR = (ERR_TMS_MIN - 13),           
    ERR_TMS_HTTP404 = (ERR_TMS_MIN - 14),           
    ERR_TMS_FSSPACE = (ERR_TMS_MIN - 15),           
    ERR_TMS_CHECKSIGN = (ERR_TMS_MIN - 16),         
    ERR_TMS_NOUPDATE = (ERR_TMS_MIN - 17),          
    ERR_TMS_GETVERSION = (ERR_TMS_MIN - 18),        
    ERR_TMS_NOVERSION = (ERR_TMS_MIN - 19),         
    ERR_TMS_UPDATE_FIRMWARE = (ERR_TMS_MIN - 20),   
    ERR_TMS_MACHINE = (ERR_TMS_MIN - 21),           
} ERR_TMS_ENUM;

typedef struct _TmsErrMsg
{
    s32 code;               
    char msg[50];           
} TmsErrMsg;


typedef struct
{
    u32 checkValue;          
    u8 num;                  
    char timeStamp[25];      
    char model[5];           
    char customer[30];       
    char appID[10];          
    char appName[20];        
    char tmsVersion[20];     
    u8 forceUpdate;          
    char reserved2[44];
} PackHeadInfo;

#define FILE_VERSION_LEN 128
typedef struct
{
    u8 reserved1[2];
    u8 forceUpdate;                          
    u32 start;                               
    u32 size;                                
    u32 checkValue;                          
    u8 reserved2[8];
    char version[FILE_VERSION_LEN];          
    char name[20];             
    bool update;               
    u32 startInApupdate;       
    u32 compeletedLen;         
    char tempFileName[20];     
    char reserved3[4];
} PackFileInfo;

typedef struct
{
    PackHeadInfo headInfo;
    PackFileInfo *packFileInfo;
} TmsInfo;

typedef struct
{
    char curVersion[128];
    char newVersion[128];
    char url[512];
    char planId[128];
    char requestTime[20];
    char forceUpdate;
    bool isHasNewVer;
    bool showTips;
    TmsInfo tmsInfo;
} TmsVersion;

typedef struct
{
    char filename[20];
    char version[FILE_VERSION_LEN];
} FileInfo;

/**
 * cache file version info
 */
typedef struct
{
    char planId[32];
    char requestTime[20];
    char orgVersion[20];
    char newVersion[20];
    u8 num;
    FileInfo *fileInfo;
} CachedUpdateInfo;

typedef struct appListInfoS
{
    char dsc[128];
    char url[512];
    char hash[64];
    u32 size;
}APPListInfo;

s32 libTmsApplyForceUpdateFlag(s32 forceUpdate);


s32 libTmsReadCachedInfos(CachedUpdateInfo *fileVersionInfo, u8 maxNum);


s32 libTmsHasEnoughFileSpace(TmsInfo *tmsInfo);


s32 libTmsUpdateCachedInfos(CachedUpdateInfo *fileVersionInfo, u8 maxNum, TmsVersion *tmsVerInfo);


s32 libTmsWriteCachedInfos(CachedUpdateInfo *fileVersionInfo, u8 maxNum);


s32 libTmsWriteHeaderInfo(TmsInfo *tmsInfo);

s32 libTmsVerifyFirmwareFile(TmsInfo *tmsInfo);


s32 libTmsUpdateApupdateHeader(TmsVersion *tmsVersion, u8 *onlineHeadInfoData);


s32 libTmsInsertDeviceFirmware(u8 *buf, u32 len, u32 start);

u32 libTmsCalcTmsFileCrc(PackFileInfo *updateFileInfo);


s32 libTmsWriteTmsFileHeaderInfo(TmsInfo *tmsInfo);


s32 libTmsIsFirmwareFile(char *fileName);

s32 libTmsUpdateSuccessful();

void libTmsCurVersion(char *s, u32 bufSize);

void getMachineID(char *id, u32 len);

void libTmsClearCache();

#endif

