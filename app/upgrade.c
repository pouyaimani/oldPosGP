#include "upgrade.h"
#include "cJSON.h"
#include "LibGlobal.h"
#include "business_common.h"
#include "tmsApi.h"


extern tmsData tmsdata;


struct moduleUpInfo
{
    char code[32];
    char preVersion[32];
    char version[32];
    char url[256];
};

 s32 compareWifiVersion(char *new);
 s32 compareGprsVersion(struct moduleUpInfo *info);
 void getGprsModuleInfo(ModuleInfo *info);
 s32 getModuleUpInfo(struct moduleUpInfo *info, const char *type);

 const TmsErrMsg errMsgTab[] = {
    {ERR_TMS_ESC, "لغو شد"},
    {ERR_TMS_ERR, "TMS خطای دریافت از"},
    {ERR_TMS_SEND, "ارسال داده با خطا مواجه شد"},
    {ERR_TMS_RECV, "دریافت داده با خطا مواجه شد"},
    {ERR_TMS_LINK, "ارتباط قطع شد"},
    {ERR_TMS_CHECK, "CRC خطای"},
    {ERR_TMS_FILEMSG, "فایل دریافتی ناقص است"},
    {ERR_TMS_FSSPACE, "فضا پر شده است"},
    {ERR_TMS_NOUPDATE, "بروز شده است"},
};

 s32 handleTmsErrReponse(s32 iRet)
{
    char errMsg[64] = {0};
    u32 i = 0;
    bool flag = false;
    s32 num = 0;

    num = sizeof(errMsgTab) / sizeof(TmsErrMsg);
    for (i = 0; i < num; i++)
    {
        if (iRet == errMsgTab[i].code)
        {
            strcpy(errMsg, errMsgTab[i].msg);
            flag = true;
            break;
        }
    }
    if (!flag)
    {
        strcpy(errMsg, "خطای بروزرسانی");
    }

    if (iRet == ERR_TMS_NOUPDATE)
    {
        //libDispSuccess(errMsg);
    }
    else
    {
        //libDispFail(errMsg);
    }

    return 0;
}

 void progressView(int a, char *ver, char *name)
{

    char progress[8] = {0};
    snprintf(progress, sizeof(progress), "%d", a);
    TraceTxt("Progress value before function call: %d, string: %s", a, progress);
    createPageGeneric(BACKPROGRESS, -1, -1, -1, name, progress, "", 0, NULL);
    //ClearScreen();

    // lv_obj_clean(lv_scr_act());

    // //char prg[128] = {0};
    // //sprintf(prg, "%2d%%", a);

    // TraceTxt("%s %s %d", name, ver, a);
    // //createPageGeneric(BACKEMPTY, -1, -1, -1, "", "", "", MESSAGE_TIMEOUT, NULL);

    //  lv_obj_t *bar = lv_bar_create(lv_scr_act());
    // lv_obj_set_size(bar, 260, 30);
    // lv_obj_align(bar, LV_ALIGN_CENTER, 0, 20);
    // lv_obj_set_style_bg_color(bar, lv_palette_main(LV_PALETTE_GREY), 0);
    // lv_obj_set_style_bg_color(bar, lv_palette_main(LV_PALETTE_BLUE), LV_PART_INDICATOR);
    // lv_bar_set_value(bar, a, LV_ANIM_ON);

    // lv_obj_t *prg = lv_label_create(bar);
    // lv_obj_set_style_text_color(prg, lv_color_black(), 0);
    // lv_label_set_text_fmt(prg, "%2d%%", a);
    // lv_obj_center(prg);
    // lv_obj_t *label_ver = lv_label_create(lv_scr_act());
    // lv_obj_set_style_text_font(label_ver, FONT_S, 0);

    // char first_part[128], second_part[128];
    // memset(first_part, 0, sizeof(first_part));
    // memset(second_part, 0, sizeof(second_part));

    // // پیدا کردن آخرین فاصله در متن
    // char *last_space = strrchr(ver, ' ');
    // if (last_space != NULL)
    // {
    //     // کپی کردن بخش اول (تا آخرین فاصله)
    //     strncpy(first_part, ver, last_space - ver);
    //     // کپی کردن بخش دوم (بعد از آخرین فاصله)
    //     strcpy(second_part, last_space + 1);
    // }
    // else
    // {
    //     // اگر فاصله پیدا نشد، کل متن را در بخش اول قرار بده
    //     strcpy(first_part, ver);
    // }

    // // ایجاد label اول
    // lv_obj_t *label_ver1 = lv_label_create(lv_scr_act());
    // lv_obj_set_style_text_font(label_ver1, FONT_S, 0);
    // lv_label_set_text(label_ver1, first_part);
    // lv_obj_set_style_text_align(label_ver1, LV_TEXT_ALIGN_CENTER, 0);
    // lv_obj_set_width(label_ver1, lv_disp_get_hor_res(NULL));
    // lv_obj_align_to(label_ver1, bar, LV_ALIGN_OUT_TOP_MID, 0, -40);

    // // ایجاد label دوم (فقط اگر بخش دوم وجود داشته باشد)
    // if (strlen(second_part) > 0)
    // {
    //     lv_obj_t *label_ver2 = lv_label_create(lv_scr_act());
    //     lv_obj_set_style_text_font(label_ver2, FONT_S, 0);
    //     lv_label_set_text(label_ver2, second_part);
    //     lv_obj_set_style_text_align(label_ver2, LV_TEXT_ALIGN_CENTER, 0);
    //     lv_obj_set_width(label_ver2, lv_disp_get_hor_res(NULL));
    //     lv_obj_align_to(label_ver2, label_ver1, LV_ALIGN_OUT_BOTTOM_MID, 0, 5);
    // }

    // موقعیت‌دهی
    // lv_obj_align_to(label_ver, bar, LV_ALIGN_OUT_TOP_MID, 0, -25);

    // if (strcmp(name, "apapp.bin"))
    //     strcpy(name, "مرحله اول");
    // if (strcmp(name, "lvgl.bin"))
    //     strcpy(name, "مرحله دوم");

    // lv_obj_t *label_filename = lv_label_create(lv_scr_act());
    // lv_obj_set_style_text_font(label_ver, FONT_S, 0);
    // lv_label_set_text(label_filename, name);
    // lv_obj_align_to(label_filename, bar, LV_ALIGN_OUT_BOTTOM_MID, 0, 10);

    // //libDispRefreshScreen();
    //  lv_refr_now(NULL);

}

 s32 downloadFile(TmsVersion *tv, s32 index)
{
    s32 ret;
    s32 httpret = 0;
    u32 doneLen = 0;
    s32 start = 0;
    s32 fileSize = 0;
    s32 downSize = 0;
    u32 size = 0;
    char resStr[128] = {0};

    TmsInfo *tmsInfo = &tv->tmsInfo;
    PackFileInfo *updateFileInfo = tmsInfo->packFileInfo + index;
    u8 *readBuf = NULL;
    u32 readBufLen = 0;

    fileSize = updateFileInfo->size;

    start = updateFileInfo->start;

    doneLen = platformGetTmsCacheFileLen(updateFileInfo);

    TraceTxt("161====>Done Len: %d, fileSize: %d", doneLen, fileSize);

    if (doneLen >= fileSize)
    {
        return SDK_OK;
    }


    progressView((doneLen * 100) / fileSize, tv->newVersion, updateFileInfo->name);
    
    readBuf = (u8 *)sdkSysGetMem(READ_BAG_BUF_MAX);
    if(readBuf == NULL)
    {
        return SDK_ERR;
    }
    memset(readBuf, 0x00, READ_BAG_BUF_MAX);
    platformSetResumeFlag();
    while (1)
    {
        memset(readBuf, 0x00, READ_BAG_BUF_MAX);
        readBufLen = READ_BAG_BUF_MAX;
        size = TMS_BLOCK_SIZE;
        if (fileSize - doneLen > size)
        {
            downSize = size;
        }
        else
        {
            downSize = fileSize - doneLen;
        }

        httpret = downloadTmsData(tv->url, start + doneLen, downSize, readBuf, &readBufLen);
        if (httpret < 0)
        {
            createPageGeneric(BACKEMPTY, -1, -1, -1, "", "لغو دانلود", "", MESSAGE_TIMEOUT, NULL);
            TraceE("downloadTmsData err ret = %d readBufLen = %d \r\n", httpret, readBufLen);
            ret = httpret;
            break;
        }

        platformWriteTmsData(updateFileInfo, tmsInfo, readBuf, readBufLen);

        ret = SDK_OK;
        doneLen += readBufLen;

        //libStBarRefrNet(-1, -1);

        sprintf(resStr, "Done Len : %d", doneLen);
        TraceTxt("%s",resStr);
        TraceTxt("File size is: %d", fileSize);
   
        progressView((doneLen * 100) / fileSize, tv->newVersion, updateFileInfo->name);
        

        if (doneLen >= fileSize)
        {
            platformClearResumeFlag();
            break;
        }
    }

    sdkSysFreeMem(readBuf);
    return ret;
}


 s32 downloadAndCheckFile(TmsVersion *tv, s32 index)
{
    s32 retry = 0;
    s32 ret = 0;
    TmsInfo *tmsInfo = &tv->tmsInfo;
    TraceTxt("tmsInfo->packFileInfo->size === > %d", tmsInfo->packFileInfo->size);
    for (retry = 0; retry < 2; retry++)
    {
        LOG_D("Retry: %d", retry);
        ret = downloadFile(tv, index);
        if(ret == ERR_TMS_ESC)
        {
            break;
        }

        if (libTmsCalcTmsFileCrc(tmsInfo->packFileInfo + index) == tmsInfo->packFileInfo[index].checkValue)
        {
            platformSetUpdateFlag(tmsInfo->packFileInfo[index].name);
            ret = SDK_OK;
            break;
        }
        else
        {
            //crc error, clear cache
            LOG_E("%s:\r\n", tmsInfo->packFileInfo[index].name);
            LOG_E("calc crc %X  \r\n", libTmsCalcTmsFileCrc(tmsInfo->packFileInfo + index));
            LOG_E("recv crc %X  \r\n", tmsInfo->packFileInfo[index].checkValue);
            //platformDelTmsCacheFile(tv, index);
            //ret = ERR_TMS_CHECK;
        }
    }

    return ret;
}


 s32 downloadFiles(TmsVersion *tv)
{
    s32 ret = SDK_OK;
    TraceTxt("downloadFiles(TmsVersion *tv) ==> %d", tv->tmsInfo.packFileInfo->size);
    for (size_t i = 0; i < tv->tmsInfo.headInfo.num; i++)
    {
        if (tv->tmsInfo.packFileInfo[i].update)
        {
            ret = downloadAndCheckFile(tv, i);
            if(ret != SDK_OK)
            {
                platformDelTmsCacheFile(tv, i);
                break;
            }
            LOG_D("%s download %d\r\n", tv->tmsInfo.packFileInfo[i].name, ret);
        }
    }

    libCommDestroyLink();
    return ret;
}


