#include "posplatform.h"
#include "crossCutting.h"

s32 readDeviceFirmware(u8 *buf, u32 len, u32 start);
static u32 crc32(PackFileInfo *updateFileInfo, char *filePath);

static void initRam(void)
{
    //Compiler-defined symbols
    extern unsigned int Image$$RW_IRAM1$$Base;
    extern unsigned int Image$$RW_IRAM1$$Length;
    extern unsigned int Image$$RW_IRAM1$$Limit;

    extern unsigned int Image$$ER_IROM1$$Base;
    extern unsigned int Image$$ER_IROM1$$Length;
    extern unsigned int Image$$ER_IROM1$$Limit;

    unsigned int *src = &Image$$ER_IROM1$$Limit;
    unsigned int *dst = &Image$$RW_IRAM1$$Base;
    unsigned int *end = src + ((unsigned int)&Image$$RW_IRAM1$$Length/sizeof(unsigned int));

    #if 0
    LOG_D("\r\n");
    LOG_D("ram_base:0x%x\r\n", &Image$$RW_IRAM1$$Base);
    LOG_D("ram_length:0x%x\r\n", &Image$$RW_IRAM1$$Length);
    LOG_D("ram_limit:0x%x\r\n\r\n", &Image$$RW_IRAM1$$Limit);
    
    LOG_D("rom_base:0x%x\r\n", &Image$$ER_IROM1$$Base);
    LOG_D("rom_length:0x%x\r\n", &Image$$ER_IROM1$$Length);
    LOG_D("rom_limit:0x%x 0x%x\r\n\r\n", &Image$$ER_IROM1$$Limit, *(int*)&Image$$ER_IROM1$$Limit);
    #endif

    while (src < end)
    {
        *dst++ = *src++;
    }
}

//app address in ram
#define MCU_BASE_ADDR  (0x1000000)
#define APP_START      (0xD8000)
#define APP_CORE_START (APP_START + 0x200)
//end

//define APP_VER for coremanage to read
//#define APP_VER "V"APPID DEVICE_MACHINE_ID APPVERSION    //VHWCS33231218001
//const char ver[20] __attribute__((at(APP_START + MCU_BASE_ADDR))) = APP_VER;
//end

//define app_entry for coremanage to call
void appMain(void);
typedef void (*core_app_start)(void);
//const core_app_start app_entry __attribute__((at(APP_CORE_START + MCU_BASE_ADDR))) = appMain;
//end



void platformSysInit(void)
{
    initRam();

    sdkEmvSetAppDir(APP_DIR);
}

void platformInitEs(void)
{
    /*do nothing*/
}


void platformDeinitEs(void)
{
    /*do noting*/
}


void platformInitScanner(void)
{
    /*do noting*/
}

void platformDeinitScanner(void)
{
    lv_scr_load(lv_scr_act());
}

void platformDelUserData(void)
{
    /*do noting*/
}

void platformSetUpdateFlag(char *name)
{
    /*do noting*/
}

void platformSetResumeFlag(void)
{
    /*do noting*/
}

void platformClearResumeFlag(void)
{
    /*do noting*/
}

void platformDelTmsCaches(void)
{
    libTmsInsertDeviceFirmware((u8 *) "TMSclean", 7, 0);
}

u32 platformGetTmsCacheFileLen(PackFileInfo *updateFileInfo)
{
    return updateFileInfo->compeletedLen;
}

u32 platformWriteTmsData(PackFileInfo *updateFileInfo, TmsInfo *tmsInfo, u8 *readBuf, u32 readBufLen)
{
    if(0 == strcmp(MODULE_CONFIG, updateFileInfo->name))
    {
        sdkFileAppend(MOD_PATH, readBuf, readBufLen);
        return SDK_OK;
    }

    if (updateFileInfo->startInApupdate != 0)
    {
        libTmsInsertDeviceFirmware(readBuf, readBufLen, updateFileInfo->startInApupdate + updateFileInfo->compeletedLen);
        updateFileInfo->compeletedLen += readBufLen;
    }

    if (libTmsIsFirmwareFile(updateFileInfo->name))
    {
        libTmsWriteTmsFileHeaderInfo(tmsInfo);
    }

    return SDK_OK;
}

void platformDelTmsCacheFile(TmsVersion *tv, u32 index)
{
    tv->tmsInfo.packFileInfo[index].compeletedLen = 0;
    libTmsWriteTmsFileHeaderInfo(&tv->tmsInfo);
}

s32 platformGetFirmwareVersion(char *file, char *buf, u32 bufsize)
{
    DeviceVersionInfo version = {0};    
    sdkSysReadDeviceVersionInfo(&version);
    if (strcmp(file, APAPPBIN) == 0)
    {
        snprintf(buf, bufsize, "%s", version.mApApp);
    }
    else if (strcmp(file, ROMBIN) == 0)
    {
        snprintf(buf, bufsize, "%s", version.mApCore);    
    }
    else if (strcmp(file, LVGLBIN) == 0)
    {
        snprintf(buf, bufsize, "%s", getImgVer());
    }
    else
    {
        buf[0] = '\0';
    }

    return SDK_OK;
}

bool platformFirmwareFile(char *fileName)
{
    if (strcmp(fileName, APAPPBIN) == 0 
    || strcmp(fileName, ROMBIN) == 0 
    || strcmp(fileName, LVGLBIN) == 0)
    {
        return true;
    }
    return false;
}

