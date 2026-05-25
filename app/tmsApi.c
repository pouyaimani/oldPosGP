#include "libUi.h"
#include "tmsApi.h"
#include "LibTms.h"
#include "LibTransmit.h"
#include "upgrade.h"
#include "tms.h"
#include "posplatform.h"


tmsData tmsdata;


const char* const SERVER_IP = "sabztms.ir";
const char* const SERVER_PORT = "18094";

#define HTTP_SEND_BUFFER_SIZE 1024
#define HTTP_RECV_BUFFER_SIZE  4096

#define ERR_MSG_JSON_CREATE "Create JSON failed"
#define ERR_MSG_JSON_STRINGIFY "JSON stringify failed"
#define ERR_MSG_HTTP_BUILD "HTTP build failed"
#define ERR_MSG_HTTP_REQUEST "HTTP request failed"
#define ERR_MSG_JSON_PARSE "JSON parse failed"

typedef struct {
    TransmitAddress address;
    HttpRequestAttr attr;
    TransmitHttpData data;
    char sendBuffer[HTTP_SEND_BUFFER_SIZE];
    char recvBuffer[HTTP_RECV_BUFFER_SIZE];
} HttpContext;

static HttpContext gHttpContext;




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

u32 Crc32(u32 crc, u8 *szSrc, u32 dwSrcLen)
{
    u32 len = dwSrcLen;
    u8 *buf = szSrc;

    while (len--)
    {
        crc = (crc >> 8) ^ CRC32TAB[(crc & 0xFF) ^ *buf++];
    }
    return crc;
}

static u32 fileCrc32(FileInfo *updateFileInfo, char *filePath)
{
    s32 ret = 0, len = 0;
    u32 readLen = 0, fileSize = 0, offset = 0;
    u8 *temp = NULL;
    u32 crc = 0xffffffff;

    temp = sdkSysGetMem(APUPDATE_HEADER_LEN);
    if (temp == NULL)
    {
        return 0;
    }

    memset(temp, 0x00, APUPDATE_HEADER_LEN);

    //fileSize = updateFileInfo->size;

    while (1)
    {
        memset(temp, 0, APUPDATE_HEADER_LEN);
        if (fileSize >= APUPDATE_HEADER_LEN)
        {
            readLen = APUPDATE_HEADER_LEN;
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
            //sdkFileRead(APUPDATE_FILE_PATH, temp, updateFileInfo->startInApupdate + len, &readLen);
        }
        len += readLen;
        fileSize -= readLen;

        crc = Crc32(crc, temp, readLen);
        if (fileSize <= 0)
        {
            break;
        }
    }

    sdkSysFreeMem(temp);
    return crc;
}

void setSwitchFlag(void) {
    const char* switchPath = "/mtd0/switch.flg";
    
    LOG_D("Setting switch flag at %s", switchPath);
    
    // حذف فایل قبلی اگر وجود دارد
    if (sdkFileIsExist(switchPath)) {
        sdkFileDel(switchPath);
    }
    
    // ایجاد فایل جدید
    if (sdkFileCreate(switchPath, 1, 0) == SDK_FILE_OK) {
        char flag = '1';
        sdkFileWrite(switchPath, &flag, 1);
        LOG_D("Switch flag set successfully");
    } else {
        LOG_E("Failed to create switch flag file, trying alternative method");
        system("echo 1 > /mtd0/switch.flg");
    }
    
    // همگام‌سازی
    system("sync");
}

static void initHttpContext() {
    memset(&gHttpContext, 0, sizeof(HttpContext));
    strcpy(gHttpContext.address.mIP, SERVER_IP);
    strcpy(gHttpContext.address.mPort, SERVER_PORT);
    
    gHttpContext.attr.mTransmitAttr.mKeepLink = false;
    gHttpContext.attr.mTransmitAttr.mSocketType = SOCKET_TYPE_TCP;
    gHttpContext.attr.mTransmitAttr.mHideTransmitView = true;
    gHttpContext.attr.mTransmitAttr.mEnableCancelWhenRecvData = true;
    
    gHttpContext.attr.mHeadKey[0] = "HTTP";
    gHttpContext.attr.mHeadVal[0] = SERVER_IP;
    
    gHttpContext.data.mSendData = (u8*)gHttpContext.sendBuffer;
    gHttpContext.data.mSendDataMaxLen = HTTP_SEND_BUFFER_SIZE;
    gHttpContext.data.mRevData = (u8*)gHttpContext.recvBuffer;
    gHttpContext.data.mRevDataMaxLen = HTTP_RECV_BUFFER_SIZE;
}

static s32 translateToTmsResult(s32 ret)
{
    switch (ret)
    {
    case 0:
    case SDK_OK:
        return SDK_OK;

    case SDK_ESC:
        return ERR_TMS_ESC;

    case ERR_TMS_NOUPDATE:

        return ERR_TMS_NOUPDATE;

    default:

        return ERR_TMS_ERR;
    }
}

