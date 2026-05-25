#include "LibGlobal.h"

typedef struct
{
    u32 mCreateLinkCount;
    u32 mCreateLinkTimeouts[6];
} TransmitCreateLinkProp;

// Optimized strdup implementation
char *libStrdup(const char *s)
{
    if (!s)
        return NULL;
    size_t len = strlen(s) + 1;
    char *newStr = sdkSysGetMem(len);
    if (newStr)
    {
        memcpy(newStr, s, len);
    }
    return newStr;
}

// Optimized strtok implementation
char *libStrtok(char *str, const char *delim)
{
    static char *last;
    if (str)
        last = str;
    if (!last || !*last)
        return NULL;

    char *start = last;
    while (*last && !strchr(delim, *last))
        last++;
    if (*last)
    {
        *last = '\0';
        last++;
    }
    return start;
}

// Optimized string splitting function
int libStrSplit(const char *str, char *parts[], const char *delimiter)
{
    if (!str || !parts || !delimiter)
        return -1;

    char *copy = libStrdup(str);
    if (!copy)
        return -1;

    int count = 0;
    char *token = libStrtok(copy, delimiter);
    while (token && count < MAX_PARTS)
    {
        parts[count] = libStrdup(token);
        if (!parts[count])
        {
            for (int i = 0; i < count; i++)
                sdkSysFreeMem(parts[i]);
            sdkSysFreeMem(copy);
            return -1;
        }
        count++;
        token = libStrtok(NULL, delimiter);
    }

    sdkSysFreeMem(copy);
    return count;
}

// Parse and populate TransmitCreateLinkProp structure
static void parseTransmitCreateLinkProp(TransmitCreateLinkProp *prop)
{
    char *items[10] = {0};
    int itemCount = libStrSplit("4:32:50:50:50", items, ":");
    bool useDefault = true;

    if (itemCount > 0 && itemCount <= (sizeof(prop->mCreateLinkTimeouts) / sizeof(u32) + 1))
    {
        int expectedCount = my_atoi(items[0]);
        if (expectedCount == itemCount - 1)
        {
            prop->mCreateLinkCount = expectedCount;
            for (int i = 0; i < prop->mCreateLinkCount; i++)
            {
                prop->mCreateLinkTimeouts[i] = my_atoi(items[i + 1]);
            }
            useDefault = false;
        }
    }

    if (useDefault)
    {
        prop->mCreateLinkCount = 3;
        for (int i = 0; i < prop->mCreateLinkCount; i++)
        {
            prop->mCreateLinkTimeouts[i] = 32;
        }
    }

    for (int i = 0; i < itemCount; i++)
    {
        sdkSysFreeMem(items[i]);
    }
}

static int transmitCreateSocket(SocketInfo *socketInfo, unsigned char socketType, char *host, char *port, bool showDisp)
{
    if (!socketInfo || !host || !port)
        return SDK_ERR;

    if (socketInfo->socketId > 0)
    {
        int status = sdkNetGetSocketStatus(socketInfo->socketId);
        if (status == SOCKET_STATUS_CONNECTED)
            return SDK_OK;
        sdkNetCloseSocket(socketInfo->socketId);
        socketInfo->socketId = 0;
    }

    SockAddr sockAddr = {0};
    sdkNetAddrSet(&sockAddr, host, sdkatoi(port));
    TraceE("IP: %s, Port: %d\r\n", sockAddr.mIp, sockAddr.mPort);

    socketInfo->socketId = sdkNetCreateSocket(&sockAddr, socketType);
    if (socketInfo->socketId <= 0)
        return SDK_NET_ERR_BASE;

    TransmitCreateLinkProp prop = {0};
    parseTransmitCreateLinkProp(&prop);

    u32 timeId = sdkTimerGetId();
    int retryCount = 0;

    while (1)
    {
        int status = sdkNetGetSocketStatus(socketInfo->socketId);
        if (status == SOCKET_STATUS_CONNECTED)
            return SDK_OK;
        if (status != SOCKET_STATUS_CONNECTING)
            return SDK_ERR;

        if (kbGetKey() == KEY_VALUE_ESC)
            return SDK_ESC;

        if (sdkSysIsTimerEnd(timeId, prop.mCreateLinkTimeouts[retryCount] * 1000))
        {
            sdkNetCloseSocket(socketInfo->socketId);
            retryCount++;
            if (retryCount >= prop.mCreateLinkCount)
                return LIB_TRANSMIT_ERR_CREATE_LINK_TIMEOUT;
            timeId = sdkTimerGetId();
        }
    }
}