u32 platformCalcTmsFileCrc(PackFileInfo *updateFileInfo)
{
    char *filePath = NULL;

    if(platformFirmwareFile(updateFileInfo->name))
    {
        if ((updateFileInfo->startInApupdate == 0) || (updateFileInfo->compeletedLen == 0))
        {
            return 0;
        }
    }
    else
    {
        if(0 == strcmp(MODULE_CONFIG, updateFileInfo->name))
        {
            filePath = MOD_PATH;
        }
    }

    return crc32(updateFileInfo, filePath);
}

s32 platformWriteApupdateHeader(TmsInfo *tmsInfo)
{
    s32 i = 0;
    s32 j = 0;
    char *buf = NULL;
    char *namelist = NULL;
    char *adrlist = NULL;
    char *lenlist = NULL;
    char *crclist = NULL;
    s32 ret = SDK_OK;

    buf = sdkSysGetMem(APUPDATE_HEADINFO_SIZE);
    namelist = sdkSysGetMem(1024);
    adrlist = sdkSysGetMem(1024);
    lenlist = sdkSysGetMem(1024);
    crclist = sdkSysGetMem(1024);

    memset(buf, 0, APUPDATE_HEADINFO_SIZE);
    memset(namelist, 0, 1024);
    memset(adrlist, 0, 1024);
    memset(lenlist, 0, 1024);
    memset(crclist, 0, 1024);

    strcpy(namelist, "[namelist]\r\n");
    strcpy(adrlist, "[adrlist]\r\n");
    strcpy(lenlist, "[lenlist]\r\n");
    strcpy(crclist, "[crclist]\r\n");

    for (i = 0; i < tmsInfo->headInfo.num; i++)
    {
        if (libTmsIsFirmwareFile(tmsInfo->packFileInfo[i].name) &&
            (tmsInfo->packFileInfo[i].update == 1) &&
            (tmsInfo->packFileInfo[i].startInApupdate != 0) &&
            (tmsInfo->packFileInfo[i].compeletedLen != 0)
            )
        {
            sprintf(namelist + strlen(namelist), "file%d=%s\r\n", j, tmsInfo->packFileInfo[i].name);
            sprintf(adrlist + strlen(adrlist), "adr%d=0x%08X\r\n", j, tmsInfo->packFileInfo[i].startInApupdate);
            sprintf(lenlist + strlen(lenlist), "len%d=%d\r\n", j, tmsInfo->packFileInfo[i].size);
            sprintf(crclist + strlen(crclist), "crc%d=0x%08X\r\n", j, tmsInfo->packFileInfo[i].checkValue ^ 0xffffffff);
            j++;
        }
    }

    strcat(buf, namelist);
    strcat(buf, adrlist);
    strcat(buf, lenlist);
    strcat(buf, crclist);

    sdkSysFreeMem(namelist);
    sdkSysFreeMem(adrlist);
    sdkSysFreeMem(lenlist);
    sdkSysFreeMem(crclist);

    libTmsInsertDeviceFirmware((u8 *) buf, APUPDATE_HEADINFO_SIZE, 0);

    if (j > 0)
    {
        ret = sdkSysSetUpdateFlag();
    }
    sdkSysFreeMem(buf);
    return ret;
}

s32 platformVerifyFirmwareFile(TmsInfo *tmsInfo)
{
    s32 ret = SDK_OK;
    PackFileInfo *packFileInfo = NULL;
    u32 i;

    for (i = 0; i < tmsInfo->headInfo.num; i++)
    {
        packFileInfo = tmsInfo->packFileInfo + i;
        if (packFileInfo->update == 1)
        {
            ret = sdkSysVerifySign(APUPDATE, packFileInfo->startInApupdate, packFileInfo->compeletedLen);
            if (ret != SDK_OK)
            {
                TraceTxt("verify apupdate err , ret = %d \r\n", ret);
                return ret;
            }
        }
    }
    return ret;
}

bool platformCheckFreeSpace(TmsInfo *tmsInfo)
{
    return true;
}

void platformRecordInit(u32 len)
{
    /*do nothing*/
}

static u32 crc32(PackFileInfo *updateFileInfo, char *filePath)
{
    s32 ret = 0, len = 0;
    u32 readLen = 0, fileSize = 0, offset = 0;
    u8 *temp = NULL;
    u32 crc = 0xffffffff;

    temp = sdkSysGetMem(FLASH_BLOCK);
    if (temp == NULL)
    {
        return 0;
    }

    memset(temp, 0x00, FLASH_BLOCK);

    fileSize = updateFileInfo->size;

    while (1)
    {
        memset(temp, 0, FLASH_BLOCK);
        if (fileSize >= FLASH_BLOCK)
        {
            readLen = FLASH_BLOCK;
        }
        else
        {
            readLen = fileSize;
        }
        if(filePath)
        {
            sdkFileRead(filePath, temp, len, &readLen);
        }
        else
        {
            readDeviceFirmware(temp, readLen, updateFileInfo->startInApupdate + len);
        }
        len += readLen;
        fileSize -= readLen;

        crc = libCrc32(crc, temp, readLen);
        if (fileSize <= 0)
        {
            break;
        }
    }

    sdkSysFreeMem(temp);
    return crc;
}

void platformSync(void)
{
}
