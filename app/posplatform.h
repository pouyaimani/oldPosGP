#ifndef POS_PLATFORM_H
#define POS_PLATFORM_H

#include "posInterface.h"
#include "LibTms.h"

#define DEVICE_MACHINE_ID  "33"
#define USER_DATA_ROOT_DIR "/mtd0/"

#define APP_DIR             USER_DATA_ROOT_DIR

#define TRANS_RECORD_PATH          "/mtd2/app_data" /*dual app how to design*/

#define BRAND_CODE "PNAP_3300"

////////////////////tms
#define APAPPBIN         "apapp.bin"
#define ROMBIN           "rom.bin"
#define LVGLBIN          "lvgl.bin"
#define MODULE_CONFIG    "module.config"

#define TMS_VERSION_CACHE  "/mtd0/tms_version"
#define CACHED_INFOS       "/mtd0/tmsfile_version"
#define APUPDATE           "/mtd2/apupdate"
#define MOD_PATH           "/mtd0/" MODULE_CONFIG
////////////////////endof tms

typedef struct TMS_DATA{

    char ts[128];

}tmsData;


extern tmsData tmsdata;

void platformSysInit(void);

void platformGetEsArea(u32 *x, u32 *y, u32 *w, u32 *h);

void platformInitEs(void);

void platformDeinitEs(void);

void platformDrawSignView(u32 x, u32 y, u32 w, u32 h);

void platformInitScanner(void);

void platformDeinitScanner(void);

void platformDelUserData(void);

void platformSetUpdateFlag(char *name);

void platformSetResumeFlag(void);

void platformClearResumeFlag(void);

u32 platformGetTmsCacheFileLen(PackFileInfo *updateFileInfo);

u32 platformWriteTmsData(PackFileInfo *updateFileInfo, TmsInfo *tmsInfo, u8 *readBuf, u32 readBufLen);

void platformDelTmsCacheFile(TmsVersion *tv, u32 index);

void platformDelTmsCaches(void);

s32 platformGetFirmwareVersion(char *file, char *version, u32 bufsize);

bool platformFirmwareFile(char *fileName);

u32 platformCalcTmsFileCrc(PackFileInfo *updateFileInfo);

s32 platformWriteApupdateHeader(TmsInfo *tmsInfo);

s32 platformVerifyFirmwareFile(TmsInfo *tmsInfo);

bool platformCheckFreeSpace(TmsInfo *tmsInfo);

void platformReadCardIcon(char *amount);


void platformRecordInit(u32 len);

void platformSync(void);
#endif