// END

 bool userSelectionUpdate(TmsVersion tv)
{
    s32 key = 0;

    if (!tv.showTips)
    {
        return true;
    }

    //libDispClearScreen();

    lv_obj_t *label = lv_label_create(lv_scr_act());
    lv_obj_align(label, LV_ALIGN_TOP_LEFT, 10, 52);
    lv_obj_set_style_text_font(label, FONT_L, 0);
    //lv_label_set_text(label, _("Version"));

    lv_obj_t *label2 = lv_label_create(lv_scr_act());
    lv_obj_align(label2, LV_ALIGN_TOP_LEFT, 10, 90);
    lv_obj_set_style_text_font(label2, FONT_S, 0);
    lv_obj_set_style_text_color(label2, lv_color_hex(0x404040), 0);
    lv_obj_set_size(label2, 300, 90);
    lv_label_set_long_mode(label2, LV_LABEL_LONG_WRAP);
    //lv_label_set_text_fmt(label2, "%s %s", _("Can be update to"), tv.newVersion);

    //libDispBtn(_("Upgrade"));

    key = kbGetKey();

    //libDispClearScreen();
    return (key == KEY_VALUE_ENTER) ? true : false;
}



 bool isUpdateModule(TmsVersion *tv)
{
    for (size_t i = 0; i < tv->tmsInfo.headInfo.num; i++)
    {
        if (0 == strcmp(MODULE_CONFIG, tv->tmsInfo.packFileInfo[i].name))
        {
            return true;
        }
    }
    return false;
}

 u8 getUpdateNum(TmsVersion *tv)
{
    u8 cnt = 0;
    for (size_t i = 0; i < MAX_FILE_NUM; i++)
    {
        if (tv->tmsInfo.packFileInfo[i].update == 1)
        {
            cnt++;
        }
    }
    return cnt;
}



 bool isValidUpdate(TmsVersion *tv)
{
    for (size_t i = 0; i < MAX_FILE_NUM; i++)
    {
        if (tv->tmsInfo.packFileInfo[i].update == 1)
        {
            return true;
        }
    }
    return false;
}

 void updateCachedInfos(TmsVersion *tv)
{
    CachedUpdateInfo cachedInfos = {0};

    cachedInfos.fileInfo = sdkSysGetMem(sizeof(FileInfo) * MAX_FILE_NUM);
    memset(cachedInfos.fileInfo, 0, sizeof(FileInfo) * MAX_FILE_NUM);

    libTmsUpdateCachedInfos(&cachedInfos, MAX_FILE_NUM, tv);
    libTmsWriteCachedInfos(&cachedInfos, MAX_FILE_NUM);

    sdkSysFreeMem(cachedInfos.fileInfo);
}


