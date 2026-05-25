#include "posInterface.h"
#include "crossCutting.h"
#include "display.h"
#include "messages.h"
/***************************************************************************/
static unsigned int gszTimerCount[7];
/***************************************************************************/
int sockFd;
TerminalInformation terminalInfo;
Config config;
Setting setting;
TurnRow turnRow;
Transaction currentTransaction;
s32 gSocket = 0;
RemoteKeyInjection rki;
AccountInfo accountInfo[20];
int selectedAccount;
char releaseDate[10+1];

/***************************************************************************/
void initRam(void)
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

    while (src < end)
    {
        *dst++ = *src++;
    }
}
void lvgl_init(void)
{
    lv_init();
    lv_port_disp_init();
    lv_port_indev_init();

    lv_group_t *g = lv_group_create();
    lv_group_set_default(g);
    lv_indev_set_group(indev_keypad, g);
    lv_group_set_wrap(g, 0);

    lv_obj_set_style_bg_color(lv_scr_act(), lv_color_white(), 0);
}
void libPrintFreeHeap(const char *func, int line)
{
    // #ifdef POS_PLATFORM_RTOS
    mem_info_t info = {0};
    ddi_misc_ioctl(MISC_IOCTL_GET_SYSTEM_MEM, &info, 0);
    TraceTxt("%s(%d):block:%d, left:%d\r\n", func, line, info.m_remaining_block, info.m_remaining_memory);
    // #endif
}
/***************************************************************************/
void sysGetTerminalInfo(void)
{
	memset (&terminalInfo, 0x00, sizeof(TerminalInformation));
    
	sdkSysReadTerminalInfo(&terminalInfo.tInfo);
    sdkSysReadDeviceVersionInfo(&terminalInfo.vInfo);
 	TraceTxt("*******************************");
    TraceTxt("mTerminalCode   : [%s]", terminalInfo.tInfo.mTerminalCode);   ///<Terminal code
    TraceTxt("mTerminalName   : [%s]", terminalInfo.tInfo.mTerminalName);   ///<Terminal name
    TraceTxt("mTerminalType   : [%d]", terminalInfo.tInfo.mTerminalType);   ///<Terminal type
    TraceTxt("-------------------------------");
	TraceTxt("mApBoot   : [%s]", terminalInfo.vInfo.mApBoot);  ///<Master BOOT Version
    TraceTxt("mApCore   : [%s]", terminalInfo.vInfo.mApCore);  ///<Master Control CORE Version
    TraceTxt("mApViva   : [%s]", terminalInfo.vInfo.mApViva);  ///<root fs Version
    TraceTxt("mApApp    : [%s]", terminalInfo.vInfo.mApApp);   ///<Master control APP program
    TraceTxt("mSpBoot   : [%s]", terminalInfo.vInfo.mSpBoot);  ///<Security Chip BOOT Version
    TraceTxt("mSpCore   : [%s]", terminalInfo.vInfo.mSpCore);  ///<Security Chip CORE Version 
	TraceTxt("mSpApp    : [%s]", terminalInfo.vInfo.mSpApp);   ///<Security Chip APP Version
    TraceTxt("mHardware : [%s]", terminalInfo.vInfo.mHardware);///<Hardware Version
	TraceTxt("*******************************");
	    
	terminalInfo.gIsWifiExist = sdkSysIsDeviceExist(SYS_DEVICE_WIFI);
    terminalInfo.gIsGprsExist = sdkSysIsDeviceExist(SYS_DEVICE_WIRELESS);
    terminalInfo.gIsLedExist = sdkSysIsDeviceExist(SYS_DEVICE_LED);
    terminalInfo.gIsPrintExist = sdkSysIsDeviceExist(SYS_DEVICE_PRINTER);
    terminalInfo.gIsAudioExist = sdkSysIsDeviceExist(SYS_DEVICE_AUDIO);
    terminalInfo.gIsScannerExist = sdkSysIsDeviceExist(SYS_DEVICE_CAMERA);
    terminalInfo.gIsBTExist = sdkSysIsDeviceExist(SYS_DEVICE_BLUETOOTH);

}
void sysGetSystemTime(unsigned char *pTime)
{
	// YYYYMMDDHHMMSS
	sdkSysGetRtcTime(pTime);
}
int sysSetDateTime(unsigned char *pTime)
{
	// YYYYMMDDHHMMSS
	return sdkSysSetRtcTime(pTime);
}
int sysReadSn(char *sn, int size)
{
	return sdkSysReadDeviceSN(SYS_SN_TYPE_CUSTOM, sn, size);
}
int sysSetDeviceVolume(int volume/*0~6*/)
{
	// T30R does not support volume adjustment
	return SDK_OK; // sdkSysSetDeviceVolume(SYS_VOLUME_TYPE_KEY, volume); // SYS_VOLUME_TYPE_AUDIO
}
void sysBeep(void)
{
	sdkSysBeepOnce();
}
void sysBeepOk(void)
{
	sysBeef(1, 150);
    sysSleep(200);
    sysBeef(2, 150);
    sysSleep(200);
}
void sysBeef(int f, int t)
{
	SDK_SYS_BEEP_FREQUENCY_LEVEL freq = ((f==1) ? SYS_BEEP_FREQUENCY_LEVEL_LOW : ((f==2) ? SYS_BEEP_FREQUENCY_LEVEL_HIGH : SYS_BEEP_FREQUENCY_LEVEL_MID));
	sdkSysBeep(freq, t);
}
void sysBeepErr(void)
{
	sysBeef(1, 150);
    sysSleep(200);
    sysBeef(2, 150);
    sysSleep(200);
    sysBeef(3, 300);
}
static void sysBeepPinError(void)
{
	sysBeef(3, 300);
}
void sysSleep(unsigned int ms)
{
	sdkSysSleep(ms);
}
int sysGetBatteryMeter(int *status, int *percent)
{
	BatteryStatus batInfo;
	int result = sdkSysGetBatteryStatus(&batInfo);
	*status = batInfo.mIsCharging;
	*percent = batInfo.mBatteryPercent;
	return result;
}
int sysStandby(void)
{
	return sdkSysEnterIdle();
}
void sysPowerOff(void)
{
	sdkSysDevicePowerOff();
}
void sysReboot(void)
{
	sdkSysDeviceReboot();
}
unsigned int sysGetTicks(void)
{
	return sdkSysGetTicks();
}
unsigned int sysTimerSet(unsigned char timerNo, unsigned int cnts)
{
	if(timerNo < 7)
	{
		gszTimerCount[timerNo] = sdkSysGetTicks() + cnts;
		return SDK_OK;
	}
	return SDK_ERR;
}
unsigned int sysTimerCheck(unsigned char timerNo)
{
	unsigned int uiCheckCount = 0;
	if(timerNo < 7)
	{
		uiCheckCount = sdkSysGetTicks();
		if(uiCheckCount < gszTimerCount[timerNo])
		{
			unsigned int remainedTime = gszTimerCount[timerNo] - uiCheckCount;
			return remainedTime;
		}
	}

	return 0;
}
/***************************************************************************/
int magnetOpen(void)
{
	int result;
	result = sdkMagOpen();
    sdkMagClear();
	return result;
}
int magnetClose(void)
{
	int result;
	result = sdkMagClose();
	return result;
}
int magnetRead(char* track2Data, int *track2Len)
{
	int result = SDK_OK;
	SDK_ICC_PARAM param;
    SDK_ICC_CARDDATA data;

	result = sdkMagReadData(&param, &data);
    if ((result == SDK_OK) && (data.ucTrack2Len > 0))
    {
        strcpy (track2Data, data.asTrack2Data);
        *track2Len = data.ucTrack2Len;
    }
    else
    {
        result = SDK_MAG_ERR_NO_SWIPE;
    }
	return result;
}
/***************************************************************************/
void kbFlush(void)
{
	sdkKeyClear();
}
int  kbGetKey(void)
{
	int _key = sdkKeyGet();
    if (_key > 0)
        TraceTxt("_key is [%02X][%02d]", _key, _key);
    return _key;
}
/***************************************************************************/
int tpOpen(void)
{
   int result = SDK_ERR;    
    if (setting.touchStatus)
    {
        result = sdkTPOpen();
    }
    //TraceTxt ("<==== setting.touchStatus [%d] result [%d] ====>", setting.touchStatus, result);
    return result;
}
int tpFlush(void)
{
    int result = SDK_ERR;
    if (setting.touchStatus)
    {
        result = sdkTPFlush();
    }
    //TraceTxt ("<==== setting.touchStatus [%d] result [%d] ====>", setting.touchStatus, result);
    return result;
}
int tpRead(int *tpx, int *tpy)
{
    int result = SDK_ERR;
    TpEvent tpEvent = { 0 };
    if (setting.touchStatus)
    {
        result = sdkTPRead(&tpEvent);
        if (result == SDK_TP_OK)
        {
            *tpx = tpEvent.x;
            *tpy = tpEvent.y;
            //TraceTxt ("<==== setting.touchStatus [%d] tpx [%d] tpy[%d] ====>", setting.touchStatus, *tpx, *tpy);
        }
    }
    else
    {
        *tpx = -1;
        *tpy = -1;
        result = SDK_TP_ERR_BASE;
    }
    return result;
}