static void delayWithoutBlock(unsigned char sec)
{
    if (sec == 0)
        return;
    u32 ticks = sdkSysGetTicks();
    while (!sdkSysIsTimerEnd(ticks, sec * 1000))
    {
        kbGetKey();
        sdkSysSleep(5);
    }
}

static int checkPPPStatus()
{
    int ret = 0;
    int status = 0;
    static unsigned char flag = 0;

    if (SOCKET_ROUTE_CELLULAR == sdkNetGetRoute())
    {
        if (SDK_CELLULAR_ERR_SIM == sdkCellularIoctl(SDK_CELLULAR_CTL_CHECKSIM, 0, 0))
            return SDK_ESIM;

        status = sdkCellularGetPPPStatus();
        TraceTxt("STATUS:[%d]\r\n", status);

        if (CELLULAR_PPP_SUCCESS == status)
            return SDK_OK;
        if (CELLULAR_PPP_READY == status)
        {
            sdkCellularStartPPPLogin(NULL, NULL, NULL, NULL);
            return SDK_EQU;
        }
        if (CELLULAR_PPP_FAIL == status)
            return SDK_ERR;
        return SDK_EQU;
    }
    else
    {
        ret = sdkWifiGetConnectAPStatus();
        if (ret == WIFI_CONNECT_AP_SUCCESS)
        {
            delayWithoutBlock(flag);
            flag = 0;
            return SDK_OK;
        }
        if (ret == WIFI_CONNECT_AP_ING)
        {
            flag = 1;
            return SDK_EQU;
        }
        return SDK_ERR;
    }
}

// Receive data with timeout and verification
static int recvTransmitData(SocketInfo *socketInfo, unsigned char *recvBuf, int recvBufLen, u32 timeOut, bool hideView,
                            bool enableCancel, VerifyRevDataFunc verifyRevDataFunc)
{
    if (!recvBuf || recvBufLen <= 0)
        return LIB_TRANSMIT_ERR_PARAM;

    u32 commuTimerId = sdkTimerGetId();
    u32 netCheckTimerId = sdkTimerGetId();
    int rcvLen = 0;
    int consecutiveErrors = 0;
    const int MAX_CONSECUTIVE_ERRORS = 3;

    if (!hideView)
    {
        // libDispProcessing(_("Receiving"));
    }

    while (1)
    {
        // بررسی برای لغو توسط کاربر
        if (enableCancel)
        {
            int key = kbGetKey();
            if (key == SDK_KEY_ESC)
            {
                TraceTxt("User cancelled receive operation\r\n");
                return SDK_ESC;
            }
        }

        // بررسی فضای بافر
        if (rcvLen >= recvBufLen)
        {
            TraceTxt("transmit err space rcvLen = %d recvBufLen = %d \r\n", rcvLen, recvBufLen);
            return LIB_TRANSMIT_ERR_SPACE;
        }

        // بررسی وضعیت سوکت در فواصل منظم
        if (sdkTimerIsEnd(netCheckTimerId, 1000))
        {
            if (SOCKET_STATUS_CONNECTED != sdkNetGetSocketStatus(socketInfo->socketId))
            {
                TraceTxt("net connect state err - socket not connected\n");
                return LIB_TRANSMIT_ERR_LINK_BROKEN;
            }
            netCheckTimerId = sdkTimerGetId();
        }

        // دریافت داده
        int ret = sdkNetSocketRecv(socketInfo->socketId, recvBuf + rcvLen, recvBufLen - rcvLen);

        if (ret < 0)
        {
            // خطای دریافت
            consecutiveErrors++;
            TraceTxt("sdkCommRecv err . ret = %d revLen = %d\r\n", ret, rcvLen);

            if (consecutiveErrors >= MAX_CONSECUTIVE_ERRORS)
            {
                return LIB_TRANSMIT_ERR_RECV;
            }

            // تأخیر کوتاه قبل از تلاش مجدد
            sdkSysSleep(50);
            continue;
        }
        else if (ret > 0)
        {
            // دریافت موفق
            consecutiveErrors = 0;             // ریست شمارنده خطا
            netCheckTimerId = sdkTimerGetId(); // ریست تایمر بررسی شبکه

            rcvLen += ret;

            // بررسی برای تکمیل دریافت
            ret = verifyRevDataFunc(recvBuf, rcvLen);

            if (ret == SDK_EQU)
            {
                // هنوز کامل نشده، ادامه دریافت
                sdkSysSleep(10);
                continue;
            }

            // بررسی وضعیت: SDK_OK = کامل، دیگر مقادیر = خطا
            return ret == SDK_OK ? rcvLen : ret;
        }

        // بررسی برای تایم‌اوت
        if (sdkSysIsTimerEnd(commuTimerId, timeOut))
        {
            TraceTxt("Rev data timeout revLen = %d \r\n", rcvLen);
            return LIB_TRANSMIT_ERR_RECV_TIMEOUT;
        }

        // تأخیر کوتاه برای کاهش مصرف CPU
        sdkSysSleep(10);
    }
}
static int transmitCreatePPP(SocketInfo *socketInfo, u32 overtime, bool hideCommDisp)
{
    u32 timeId = sdkSysGetTicks();

    if (!hideCommDisp)
    {
    }

    while (1)
    {
        if (kbGetKey() == KEY_VALUE_ESC)
            return SDK_ESC;
        if (sdkSysIsTimerEnd(timeId, overtime))
            return SDK_TIME_OUT;

        int ret = checkPPPStatus();
        if (ret != SDK_EQU)
            return ret;

        sdkSysSleep(10);
    }
}