s32 handleTmsReponse(s32 iRet, TmsVersion *tv)
{
    s32 ret = 0;

    if (iRet != SDK_OK)
    {
        return handleTmsErrReponse(iRet);
    }

    // updateCachedInfos(tv);

    ret = libTmsWriteHeaderInfo(&tv->tmsInfo);
    LOG_D("libTmsWriteHeaderInfo:%d\r\n", ret);
    if (ret == SDK_OK)
    {
        //libBeepOk();
        // ret = (libTmsVerifyFirmwareFile(&tv->tmsInfo) == SDK_OK) ? SDK_OK : ERR_TMS_CHECK;
        // LOG_D("libTmsVerifyFirmwareFile:%d\r\n", ret);
    }

    if (SDK_OK != ret)
    {
        handleTmsErrReponse(ERR_TMS_CHECK);
        libTmsInsertDeviceFirmware((u8 *)"TMSclean", 7, 0);
        return SDK_ERR;
    }

    libTmsApplyForceUpdateFlag(false);

    if (!isValidUpdate(tv))
    {
        sdkFileWrite(TMS_VERSION_CACHE, tv->newVersion, strlen(tv->newVersion));

        handleTmsErrReponse(ERR_TMS_NOUPDATE);
    }
    else
    {
        char serialNo[32] = {0};
        char appVersion[128] = {0};
        char dateTime[64] = {0};
        int res = 0;
        pubReadSerialNo(serialNo, sizeof(serialNo));
        sprintf(appVersion, "V%s",PNA_TMS_VERSION);
        createPageGeneric(BACKEMPTY, -1, -1, -1, "TMS", "در حال نصب", "لطفا صبر کنید", MESSAGE_TIMEOUT, NULL);
        //TMS: اعلام کردن بروزرسانی به سرور
        res = reportUpgradeResult(serialNo, BRAND_CODE, appVersion, tv->newVersion, NULL, 1, NULL, tmsdata.ts, NULL, NULL);
        if(res == 0)
        {
            //TMS: اعلام کردن بروزرسانی به سرور
            res = reportDeviceInfo(serialNo, BRAND_CODE, tv->newVersion, 1, NULL, NULL, NULL, NULL, NULL,
                 NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL);
            if(res == 0)
            {
                createPageGeneric(BACKEMPTY, -1, -1, -1, "TMS", "اعلان بروزرسانی با", "موفقیت انجام شد", MESSAGE_TIMEOUT, NULL);
                sdkSysSleep(1000);
                createPageGeneric(BACKEMPTY, -1, -1, -1, "TMS", "در حال نصب", "لطفا صبر کنید", MESSAGE_TIMEOUT, NULL);
                sdkSysDeviceReboot();
                sdkSysSleep(1000);

                setSwitchFlag();
            }
        }
        //libDispSuccess(_("Download Complete"));
        createPageGeneric(BACKEMPTY, -1, -1, -1, "TMS", "در حال راه اندازی مجدد", "", MESSAGE_TIMEOUT, NULL);
        sdkSysSleep(1000);
        sdkSysDeviceReboot();
    }

    return SDK_OK;
}


 s32 downloadVersionHeader(TmsVersion *tv)
{
    u8 *data = NULL;
    u32 len = APUPDATE_HEADINFO_SIZE + TMS_RESPONSE_HEAD_MAX_LEN;
    s32 ret = 0;

    data = (u8 *)sdkSysGetMem(len);
    if (data == NULL)
    {
        return SDK_ERR;
    }

    memset(data, 0x00, len);

    //libDispPrompt(_("TMS در حال دریافت اطلاعات از"), 1);

    ret = downloadTmsData(tv->url, 0, APUPDATE_HEADINFO_SIZE, data, &len);
    if (ret < 0)
    {
        goto exit;
    }

    //libDispPrompt(_("در حال دریافت اطلاعات فایل"), 1);

    ret = libTmsUpdateApupdateHeader(tv, data);
    if (ret != SDK_OK)
    {
        goto exit;
    }

    ret = SDK_OK;

exit:
    if (data != NULL)
        sdkSysFreeMem(data);

    return ret;
}