int tpClose(void)
{
    int result = SDK_ERR;
    if (setting.touchStatus)
    {
        result = sdkTPClose();
    }

    //TraceTxt ("<==== setting.touchStatus [%d] result [%d] ====>", setting.touchStatus, result);

    return result;

}


/***************************************************************************/
int fileExist(const char* fileName)
{
	int result = sdkFileIsExist(fileName);
	TraceTxt("app_file_exists(%s) => [%d]", fileName, result);
	return (result == 0) ? SDK_FILE_OK : SDK_FILE_ERROR;
}
int fileGetSize(const char* fileName)
{
	return sdkFileGetSize(fileName);
}
int fileDelete(const char* fileName)
{
	return sdkFileDel(fileName);
}
int fileRead(const char* fileName, unsigned char* data, unsigned int offset, unsigned int *len)
{
	return sdkFileRead(fileName, data, offset, len);
}
int fileWrite(const char* fileName, unsigned char* data, unsigned int len)
{
	return sdkFileWrite(fileName, data, len);
}
int fileInsert(const char* fileName, unsigned char* data, unsigned int offset, unsigned int len)
{
    return sdkFileInsert(fileName, data, offset, len);
}
int fileAppend(const char* fileName, unsigned char* data, unsigned int len)
{
	return sdkFileAppend(fileName, data, len);
}
int fileOverWrite(const char* fileName, unsigned char* data, unsigned int len)
{
	int result = fileDelete(fileName);
	TraceTxt("fileDelete => [%d]", result);
	result = fileWrite(fileName, data, len);
	TraceTxt("fileWrite => [%d]", result);
	return result;
}
/***************************************************************************/
int prnOpen(void)
{
	return sdkPrintOpen();
}
int prnClose(void)
{
	return sdkPrintClose();
}
int prnStatus(void)
{
    // SDK_PRINT_FREE, SDK_PRINT_PRINTING, SDK_PRINT_NO_PAPER, SDK_PRINT_OVER_TEMP, SDK_PRINT_ERR
	return sdkPrintGetStatus();
}
int prnSetFont(const void *font)
{
    return sdkPrintSetFont(font);
}
int prnFeedPaper(int pixel)
{
	return sdkPrintFeed(pixel);
}
int prnSetGray(int grayLevel)
{
    int result = SDK_PRINT_OK;
    int gLevel = sdkPrintGetGray();
    if (gLevel != grayLevel)
        result = sdkPrintSetGray(grayLevel);
    return result;
}
int prnSetLineSpace(int lineGap)
{
	return sdkPrintSetGap(lineGap, 0);
}
int prnPrintImage(const uint8_t *imageBuf, int width, int height)
{
    PrintFormat format = {0};
     memset (&format, 0x00, sizeof(PrintFormat));
	return sdkPrintImage(&format, imageBuf, width, height);
}
int prnPrintText(PRINT_ALIGN mAlign, bool mBold, PRINT_REVERSE mReverse, int fontSize, const char *text)
{
	int result = 0;
    PrintFormat format = {0};
    memset (&format, 0x00, sizeof(PrintFormat));
    format.mAlign = mAlign;
    format.mBold = mBold;
    format.mReverse = mReverse;
	format.mFontHeight = fontSize;
    result = sdkPrintText(&format, text);
	TraceTxt("[%d] = prnPrintText(fontSize[%d])", result, fontSize);
	return result;
}
int32_t prnPrintTexts(bool mBold, PRINT_REVERSE mReverse, int fontSize, const char *text1, const char *text2)
{
	int result = 0;
    PrintFormat format = {0};
    memset (&format, 0x00, sizeof(PrintFormat));
    format.mBold = mBold;
    format.mReverse = mReverse;
	format.mFontHeight = fontSize;
    result = sdkPrintCombinedText(&format, text1, text2);
	TraceTxt("[%d] = prnPrintTexts(fontSize[%d])", result, fontSize);
	return result;
}
int32_t prnPrintStart(void)
{
    return sdkPrintStart();
}
/***************************************************************************/
int pedPlainKeyInject(SDK_PED_KEY_TYPE destKeyType, int keyIndex, void *keyData, int keyLen)
{
	int result = 0;
	PedKeyInfo keyInfo = {0};
	PedKeyCheckValue checkValue = {0};

	keyInfo.mSrcKeyType = 0; 	// Plain
	keyInfo.mDestKeyType = destKeyType;
	keyInfo.mSrcKeyIndex = 0;
	keyInfo.mDestKeyIndex = keyIndex;
	keyInfo.mDestKeyLen = keyLen;
	memcpy(keyInfo.mDestKey, keyData, keyLen);

	result = sdkPedWriteKey(&keyInfo, &checkValue);
	TraceExt(keyData, keyLen, "[pedPlainKeyInject::keyLen(%d)result[%d]]", keyLen, result);
	return result;
}
int pedEncryptedKeyInject(int masterIndex, int keyIndex, void *keyData, int keyLen)
{
	int result = 0;
	PedKeyInfo keyInfo = {0};
	PedKeyCheckValue checkValue = {0};

	checkValue.mCheckMode = PED_CHECK_MODE_DES;

	keyInfo.mSrcKeyType = PED_KEY_TLK;
	keyInfo.mDestKeyType = PED_KEY_TDES_TMK;
	keyInfo.mSrcKeyIndex = masterIndex;
	keyInfo.mDestKeyIndex = keyIndex;
	keyInfo.mDestKeyLen = keyLen;
	memcpy(keyInfo.mDestKey, keyData, keyLen);

	result = sdkPedWriteKey(&keyInfo, &checkValue);
	TraceExt(keyData, keyLen, "[masterKeyInject::keyLen(%d)result[%d]]", keyLen, result);
	return result;
}
int pedMasterKeyInject(int mKeyId, void *keyData, int keyLen)
{
	int result = 0;
	PedKeyInfo keyInfo = {0};
	PedKeyCheckValue checkValue = {0};

	keyInfo.mSrcKeyType = 0; 	// Plain
	keyInfo.mDestKeyType = PED_KEY_TDES_TMK;
	keyInfo.mSrcKeyIndex = 0;
	keyInfo.mDestKeyIndex = mKeyId;
	keyInfo.mDestKeyLen = keyLen;
	memcpy(keyInfo.mDestKey, keyData, keyLen);

	result = sdkPedWriteKey(&keyInfo, &checkValue);
	TraceExt(keyData, keyLen, "[mKeyInject::keyLen(%d)result[%d]]", keyLen, result);
	return result;
}
int pedWorkingKeyInject(int mKeyId, SDK_PED_KEY_TYPE destKeyType, int wKeyId, void *keyData, int keyLen)
{
	int result = 0;
	PedKeyInfo keyInfo = {0};
	PedKeyCheckValue checkValue = {0};

	checkValue.mCheckMode = PED_CHECK_MODE_DES;

	keyInfo.mSrcKeyType = PED_KEY_TDES_TMK;
	keyInfo.mDestKeyType = destKeyType;
	keyInfo.mSrcKeyIndex = mKeyId;
	keyInfo.mDestKeyIndex = wKeyId;
	keyInfo.mDestKeyLen = keyLen;
	memcpy(keyInfo.mDestKey, keyData, keyLen);

	result = sdkPedWriteKey(&keyInfo, &checkValue);
	TraceExt(keyData, keyLen, "[wKeyInject::keyLen(%d)result[%d]]", keyLen, result);
	return result;
}
int pedMacKeyInject(int mKeyId, int wKeyId, void *keyData, int keyLen)
{
	return pedWorkingKeyInject(mKeyId, PED_KEY_TAK, wKeyId, keyData, keyLen);
}
int pedPinKeyInject(int mKeyId, int wKeyId, void *keyData, int keyLen)
{
	return pedWorkingKeyInject(mKeyId, PED_KEY_TDES_TPK, wKeyId, keyData, keyLen);
}
int pedDataKeyInject(int mKeyId, int wKeyId, void *keyData, int keyLen)
{
	return pedWorkingKeyInject(mKeyId, PED_KEY_TDK, wKeyId, keyData, keyLen);
}
int pedGetKcv(SDK_PED_KEY_TYPE keyType, unsigned char keyIndex, unsigned char *kcv)
{
    int result = SDK_PED_ERR_BASE;
    u32 keyGroup = 0;
    PedKeyCheckValue kcvOut = { 0 };

    result = sdkPedGetKcv(keyGroup, keyType, keyIndex, &kcvOut);
    if (result == SDK_PED_OK)
        memcpy (kcv, kcvOut.mCheckBuf, 4);
}
int pedEncrypt(int wKeyId, void *buffer, int bufLen, void *encryptedData)
{
	int result = 0;
	u32 keyGroup = 0;
	PedAccountData accData = { 0 };

	result = sdkPedEncryptAccountData(keyGroup, PED_KEY_TDK, wKeyId, PED_ACCOUNTALG_TDES_ENC_ECB, 0, 0, buffer, bufLen, &accData);
	memcpy (encryptedData, accData.mAccountBlockData, accData.mAccountDataLen);

	return result;
}
int pedDecrypt(int wKeyId, void *buffer, int bufLen, void *decryptedData)
{
	int result = 0;
	u32 keyGroup = 0;
	PedAccountData accData = { 0 };

	TraceExt(buffer, bufLen, "[accDecrypt::buffer(%d)]", bufLen);
	result = sdkPedEncryptAccountData(keyGroup, PED_KEY_TDK, wKeyId, PED_ACCOUNTALG_TDES_DEC_ECB, 0, 0, buffer, bufLen, &accData);
	memcpy (decryptedData, accData.mAccountBlockData, accData.mAccountDataLen);
	TraceExt(accData.mAccountBlockData, accData.mAccountDataLen, "[accDecrypt::mAccountBlockData(%d)result[%d]]", accData.mAccountDataLen, result);

	return result;
}
int pedClearKeys(int clrMaster, int keyLen)
{
	int result = 0;
	unsigned char zKey[24] = { 0x1C };

	if (clrMaster == 1)
	{
		result = pedMasterKeyInject(TMK_INDEX, zKey, keyLen);
		TraceTxt("clearKeys::masterKeyInject[%d]", result);
	}
	result = pedMacKeyInject(TMK_INDEX, TAK_INDEX, zKey, keyLen);
	TraceTxt("clearKeys::macKeyInject[%d]", result);
	result = pedPinKeyInject(TMK_INDEX, TPK_INDEX, zKey, keyLen);
	TraceTxt("clearKeys::pinKeyInject[%d]", result);
	result = pedDataKeyInject(TMK_INDEX, TDK_INDEX, zKey, keyLen);
	TraceTxt("clearKeys::dataKeyInject[%d]", result);

	return result;
}
int pedGetMacBytes(int keyIndex, int keyLen, u8* data, s32 dataLen, u8* mac)
{
	int result = 0;
	u32 keyGroup = 0;
	PedMacData macData = {0};
    SDK_PED_MAC_MODE mode = (keyLen == 8) ? PED_MAC_X99 : PED_MAC_X919;

	result = sdkPedGetMac(keyGroup, PED_KEY_TAK, keyIndex, mode, 0, 0, data, dataLen, &macData); // PED_MAC_X99, PED_MAC_X919
	memcpy (mac, macData.mMacBlockData, macData.mMacDataLen);
	TraceExt(mac, 8, "&&& sdkPedGetMac[%d] : ", result);

	return result;
}
int pedGetMacAscii(int keyIndex, int keyLen, u8* data, s32 dataLen, u8* mac)
{
	int result = 0;
	u8 tmpMac[8] = { 0 };

	result = pedGetMacBytes(keyIndex, keyLen, data, dataLen, tmpMac);

	pubBytesToHexString(tmpMac, 4, (char*)mac);

	TraceExt(mac, 8, "getMacAscii [%s] Result[%d]", mac, result);

	return result;
}
static int pinKeyGet(void)
{
	int key = kbGetKey();
    if (key > 0)
   		sysBeep();
    return key;
}
static int appGetPin(void)
{
    int kv = 0;
    int ret = PIN_NONE;

	kv = pinKeyGet();	

    switch (kv)
    {
    case KEY_VALUE_UP:
        ret = PIN_NUM;
        break;

    case KEY_VALUE_CLEAR:
        ret = PIN_CLEAR;
        break;

    case KEY_VALUE_ENTER:
        ret = PIN_ENTER;
        break;

    case KEY_VALUE_ESC:
        ret = PIN_ESC;
        break;

    case KEY_VALUE_FUNCTION:
    case KEY_VALUE_DOWN:
        ret = PIN_ERR;
        break;

    default:
        ret = PIN_NONE;
        break;
    }

    return ret;
}
int getPinBlock (const u8 *dataIn, u32 dataInLen, int timeoutMs, u8 *dataOut)
{
  int32_t ret = 0;
    PedPinBlockData pedPinBlockData = {0};
    int32_t pinKey = 0;
    int32_t len = 0;
    int32_t minLen = 4;
    int32_t maxLen = 4;
    char disp[32] = {0};
    u32 keyGroup = 0;
    SDK_PED_KEY_TYPE pedKeyType = PED_KEY_TDES_TPK;
    SDK_PED_PIN_MODE pedPinMode = PED_PIN_ISO_9564_0;
	int x0 = 31;
	int y0 = 133;
	int width = 262;
	int height = 41;
	u8 flag = 1;
	char message[128] = { 0 };
    lv_obj_t *label;

    ret = sdkPedEnterPinInputMode(keyGroup, pedKeyType, TPK_INDEX, pedPinMode, 0, minLen, maxLen, timeoutMs);

    TraceTxt("@@ getPinBlock::sdkPedEnterPinInputMode[%d]", ret);
	if (ret == SDK_PED_OK)
    {
    	kbFlush();
    }
    else
    {
    	return SDK_ERR;
    }

	// -------------------------------------------------------------------
    // ToDo
//	if (setting.SoundVolume <= 0)
//		sdkSysSetDeviceVolume(SYS_VOLUME_TYPE_AUDIO, 5);
	// if (setting.SoundVolume > 0)
	// 	playAudioFile(WAV_ENTER_PASSWORD);
	// -------------------------------------------------------------------


	memset (message, 0x00, sizeof(message));
	getUiMessage(108, message); // Enter PIN Necessarily by Customer
    label = scrDrawRect(10, EDIT_ROW*ROW_HEIGHT, 300, ROW_HEIGHT+5, FONT_L, getMenuColor(), GRAY_COLOR, message);

    lv_obj_set_style_text_color(label, BLACK_COLOR, 0);
	while (flag)
    {
		pinKey = appGetPin();

        switch (pinKey)
        {
        case PIN_NUM:
           	TraceTxt("@@ getPinBlock::key[%02x]len[%d]minLen[%d]maxLen[%d]", pinKey, len, minLen, maxLen);
			if (len > maxLen-1)
			{
				sysBeepErr();
				continue;
			}
			disp[len++] = '*';
            lv_label_set_text_fmt(label, "%s", disp);
	        lv_refr_now(NULL);
            break;

        case PIN_CLEAR:
            memset(disp, 0X00, sizeof(disp));
            len = 0;
            lv_label_set_text_fmt(label, "%s", disp);
	        lv_refr_now(NULL);
            break;

        case PIN_ENTER:
        	TraceTxt("@@ getPinBlock::lem[%d]maxLen[%d]", len, maxLen);
            if (len < maxLen)
            {
            	TraceTxt("Where are you going to dude?!?!?!");
            	sdkSysBeepOnce();
            }
            else
            {
            	ret = SDK_OK;
            	TraceTxt("Done !");
            	sdkSysBeepOnce();
            	flag = 0;
            }
            break;

        case PIN_ESC:
            ret = SDK_ESC;
            flag = 0;
            break;

        case PIN_ERR:
            sysBeepErr();
            break;

        default:
            break;

        } // switch

   } // while (flag)

	sdkPedExitPinInputMode();

	if (ret == SDK_OK)
	{
		ret = sdkPedGetPinBlock(keyGroup, pedKeyType, TPK_INDEX, pedPinMode, 0, (u8 *)dataIn, dataInLen, &pedPinBlockData);
		memcpy(dataOut, pedPinBlockData.mPinbBockData, pedPinBlockData.mPinBlockDataLen);
		TraceExt(dataOut, pedPinBlockData.mPinBlockDataLen, "@@ getPinBlock::pinBlock [%d] @@", ret);
	}

	// -------------------------------------------------------------------
//	if (setting.SoundVolume <= 0)
//		sdkSysSetDeviceVolume(SYS_VOLUME_TYPE_AUDIO, 0);
//	forceAudio = 0;
    // -------------------------------------------------------------------

    return ret;
}