s32 downloadTmsData(char *url, s32 start, s32 length, u8 *data, u32 *datalen)
{
    s32 ret = SDK_OK;
    TransmitAddress address = {0};
    HttpRequestAttr attr = {0};
    TransmitHttpData transmitHttpData = {0};
    char path[512] = {0};
    u8 https;
    libParseUrl(url, &https, address.mIP, address.mPort, path);

    //Trendit's server always support HTTP port
    if(strcmp(address.mPort, "443") == 0)
    {
        memset(address.mPort, 0, sizeof(address.mPort));
        strcpy(address.mPort, "80");
    }
    libTransmitHttpBuildRequestAttr(&attr, path, HTTP_METHOD_GET, HTTP_CONTENT_TEXT, HTTP_AGENT_DOWNLOAD);

    //keep alive to downloading
    attr.mTransmitAttr.mKeepLink = true;
    attr.mTransmitAttr.mHideTransmitView = true;
    attr.mTransmitAttr.mEnableCancelWhenRecvData = true;

    transmitHttpData.mSendDataMaxLen = MAX_NET_BUF;
    transmitHttpData.mSendData = sdkGetMem(MAX_NET_BUF);
    memset(transmitHttpData.mSendData, 0x00, MAX_NET_BUF);
    transmitHttpData.mRevData = data;
    transmitHttpData.mRevDataLen = *datalen;
    transmitHttpData.mRevDataMaxLen = *datalen;

    transmitHttpData.mSendDataLen = sprintf((char *) transmitHttpData.mSendData, "Range: bytes=%d-%d", start, start + length - 1);

    ret = libHttpTransmit(&address, &attr, &transmitHttpData, NULL);
    if (ret == SDK_OK)
    {
        *datalen = transmitHttpData.mRevDataLen;
    }

    sdkFreeMem(transmitHttpData.mSendData);
    libTransmitHttpFreeRequestAttr(&attr);
    

    return translateToTmsResult(ret);
}

s32 prepareUpdateFile(UpgradeInfo *upgradeInfo, const char *fileName) {
    // ساختار فایل تنظیمات
    char configData[APUPDATE_HEADER_LEN] = {0};
    char namelist[256] = {0};
    char adrlist[256] = {0};
    char lenlist[256] = {0};
    char crclist[256] = {0};
    u32 crc = 0xFFFFFFFF; // مقدار فرضی
    
    // بررسی اندازه فایل
    u32 fileSize = sdkFileGetSize("/mtd2/apupdate");
    if (fileSize <= APUPDATE_HEADER_LEN) {
        LOG_E("APUPDATE file too small or doesn't exist: %u bytes", fileSize);
        return SDK_ERR;
    }
    
    // ایجاد اطلاعات پیکربندی
    strcpy(namelist, "[namelist]\r\nfile0=apapp.bin\r\n");
    sprintf(adrlist, "[adrlist]\r\nadr0=0x%08X\r\n", APUPDATE_HEADER_LEN);
    sprintf(lenlist, "[lenlist]\r\nlen0=%u\r\n", fileSize - APUPDATE_HEADER_LEN);
    sprintf(crclist, "[crclist]\r\ncrc0=0x%08X\r\n", crc ^ 0xFFFFFFFF);
    
    // ترکیب همه اطلاعات
    strcat(configData, namelist);
    strcat(configData, adrlist);
    strcat(configData, lenlist);
    strcat(configData, crclist);
    
    // نوشتن هدر به فایل
    s32 ret = sdkFileInsert("/mtd2/apupdate", configData, 0, APUPDATE_HEADER_LEN);
    if (ret != SDK_FILE_OK) {
        LOG_E("Failed to write config header");
        return SDK_ERR;
    }
    
    LOG_D("Update file header prepared successfully");
    return SDK_OK;
}

bool verifyDownloadedFile(const char *fileName, const char *expectedHash) {
    s32 ret = SDK_OK;
    u32 fileSize = 0;
    u8 *buffer = NULL;
    u32 crc = 0xffffffff;
    size_t bufferSize = 4096; // Buffer size for reading
    
    // Check parameters
    if (!fileName || !expectedHash) {
        return false;
    }
    
    // Get file size
    fileSize = sdkFileGetSize(fileName);
    if (fileSize <= 0) {
        return false;
    }
    
    // Allocate buffer
    buffer = sdkSysGetMem(bufferSize);
    if (!buffer) {
        return false;
    }
    
    // Calculate CRC
    u32 remaining = fileSize;
    u32 offset = 0;
    
    // Simple CRC calculation without libCrc32
    while (remaining > 0) {
        u32 toRead = (remaining < bufferSize) ? remaining : bufferSize;
        u32 bytesRead = toRead;
        
        memset(buffer, 0, bufferSize);
        ret = sdkFileRead(fileName, buffer, offset, &bytesRead);
        
        if (ret != SDK_FILE_OK || bytesRead != toRead) {
            sdkSysFreeMem(buffer);
            return false;
        }
        
        // Simple CRC algorithm (this is a very basic implementation)
        for (u32 i = 0; i < bytesRead; i++) {
            crc = ((crc << 5) + crc) + buffer[i];
        }
        
        offset += bytesRead;
        remaining -= bytesRead;
    }
    
    sdkSysFreeMem(buffer);
    
    // Compare hashes (simplified)
    char calculatedHash[16] = {0};
    sprintf(calculatedHash, "%08X", crc);
    
    return (strcasecmp(calculatedHash, expectedHash) == 0);
}

