#include "LibTms.h"
#include "sdkGlobal.h"
#include "ddiglobal.h"
#include "sdkUtils.h"
#include "sdkFile.h"
#include "crossCutting.h"
#include "posplatform.h"
#include "LibGlobal.h"

static const u32 CRC32TAB[256] =
    {
        0x00000000, 0x77073096, 0xEE0E612C, 0x990951BA, 0x076DC419, 0x706AF48F, 0xE963A535, 0x9E6495A3, 0x0EDB8832, 0x79DCB8A4, 0xE0D5E91E,
        0x97D2D988, 0x09B64C2B, 0x7EB17CBD, 0xE7B82D07, 0x90BF1D91,
        0x1DB71064, 0x6AB020F2, 0xF3B97148, 0x84BE41DE, 0x1ADAD47D, 0x6DDDE4EB, 0xF4D4B551, 0x83D385C7, 0x136C9856, 0x646BA8C0, 0xFD62F97A,
        0x8A65C9EC, 0x14015C4F, 0x63066CD9, 0xFA0F3D63, 0x8D080DF5,
        0x3B6E20C8, 0x4C69105E, 0xD56041E4, 0xA2677172, 0x3C03E4D1, 0x4B04D447, 0xD20D85FD, 0xA50AB56B, 0x35B5A8FA, 0x42B2986C, 0xDBBBC9D6,
        0xACBCF940, 0x32D86CE3, 0x45DF5C75, 0xDCD60DCF, 0xABD13D59,
        0x26D930AC, 0x51DE003A, 0xC8D75180, 0xBFD06116, 0x21B4F4B5, 0x56B3C423, 0xCFBA9599, 0xB8BDA50F, 0x2802B89E, 0x5F058808, 0xC60CD9B2,
        0xB10BE924, 0x2F6F7C87, 0x58684C11, 0xC1611DAB, 0xB6662D3D,
        0x76DC4190, 0x01DB7106, 0x98D220BC, 0xEFD5102A, 0x71B18589, 0x06B6B51F, 0x9FBFE4A5, 0xE8B8D433, 0x7807C9A2, 0x0F00F934, 0x9609A88E,
        0xE10E9818, 0x7F6A0DBB, 0x086D3D2D, 0x91646C97, 0xE6635C01,
        0x6B6B51F4, 0x1C6C6162, 0x856530D8, 0xF262004E, 0x6C0695ED, 0x1B01A57B, 0x8208F4C1, 0xF50FC457, 0x65B0D9C6, 0x12B7E950, 0x8BBEB8EA,
        0xFCB9887C, 0x62DD1DDF, 0x15DA2D49, 0x8CD37CF3, 0xFBD44C65,
        0x4DB26158, 0x3AB551CE, 0xA3BC0074, 0xD4BB30E2, 0x4ADFA541, 0x3DD895D7, 0xA4D1C46D, 0xD3D6F4FB, 0x4369E96A, 0x346ED9FC, 0xAD678846,
        0xDA60B8D0, 0x44042D73, 0x33031DE5, 0xAA0A4C5F, 0xDD0D7CC9,
        0x5005713C, 0x270241AA, 0xBE0B1010, 0xC90C2086, 0x5768B525, 0x206F85B3, 0xB966D409, 0xCE61E49F, 0x5EDEF90E, 0x29D9C998, 0xB0D09822,
        0xC7D7A8B4, 0x59B33D17, 0x2EB40D81, 0xB7BD5C3B, 0xC0BA6CAD,
        0xEDB88320, 0x9ABFB3B6, 0x03B6E20C, 0x74B1D29A, 0xEAD54739, 0x9DD277AF, 0x04DB2615, 0x73DC1683, 0xE3630B12, 0x94643B84, 0x0D6D6A3E,
        0x7A6A5AA8, 0xE40ECF0B, 0x9309FF9D, 0x0A00AE27, 0x7D079EB1,
        0xF00F9344, 0x8708A3D2, 0x1E01F268, 0x6906C2FE, 0xF762575D, 0x806567CB, 0x196C3671, 0x6E6B06E7, 0xFED41B76, 0x89D32BE0, 0x10DA7A5A,
        0x67DD4ACC, 0xF9B9DF6F, 0x8EBEEFF9, 0x17B7BE43, 0x60B08ED5,
        0xD6D6A3E8, 0xA1D1937E, 0x38D8C2C4, 0x4FDFF252, 0xD1BB67F1, 0xA6BC5767, 0x3FB506DD, 0x48B2364B, 0xD80D2BDA, 0xAF0A1B4C, 0x36034AF6,
        0x41047A60, 0xDF60EFC3, 0xA867DF55, 0x316E8EEF, 0x4669BE79,
        0xCB61B38C, 0xBC66831A, 0x256FD2A0, 0x5268E236, 0xCC0C7795, 0xBB0B4703, 0x220216B9, 0x5505262F, 0xC5BA3BBE, 0xB2BD0B28, 0x2BB45A92,
        0x5CB36A04, 0xC2D7FFA7, 0xB5D0CF31, 0x2CD99E8B, 0x5BDEAE1D,
        0x9B64C2B0, 0xEC63F226, 0x756AA39C, 0x026D930A, 0x9C0906A9, 0xEB0E363F, 0x72076785, 0x05005713, 0x95BF4A82, 0xE2B87A14, 0x7BB12BAE,
        0x0CB61B38, 0x92D28E9B, 0xE5D5BE0D, 0x7CDCEFB7, 0x0BDBDF21,
        0x86D3D2D4, 0xF1D4E242, 0x68DDB3F8, 0x1FDA836E, 0x81BE16CD, 0xF6B9265B, 0x6FB077E1, 0x18B74777, 0x88085AE6, 0xFF0F6A70, 0x66063BCA,
        0x11010B5C, 0x8F659EFF, 0xF862AE69, 0x616BFFD3, 0x166CCF45,
        0xA00AE278, 0xD70DD2EE, 0x4E048354, 0x3903B3C2, 0xA7672661, 0xD06016F7, 0x4969474D, 0x3E6E77DB, 0xAED16A4A, 0xD9D65ADC, 0x40DF0B66,
        0x37D83BF0, 0xA9BCAE53, 0xDEBB9EC5, 0x47B2CF7F, 0x30B5FFE9,
        0xBDBDF21C, 0xCABAC28A, 0x53B39330, 0x24B4A3A6, 0xBAD03605, 0xCDD70693, 0x54DE5729, 0x23D967BF, 0xB3667A2E, 0xC4614AB8, 0x5D681B02,
        0x2A6F2B94, 0xB40BBE37, 0xC30C8EA1, 0x5A05DF1B, 0x2D02EF8D};