s32 tmsUpdate(bool showTips)
{
    TmsVersion tv = {0};
    s32 ret = 0;

    //libDispPrompt(_("در حال بررسی میزان شارژ باتری"), 1);

    TraceTxt("tmsUpdate==> size is : %d", tv.tmsInfo.packFileInfo->size);


    memset(&tv, 0, sizeof(TmsVersion));
    tv.showTips = showTips;

    libTmsCurVersion(tv.curVersion, sizeof(tv.curVersion));
    TraceTxt("libTmsCurVersion: %s", tv.curVersion);
    //ret = checkUpdates(&tv);
    if (ret != SDK_OK)
    {
        goto exit;
    }

    //libTmsApplyForceUpdateFlag(tv.forceUpdate);
    //libKeySetEscEnable(tv.forceUpdate ? false : true);

    if (strcmp(tv.curVersion, tv.newVersion) == 0 || !tv.isHasNewVer)
    {
        ret = ERR_TMS_NOUPDATE;
        goto exit;
    }

    tv.tmsInfo.packFileInfo = (PackFileInfo *)sdkSysGetMem(sizeof(PackFileInfo) * MAX_FILE_NUM);
    memset(tv.tmsInfo.packFileInfo, 0, (sizeof(PackFileInfo) * MAX_FILE_NUM));

    ret = downloadVersionHeader(&tv);

    if (ret != SDK_OK)
    {
        goto exit;
    }

    if (!userSelectionUpdate(tv))
    {
        ret = ERR_TMS_ESC;
        goto exit;
    }

    if (!libTmsHasEnoughFileSpace(&tv.tmsInfo))
    {
        ret = ERR_TMS_FSSPACE;
        goto exit;
    }

    ret = downloadFiles(&tv);
    if (ret != SDK_OK)
    {
        goto exit;
    }

    handleTmsReponse(ret, &tv);

exit:
    libCommDestroyLink();
    //libKeySetEscEnable(true);
    if (ret != SDK_OK)
    {
        if (showTips)
        {
            //libDispClearScreen();
            handleTmsErrReponse(ret);
        }
    }

    if (tv.tmsInfo.packFileInfo != NULL)
        sdkSysFreeMem(tv.tmsInfo.packFileInfo);

    if (showTips)
        //libDispClearScreen();
    return ret;
}


 s32 compareWifiVersion(char *new)
{
    char current[32] = {0};

    sdkWifiIoctl(SDK_WIFI_IOCTL_GET_FIRMWARE_VER, (uintptr_t)1, (uintptr_t)current);

    if (strcmp(new, current) <= 0)
    {
        //libDispSuccess(_("WiFi already up to date"));
        return ERR_TMS_NOUPDATE;
    }

    return SDK_OK;
}

 s32 compareGprsVersion(struct moduleUpInfo *info)
{
    ModuleInfo local = {0};

    getGprsModuleInfo(&local);

    if (strcmp(info->version, local.mModuleVersion) == 0)
    {
        //libDispSuccess(_("GPRS already up to date"));
        return ERR_TMS_NOUPDATE;
    }

    if (strcmp(info->code, local.mModuleCode) != 0)
    {
        //libDispFail(_("Module code not match"));
        return SDK_ERR;
    }

    if (strcmp(info->preVersion, local.mModuleVersion) != 0)
    {
        //libDispFail(_("Module pre-version not match"));
        return SDK_ERR;
    }

    return SDK_OK;
}

 void getGprsModuleInfo(ModuleInfo *info)
{
    u32 t = sdkSysGetTicks();
    while (1)
    {
        if (sdkSysIsTimerEnd(t, 2000))
        {
            break;
        }

        memset(info, 0, sizeof(ModuleInfo));
        if (SDK_CELLULAR_OK == sdkCellularGetModuleInfo(info) && strlen(info->mModuleCode) > 0 && strlen(info->mModuleVersion) > 0)
        {
            break;
        }
    }
    LOG_D("GPRS.CODE:%s\r\n", info->mModuleCode);
    LOG_D(" GPRS.VER:%s\r\n", info->mModuleVersion);
}

 s32 getModuleUpInfo(struct moduleUpInfo *info, const char *type)
{
    s32 ret = 0;
    u32 filesize = 0;
    u8 *filedata = NULL;

    filesize = sdkFileGetSize(MOD_PATH);
    if (filesize <= 0)
    {
        return ERR_TMS_ERR;
    }

    filedata = sdkSysGetMem(filesize);
    if (NULL == filedata)
    {
        return ERR_TMS_ERR;
    }
    memset(filedata, 0, filesize);
    ret = sdkFileRead(MOD_PATH, filedata, 0, &filesize);
    if (SDK_FILE_OK != ret)
    {
        ret = ERR_TMS_ERR;
        goto out;
    }

    LOG_D("%s\r\nsize:%d\r\n", filedata, filesize);

    cJSON *jsRoot = cJSON_Parse((const char *)filedata);
    if (jsRoot == NULL)
    {
        ret = ERR_TMS_ERR;
        goto out;
    }

    cJSON *jsData = cJSON_GetObjectItem(jsRoot, "update");
    if (jsData == NULL)
    {
        ret = ERR_TMS_ERR;
        goto out;
    }

    for (size_t i = 0; i < cJSON_GetArraySize(jsData); i++)
    {
        cJSON *temp = cJSON_GetArrayItem(jsData, i);
        if (temp != NULL)
        {
            cJSON *nameItem = cJSON_GetObjectItem(temp, "name");
            if (nameItem != NULL && nameItem->type == cJSON_String)
            {
                LOG_D("NAME:[%s]-[%s]\r\n", nameItem->valuestring, type);
                if (strcmp(type, nameItem->valuestring) != 0)
                    continue;
            }

            cJSON *verItem = cJSON_GetObjectItem(temp, "ver");
            if (verItem != NULL && verItem->type == cJSON_String)
            {
                snprintf(info->version, sizeof(info->version), "%s", verItem->valuestring);
            }

            cJSON *urlItem = cJSON_GetObjectItem(temp, "url");
            if (urlItem != NULL && urlItem->type == cJSON_String)
            {
                snprintf(info->url, sizeof(info->url), "%s", urlItem->valuestring);
            }

            cJSON *codeItem = cJSON_GetObjectItem(temp, "code");
            if (codeItem != NULL && codeItem->type == cJSON_String)
            {
                snprintf(info->code, sizeof(info->code), "%s", codeItem->valuestring);
            }

            cJSON *preverItem = cJSON_GetObjectItem(temp, "pre_ver");
            if (preverItem != NULL && preverItem->type == cJSON_String)
            {
                snprintf(info->preVersion, sizeof(info->preVersion), "%s", preverItem->valuestring);
            }

            ret = SDK_OK;
            LOG_D("%10s:%s\r\n", "code", info->code);
            LOG_D("%10s:%s\r\n", "ver", info->version);
            LOG_D("%10s:%s\r\n", "pre_ver", info->preVersion);
            LOG_D("%10s:%s\r\n", "url", info->url);
            break;
        }
    }

out:
    if (filedata != NULL)
    {
        sdkSysFreeMem(filedata);
    }
    if (jsRoot != NULL)
    {
        cJSON_Delete(jsRoot);
    }

    return ret;
}