s32 libParseUrl(char *url, u8 *https, char *domain, char *port, char *path)
{
    char *p1, *p2;
    char *str;

    str = (char *)sdkSysGetMem(1024);
    if (!str) return SDK_ERR;
    memset(str, 0, 1024);

    if (strncmp(url, "http://", 7) == 0) {
        p1 = &url[7];
        *https = 0;
    } else if (strncmp(url, "https://", 8) == 0) {
        p1 = &url[8];
        *https = 1;
    } else {
        p1 = &url[0];
        *https = 0;
    }

    if ((p2 = strstr(p1, "/")) == NULL) {
        sprintf(str, "%s", p1);
        if (path != NULL)
            snprintf(path, 512, "/");
    } else {
        strncpy(str, p1, p2 - p1);
        if (path != NULL)
            snprintf(path, 512, "%s", p2);
    }

    if ((p1 = strstr(str, ":")) != NULL) {
        *p1 = 0;
        if (domain != NULL)
            snprintf(domain, 256, "%s", str);
        if (port != NULL)
            snprintf(port, 5, "%s", p1 + 1);
    } else {
        if (domain != NULL)
            snprintf(domain, 256, "%s", str);

        if (*https == 0) {
            if (port != NULL)
                snprintf(port, 5, "80");
        } else {
            if (port != NULL)
                snprintf(port, 5, "443");
        }
    }

    sdkSysFreeMem(str);
    return SDK_OK;
}

 s32 downloadUpgradeFile(UpgradeInfo *upgradeInfo, const char *destinationPath) {
    s32 ret = SDK_OK;
    u32 doneLen = 0;
    s32 fileSize = 0;
    s32 downSize = 0;
    u32 readBufLen = 0;
    u8 *readBuf = NULL;
    
    // پاک کردن فایل APUPDATE قبلی برای اطمینان از عدم تداخل
    sdkFileDel("/mtd2/apupdate");
    
    // ایجاد فایل جدید با اندازه کافی
    fileSize = upgradeInfo->fileSize;
    if (fileSize <= 0) {
        LOG_E("Invalid file size: %d", fileSize);
        return SDK_ERR;
    }
    
    // ایجاد فایل با اندازه سربرگ + اندازه فایل آپدیت
    ret = sdkFileCreate("/mtd2/apupdate", APUPDATE_HEADER_LEN + fileSize, 0);
    if (ret != SDK_FILE_OK) {
        LOG_E("Failed to create APUPDATE file");
        return SDK_ERR;
    }
    
    // تخصیص بافر برای دانلود
    readBuf = (u8 *)sdkSysGetMem(READ_BAG_BUF_MAX);
    if(readBuf == NULL) {
        return SDK_ERR;
    }
    
    // نوشتن هدر خالی در ابتدای فایل
    memset(readBuf, 0, READ_BAG_BUF_MAX);
    ret = sdkFileWrite("/mtd2/apupdate", readBuf, APUPDATE_HEADER_LEN);
    if (ret != SDK_FILE_OK) {
        LOG_E("Failed to write header placeholder");
        sdkSysFreeMem(readBuf);
        return SDK_ERR;
    }
    
    LOG_D("Downloading firmware file size: %d bytes", fileSize);

    TmsVersion tv = {0};

    memcpy(tv.curVersion, upgradeInfo->version, sizeof(upgradeInfo->version));
    memcpy(tv.url, upgradeInfo->url, sizeof(upgradeInfo->url));
    strcpy(tv.forceUpdate, '0');
    memcpy(tv.isHasNewVer, 1, sizeof(tv.isHasNewVer));

    ret = downloadVersionHeader(&tv);
    // // دانلود و نوشتن مستقیم در فایل
    // while (doneLen < fileSize) {
    //     memset(readBuf, 0, READ_BAG_BUF_MAX);
    //     readBufLen = READ_BAG_BUF_MAX;
        
    //     // محاسبه اندازه چانک
    //     if (fileSize - doneLen > 2048) {
    //         downSize = 2048;
    //     } else {
    //         downSize = fileSize - doneLen;
    //     }
        
    //     // دانلود چانک
    //     ret = downloadTmsData(upgradeInfo->url, doneLen, downSize, readBuf, &readBufLen);
    //     if (ret != SDK_OK || readBufLen == 0) {
    //         LOG_E("Download failed: error %d at offset %d", ret, doneLen);
    //         sdkSysFreeMem(readBuf);
    //         return ret;
    //     }
        
    //     // نوشتن مستقیم در فایل APUPDATE با آفست مناسب
    //     ret = sdkFileWrite("/mtd2/apupdate", readBuf, APUPDATE_HEADER_LEN + doneLen);
    //     if (ret != SDK_FILE_OK) {
    //         LOG_E("Failed to write data chunk to APUPDATE file");
    //         sdkSysFreeMem(readBuf);
    //         return SDK_ERR;
    //     }
        
    //     doneLen += readBufLen;
    //     LOG_D("Download progress: %u/%d bytes (%d%%)", doneLen, fileSize, (doneLen * 100) / fileSize);
        
    //     // نمایش پیشرفت
    //     char resStr[256] = {0};
    //     sprintf(resStr, "Download progress: %u/%d bytes (%d%%)", doneLen, fileSize, (doneLen * 100) / fileSize);
    //     createPageGeneric(BACKEMPTY, -1, -1, -1, "TMS", resStr, "", MESSAGE_TIMEOUT, NULL);
        
    //     if (KEY_VALUE_ESC == kbGetKey()) {
    //         LOG_D("Download cancelled by user");
    //         sdkSysFreeMem(readBuf);
    //         return SDK_ESC;
    //     }
        
    //     sdkSysSleep(10);
    // }
    
    // sdkSysFreeMem(readBuf);
    
    // // فلش کردن بافرها
    // system("sync");
    // sdkSysSleep(500);
    
    // LOG_D("Download completed successfully: %u bytes", doneLen);
    // return SDK_OK;
}
 