u32 libCrc32(u32 crc, u8 *szSrc, u32 dwSrcLen)
{
    u32 len = dwSrcLen;
    u8 *buf = szSrc;

    while (len--)
    {
        crc = (crc >> 8) ^ CRC32TAB[(crc & 0xFF) ^ *buf++];
    }
    return crc;
}

s32 readDeviceFirmware(u8 *buf, u32 len, u32 start)
{
    u32 ret = len;
    return sdkFileRead(APUPDATE, buf, start, &ret);
}

//struct to bytes
static s32 tmsInfoToData(u8 *data, TmsInfo *tmsInfo)
{
    s32 offset = 0;
    s32 i = 0;
    u32 crc = 0xffffffff;
    PackFileInfo *packFileInfos = tmsInfo->packFileInfo;

    memcpy(data, &tmsInfo->headInfo, sizeof(PackHeadInfo));
    offset += sizeof(PackHeadInfo);

    for (i = 0; i < tmsInfo->headInfo.num; i++)
    {
        memcpy(data + offset, &packFileInfos[i], sizeof(PackFileInfo));
        offset += sizeof(PackFileInfo);
    }

    crc = libCrc32(crc, data + sizeof(crc), APUPDATE_HEADINFO_SIZE - sizeof(crc));
    memcpy(data, &crc, sizeof(crc));

    return SDK_OK;
}