s32 libTransmitCreateLink(SocketInfo *socketInfo, TransmitAddress *address, TransmitAttr *attr) {
    if (!address || strlen((char *)address->mIP) == 0 || strlen((char *)address->mPort) == 0) {
        TraceTxt("commu address is empty.\r\n");
        return LIB_TRANSMIT_ERR_PARAM;
    }

    if (!socketInfo) socketInfo = &gSocketInfo;

    // پاکسازی اطلاعات سوکت قبلی اگر وجود دارد
    if (socketInfo->socketId > 0) {
        sdkNetCloseSocket(socketInfo->socketId);
        memset(socketInfo, 0, sizeof(SocketInfo));
        sdkSysSleep(50);  // تأخیر برای اطمینان از بسته شدن کامل
    }

    // ایجاد اتصال PPP
    s32 ret = transmitCreatePPP(socketInfo, 30000, attr->mHideTransmitView);
    if (ret != SDK_OK) {
        TraceTxt("transmitCreatePPP failed with error %d\r\n", ret);
        return ret;
    }

    // بررسی پشتیبان
    bool supportBackup = strlen(address->mBackupIP) > 0 && strlen(address->mBackupPort) > 0;
    bool useBackup = address->mUseBackUp;

    // تلاش اتصال با میزبان اصلی و پشتیبان
    for (int count = 0; count < 2; count++) {
        char *host = useBackup ? address->mBackupIP : address->mIP;
        char *port = useBackup ? address->mBackupPort : address->mPort;

        TraceTxt("%d connect to [%s:%s]\r\n", useBackup, host, port);
        
        // تلاش برای ایجاد سوکت با تأخیر تطبیقی
        for (int socketRetry = 0; socketRetry < 3; socketRetry++) {
            ret = transmitCreateSocket(socketInfo, attr->mSocketType, host, port, 
                                     attr->mHideTransmitView ? false : true);
            
            if (ret == SDK_OK || ret == SDK_ESC) {
                break;
            }
            
            // تأخیر افزایشی قبل از تلاش مجدد
            sdkSysSleep(200 * (socketRetry + 1));
            
            // بستن هرگونه سوکت ناقص
            if (socketInfo->socketId > 0) {
                sdkNetCloseSocket(socketInfo->socketId);
                socketInfo->socketId = 0;
            }
        }

        if (ret == SDK_ESC) {
            break;
        }
        
        if (ret == SDK_OK) {
            // ذخیره تنظیمات میزبان موفق
            address->mUseBackUp = useBackup;
            
            // تنظیم اطلاعات سوکت
            socketInfo->commMode = attr->mSocketType;
            strncpy(socketInfo->address, host, sizeof(socketInfo->address) - 1);
            socketInfo->addressPort = my_atoi(port);
            
            return SDK_OK;
        }

        // اگر پشتیبان موجود نیست، خروج از حلقه
        if (!supportBackup) break;

        // تغییر به سرور دیگر
        sdkNetCloseSocket(socketInfo->socketId);
        socketInfo->socketId = 0;
        useBackup = !useBackup;
        TraceTxt("retry transmitCreateSocket err ret = %d count = %d \r\n", ret, count);
    }

    return ret;
}