s32 installUpdate(UpgradeInfo *upgradeInfo) 
{
    s32 ret = SDK_OK;
    
    // 1. ذخیره نسخه جدید
    if (sdkFileIsExist(APUPDATE_FILE_PATH)) {
        sdkFileDel(APUPDATE_FILE_PATH);
    }
    
    ret = sdkFileWrite(APUPDATE_FILE_PATH, upgradeInfo->version, strlen(upgradeInfo->version));
    if (ret == SDK_FILE_OK) {
        LOG_D("Version saved: %s to %s", upgradeInfo->version, APUPDATE_FILE_PATH);
    } else {
        LOG_E("Failed to save version, error: %d", ret);
    }
    
    // 2. اطمینان از وجود فایل APUPDATE در مسیر درست
    u32 apSize = sdkFileGetSize("/mtd2/apupdate");
    if (apSize <= 0) {
        LOG_E("APUPDATE file does not exist or is empty at /mtd2/apupdate");
        // اگر فایل موجود نیست، شاید بخواهیم خطا برگردانیم
        // اما به هر حال ادامه می‌دهیم
    } else {
        LOG_D("APUPDATE file found with size: %u bytes", apSize);
    }
    
    // 3. تنظیم فلگ راه‌اندازی مجدد
    setSwitchFlag();
    
    // 4. سینک کردن فایل‌ها و منتظر ماندن برای ذخیره کامل
    system("sync");
    sdkSysSleep(3000);
    
    // 5. راه‌اندازی مجدد سیستم
    LOG_D("Rebooting to apply updates...");
    sdkSysDeviceReboot();
    
    // اگر به اینجا رسیدیم، روش دیگری برای راه‌اندازی مجدد امتحان می‌کنیم
    sdkSysSleep(500);
    system("reboot");
    
    return SDK_OK;
}

/*
 s32 dataToTmsInfo(ApupdateHeader *tmsInfo, u8 *data)
{
    s32 i = 0;
    u32 fileOffset = APUPDATE_HEADER_LEN;
    u32 crc = 0xffffffff;
    u32 offset = 0;

    crc = Crc32(crc, data + sizeof(crc), APUPDATE_HEADER_LEN - sizeof(crc));
    if (memcmp(&crc, data, sizeof(crc)) != 0)
    {
        LOG_D("head crc error\r\n");
        return SDK_ERR;
    }

    memcpy(&tmsInfo->headInfo, data, sizeof(HeadInfo));
    offset += sizeof(HeadInfo);

    LOG_D("\r\n");
    LOG_D("----------header----------\r\n");
    LOG_D("%15s:\t[%d] \r\n", "file num", tmsInfo->headInfo.num);
    LOG_D("%15s:\t[%s] \r\n", "pack time", tmsInfo->headInfo.timeStamp);
    LOG_D("%15s:\t[%s] \r\n", "customer", tmsInfo->headInfo.customer);
    LOG_D("%15s:\t[%s] \r\n", "appid", tmsInfo->headInfo.appID);
    LOG_D("%15s:\t[%s] \r\n", "version", tmsInfo->headInfo.tmsVersion);
    LOG_D("%15s:\t[%c] \r\n", "forceUpdate", tmsInfo->headInfo.forceUpdate);
    LOG_D("\r\n");
    
    LOG_D("----------file----------\r\n");
    for (i = 0; i < tmsInfo->headInfo.num; i++)
    {
        memcpy(&tmsInfo->packFileInfo[i], data + offset, sizeof(FileInfo));
        offset += sizeof(FileInfo);

        tmsInfo->packFileInfo[i].startInApupdate = fileOffset;
        fileOffset += tmsInfo->packFileInfo[i].size;

        crc = fileCrc32(&tmsInfo->packFileInfo[i], NULL);
        if(tmsInfo->packFileInfo[i].checkValue == crc)
        {
            tmsInfo->packFileInfo[i].update = 1;
            LOG_D("%15s:\t[%s] update\t\r\n", tmsInfo->packFileInfo[i].name, tmsInfo->packFileInfo[i].version);
        }
        else
        {
            LOG_D("%15s:\t[%s] crc error %x %x\r\n", tmsInfo->packFileInfo[i].name, tmsInfo->packFileInfo[i].version, tmsInfo->packFileInfo[i].checkValue, crc);
        }
    }
    LOG_D("\r\n");
    return 0;
}
    */ 