static bool isCheckAppIdAndMachineType(char *appID)
{
    s32 machineid = 0;
    char compareMachine[10] = {0};

    machineid = ddi_misc_ioctl(MISC_IOCTL_GETTMSMACHINETYPEID, 0, 0);
    snprintf(compareMachine, sizeof(compareMachine), "%s_%02x", APPID, (machineid&0xffff) >> 8);
    TraceD("appID[%s]  compareMachine[%s]\r\n", appID, compareMachine);
    if (memcmp(compareMachine, appID, 7) != 0)
    {
        TraceD("head machine error\r\n");
        return false;
    }
    return true;
}


static s32 dataToTmsInfo(TmsInfo *tmsInfo, u8 *data, bool isLocalData)
{

    // if (strncmp((char*)data, "TMSclean", 8) == 0) {
    //     // فایل پاک شده است، آن را درست مدیریت کنید
    //     TraceTxt("فایل با مارکر TMSclean شروع می‌شود - داده غیرمعتبر است");
    //     return ERR_TMS_FILEMSG; // یا کد خطای مناسب دیگر
    // }
    

    s32 i = 0;
    u32 fileOffset = APUPDATE_HEADINFO_SIZE;
    u32 crc = 0xffffffff;
    u32 offset = 0;

    TraceTxt("data in dataToTmsInfo is: %s", data);
    sysSleep(4000);

    crc = libCrc32(crc, data + sizeof(crc), APUPDATE_HEADINFO_SIZE - sizeof(crc));
    if (memcmp(&crc, data, sizeof(crc)) != 0)
    {
        TraceD("head crc error\r\n");
        return SDK_ERR;
    }

    memcpy(&tmsInfo->headInfo, data, sizeof(PackHeadInfo));
    
    //TMS: اینجا
    offset += (sizeof(PackHeadInfo)) - 1;

    TraceD("\r\n");
    TraceD("----------header----------\r\n");
    TraceD("%15s data\r\n", isLocalData ? "local" : "server");
    TraceD("%15s:\t[%d] \r\n", "file num", tmsInfo->headInfo.num);
    TraceD("%15s:\t[%s] \r\n", "pack time", tmsInfo->headInfo.timeStamp);
    TraceD("%15s:\t[%s] \r\n", "customer", tmsInfo->headInfo.customer);
    TraceD("%15s:\t[%s] \r\n", "appid", tmsInfo->headInfo.appID);
    TraceD("%15s:\t[%s] \r\n", "version", tmsInfo->headInfo.tmsVersion);
    TraceD("%15s:\t[%c] \r\n", "forceUpdate", tmsInfo->headInfo.forceUpdate);
    TraceD("\r\n");
    
    TraceD("----------file----------\r\n");
    for (i = 0; i < tmsInfo->headInfo.num; i++)
    {
        if (i == 0)
        {
            memcpy(&tmsInfo->packFileInfo[i], data + offset, sizeof(PackFileInfo));

            TraceD("%15s:\t[%s]\r\n", tmsInfo->packFileInfo[i].name, tmsInfo->packFileInfo[i].version);

            if (!isLocalData)
            {
                tmsInfo->packFileInfo[i].update = false;
                if (libTmsIsFirmwareFile(tmsInfo->packFileInfo[i].name))
                {
                    if (fileOffset & 0xFFFu)
                    {
                        fileOffset = (fileOffset & 0xFFFFF000) + 0x1000;
                    }

                    tmsInfo->packFileInfo[i].startInApupdate = fileOffset;
                    fileOffset += tmsInfo->packFileInfo[i].size;
                    tmsInfo->packFileInfo[i].compeletedLen = 0;
                }
            }
        }

        if(i == 1)
        {   
            //TMS: اینجا
            offset += (sizeof(PackFileInfo) - 4);
            memcpy(&tmsInfo->packFileInfo[i], data + offset, sizeof(PackFileInfo));

            TraceD("%15s:\t[%s]\r\n", tmsInfo->packFileInfo[i].name, tmsInfo->packFileInfo[i].version);
            if (!isLocalData)
            {
                tmsInfo->packFileInfo[i].update = false;
                if (libTmsIsFirmwareFile(tmsInfo->packFileInfo[i].name))
                {
                    if (fileOffset & 0xFFFu)
                    {
                        fileOffset = (fileOffset & 0xFFFFF000) + 0x1000;
                    }

                    tmsInfo->packFileInfo[i].startInApupdate = fileOffset;
                    fileOffset += tmsInfo->packFileInfo[i].size;
                    tmsInfo->packFileInfo[i].compeletedLen = 0;
                }
            }
        }
    }
    TraceD("\r\n");
    return SDK_OK;
}

