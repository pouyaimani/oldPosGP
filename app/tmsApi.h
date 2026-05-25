#ifndef TMS_API_H
#define TMS_API_H

#include "LibGlobal.h"
#include "crossCutting.h"

#define ERR_TMS_PARAM           -1001   

#define TMS_BLOCK_SIZE  1024
#define CRC_BUFFER_SIZE 4096

// 2048 -> 4096
#define TMS_RESPONSE_HEAD_MAX_LEN       2048


#define MAX_TRANSPARENT_SIZE  (500)

#define MAX_FILE_NUM       5

#define FLASH_BLOCK (4096)
#define APUPDATE_HEADINFO_SIZE     FLASH_BLOCK
#define VERSION_FILE_SIZE  2048

#define ERR_TMS_MIN (-300)


typedef struct {
    bool isHasNewVersion;
    char message[128];
    char planId[32];
    char version[16];
    char url[512];
    u32 fileSize;
    char hash[64];
    int responseCode;
    char ts[64];
} UpgradeInfo;




extern const char* const SERVER_IP;
extern const char* const SERVER_PORT;



int CheckDeviceUpgrade(bool showMessage);

s32 checkDeviceUpgrade(const char *deviceSn, const char *brandCode, const char *currentVersion, int packResourceType, UpgradeInfo* info);
s32 getUpgradePackInfo(const char *deviceSn, const char *brandCode, const char *version, int packResourceType);
s32 reportUpgradeResult(const char *deviceSn, const char *brandCode, const char *originalVersion, 
                       const char *currentVersion, int taskId, bool success, 
                       const char *execMessage, const char *requestTime, 
                       const char *downloadFinishTime, const char *installFinishTime);
s32 reportDeviceInfo(const char *deviceSn, const char *brandCode, const char *currentVersion,
                    int packResourceType, const char *imei, const char *iccid,
                    const char *lac, const char *cid, const char *apBootVersion,
                    const char *apCoreVersion, const char *apVivaVersion,
                    const char *apManageVersion, const char *apAppVersion,
                    const char *spBootVersion, const char *spCoreVersion,
                    const char *spAppVersion, const char *romType);

s32 checkTimeSync(char *deviceSn);
s32 getMultiAppInfo(const char *deviceSn, const char *brandCode);
s32 downloadUpgradeFile(UpgradeInfo *upgradeInfo, const char *fileName);


#endif