int pedTest(void)
{
	int result = 0;
    // MASTER : 8f 16 1c 2b 5f 0e 89 1f d9 43 01 3b c2 d8 59 09
	unsigned char uMasterKey[16] = { 0x8F, 0x16, 0x1C, 0x2B, 0x5F, 0x0E, 0x89, 0x1F,
									0xD9, 0x43, 0x01, 0x3B, 0xC2, 0xD8, 0x59, 0x09};
	unsigned char uMacKey[] = { 0xC8, 0xB8, 0xB0, 0x8C, 0x46, 0xFB, 0x9C, 0x39, 
                                0xAE, 0xC5, 0x24, 0x81, 0xD1, 0x11, 0x5E, 0x54 };

	char buffer[512] = { 0 };
	unsigned char data[256] = { 0 };
	unsigned char mac[8] = { 0 };
	char pan[16+1] = { 0 };
	unsigned char bcdPan[8] = { 0 };
	unsigned char pin[8] = { 0 };
    int length = 0;

	pedMasterKeyInject(TMK_INDEX, uMasterKey, 16);
	pedMacKeyInject(TMK_INDEX, TAK_INDEX, uMacKey, 16);

	strcpy (buffer, "01102038010002c10001930000000024181610100700083030333032343336383933303030303030303037343133383301062331cad3ca2081d1cfc7ceca20d3c8d25c4a554a4a49494b0432205c200934393130393030353711353337343631333739373303363131023920274349523337303138303030303030303030303237373430333132390349363015503230323431303037313831363130");
    length = strlen(buffer)/2;
	pubHexStringToBytes(buffer, length, data);
	TraceExt(data, length, "[data(%d)]", length);
	result = pedGetMacBytes(TAK_INDEX, 16, data, length, mac);
	/*
	MAC:           E3D5E8C8334042F6
	Truncated MAC: E3D5E8C8
	*/


	return result;
}
/***************************************************************************/
static int getSimId (s8 *simid)
{
    u32 timeOut = 10 * 1000;
    s32 ret = 0;
    s32 t1, t2 = 0;

    t1 = sdkSysGetTicks();
    t2 = t1;
    while (1)
    {
        if (KEY_VALUE_ESC == kbGetKey())
            break;

        if (sdkSysIsTimerEnd(t2, 1000))
        {
            t2 = sdkSysGetTicks();
            ret = sdkCellularIoctl(SDK_CELLULAR_CHECK_SIM_CARD_ID, (uintptr_t)simid, 0);
            TraceTxt("ret:%d, simid:%d", ret, *simid);
            if (SDK_CELLULAR_OK == ret && *simid >= 0)
            {
                return SDK_CELLULAR_OK;
            }
        }

        if (sdkSysIsTimerEnd(t1, timeOut))
        {
            return SDK_CELLULAR_ERR_TIMEOUT;
        }
        sdkSysSleep(5);
    }
    return SDK_CELLULAR_ERR_BASE;
}
static s32 switchSimCardId(s8 srcID, s8 dstID)
{
    s32 ret;

    if (srcID == dstID)
    {
        return SDK_CELLULAR_OK;
    }

    sdkCellularClose();

    ret = sdkCellularIoctl(SDK_CELLULAR_CHANGE_SIM_CARD_ID, (u8)dstID, 0);
    TraceTxt("change %d -> %d , ret:%d", srcID, dstID, ret);

    sdkCellularOpen(NULL);

    return ret;
}
int checkSimCardStatus(void)
{
    return sdkCellularIoctl(SDK_CELLULAR_SIM_CARD_STATUS, 0, 0); // 1-Double 0-Single
}
int commSetMode(SOCKET_ROUTE commMode, int arg)
{
    int result = 0;
    setting.connectionType = commMode;

    sdkNetSetRoute(commMode);

    if (commMode == SOCKET_ROUTE_CELLULAR)
    {
        unsigned int gprsTimer = 4;
        int overtime = 30 * 1000;
        int curSimId = -1;
        int simStatus = -1;
        int chkSim = -1;

        result = sdkWifiClose();
        TraceTxt("-------------- sdkWifiClose [%d]", result);



        TraceTxt("-------------- sdkCellularOpen ... ");
        sysTimerSet(gprsTimer, overtime);
        do 
        {
            result = sdkCellularOpen(NULL);
            // TraceTxt("-------------- sdkCellularOpen [%d]", result);

            if (sysTimerCheck(gprsTimer) <= 0)
            {
                TraceTxt("-------------- sdkCellularOpen : TimeOut Elapsed!!!");
                break;
            }
            sysSleep(100);            

        } while (result != SDK_CELLULAR_OK);
        TraceTxt("-------------- sdkCellularOpen [%d]", result);




		if (setting.currentSimId < 0)
			setting.currentSimId = 0;
        TraceTxt("-------------- setting.currentSimId [%d]", setting.currentSimId);

        simStatus = checkSimCardStatus();
        TraceTxt("-------------- simStatus [%d]", simStatus);
        if (simStatus >= 0) // 1-Double 0-Single
        {
            if (arg >= 0)
            {
                curSimId = arg;
            // }
            // else
            // {
            //     result = getSimId(&curSimId);
            //     TraceTxt("-------------- getSimId(%d) [%d]", curSimId, result);
            // }
            
            // if (curSimId != setting.currentSimId)
            // {
                result = switchSimCardId(setting.currentSimId, curSimId);
                TraceTxt("-------------- [%d] = switchSimCardId(%d, %d)", result, setting.currentSimId, curSimId);
            }
        }

        chkSim = sdkCellularIoctl(SDK_CELLULAR_CTL_CHECKSIM, curSimId, 0);
        TraceTxt("-------------- [%d] = sdkCellularIoctl(SDK_CELLULAR_CTL_CHECKSIM, %d, 0) ... ", chkSim, curSimId);
        if (SDK_CELLULAR_ERR_SIM == chkSim)
        {
            result = sdkCellularClose();
            TraceTxt("-------------- sdkCellularClose [%d]", result);
            TraceTxt ("sim card not insert");
            return SDK_CELLULAR_ERR_SIM;
        }


        // TraceTxt("-------------- sdkCellularOpen ... ");
        // sysTimerSet(gprsTimer, overtime);
        // do 
        // {
        //     result = sdkCellularOpen(NULL);
        //     // TraceTxt("-------------- sdkCellularOpen [%d]", result);

        //     if (sysTimerCheck(gprsTimer) <= 0)
        //     {
        //         TraceTxt("-------------- sdkCellularOpen : TimeOut Elapsed!!!");
        //         break;
        //     }
        //     sysSleep(100);            

        // } while (result != SDK_CELLULAR_OK);
        // TraceTxt("-------------- sdkCellularOpen [%d]", result);

    }
    else
    {        
        result = sdkCellularClose();
        TraceTxt("-------------- sdkCellularClose [%d]", result);
        result = sdkWifiOpen();
		TraceTxt("-------------- sdkWifiOpen [%d]", result);

    }
	pubSaveSetting();

    return result;
}
SOCKET_ROUTE commGetMode(void)
{
    return setting.connectionType;
}
static s32 queryPPPStatus()
{
    s32 ret = SDK_EQU;
    SOCKET_ROUTE mode = sdkNetGetRoute();
    if (mode == SOCKET_ROUTE_CELLULAR)
    {
        ret = sdkCellularGetPPPStatus();
		TraceTxt("sdkCellularGetPPPStatus is [%d]", ret);
        if (CELLULAR_PPP_SUCCESS == ret)
        {
            ret = SDK_OK;
        }
        else if (CELLULAR_PPP_READY == ret)
        {
            int res = sdkCellularStartPPPLogin(NULL, NULL, NULL, NULL);			
            ret = SDK_EQU;
			TraceTxt("sdkCellularStartPPPLogin is [%d][%d]", res, ret);
        }
        else if (CELLULAR_PPP_FAIL == ret)
        {
            ret = SDK_ERR;
        }
        else
        {
            ret = SDK_EQU;
        }
    }
    else
    {
        ret = sdkWifiGetConnectAPStatus();
        if (ret == WIFI_CONNECT_AP_SUCCESS)
        {
            ret = SDK_OK;
        }
        else
        {
            ret = SDK_EQU;
        }
    }

    return ret;
}
s32 commCreatePPP(u32 overtime, bool hideCommDisp)
{
    s32 ret = 0;
    u32 timeId = 0;

    if (!hideCommDisp)
    {
        // ToDo : ui_processing(_("Registering network"));
    }

    timeId = sdkSysGetTicks();
    while (1)
    {
        if(SDK_CELLULAR_ERR_SIM == sdkCellularIoctl(0,0,0))
        {
            // ToDo : ui_fail(lv_scr_act(), _("SIM card not inserted"));
            return SDK_ERR;
        }

        if (sdkSysIsTimerEnd(timeId, overtime))
        {
            ret = SDK_TIME_OUT;
            break;
        }
        ret = queryPPPStatus();
        if (SDK_EQU != ret)
        {
            break;
        }
        sdkSysSleep(5);
    }
    
	TraceTxt("commCreatePPP yet is [%d]", ret);

    switch (ret)
    {
        case SDK_OK:
        case SDK_ESC:
			TraceTxt ("queryPPPStatus()==>[%d]", ret);
            return ret;

        default:
            TraceTxt ("queryPPPStatus()==>[%d]", ret);
            return ret;
    }
}
static s32 syncCreateLink(s32 *socketID, SDK_SOCKET_TYPE socketType, char *swip, char *swport, bool showDisp)
{
    s32 ret;
    u32 timeId = 0, timeSec = 0, timeSecId = 0, timeout = 60 * 1000;
    u32 retryCount = 4;
    SockAddr sockAddr = {0};
	char swIp[32];
	char swPort[8];

    if (NULL == swip || NULL == swport || strlen(swip) == 0 || strlen(swport) == 0)
    {
        return SDK_PARA_ERR;
    }

	pubRemoveLeadingZero(swport, swPort);
	pubRemoveIpAddressLeadingZero(swip, strlen(swip), swIp);

    if (*socketID > 0)
    {
        ret = sdkNetGetSocketStatus(*socketID);
        if (SOCKET_STATUS_CONNECTED == ret)
        {
            // LOG_D("sdkNetGetSocketStatus:%d,socketID:%d\r\n", ret, *socketID);
            return SDK_OK;
        }
    }

    timeId = sdkSysGetTicks();

    memset(&sockAddr, 0, sizeof(sockAddr));
    sdkNetAddrSet(&sockAddr, swIp, sdkatoi(swPort));

    ret = sdkNetCreateSocket(&sockAddr, socketType);
	TraceTxt("sdkNetCreateSocket ret [%d]", ret);
    if (ret <= 0)
    {
        return SDK_NET_ERR_BASE;
    }

    if(showDisp)
    {
        // ToDo : ui_processing(_("Connecting"));
    }

    timeId = sdkSysGetTicks();

    *socketID = ret;
	TraceTxt("socketID is [%d]", *socketID);
        
    while (1)
    {
        ret = sdkNetGetSocketStatus(*socketID);
       TraceTxt ("sdkNetGetSocketStatus ret [%d]", ret);

        if (ret == SOCKET_STATUS_CONNECTED)
        {
            ret = SDK_OK;
            break;
        }
        else if (ret != SOCKET_STATUS_CONNECTING)
        {            
            ret = SDK_ERR;
            break;
        }

        if (sdkSysIsTimerEnd(timeSecId, 1000))
        {
            timeSec++;
            timeSecId = sdkSysGetTicks();
            TraceTxt ("(%d) syncCreateLink[%s, %s]=>[%d]", timeSec, swIp, swPort, ret);
        }

        if (sdkSysIsTimerEnd(timeId, timeout))
        {
            TraceTxt ("create link timeout !!! timeout [%d] retryCount [%d]", timeout, retryCount);
            ret = SDK_TIME_OUT;
            //            sdkNetCloseSocket(*socket);
            break;
        }
    }
    sdkKeyClear();
    

    if (ret != SDK_OK)
    {
        sdkNetCloseSocket(*socketID);
        *socketID = 0;
    }

    return ret;
}
s32 commSetup(s32 *socketID, char *ascip, char *ascport, bool mHideCommuDisp)
{
    u32 commPPPTimeout = 0;
    s32 ret = 0;

    ret = commCreatePPP(COMMU_TIMEOUT, mHideCommuDisp);
	TraceTxt("CommCreatePPP ret [%d]", ret);
    if (ret != SDK_OK)
    {        
        return ret;
    }

    //    LOG_D("create link ip = %s port = %s \r\n", ascip, ascport);

    ret = syncCreateLink(socketID, setting.connectionType, ascip, ascport, mHideCommuDisp);
    if (ret == SDK_ESC || ret == SDK_OK)
    {
        return ret;
    }
    TraceTxt("syncCreateLink err ret [%d]", ret);

    return ret;
}
void commGetSimId(s8 *simId)
{
    u32 timeOut = 10 * 1000;
    s32 ret = 0;
    s32 t1, t2 = 0;

    t1 = sdkSysGetTicks();
    t2 = t1;
    while (1)
    {
        if(sdkSysIsTimerEnd(t2, 1000))
        {
            t2 = sdkSysGetTicks();
            ret = sdkCellularIoctl(SDK_CELLULAR_CHECK_SIM_CARD_ID, (uintptr_t)simId, 0);
            TraceTxt("ret [%d] simid [%d]", ret, *simId);
            if (SDK_CELLULAR_OK == ret && *simId >= 0)
            {
                return;
            }
        }

        if(sdkSysIsTimerEnd(t1, timeOut))
        {
            break;
        }
        sdkSysSleep(5);
    }
}
void commGetGprsStationInfo(BaseStationInfo *stInfo)
{
    sdkCellularGetBaseStationInfo(stInfo);
}
void commGetWirelessInfo(wireless_net_info_t *netInfo)
{
    sdkCellularIoctl(DDI_GPRS_GET_NET_INFO, (uintptr_t)netInfo, 0);
}
int commGetModuleInfo(char *imei)
{
    int result = 0;
    ModuleInfo moduleInfo = { 0 };
    result = sdkCellularGetModuleInfo(&moduleInfo);
    if (result == SDK_CELLULAR_OK)
	    strcpy (imei, moduleInfo.mImei);
    return result;
}
int commGetSimInfo(char *imsi)
{
    int result = 0;
    SimInfo simInfo = { 0 };
    result = sdkCellularGetSimInfo(&simInfo);
    if (result == SDK_CELLULAR_OK)
	    strcpy (imsi, simInfo.mImsi);
    return result;
}
static void commSortApInfo(WifiAPInfo *apInfo, int num)
{
    int i, j;
    WifiAPInfo temp = {0};
    wifi_wpa_status_t currentApInfo = {0};

    for (i = 0; i < num - 1; i++)
    {
        for (j = 0; j < num - 1 - i; j++)
        {
            if (apInfo[j].mRssi < apInfo[j + 1].mRssi)
            {
                memcpy(&temp, &apInfo[j], sizeof(WifiAPInfo));
                memcpy(&apInfo[j], &apInfo[j + 1], sizeof(WifiAPInfo));
                memcpy(&apInfo[j + 1], &temp, sizeof(WifiAPInfo));
            }
        }
    }

    sdkWifiIoctl(WIFI_IOCTL_GETWPASTATUS, (uintptr_t)&currentApInfo, 0);
    // put current connection wifi first
    for (i = 1; i < num; i++)
    {
        if ((strcmp(apInfo[i].mSsid, currentApInfo.ssid) != 0))
        {
            continue;
        }

        memset(&temp, 0x00, sizeof(WifiAPInfo));
        memcpy(&temp, &apInfo[i], sizeof(WifiAPInfo));

        memset(&apInfo[i], 0x00, sizeof(WifiAPInfo));
        memcpy(&apInfo[i], &apInfo[0], sizeof(WifiAPInfo));

        memset(&apInfo[0], 0x00, sizeof(WifiAPInfo));
        memcpy(&apInfo[0], &temp, sizeof(WifiAPInfo));
        break;
    }
}
s32 libAscToBcd(u8 *pbcDest, const char *pasSrc, u32 siSrclen)
{
    u32 i = 0;
    u8 high = 0, low = 0;

    if ((NULL == pasSrc) || (NULL == pbcDest) || (siSrclen < 0))
    {

        return SDK_PARA_ERR;
    }

    for (i = 0; i < siSrclen; i++)
    {
        if ((pasSrc[i] < '0') || ((pasSrc[i] > '9') && (pasSrc[i] < 'A')) || ((pasSrc[i] > 'F') && (pasSrc[i] < 'a')) || (pasSrc[i] > 'f'))
        {
            return SDK_PARA_ERR;
        }
    }

    for (i = 0; i < siSrclen; i++)
    {

        if ((*(pasSrc + i) >= 0x61) && (*(pasSrc + i) <= 0x66))
        {
            high = (u8)(*(pasSrc + i) - 0x57);
        }
        else if ((*(pasSrc + i) >= 0x41) && (*(pasSrc + i) <= 0x46))
        {
            high = (u8)(*(pasSrc + i) - 0x37);
        }
        else if ((*(pasSrc + i) >= 0x30) && (*(pasSrc + i) <= 0x39))
        {
            high = (u8)(*(pasSrc + i) - 0x30);
        }
        else
        {
            high = 0x00;
        }

        i++;

        if (i < siSrclen)
        {
            if ((*(pasSrc + i) >= 0x61) && (*(pasSrc + i) <= 0x66))
            {
                low = (u8)(*(pasSrc + i) - 0x57);
            }
            else if ((*(pasSrc + i) >= 0x41) && (*(pasSrc + i) <= 0x46))
            {
                low = (u8)(*(pasSrc + i) - 0x37);
            }
            else if ((*(pasSrc + i) >= 0x30) && (*(pasSrc + i) <= 0x39))
            {
                low = (u8)(*(pasSrc + i) - 0x30);
            }
            else
            {
                low = 0x00;
            }
        }
        else
        {
            i--;
            low = 0x00;
        }
        *(pbcDest + i / 2) = (high << 4) | low;
    }

    return (siSrclen + 1) / 2;
}
static void encodeSsid(char *src, u32 srcLen)
{
    char temp[128] = {0};
    char *tok = "\\x";
    int i = 0, j = 0;

    for (i = 0; i < strlen(src);)
    {
        if (0 == memcmp(src + i, tok, strlen(tok)))
        {
            libAscToBcd(&temp[j++], src + i + strlen(tok), 2);
            i += 4;
        }
        else
        {
            temp[j++] = src[i++];
        }
    }

    memset(src, 0, srcLen);
    memcpy(src, temp, j);

    //strip the ""
    if(src[0] == '"' && src[strlen(src) - 1] == '"')
    {
        memset(temp, 0, sizeof(temp));
        snprintf(temp, sizeof(temp), "%s", src);

        memset(src, 0, srcLen);
        memcpy(src, temp + 1, strlen(temp) - 2);
    }
}
static void commFilterEmptySSID(WifiAPInfo *wifiApInfo, u32 *num)
{
    WifiAPInfo *tempInfo = NULL;
    s32 i = 0, j = 0;
    u32 tempNum = 0;

    if (!wifiApInfo || !num)
    {
        return;
    }

    tempNum = *num;
    tempInfo = sdkSysGetMem(sizeof(WifiAPInfo) * tempNum);
    memset(tempInfo, 0, sizeof(WifiAPInfo) * tempNum);

    memcpy(tempInfo, wifiApInfo, sizeof(WifiAPInfo) * tempNum);

    for (i = 0; i < tempNum; i++)
    {
        TraceTxt("*  tempInfo[%d].mSsid is [%s]", i, tempInfo[i].mSsid);
        encodeSsid(tempInfo[i].mSsid, sizeof(tempInfo[i].mSsid));
        TraceTxt("** tempInfo[%d].mSsid is [%s]", i, tempInfo[i].mSsid);
        if (strlen(tempInfo[i].mSsid) > 0 && tempInfo[i].mSecMode != 0)
        {
            memcpy(&wifiApInfo[j], &tempInfo[i], sizeof(WifiAPInfo));
            j++;
        }
    }

    sdkSysFreeMem(tempInfo);
    *num = (u32)(j);
}
s32 commScanWifiAp(WifiAPInfo *apInfos, u32 *scanApNum)
{
    s32 ret;
    s32 key = 0;
    s32 timeID = 0;
    u8 scanning = 0;
    u32 timeout = 15 * 1000;

    kbWaitKeys(KEY_MASK_ESC, 1000);

    timeID = sdkSysGetTicks();
    while (1)
    {
        if(scanning == 0)
        {
            ret = sdkWifiStartScanAP(apInfos, *scanApNum);
            if (ret == SDK_WIFI_OK)
            {
                scanning = 1;
            }
        }

        key = kbGetKey();
        if (KEY_VALUE_ESC == key)
        {
            return key;
        }

        if (sdkSysIsTimerEnd(timeID, timeout))
        {
            TraceTxt("scan ap timeout!");
            return SDK_TIME_OUT;
        }

        ret = sdkWifiGetScanAPStatus(scanApNum);
        if (ret == WIFI_SCAN_AP_SUCCESS && *scanApNum >= 1)
        {
            ret = sdkWifiGetScanApInfos(apInfos, scanApNum);
            break;
        }

        sdkSysSleep(100);
    }

    if(ret == SDK_WIFI_OK)
    {
        // for (u32 i = 0; i < *scanApNum; i++)
        // {
        //     char* ssid = apInfos[i].mSsid;
        //     int writePos = 0;
        //     int len = strlen(ssid);
            
        //     for (int j = 0; j < len; j++)
        //     {
        //         unsigned char c = (unsigned char)ssid[j];
        //         if (c == 0xC2 && j + 1 < len && (unsigned char)ssid[j + 1] == 0xA0)
        //         {
        //             j++; // پرش از Non-Breaking Space
        //             continue;
        //         }
        //         else if (c >= 0x20 && c <= 0x7E)
        //         {
        //             ssid[writePos++] = c;
        //         }
        //     }
        //     ssid[writePos] = '\0';
        // }
        
        commSortApInfo(apInfos, *scanApNum);
        commFilterEmptySSID(apInfos, scanApNum);
        return SDK_OK;
    }
    else
    {
        return SDK_ERR;
    }
}
s32 commPollWifiConnectStatus(void)
{
    s32 key, ret;
    u32 timeout = 30 * 1000;
    u32 timeID = 0;

    timeID = sdkSysGetTicks();
    while (1)
    {
        key = pubKeyGet(FALSE);
        if (KEY_VALUE_ESC == key)
        {
            ret = KEY_VALUE_ESC;
            break;
        }

        if (sdkSysIsTimerEnd(timeID, timeout))
        {
            LOG_D("sdkWifiGetConnectAPStatus timeout [%d]", ret);
            ret = SDK_TIME_OUT;
            break;
        }

        ret = sdkWifiGetConnectAPStatus();  
        // TraceTxt("[%d] = sdkWifiGetConnectAPStatus()", ret);      
        if (ret == WIFI_CONNECT_AP_SUCCESS)
        {
            TraceTxt("sdkWifiGetConnectAPStatus succeed [%d]", ret);
            ret = SDK_OK;
            break;
        }
        else if(ret == WIFI_CONNECT_AP_ERR)
        {
            TraceTxt("sdkWifiGetConnectAPStatus failed [%d]", ret);
            ret = SDK_ERR;
            break;
        }
        sdkSysSleep(10);
    }

    if(ret != SDK_OK)
    {
        sdkWifiDisConnectAP();
    }

    return ret;
}
void commGetWifiInfo(wifi_net_info_t *wpaStatus, s32 *rssi)
{
    sdkWifiIoctl(WIFI_IOCTL_GET_NET_INFO, (uintptr_t)wpaStatus, 0);
    sdkWifiGetConnectAPRssi(rssi);
}
int commOpenSocket(char *_ip, u16 _port, int _ssl, int _tms, int *socketId)
{
	s32 sockId = 0;
	SockAddr sockAddr = { 0 };
	int ret = 0;
	u32 timeSecId = 0;
	u32 timeSec = 0;
	u32 timeId = 0;    
    
	sdkNetAddrSet(&sockAddr, _ip, _port);
    sockId = sdkNetCreateSocket(&sockAddr, SOCKET_STREAM);
    TraceTxt("+++ [%d] = sdkNetCreateSocket(%s, %d)", sockId, _ip, _port);
	if (sockId <= 0)
    {
        *socketId = -1;
        return SDK_NET_ERR_BASE;
    }

	timeId = sdkSysGetTicks();
	while (1)
    {
        ret = sdkNetGetSocketStatus(sockId);
        // TraceTxt("sdkNetGetSocketStatus[%d] socketId[%d]", ret, sockId);

        if (ret == SOCKET_STATUS_CONNECTED)
        {
			TraceTxt("sdkNetGetSocketStatus[%d] socketId[%d] Connected", ret, sockId);
            ret = SDK_OK;
            break;
        }
        else if (ret != SOCKET_STATUS_CONNECTING)
        {
            TraceTxt("create link socketId[%d] error ret [%d]", sockId, ret);
            ret = SDK_ERR;
            break;
        }

        if (sdkSysIsTimerEnd(timeId, COMMU_TIMEOUT))
        {
            TraceTxt("create link timeout !!! timeout [%d]", COMMU_TIMEOUT);
            ret = SDK_TIME_OUT;
            break;
        }

        if (pubKeyGet(FALSE) == KEY_VALUE_ESC)
        {
            ret = SDK_ESC;
            break;
        }

    }

	if (ret != SDK_OK)
    {
        sdkNetCloseSocket(sockId);
		*socketId = -1;
        return ret;
    }

	*socketId = sockId;
	return SDK_OK;
}
int commOpenSsl(int socketId, char *_ip)
{
    int result = 0;
    long t0;
    long t1;
    long t2;
    unsigned char errmsg[256] = {0};
    TraceTxt("################################################################");
    TraceTxt("##### sdk_mbedtls_ssl_open(%d)", socketId);
    t0 = sysGetTicks();
    result = sdk_mbedtls_ssl_open(socketId);
    t2 = sysGetTicks();
    TraceTxt("##### [%d] = sdk_mbedtls_ssl_open lasts [%d]ms #####", result, t2-t0);
    if(result < 0)
    {
        //commCloseSocket(&socketId);
        return -1;
    }

    t1 = sysGetTicks();
    result = sdk_mbedtls_ssl_set_host_name(_ip);
    t2 = sysGetTicks();
    TraceTxt("##### [%d] = sdk_mbedtls_ssl_set_host_name(%s) lasts [%d]ms #####", result, _ip, t2-t1);

    t1 = sysGetTicks();
    result = sdk_mbedtls_ssl_handshake(errmsg, sizeof(errmsg));
    t2 = sysGetTicks();
    TraceTxt("##### [%d] = sdk_mbedtls_ssl_handshake::errmsg[%s] lasts [%d]ms #####", result, errmsg, t2-t1);
    if (result != DDI_OK)
    {
        //commCloseSocket(&socketId);
        return -2;
    }
	TraceTxt("################################################################ lasts [%d]ms", t2-t0);
    return result;
}
int commCloseSocket(int *socketId)
{
   	int result = -1;
    result = sdkNetCloseSocket(*socketId);
    TraceTxt("##### sdkNetCloseSocket(%d) result[%d] #####", *socketId, result);
    *socketId = -1;
    return result;
}
int commCloseSsl(void)
{
    int result = sdk_mbedtls_ssl_close();
    TraceTxt("##### sdk_mbedtls_ssl_close result[%d] #####", result);
    return result;
}
int commCellularConnect(void)
{
    s32 ret = SDK_OK;
    u32 timeOut = 30 * 1000;
    u32 tick = 0;
    // int curSimId = -1;

    tick = sdkSysGetTicks();
    
    TraceTxt ("------------ sdkCellularGetPPPStatus ...");
    while (1)
    {        
        u32 status = sdkCellularGetPPPStatus();
        // TraceTxt ("STATUS:[%d]", status);
        if (CELLULAR_PPP_SUCCESS == status)
        {
            TraceTxt ("------------ CELLULAR_PPP_SUCCESS [%d]", status);
            ret = SDK_OK;
            break;
        }
        else if (CELLULAR_PPP_READY == status)
        {
            TraceTxt ("------------ CELLULAR_PPP_READY [%d]", status);
            ret = sdkCellularStartPPPLogin(NULL, NULL, NULL, NULL);
            TraceTxt ("------------ sdkCellularStartPPPLogin [%d]", ret);
            if(ret != SDK_CELLULAR_OK)
            {
                ret = SDK_CELLULAR_ERR_BASE;
            }
            break;
        }
        else if (CELLULAR_PPP_FAIL == status)
        {
            int result = sdkCellularClose();
            TraceTxt("-------------- sdkCellularClose [%d]", result);
            TraceTxt ("------------ CELLULAR_PPP_FAIL [%d]", status);
            ret = SDK_ERR;
            break;
        }

        sdkSysSleep(10);
        if(sdkSysIsTimerEnd(tick, timeOut))
        {
            int result = sdkCellularClose();
            TraceTxt("-------------- sdkCellularClose [%d]", result);
            TraceTxt ("------------ Cellular timeOut [%d]", status);
            ret = SDK_TIME_OUT;
            break;
        }
        if(KEY_VALUE_ESC == sdkKeyGet())
        {
            int result = sdkCellularClose();
            TraceTxt("-------------- sdkCellularClose [%d]", result);
            TraceTxt ("------------ Cellular Cancelled [%d]", status);
            break;
        }
    
    } // while (1)
    
    return ret;
}
int commSend(int32_t *socketId, const uint8_t *data, uint32_t dataLen, uint32_t timeOut)
{
    s32 result = 0;    
    if (setting.useSsl == 0)
    {
        result = sdkNetSocketSend(*socketId, data, dataLen, timeOut);
    }
    else
    {
        result = sdk_mbedtls_ssl_send(data, dataLen);
    }
    return result;
}
int commRecv(int32_t *socketId, uint8_t *data, uint32_t dataLen)
{
    s32 result = 0;    
    if (setting.useSsl == 0)
    {
        result = sdkNetSocketRecv(*socketId, data, dataLen);
    }
    else
    {
        result = sdk_mbedtls_ssl_recv(data, dataLen);
    }
    return result;
}
/***************************************************************************/
static int rowHeight = ROW_HEIGHT;
void scrSetRowHeight(int _rowHeight)
{
    rowHeight = _rowHeight;
}