static s32 getDeviceCurrentFirmwareVersion(char *file, char *version, u32 bufsize)
{
    return platformGetFirmwareVersion(file, version, bufsize);
}

s32 libTmsIsFirmwareFile(char *fileName)
{
    return platformFirmwareFile(fileName);
}

u32 libTmsCalcTmsFileCrc(PackFileInfo *updateFileInfo)
{
    return platformCalcTmsFileCrc(updateFileInfo);
}

static s32 getFileVersion(CachedUpdateInfo *cachedInfos, u8 maxNum, char *file, char *version)
{
    s32 i = 0;

    for (i = 0; i < maxNum; i++)
    {
        if (strcmp(cachedInfos->fileInfo[i].filename, file) == 0)
        {
            strcpy(version, cachedInfos->fileInfo[i].version);
            break;
        }
    }
    return SDK_OK;
}

static s32 getConfigField(char *src, char *mainField, char *field, char *out, s32 outMax)
{
    char *p1 = NULL;
    char *p2 = NULL;
    char *p3 = NULL;
    char *p4 = NULL;
    u32 i = 0;
    u8 temp[512] = {0};

    p1 = strstr(src, mainField);
    if (p1 == NULL)
    {
        return -1;
    }

    if (field == NULL)
    {
        return 0;
    }

    p2 = strstr(p1, field);
    if (p2 == NULL)
    {
        return -1;
    }

    p3 = strstr(p2, "=");
    if (p3 == NULL)
    {
        return -1;
    }

    p3++;

    p4 = p3;
    for (i = 0; i < 100; i++)
    {
        if ((*p4 == '\n') || (*p4 == '\r') || (*p4 == '\t'))
        {
            break;
        }
        p4++;
    }

    if (i >= 100)
    {
        return -1;
    }

    i = (u32)(p4 - p3);
    if ((i > outMax) || (i == 0))
    {
        return -1;
    }

    memcpy(out, p3, i);
    memcpy(temp, p3, i);

    return 0;
}

/**
 * 和本地文件效验，看文件是否需要下载更新
 * @param tmsInfo
 * @return
 */