// Transmit data using the specified callback functions
// این بخش جایگزین عملیات ارسال در libTransmitById در LibTransmit.c می‌شود

s32 libTransmitById(SocketInfo *socketInfo, TransmitAddress *address, TransmitAttr *attr, TransmitData *data,
                    TransmitCallback *transmitCallback)
{
    if (!address || !attr || !transmitCallback || !transmitCallback->mBuildSendData ||
        !transmitCallback->mVerifyRecvDataFunc)
    {
        TraceTxt("transmit param err !!!\r\n");
        return LIB_TRANSMIT_ERR_PARAM;
    }

    if (!socketInfo)
        socketInfo = &gSocketInfo;

    // بررسی وضعیت سوکت موجود و بستن آن در صورت نیاز
    if (socketInfo->socketId > 0)
    {
        int status = sdkNetGetSocketStatus(socketInfo->socketId);
        if (status != SOCKET_STATUS_CONNECTED)
        {
            // بستن صریح سوکت قبلی و پاکسازی اطلاعات آن
            LOG_D("Closing stale socket %d with status %d", socketInfo->socketId, status);
            sdkNetCloseSocket(socketInfo->socketId);
            socketInfo->socketId = 0;

            // پاکسازی اطلاعات سوکت
            memset(socketInfo, 0, sizeof(SocketInfo));

            // تأخیر کوتاه برای اطمینان از بسته شدن کامل سوکت
            sdkSysSleep(50);
        }
    }

    // ایجاد اتصال جدید اگر نیاز است
    if (socketInfo->socketId <= 0)
    {
        int retry = 0;
        const int MAX_RETRIES = 3;
        s32 ret = SDK_ERR;

        while (retry < MAX_RETRIES)
        {
            ret = libTransmitCreateLink(socketInfo, address, attr);
            if (ret == SDK_OK)
            {
                break;
            }
            else if (ret == SDK_ESC)
            {
                TraceTxt("libTransmitCreateLink cancelled\r\n");
                return SDK_ESC;
            }
            else
            {
                TraceTxt("libTransmitCreateLink err retry=%d ret=%d\r\n", retry, ret);

                // تأخیر افزایشی قبل از تلاش مجدد
                sdkSysSleep(100 * (retry + 1));

                // بستن هرگونه سوکت باقیمانده
                if (socketInfo->socketId > 0)
                {
                    sdkNetCloseSocket(socketInfo->socketId);
                    socketInfo->socketId = 0;
                }

                retry++;
            }
        }

        if (ret != SDK_OK)
        {
            TraceTxt("libTransmitCreateLink err ret = %d\r\n", ret);
            return (ret == SDK_ESC) ? SDK_ESC : LIB_TRANSMIT_ERR_CREATE_LINK;
        }
    }

    // ساخت داده‌های ارسالی
    int ret = transmitCallback->mBuildSendData(data->mTransmitObject);
    if (ret <= 0)
    {
        TraceTxt("build send data error ret = %d \n", ret);
        return LIB_TRANSMIT_ERR_BUILD_DATA;
    }

    // فراخوانی رویداد شروع ارسال
    if (transmitCallback->mOnTransmitStart)
    {
        ret = transmitCallback->mOnTransmitStart(data->mTransmitObject);
        if (ret != SDK_OK)
        {
            TraceTxt("on Transmit Start error, ret = %d \n", ret);
            return ret;
        }
    }

    // دریافت اندازه داده‌های ارسالی
    u32 sendDataLen = data->mGetSendDataLenFunc(data->mTransmitObject);

    // تلاش ارسال با مکانیزم تلاش مجدد
    int sendRetry = 0;
    const int MAX_SEND_RETRIES = 2;
    while (sendRetry < MAX_SEND_RETRIES)
    {
        ret = sdkNetSocketSend(socketInfo->socketId, data->mGetSendDataFunc(data->mTransmitObject),
                               sendDataLen, 10000); // تایم‌اوت 10 ثانیه

        if (ret == sendDataLen)
        {
            // ارسال موفق
            break;
        }
        else
        {
            TraceTxt("send error, retry %d, ret = %d, expected = %d \n", sendRetry, ret, sendDataLen);

            if (ret < 0)
            {
                // خطای ارسال - بررسی وضعیت سوکت
                int status = sdkNetGetSocketStatus(socketInfo->socketId);
                if (status != SOCKET_STATUS_CONNECTED)
                {
                    // بستن سوکت و ایجاد مجدد
                    sdkNetCloseSocket(socketInfo->socketId);
                    socketInfo->socketId = 0;
                    ret = libTransmitCreateLink(socketInfo, address, attr);
                    if (ret != SDK_OK)
                        break;
                }
            }

            // تأخیر قبل از تلاش مجدد
            sdkSysSleep(100 * (sendRetry + 1));
            sendRetry++;
        }
    }

    if (sendRetry >= MAX_SEND_RETRIES || ret != sendDataLen)
    {
        TraceTxt("send error after retries, ret = %d \n", ret);

        // در صورتی که پرچم اتصال همیشه باز نیست، اتصال را ببندید
        if (!attr->mKeepLink)
        {
            libCommDestroyLinkById(socketInfo);
        }

        return LIB_TRANSMIT_ERR_SEND;
    }

    // فراخوانی رویداد موفقیت ارسال
    if (transmitCallback->mOnSendDataSuccess)
    {
        transmitCallback->mOnSendDataSuccess(data->mTransmitObject);
    }

    // دریافت داده‌ها
    ret = recvTransmitData(socketInfo, data->mGetRecvDataFunc(data->mTransmitObject),
                           data->mGetRecvDataMaxLenFunc(data->mTransmitObject), 30000, attr->mHideTransmitView,
                           attr->mEnableCancelWhenRecvData, transmitCallback->mVerifyRecvDataFunc);

    if (ret <= 0)
    {
        TraceTxt("Recv error ret = %d \n", ret);

        // در صورتی که پرچم اتصال همیشه باز نیست، اتصال را ببندید
        if (!attr->mKeepLink)
        {
            libCommDestroyLinkById(socketInfo);
        }

        return ret;
    }

    // تنظیم طول داده‌های دریافتی
    data->mSetRecvDataLenFunc(data->mTransmitObject, ret);

    // فراخوانی رویداد پایان ارسال
    if (transmitCallback->mOnTransmitEnd)
    {
        transmitCallback->mOnTransmitEnd(data->mTransmitObject, true, true, SDK_OK);
    }

    // بستن اتصال اگر نیاز است
    if (!attr->mKeepLink)
    {
        libCommDestroyLinkById(socketInfo);
    }
    else
    {
        // بررسی مجدد وضعیت سوکت برای اطمینان از صحت آن
        int status = sdkNetGetSocketStatus(socketInfo->socketId);
        if (status != SOCKET_STATUS_CONNECTED)
        {
            TraceTxt("Socket in unexpected state after transmission: %d\r\n", status);
            libCommDestroyLinkById(socketInfo);
        }
    }

    return SDK_OK;
}