/*
 s32 rewriteApupdateHeader(ApupdateHeader *tmsInfo)
{
    s32 i = 0;
    s32 cnt = 0;
    char *buf = NULL;
    char *namelist = NULL;
    char *adrlist = NULL;
    char *lenlist = NULL;
    char *crclist = NULL;
    s32 ret = -1;

    buf = sdkSysGetMem(APUPDATE_HEADER_LEN);
    namelist = sdkSysGetMem(1024);
    adrlist = sdkSysGetMem(1024);
    lenlist = sdkSysGetMem(1024);
    crclist = sdkSysGetMem(1024);

    memset(buf, 0, APUPDATE_HEADER_LEN);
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
        if(tmsInfo->packFileInfo[i].update == 1)
        {
            sprintf(namelist + strlen(namelist), "file%d=%s\r\n", cnt, tmsInfo->packFileInfo[i].name);
            sprintf(adrlist + strlen(adrlist), "adr%d=0x%08X\r\n", cnt, tmsInfo->packFileInfo[i].startInApupdate);
            sprintf(lenlist + strlen(lenlist), "len%d=%d\r\n", cnt, tmsInfo->packFileInfo[i].size);
            sprintf(crclist + strlen(crclist), "crc%d=0x%08X\r\n", cnt, tmsInfo->packFileInfo[i].checkValue ^ 0xffffffff);
            cnt++;
        }
    }

    strcat(buf, namelist);
    strcat(buf, adrlist);
    strcat(buf, lenlist);
    strcat(buf, crclist);

    if(cnt > 0)
    {
        sdkFileWrite(APUPDATE_FILE_PATH, (u8 *) buf, APUPDATE_HEADER_LEN);
        ret = sdkSysSetUpdateFlag();
        LOG_D("sdkSysSetUpdateFlag:%d\r\n", ret);
    }

    sdkSysFreeMem(namelist);
    sdkSysFreeMem(adrlist);
    sdkSysFreeMem(lenlist);
    sdkSysFreeMem(crclist);
    sdkSysFreeMem(buf);

    return ret;
}
    */

/*
int install_updates(void)
{
    u32 readLen = 0;
    s32 ret = 0;
    ApupdateHeader tmsinfo = {0};

    char *header = sdkSysGetMem(APUPDATE_HEADER_LEN);
    if(header == NULL)
    {
        return -1;
    }

    tmsinfo.packFileInfo = sdkSysGetMem(sizeof(FileInfo) * 15);
    if(tmsinfo.packFileInfo == NULL)
    {
        sdkSysFreeMem(header);
        return -1;
    }
    memset(tmsinfo.packFileInfo, 0, sizeof(FileInfo) * 15);

    readLen = APUPDATE_HEADER_LEN;
    memset(header, 0, APUPDATE_HEADER_LEN);
    ret = sdkFileRead(APUPDATE_FILE_PATH, header, 0, &readLen);
    if(ret != SDK_FILE_OK)
    {
        LOG_E("read apupdate header failed\r\n");
        goto out;
    }

    ret = dataToTmsInfo(&tmsinfo, header);
    if(ret != 0)
    {
        goto out;
    }

    ret = rewriteApupdateHeader(&tmsinfo);

    out:
    sdkSysFreeMem(header);
    return ret;
}
    */
 