static s32 updateFileDownState(TmsInfo *tmsInfo)
{
    s32 i = 0;
    char version[FILE_VERSION_LEN] = {0};
    CachedUpdateInfo cachedInfos;

    memset(&cachedInfos, 0, sizeof(cachedInfos));
    cachedInfos.fileInfo = sdkSysGetMem(sizeof(FileInfo) * MAX_FILE_NUM);
    memset(cachedInfos.fileInfo, 0, sizeof(FileInfo) * MAX_FILE_NUM);
    libTmsReadCachedInfos(&cachedInfos, MAX_FILE_NUM);

    LOG_D("\r\n");
    for (i = 0; i < tmsInfo->headInfo.num; i++)
    {
        if(0 == strcmp(tmsInfo->packFileInfo[i].name, MODULE_CONFIG))
        {
            //if module file exists, always upgrade
            tmsInfo->packFileInfo[i].update = true;
            continue;
        }


        if (tmsInfo->packFileInfo[i].forceUpdate == '0')
        {
            memset(version, 0, sizeof(version));
            if (libTmsIsFirmwareFile(tmsInfo->packFileInfo[i].name))
            {
                getDeviceCurrentFirmwareVersion(tmsInfo->packFileInfo[i].name, version, sizeof(version));
            }
            else
            {
                getFileVersion(&cachedInfos, MAX_FILE_NUM, tmsInfo->packFileInfo[i].name, version);
            }

            LOG_D(" local:[%s]\r\n", version);
            LOG_D("server:[%s]\r\n", tmsInfo->packFileInfo[i].version);
            if (strcmp((char *)version, (char *)tmsInfo->packFileInfo[i].version) >= 0)
            {
                TraceD("not update [%s]\r\n", tmsInfo->packFileInfo[i].name);
                tmsInfo->packFileInfo[i].update = false;
            }
            else
            {
                TraceD("update [%s]\r\n", tmsInfo->packFileInfo[i].name);
                tmsInfo->packFileInfo[i].update = true;
            }

            if (!libTmsIsFirmwareFile(tmsInfo->packFileInfo[i].name) && (tmsInfo->packFileInfo[i].update == false))
            {
                if (sdkFileGetSize(tmsInfo->packFileInfo[i].name) != tmsInfo->packFileInfo[i].size)
                {
                    tmsInfo->packFileInfo[i].update = true;
                }
            }
        }
        else
        {
            TraceD("forceUpdate [%s]\r\n", tmsInfo->packFileInfo[i].name);
            tmsInfo->packFileInfo[i].update = true;
        }
        LOG_D("\r\n");
    }

    sdkSysFreeMem(cachedInfos.fileInfo);

    return SDK_OK;
}

s32 libTmsWriteTmsFileHeaderInfo(TmsInfo *tmsInfo)
{
    u8 *data = NULL;
    data = sdkSysGetMem(APUPDATE_HEADINFO_SIZE);
    memset(data, 0, APUPDATE_HEADINFO_SIZE);

    tmsInfoToData(data, tmsInfo);

    libTmsInsertDeviceFirmware(data, APUPDATE_HEADINFO_SIZE, 0);
    sdkSysFreeMem(data);
    return SDK_OK;
}

s32 libTmsApplyForceUpdateFlag(s32 forceUpdate)
{

        //libPropertiesSet(PROP_HAS_VERSION_FORCE_UPDATE, forceUpdate);
        //libPropertiesApply();
    
}

s32 libTmsUpdateCachedInfos(CachedUpdateInfo *cachedInfos, u8 maxNum, TmsVersion *tmsVerInfo)
{
    s32 i = 0;

    memcpy(cachedInfos->planId, tmsVerInfo->planId, sizeof(cachedInfos->planId));
    memcpy(cachedInfos->requestTime, tmsVerInfo->requestTime, sizeof(cachedInfos->requestTime));
    memcpy(cachedInfos->orgVersion, tmsVerInfo->curVersion, sizeof(cachedInfos->orgVersion));
    memcpy(cachedInfos->newVersion, tmsVerInfo->newVersion, sizeof(cachedInfos->newVersion));

    for (i = 0; i < maxNum; i++)
    {
        if (!tmsVerInfo->tmsInfo.packFileInfo[i].update == 1)
        {
            continue;
        }
        memset(cachedInfos->fileInfo[i].filename, 0, sizeof(cachedInfos->fileInfo[i].filename));
        memset(cachedInfos->fileInfo[i].version, 0, sizeof(cachedInfos->fileInfo[i].version));

        snprintf(cachedInfos->fileInfo[i].filename, sizeof(cachedInfos->fileInfo[i].filename), "%s", tmsVerInfo->tmsInfo.packFileInfo[i].name);
        snprintf(cachedInfos->fileInfo[i].version, sizeof(cachedInfos->fileInfo[i].version), "%s", tmsVerInfo->tmsInfo.packFileInfo[i].version);

        LOG_D("File%02d %s %s\r\n", i, tmsVerInfo->tmsInfo.packFileInfo[i].name, tmsVerInfo->tmsInfo.packFileInfo[i].version);
    }
    return SDK_OK;
}