s32 scrSetScreenLight(u32 value)
{
    if (value == 0)
    {
        return SDK_PARA_ERR;
    }
    ddi_lcd_ioctl(DDI_LCD_CTL_BRIGHT, value, 0);
    return SDK_OK;
}

void scrClearScreen(void)
{
	lv_obj_clean(lv_scr_act());
}
void scrBrushScreen(void)
{
	lv_refr_now(NULL);
}
void scrDrawLine(int x, int y, int width, int height, lv_color_t color)
{
	lv_point_t line_points[2];
	lv_obj_t *line = lv_line_create(lv_scr_act());

	line_points[0].x = x;
	line_points[0].y = y;
	line_points[1].x = x+width;
	line_points[1].y = y+height;	
	lv_line_set_points(line, line_points, 2);
	lv_obj_set_style_line_color(line, color, 0);
	lv_obj_set_style_line_width(line, 1, 0);
}
void scrClearRect(int x, int y, int width, int height, lv_color_t bcolor, lv_color_t fcolor)
{	
    lv_obj_t *cont = lv_obj_create(lv_scr_act());
    lv_obj_set_style_border_width(cont, 0, 0);
    lv_obj_set_style_pad_all(cont, 0, 0);
    lv_obj_set_style_radius(cont, 5, 5);
    lv_obj_clear_flag(cont, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_size(cont, width, height);
    lv_obj_align(cont, LV_ALIGN_TOP_LEFT, x, y);
    lv_obj_set_style_border_width(cont, 3, 0);
    lv_obj_set_style_border_color(cont, bcolor, 0);
    lv_obj_set_style_bg_color(cont, BACK_COLOR, 0);

	lv_refr_now(NULL);
}
lv_obj_t *scrDrawRect(int x, int y, int width, int height, lv_font_t *font, lv_color_t bcolor, lv_color_t fcolor, char *text)
{	
    lv_obj_t *cont = lv_obj_create(lv_scr_act());
    lv_obj_set_style_border_width(cont, 0, 0);
    lv_obj_set_style_pad_all(cont, 0, 0);
    lv_obj_set_style_radius(cont, 5, 5);
    lv_obj_clear_flag(cont, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_size(cont, width, height);
    lv_obj_align(cont, LV_ALIGN_TOP_LEFT, x, y);
    lv_obj_set_style_border_width(cont, 3, 0);
    lv_obj_set_style_border_color(cont, bcolor, 0);
    lv_obj_set_style_bg_color(cont, BACK_COLOR, 0);

    lv_obj_t *label = lv_label_create(cont);
    lv_obj_set_style_text_font(label, font, 0);
    lv_obj_set_style_text_color(label, fcolor, 0);
    lv_obj_center(label);
    lv_obj_set_style_text_align(label, LV_TEXT_ALIGN_CENTER, 0);

	lv_label_set_text_fmt(label, "%s", text);
	lv_refr_now(NULL);

    return label;
}
void scrUpdateRectText(lv_obj_t *label, lv_color_t fcolor, char *text)
{	
    lv_label_set_text_fmt(label, "%s", text);
    lv_obj_set_style_text_color(label, fcolor, 0);
	lv_refr_now(NULL);
}

int scrPrint(int row, int col, char* text, int align, lv_font_t *font, lv_color_t bgcolor, lv_color_t fgcolor)
{
	int result = 0;
	int width = 320;
	int x = 0;
	int y = row * rowHeight;
	int xOffset = 0;
	int yOffset = (rowHeight == ROW_HEIGHT) ? 5 : 12; // 2

	if (align == LV_ALIGN_TOP_RIGHT)
		xOffset = -10;
	else if (align == LV_ALIGN_TOP_LEFT)
		xOffset = 10;
	else
		xOffset = 0;
    lv_obj_t *cont = lv_obj_create(lv_scr_act());
	lv_obj_set_style_pad_all(cont, 0, 0);
	lv_obj_set_style_radius(cont, 0, 0);
	lv_obj_set_style_border_width(cont, 0, 0);
	lv_obj_align(cont, LV_ALIGN_TOP_MID, x, y);
	lv_obj_set_style_bg_color(cont, bgcolor, 0);
	lv_obj_set_size(cont, width, rowHeight);

	lv_obj_t *label = lv_label_create(cont);
	lv_obj_align(label, align, xOffset, yOffset);
	lv_label_set_text(label, text);
	lv_obj_set_style_text_color(label, fgcolor, 0);
	lv_obj_set_style_text_font(label, font, 0);

	scrBrushScreen();

	return result;
}
int scrPrintTransparent(int row, int col, char* text, int align, lv_font_t *font, lv_color_t fgcolor)
{
	int result = 0;
	int width = 320;
	int x = 0;
	int y = row * rowHeight;
	int xOffset = 0;
	int yOffset = (rowHeight == ROW_HEIGHT) ? 5 : 12;

	if (align == LV_ALIGN_TOP_RIGHT)
		xOffset = -10;
	else if (align == LV_ALIGN_TOP_LEFT)
		xOffset = 10;
	else
		xOffset = 0;

	lv_obj_t *label = lv_label_create(lv_scr_act());
	lv_obj_align(label, align, xOffset, y+yOffset);
	lv_label_set_text(label, text);
	lv_obj_set_style_text_color(label, fgcolor, 0);
	lv_obj_set_style_text_font(label, font, 0);

	lv_refr_now(NULL);

	return result;
}
int scrPrintWithIndex(int row, int col, char* text, int index, int align, lv_font_t *font, lv_color_t fgcolor)
{
	int result = 0;	
	int x = 0;
	int y = row * rowHeight;
	int xOffset1 = 0;
	int xOffset2 = 0;
	int yOffset = (rowHeight == ROW_HEIGHT) ? 5 : 12;
    char txtIndex[8] = { 0 };    

    lv_obj_t *label1 = lv_label_create(lv_scr_act());

    lv_coord_t letter_space = lv_obj_get_style_text_letter_space(label1, LV_PART_MAIN);
    lv_coord_t letter_height    = lv_font_get_line_height(font);
    sprintf (txtIndex, " .%d", index);
    int txtIndexWidth = lv_txt_get_width(txtIndex, strlen(txtIndex), font, letter_space, LV_TEXT_FLAG_NONE);

	if (align == LV_ALIGN_TOP_RIGHT)
	{
		xOffset1 = -5 - txtIndexWidth;
		xOffset2 = -5;
	}
	else if (align == LV_ALIGN_TOP_LEFT)
	{
		xOffset1 = 5 + txtIndexWidth;
		xOffset2 = 5;
	}
	else
	{
		xOffset1 = 0;
		xOffset2 = 0;
	}

    

	
	lv_obj_align(label1, align, xOffset2, y+yOffset);
	lv_label_set_text(label1, txtIndex);
	lv_obj_set_style_text_color(label1, fgcolor, 0);
	lv_obj_set_style_text_font(label1, font, 0);


	lv_obj_t *label2 = lv_label_create(lv_scr_act());
	lv_obj_align(label2, align, xOffset1, y+yOffset);
	lv_label_set_text_fmt(label2, "%s", text);
	lv_obj_set_style_text_color(label2, fgcolor, 0);
	lv_obj_set_style_text_font(label2, font, 0);

	lv_refr_now(NULL);

	return result;
}
int setTextColorWithIndex(int idx, int veryFirstItemsCount, lv_color_t fgcolor, int refresh)
{
    lv_label_t *label10 = lv_obj_get_child(lv_scr_act(), idx*2+veryFirstItemsCount+0); // idx*2+0);
    lv_obj_set_style_text_color(label10, fgcolor, 0);
    lv_label_t *label11 = lv_obj_get_child(lv_scr_act(), idx*2+veryFirstItemsCount+1); // idx*2+1);
    lv_obj_set_style_text_color(label11, fgcolor, 0);
    if (refresh)    lv_refr_now(NULL);
}
void scrPrintCombinedTransparent(int row, char* text1, char* text2, lv_font_t *font, lv_color_t fgcolor, int brushScreen)
{
	int x = 0;
	int y = row * rowHeight;
	int xOffset1 = -10;
	int xOffset2 = 10;
	int yOffset = (rowHeight == ROW_HEIGHT) ? 5 : 12;

 	lv_obj_t *label1 = lv_label_create(lv_scr_act());
	lv_obj_align(label1, LV_ALIGN_TOP_RIGHT, xOffset1, y+yOffset);
	lv_label_set_text(label1, text1);
	lv_obj_set_style_text_color(label1, fgcolor, 0);
	lv_obj_set_style_text_font(label1, font, 0);

	lv_obj_t *label2 = lv_label_create(lv_scr_act());
	lv_obj_align(label2, LV_ALIGN_TOP_LEFT, xOffset2, y+yOffset);
	lv_label_set_text(label2, text2);
	lv_obj_set_style_text_color(label2, fgcolor, 0);
	lv_obj_set_style_text_font(label2, font, 0);
    if (brushScreen)
        lv_refr_now(NULL);
}
int scrPrintCombined(int row, char* text1, char* text2, lv_font_t *font, lv_color_t bgcolor, lv_color_t fgcolor)
{
	int result = 0;
	int width = 320;
	int x = 0;
	int y = row * rowHeight;
	int xOffset1 = -10;
	int xOffset2 = 10;
	int yOffset = (rowHeight == ROW_HEIGHT) ? 5 : 12; // 2

    lv_obj_t *cont = lv_obj_create(lv_scr_act());
	lv_obj_set_style_pad_all(cont, 0, 0);
	lv_obj_set_style_radius(cont, 0, 0);
	lv_obj_set_style_border_width(cont, 0, 0);
	lv_obj_align(cont, LV_ALIGN_TOP_MID, x, y);
	lv_obj_set_style_bg_color(cont, bgcolor, 0);
	lv_obj_set_size(cont, width, rowHeight);

	lv_obj_t *label1 = lv_label_create(cont);
	lv_obj_align(label1, LV_ALIGN_TOP_RIGHT, xOffset1, yOffset);
	lv_label_set_text(label1, text1);
	lv_obj_set_style_text_color(label1, fgcolor, 0);
	lv_obj_set_style_text_font(label1, font, 0);

	lv_obj_t *label2 = lv_label_create(cont);
	lv_obj_align(label2, LV_ALIGN_TOP_LEFT, xOffset2, yOffset);
	lv_label_set_text(label2, text2);
	lv_obj_set_style_text_color(label2, fgcolor, 0);
	lv_obj_set_style_text_font(label2, font, 0);

	scrBrushScreen();
	TraceTxt ("text1[%s] text2[%s] ", text1, text2);

	return result;
}
void scrShowPicture(const void *src, int x, int y, int refresh)
{
    lv_obj_t *img = lv_img_create(lv_scr_act());
    lv_img_set_src(img, src);
    lv_obj_align(img, LV_ALIGN_CENTER, x, y);
    if (refresh)    lv_refr_now(NULL);
}

static lv_obj_t *lblIndex;
int scrPrintTransparentEx(int row, char* text, lv_font_t *font, lv_color_t fgcolor)
{
	int result = 0;
	int width = 320;
	int x = 0;
	int y = row * rowHeight;
	int yOffset = (rowHeight == ROW_HEIGHT) ? 5 : 12;


    if (lblIndex == NULL)
	    lblIndex = lv_label_create(lv_scr_act());
	lv_obj_align(lblIndex, LV_ALIGN_TOP_MID, 0, y+yOffset);
	lv_label_set_text(lblIndex, text);
	lv_obj_set_style_text_color(lblIndex, fgcolor, 0);
	lv_obj_set_style_text_font(lblIndex, font, 0);

	lv_refr_now(NULL);

	return result;
}
/***************************************************************************/
s32 sdkSHA1(u8 *pheSrc, u32 siLen, u8 *pheDest)
{
//    if (NULL == pheSrc || NULL == pheDest || siLen <= 0)
//    {
//
//        return SDK_PARA_ERR;
//    }
    ddi_arith_hash(pheSrc, siLen, pheDest, HASHTYPE_1);
    return SDK_OK;
}
s32 sdkSHA256(u8 *pheSrc, u32 siLen, u8 *pheDest)
{
    if (NULL == pheSrc || NULL == pheDest || siLen <= 0)
    {
        
        return SDK_PARA_ERR;
    }
    ddi_arith_hash(pheSrc, siLen, pheDest, HASHTYPE_256);
    return SDK_OK;
}
/***************************************************************************/
int sdkatoi(const char *str)
{
    int s = 0;
    bool falg = false;

    while (*str == ' ')
    {
        str++;
    }
    if (*str == '-' || *str == '+')
    {
        if (*str == '-')
            falg = true;
        str++;
    }
    while (*str >= '0' && *str <= '9')
    {
        s = s * 10 + *str - '0';
        str++;
        if (s < 0)
        {
            s = 2147483647;
            break;
        }
    }
    return s * (falg ? -1 : 1);

}
int sdkisspace(char c)
{
    if (c == '\t' || c == '\n' || c == ' ')
    {
        return 1;
    }
    else
    {
        return 0;
    }
}
int sdkisdigit(int c)
{
    return (c >= '0' && c <= '9');
}
long sdkatol(const char *nptr)
{
    int c;
    long total;
    int sign;


    while (sdkisspace((int) (unsigned char) *nptr))
        ++nptr;

    c = (int) (unsigned char) *nptr++;
    sign = c;
    if (c == '-' || c == '+')
        c = (int) (unsigned char) *nptr++;

    total = 0;

    while (sdkisdigit(c))
    {
        total = 10 * total + (c - '0');
        c = (int) (unsigned char) *nptr++;
    }

    if (sign == '-')
        return -total;
    else
        return total;
}
int toLower(int c)
{
    if (c >= 'A' && c <= 'Z')
    {
        return c + 'a' - 'A';
    }
    else
    {
        return c;
    }
}
int sdkHexStrtoi(char s[])
{
    int i;
    int n = 0;
    if (s[0] == '0' && (s[1] == 'x' || s[1] == 'X'))
    {
        i = 2;
    }
    else
    {
        i = 0;
    }
    for (; (s[i] >= '0' && s[i] <= '9') || (s[i] >= 'a' && s[i] <= 'z') || (s[i] >= 'A' && s[i] <= 'Z'); ++i)
    {
        if (toLower(s[i]) > '9')
        {
            n = 16 * n + (10 + toLower(s[i]) - 'a');
        }
        else
        {
            n = 16 * n + (toLower(s[i]) - '0');
        }
    }
    return n;
}
/***************************************************************************/
void zeros_to_stars(char *s) {
    if (!s) return;
    for (; *s; ++s) {
        if (*s == '0') *s = '*';
    }
}