s32 downloadAndInstallUpgrade(const char *deviceSn, const char *brandCode, const char *currentVersion, int packResourceType,bool showMessage) {
    
    UpgradeInfo upgradeInfo;
    s32 ret;
    char fileName[64] = "apapp.bin";
    TmsVersion tv = {0};
    APPListInfo appInfo;
    memset(&tv, 0x00, sizeof(TmsVersion));
    //memset(&tv.tmsInfo, 0x00, sizeof(tv.tmsInfo));
    memset(&appInfo, 0x00, sizeof(APPListInfo));
    //tv.tmsInfo.packFileInfo->size = 0;
    
    memset(&upgradeInfo, 0, sizeof(UpgradeInfo));
    createPageGeneric(BACKEMPTY, -1, 999, -1, "", "", "", 0, NULL);
    ret = checkDeviceUpgrade(deviceSn, brandCode, currentVersion, packResourceType, &upgradeInfo);
    if (ret != SDK_OK) {
        return ret;
    }

    libTmsClearCache();

/*     strcpy(tv.url, upgradeInfo.url);
    strcpy(tv.newVersion, upgradeInfo.version);
    strcpy(tv.curVersion, currentVersion);
    strcpy(tv.forceUpdate, "false");
    TraceTxt("upgradeInfo.fileSize : %d", upgradeInfo.fileSize);
    u32 tempSize = upgradeInfo.fileSize;
    TraceTxt("Temp variable value: %u", tempSize);
    tv.isHasNewVer = 1;
    tv.tmsInfo.packFileInfo->size = tempSize;
    TraceTxt("tv.tmsInfo.packFileInfo->size : %d", tv.tmsInfo.packFileInfo->size); */

    strcpy(appInfo.hash, upgradeInfo.hash);
    strcpy(appInfo.url, upgradeInfo.url);
    strcpy(appInfo.dsc, upgradeInfo.version);
    appInfo.size= upgradeInfo.fileSize;
   
    TraceTxt("appInfo.size is : %d", appInfo.size);
    if (!upgradeInfo.isHasNewVersion) {
        if (showMessage == true)
            createPageGeneric(BACKEMPTY, 900, 896, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
        return ERR_TMS_NOUPDATE;
    }
    ret = tmsInstall(1, &appInfo,showMessage);

     if(ret != SDK_OK)
    {
        if (showMessage == true)
            createPageGeneric(BACKEMPTY, 900, 896, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
       
        
        return ret;
    }
    
    if (!upgradeInfo.isHasNewVersion) {
        return ERR_TMS_NOUPDATE;
    }
    
    if (kbGetKey() == KEY_VALUE_ESC) {
        return ERR_TMS_ESC;
    }
    
    // دانلود فایل آپدیت
    //TMS: 4. نصب فایلهای دانلود شده
    ret = downloadUpgradeFile(&upgradeInfo, fileName);
    if (ret != SDK_OK) {
        return ret;
    }
    
    // آماده‌سازی فایل برای نصب
    ret = prepareUpdateFile(&upgradeInfo, fileName);
    if (ret != SDK_OK) {
        return ret;
    }
    
    // تنظیم فلگ آپدیت
    setSwitchFlag();
    
    // همگام‌سازی
    system("sync");
    sdkSysSleep(2000);
    
    // راه‌اندازی مجدد
    sdkSysDeviceReboot();
    
    // روش جایگزین راه‌اندازی مجدد
    sdkSysSleep(500);
    system("reboot");
    
    return SDK_OK;
}

static s32 sendHttpRequest(const char* endpoint, const char* method, const char* jsonString) {
    s32 ret;
    
    ret = libTransmitHttpBuildRequestAttr(&gHttpContext.attr, endpoint, method,
                                         HTTP_CONTENT_JSON, HTTP_AGENT_DEFAULT);
    if (ret != SDK_OK) {
        TraceTxt(ERR_MSG_HTTP_BUILD "\r\n");
        return ret;
    }

    if (jsonString) {
        size_t jsonLen = strlen(jsonString);
        if (jsonLen >= HTTP_SEND_BUFFER_SIZE) {
            return !SDK_OK;
        }
        memcpy(gHttpContext.data.mSendData, jsonString, jsonLen);
        gHttpContext.data.mSendDataLen = jsonLen;
    }

    return libHttpTransmit(&gHttpContext.address, &gHttpContext.attr, &gHttpContext.data, NULL);
}

s32 checkDeviceUpgrade(const char *deviceSn, const char *brandCode, const char *currentVersion,
                       int packResourceType, UpgradeInfo* upgradeInfo)
{

    cJSON *requestRoot = NULL, *responseRoot = NULL;
    char *jsonString = NULL;
    s32 ret;

 
    upgradeInfo->responseCode = -1; // Default to error
    

    initHttpContext();

    requestRoot = cJSON_CreateObject();
    if (!requestRoot)
    {
        TraceTxt(ERR_MSG_JSON_CREATE "\r\n");
        return LIB_HTTP_ERR_JSON;
    }

    cJSON_AddStringToObject(requestRoot, "deviceSn", deviceSn);
    cJSON_AddStringToObject(requestRoot, "brandCode", brandCode);
    cJSON_AddStringToObject(requestRoot, "currentVersion", currentVersion);
    cJSON_AddNumberToObject(requestRoot, "packResourceType", packResourceType);

    jsonString = cJSON_PrintUnformatted(requestRoot);
    if (!jsonString)
    {
        ret = LIB_HTTP_ERR_JSON;
        return ret;
    }

    ret = sendHttpRequest("/api/device/upgrade/check", HTTP_METHOD_POST, jsonString);
    TraceTxt("API return: %d", ret);
    if (ret != SDK_OK)
    return ret;

    responseRoot = cJSON_Parse((char *)gHttpContext.data.mRevData);
    if (!responseRoot)
    {
        ret = LIB_HTTP_ERR_JSON;
        return ret;
    }

    cJSON *code = cJSON_GetObjectItem(responseRoot, "code");
    cJSON *data = cJSON_GetObjectItem(responseRoot, "data");

    if (code)
    {
        TraceTxt("Code: %d\r\n", code->valueint);
      
            upgradeInfo->responseCode = code->valueint;
        
    }

    if (data)
    {
        cJSON *isHasNewVersion = cJSON_GetObjectItem(data, "isHasNewVersion");
        cJSON *message = cJSON_GetObjectItem(data, "message");
        cJSON *planId = cJSON_GetObjectItem(data, "planId");
        cJSON *version = cJSON_GetObjectItem(data, "version");
        cJSON *url = cJSON_GetObjectItem(data, "url");
        cJSON *fileSize = cJSON_GetObjectItem(data, "fileSize");
        cJSON *hash = cJSON_GetObjectItem(data, "hash");
        cJSON *ts = cJSON_GetObjectItem(data, "ts");

        if (isHasNewVersion)
        {
            upgradeInfo->isHasNewVersion = isHasNewVersion->valueint;
        }

        if (message && message->valuestring)
        {
            strncpy(upgradeInfo->message, message->valuestring, sizeof(upgradeInfo->message) - 1);
        }

        if (planId && planId->valuestring)
        {
            strncpy(upgradeInfo->planId, planId->valuestring, sizeof(upgradeInfo->planId) - 1);
        }

        if (version && version->valuestring)
        {
            strncpy(upgradeInfo->version, version->valuestring, sizeof(upgradeInfo->version) - 1);
            TraceTxt("New version: %s\r\n", version->valuestring);
        }

        if (url && url->valuestring)
        {
            strncpy(upgradeInfo->url, url->valuestring, sizeof(upgradeInfo->url) - 1);
            TraceTxt("URL: %s\r\n", url->valuestring);
        }

        if (fileSize)
        {
            // Check if it's a string or a number
            if (fileSize->type == cJSON_String && fileSize->valuestring)
            {
                upgradeInfo->fileSize = my_atoi(fileSize->valuestring);
            }
            else if (fileSize->type == cJSON_Number)
            {
                upgradeInfo->fileSize = fileSize->valueint;
            }
        }

        if (hash && hash->valuestring)
        {
            strncpy(upgradeInfo->hash, hash->valuestring, sizeof(upgradeInfo->hash) - 1);
        }

        if (ts && ts->valuestring)
        {
            memset(&tmsdata, 0x00, sizeof(tmsData));
            strcpy(tmsdata.ts, ts->valuestring);
            strncpy(upgradeInfo->ts, ts->valuestring, sizeof(upgradeInfo->ts) - 1);
        }
    }




    if (ret != SDK_OK)
    {
        upgradeInfo->responseCode = ret;
    }

    return ret;
}

s32 getUpgradePackInfo(const char *deviceSn, const char *brandCode, const char *version, int packResourceType) {
    cJSON *requestRoot = NULL, *responseRoot = NULL;
    char *jsonString = NULL;
    s32 ret;

    initHttpContext();

    requestRoot = cJSON_CreateObject();
    if (!requestRoot) {
        TraceTxt(ERR_MSG_JSON_CREATE "\r\n");
        return LIB_HTTP_ERR_JSON;
    }

    cJSON_AddStringToObject(requestRoot, "deviceSn", deviceSn);
    cJSON_AddStringToObject(requestRoot, "brandCode", brandCode);
    cJSON_AddStringToObject(requestRoot, "version", version);
    cJSON_AddNumberToObject(requestRoot, "packResourceType", packResourceType);

    jsonString = cJSON_PrintUnformatted(requestRoot);
    if (!jsonString) {
        ret = LIB_HTTP_ERR_JSON;
        goto exit;
    }

    ret = sendHttpRequest("/api/device/upgrade/pack/info", HTTP_METHOD_POST, jsonString);
    if (ret != SDK_OK) goto exit;

    responseRoot = cJSON_Parse((char*)gHttpContext.data.mRevData);
    if (!responseRoot) {
        ret = LIB_HTTP_ERR_JSON;
        goto exit;
    }

    cJSON *data = cJSON_GetObjectItem(responseRoot, "data");
    if (data) {
        cJSON *url = cJSON_GetObjectItem(data, "url");
        cJSON *hash = cJSON_GetObjectItem(data, "hash");
        if (url) TraceTxt("URL: %s\r\n", url->valuestring);
        if (hash) TraceTxt("Hash: %s\r\n", hash->valuestring);
    }

exit:
    if (requestRoot) cJSON_Delete(requestRoot);
    if (responseRoot) cJSON_Delete(responseRoot);
    if (jsonString) free(jsonString);
    return ret;
}

s32 reportUpgradeResult(const char *deviceSn, const char *brandCode, const char *originalVersion, 
                       const char *currentVersion, int taskId, bool success, 
                       const char *execMessage, const char *requestTime, 
                       const char *downloadFinishTime, const char *installFinishTime) {
    cJSON *requestRoot = NULL, *responseRoot = NULL;
    char *jsonString = NULL;
    s32 ret;

    initHttpContext();

    requestRoot = cJSON_CreateObject();
    if (!requestRoot) {
        TraceTxt(ERR_MSG_JSON_CREATE "\r\n");
        return LIB_HTTP_ERR_JSON;
    }

    cJSON_AddStringToObject(requestRoot, "deviceSn", deviceSn);
    cJSON_AddStringToObject(requestRoot, "brandCode", brandCode);
    cJSON_AddStringToObject(requestRoot, "originalVersion", originalVersion);
    cJSON_AddStringToObject(requestRoot, "currentVersion", currentVersion);
    cJSON_AddBoolToObject(requestRoot, "success", success);
    cJSON_AddStringToObject(requestRoot, "requestTime", requestTime);

    if (taskId > 0) {
        cJSON_AddNumberToObject(requestRoot, "taskId", taskId);
    }
    if (execMessage && *execMessage) {  // Check if string is not empty
        cJSON_AddStringToObject(requestRoot, "execMessage", execMessage);
    }
    if (downloadFinishTime && *downloadFinishTime) {
        cJSON_AddStringToObject(requestRoot, "downloadFinishTime", downloadFinishTime);
    }
    if (installFinishTime && *installFinishTime) {
        cJSON_AddStringToObject(requestRoot, "installFinishTime", installFinishTime);
    }

    jsonString = cJSON_PrintUnformatted(requestRoot);
    if (!jsonString) {
        ret = LIB_HTTP_ERR_JSON;
        goto exit;
    }

    ret = sendHttpRequest("/api/device/upgrade/result/report", HTTP_METHOD_POST, jsonString);
    if (ret != SDK_OK) {
        goto exit;
    }

    responseRoot = cJSON_Parse((char*)gHttpContext.data.mRevData);
    if (!responseRoot) {
        ret = LIB_HTTP_ERR_JSON;
        goto exit;
    }

    cJSON *code = cJSON_GetObjectItem(responseRoot, "code");
    cJSON *message = cJSON_GetObjectItem(responseRoot, "message");

    if (code) {
        TraceTxt("Code: %d\r\n", code->valueint);
        if(code->valueint == 0)
        {
            return 0;
        }
    }
    if (message) {
        TraceTxt("Message: %s\r\n", message->valuestring);
    }

exit:
    if (requestRoot) cJSON_Delete(requestRoot);
    if (responseRoot) cJSON_Delete(responseRoot);
    if (jsonString) free(jsonString);
    return ret;
}


s32 reportDeviceInfo(const char *deviceSn, const char *brandCode, const char *currentVersion,
                    int packResourceType, const char *imei, const char *iccid,
                    const char *lac, const char *cid, const char *apBootVersion,
                    const char *apCoreVersion, const char *apVivaVersion,
                    const char *apManageVersion, const char *apAppVersion,
                    const char *spBootVersion, const char *spCoreVersion,
                    const char *spAppVersion, const char *romType) {

    cJSON *requestRoot = NULL, *responseRoot = NULL, *extInfo = NULL;
    char *jsonString = NULL;
    s32 ret;

    initHttpContext();

    requestRoot = cJSON_CreateObject();
    if (!requestRoot) {
        TraceTxt(ERR_MSG_JSON_CREATE "\r\n");
        return LIB_HTTP_ERR_JSON;
    }

    cJSON_AddStringToObject(requestRoot, "deviceSn", deviceSn);
    cJSON_AddStringToObject(requestRoot, "brandCode", brandCode);
    cJSON_AddStringToObject(requestRoot, "currentVersion", currentVersion);
    cJSON_AddNumberToObject(requestRoot, "packResourceType", packResourceType);

    extInfo = cJSON_CreateObject();
    if (!extInfo) {
        TraceTxt("Create extInfo JSON failed\r\n");
        ret = LIB_HTTP_ERR_JSON;
        goto exit;
    }

    struct {
        const char *value;
        const char *key;
    } fields[] = {
        {imei, "imei"},
        {iccid, "iccid"},
        {lac, "lac"},
        {cid, "cid"},
        {apBootVersion, "apBootVersion"},
        {apCoreVersion, "apCoreVersion"},
        {apVivaVersion, "apVivaVersion"},
        {apManageVersion, "apManageVersion"},
        {apAppVersion, "apAppVersion"},
        {spBootVersion, "spBootVersion"},
        {spCoreVersion, "spCoreVersion"},
        {spAppVersion, "spAppVersion"},
        {romType, "romType"}
    };

    for (size_t i = 0; i < sizeof(fields)/sizeof(fields[0]); i++) {
        if (fields[i].value && *fields[i].value) {
            cJSON_AddStringToObject(extInfo, fields[i].key, fields[i].value);
        }
    }

    cJSON_AddItemToObject(requestRoot, "deviceExtInfo", extInfo);

    jsonString = cJSON_PrintUnformatted(requestRoot);
    if (!jsonString) {
        ret = LIB_HTTP_ERR_JSON;
        goto exit;
    }

    ret = sendHttpRequest("/api/device/info/report", HTTP_METHOD_POST, jsonString);
    if (ret != SDK_OK) {
        goto exit;
    }

    responseRoot = cJSON_Parse((char*)gHttpContext.data.mRevData);
    if (!responseRoot) {
        ret = LIB_HTTP_ERR_JSON;
        goto exit;
    }

    cJSON *code = cJSON_GetObjectItem(responseRoot, "code");
    cJSON *message = cJSON_GetObjectItem(responseRoot, "message");

    if (code) {
        TraceTxt("Code: %d\r\n", code->valueint);
        if(code->valueint == 0)
        {
            return 0;
        }
    }
    if (message) {
        TraceTxt("Message: %s\r\n", message->valuestring);
    }

exit:
    if (requestRoot) cJSON_Delete(requestRoot);
    if (responseRoot) cJSON_Delete(responseRoot);
    if (jsonString) free(jsonString);
    return ret;
}


s32 checkTimeSync(char *dateTime) {
    cJSON *responseRoot = NULL;
    s32 ret;
    char url[64] = "/api/ntp/sync";  

    TraceTxt("In time check");

    initHttpContext();


    ret = sendHttpRequest(url, HTTP_METHOD_GET, NULL);
    if (ret != SDK_OK) {
        goto exit;
    }

    responseRoot = cJSON_Parse((char*)gHttpContext.data.mRevData);
    if (!responseRoot) {
        ret = LIB_HTTP_ERR_JSON;
        goto exit;
    }

    cJSON *code = cJSON_GetObjectItem(responseRoot, "code");
    cJSON *data = cJSON_GetObjectItem(responseRoot, "data");

    if (code) {
        TraceTxt("Code: %d\r\n", code->valueint);
    }
    if (data) {
        cJSON *ts = cJSON_GetObjectItem(data, "ts");
        if (ts) {
            TraceTxt("Timestamp: %s\r\n", ts->valuestring);
            strcpy(dateTime, ts->valuestring);
        }
    }

exit:
    if (responseRoot) cJSON_Delete(responseRoot);
    return ret;
}


int CheckDeviceUpgrade(bool showMessage)
{
    int ret;
    char serialNo[32] = {0};
    char appVersion[128] = {0};
    pubReadSerialNo(serialNo, sizeof(serialNo));
    sprintf(appVersion, "V%s", PNA_TMS_VERSION);
    // TMS: 2.در این تابع کارهای فراخوانی وب سرویس و آماده سازی نصب انجام میشه
    ret = downloadAndInstallUpgrade(serialNo, BRAND_CODE, appVersion, 1,showMessage);
    return ret;
  
}