s32 libTmsReadCachedInfos(CachedUpdateInfo *cacheInfos, u8 maxNum)
{
    char *record = NULL;
    s32 ret = 0;
    s32 i = 0;
    u32 ulen = 0;
    char mainFid[64] = {0};

    ulen = sdkFileGetSize(CACHED_INFOS);
    if (ulen <= 0)
    {
        return SDK_ERR;
    }

    record = sdkSysGetMem(ulen);
    memset(record, 0x00, ulen);

    cacheInfos->num = 0;
    sdkFileRead(CACHED_INFOS, (u8 *)record, 0, &ulen);
    if (ulen <= 0)
    {
        sdkSysFreeMem(record);
        return 0;
    }

    getConfigField(record, "[HEAD]", "planId", cacheInfos->planId, sizeof(cacheInfos->planId));
    getConfigField(record, "[HEAD]", "requestTime", cacheInfos->requestTime, sizeof(cacheInfos->requestTime));
    getConfigField(record, "[HEAD]", "orgVersion", cacheInfos->orgVersion, sizeof(cacheInfos->orgVersion));
    getConfigField(record, "[HEAD]", "newVersion", cacheInfos->newVersion, sizeof(cacheInfos->newVersion));
    for (i = 0; i < maxNum; i++)
    {
        memset(mainFid, 0, sizeof(mainFid));
        sprintf(mainFid, "[FILE%02d]", i);

        // 判断主域是否存在
        ret = getConfigField(record, mainFid, 0, 0, 0);
        if (ret < 0)
        {
            break;
        }
        getConfigField(record, mainFid, "filename", cacheInfos->fileInfo[i].filename, sizeof(cacheInfos->fileInfo[i].filename));
        getConfigField(record, mainFid, "version", cacheInfos->fileInfo[i].version, sizeof(cacheInfos->fileInfo[i].version));
    }

    cacheInfos->num = (u8)i;

    sdkSysFreeMem(record);
    return cacheInfos->num;
}

s32 libTmsHasEnoughFileSpace(TmsInfo *tmsInfo)
{
    return platformCheckFreeSpace(tmsInfo);
}

s32 libTmsWriteCachedInfos(CachedUpdateInfo *cachedInfos, u8 maxNum)
{
    char *record;
    s32 i = 0;

    record = sdkSysGetMem(VERSION_FILE_SIZE);
    if (record == NULL)
    {
        return SDK_ERR;
    }

    memset(record, 0, VERSION_FILE_SIZE);
    snprintf(record, VERSION_FILE_SIZE, "[HEAD]\nplanId=%s\nrequestTime=%s\norgVersion=%s\nnewVersion=%s\r\n",
             cachedInfos->planId,
             cachedInfos->requestTime,
             cachedInfos->orgVersion,
             cachedInfos->newVersion);

    for (i = 0; i < maxNum; i++)
    {
        LOG_D("cachedInfos->fileInfo[%d].filename:%s\r\n", i, cachedInfos->fileInfo[i].filename);
        if (strlen(cachedInfos->fileInfo[i].filename))
        {
            snprintf(record + strlen(record), VERSION_FILE_SIZE - strlen(record), "[FILE%02d]\nfilename=%s\nversion=%s\n",
                     i, cachedInfos->fileInfo[i].filename, cachedInfos->fileInfo[i].version);
        }
    }

    TraceD("save \n%s\n to %s\n len = %d\n", record, CACHED_INFOS, strlen(record));
    // if(!sdkFileIsExist(CACHED_INFOS))
    // {
    //     // system("mkdir -p /userdata/tms");
    // }
    sdkFileWrite(CACHED_INFOS, (u8 *)record, VERSION_FILE_SIZE);
    sdkSysFreeMem(record);

    return SDK_OK;
}

s32 libTmsWriteHeaderInfo(TmsInfo *tmsInfo)
{
    return platformWriteApupdateHeader(tmsInfo);
}

s32 libTmsVerifyFirmwareFile(TmsInfo *tmsInfo)
{
    return platformVerifyFirmwareFile(tmsInfo);
}