s32 tmsInstall(bool showTips, APPListInfo *appInfo,bool showMessage)
{
    if (showMessage == true)
       createPageGeneric(BACKEMPTY, 900, 901, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
    TmsVersion tv = {0};
    s32 ret = 0;

    memset(&tv, 0, sizeof(TmsVersion));

    snprintf(tv.url, sizeof(tv.url), "%s", appInfo->url);
    snprintf(tv.newVersion, sizeof(tv.newVersion), "%s", appInfo->dsc);

    TraceTxt("981====> appInfo.size: %d", appInfo->size);

    tv.tmsInfo.packFileInfo = (PackFileInfo *)sdkSysGetMem(sizeof(PackFileInfo) * MAX_FILE_NUM);
    memset(tv.tmsInfo.packFileInfo, 0, (sizeof(PackFileInfo) * MAX_FILE_NUM));
    if (showMessage == true)
        createPageGeneric(BACKEMPTY, -1, -1, -1, "TMS", tv.newVersion, "", MESSAGE_TIMEOUT, NULL);
    

    ret = downloadVersionHeader(&tv);

    if (ret != SDK_OK)
    {
        //libDispPrompt(_("خطای دریافت"), 1);
         if (showMessage == true)
            createPageGeneric(BACKEMPTY, 900, 896, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
        goto exit;
    }
    //libDispPrompt(_("در حال بررسی فضای حافطه"), 1);
     if (showMessage == true)
       createPageGeneric(BACKEMPTY, 900, 897, -1, "", "", "", MESSAGE_TIMEOUT, NULL);

    if (!libTmsHasEnoughFileSpace(&tv.tmsInfo))
    {
        ret = ERR_TMS_FSSPACE;
        goto exit;
    }

    //libDispPrompt(_("در حال دانلود"), 1);
    if (showMessage == true)
       createPageGeneric(BACKEMPTY, 900, 898, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
   

    ret = downloadFiles(&tv);
    if (ret != SDK_OK)
    {
        goto exit;
    }
    LOG_D("downloadFiles:%d\r\n", ret);

    //libDispPrompt(_("در حال صحت سنجی فایل دریافت شده"), 1);

    handleTmsReponse(ret, &tv);

exit:
    libTmsClearCache();
    libCommDestroyLink();
    //libKeySetEscEnable(true);
    if (ret != SDK_OK)
    {
        if (showTips)
        {
            //libDispClearScreen();
            handleTmsErrReponse(ret);
        }
    }

    if (tv.tmsInfo.packFileInfo != NULL)
        sdkSysFreeMem(tv.tmsInfo.packFileInfo);

    if (showTips)
        //libDispClearScreen();
    return ret;
}