s32 libTmsUpdateApupdateHeader(TmsVersion *tv, u8 *onlineHeadInfoData)
{
    s32 ret;
    u8 *headInfo = NULL;
    TmsInfo *tmsInfo = &tv->tmsInfo;
    PackFileInfo *updateFileInfo;
    bool matchHeaderInfo = false;

    headInfo = sdkSysGetMem(APUPDATE_HEADINFO_SIZE);
    if (headInfo == NULL)
    {
        return SDK_ERR;
    }


    libTmsClearCache();

    memset(headInfo, 0, APUPDATE_HEADINFO_SIZE);

    readDeviceFirmware(headInfo, APUPDATE_HEADINFO_SIZE, 0);
    

    ret = dataToTmsInfo(tmsInfo, headInfo, true);
    if (ret == SDK_OK)
    {
        matchHeaderInfo = memcmp(headInfo + 4, onlineHeadInfoData + 4, 1 + 25) == 0 ? true : false;
    }

    //如头信息匹配说明当前缓存文件和服务器上是同一版本,可续传
    //否则要更新本地头信息，重新下载
    if (!matchHeaderInfo)
    {
        TraceTxt("Here in !matchHeaderInfo");
        libTmsClearCache();
        updateFileInfo = tmsInfo->packFileInfo;
        memset(updateFileInfo, 0, (sizeof(PackFileInfo) * MAX_FILE_NUM));
        memset(tmsInfo, 0, sizeof(TmsInfo));
        tmsInfo->packFileInfo = updateFileInfo;
        ret = dataToTmsInfo(tmsInfo, onlineHeadInfoData, false);
        if (ret == SDK_OK)
        {
            // if (!isCheckAppIdAndMachineType(tmsInfo->headInfo.appID))
            // {
            //     ret = ERR_TMS_MACHINE;
            //     goto exit;
            // }
            tmsInfoToData(onlineHeadInfoData, tmsInfo);
            libTmsInsertDeviceFirmware(onlineHeadInfoData, APUPDATE_HEADINFO_SIZE, 0);
        }
        else
        {
            TraceE("web data to tms list msg err ret = %d \r\n", ret);
            ret = ERR_TMS_FILEMSG;
            goto exit;
        }
    }
    ret = SDK_OK;
    updateFileDownState(tmsInfo);

exit:

    if (headInfo != NULL)
        sdkSysFreeMem(headInfo);

    return ret;
}

s32 libTmsInsertDeviceFirmware(u8 *buf, u32 len, u32 start)
{
    return sdkFileInsert(APUPDATE, buf, start, len);
}

s32 libTmsUpdateSuccessful()
{
    CachedUpdateInfo cachedInfos = {0};
    FileInfo fileInfos[MAX_FILE_NUM] = {0};
    char currentVer[256] = {0};
    int cnt = 0;

    cachedInfos.fileInfo = fileInfos;
    libTmsReadCachedInfos(&cachedInfos, MAX_FILE_NUM);

    LOG_D("fileInfos[i].version <-> currentVer\r\n");
    for (size_t i = 0; i < MAX_FILE_NUM; i++)
    {
        if (strlen(fileInfos[i].filename))
        {
            memset(currentVer, 0, sizeof(currentVer));
            getDeviceCurrentFirmwareVersion(fileInfos[i].filename, currentVer, sizeof(currentVer));
            LOG_D("%s <-> %s \r\n", fileInfos[i].version, currentVer);
            if (0 == strcmp(fileInfos[i].version, currentVer))
            {
                cnt++;
            }
        }
    }

    return (cnt == cachedInfos.num);
}

void libTmsCurVersion(char *s, u32 bufSize)
{
    u32 len = bufSize;

    int ret = sdkFileRead(TMS_VERSION_CACHE, s, 0, &len);
    if (strlen(s) == 0 || ret == SDK_FILE_ERROR)
    {
        snprintf(s, bufSize, "%s", TMS_VERSION);
    }
}

void getMachineID(char *id, u32 len)
{
    s32 machineid = ddi_misc_ioctl(MISC_IOCTL_GETTMSMACHINETYPEID, 0, 0);
    snprintf(id, len, "%04x", machineid);
}

void libTmsClearCache(void)
{
    sdkFileDel(APUPDATE);

    platformDelTmsCaches();
}