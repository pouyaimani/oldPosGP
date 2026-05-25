#include "LibGlobal.h"

int isDigit(int c)
{
    return (c >= '0' && c <= '9');
}
int c2i(char ch)
{

    if (isDigit(ch))
        return ch - 48;

    if (ch < 'A' || (ch > 'F' && ch < 'a') || ch > 'f')
        return -1;

    return (ch >= 'A' && ch <= 'F') ? ch - 55 : ch - 87;
}
s32 libHex2dec(char *hex)
{
    int len;
    int num = 0;
    int temp;
    int bits;
    int i;

    len = strlen(hex);

    for (i = 0; i < len; i++)
    {
        temp = c2i(*(hex + i));
        bits = (len - i - 1) * 4;
        temp = temp << bits;
        num = num | temp;
    }

    return num;
}

static s32 isHttpResponseOk(s8 *recvBuf)
{
    char *pPtr = NULL;
    s32 errorCode = 0;

    pPtr = strstr(recvBuf, "HTTP/");
    if (NULL == pPtr)
    {
        TraceTxt("recv http format err buf = %s \r\n", recvBuf);
        return LIB_HTTP_ERR_FORMAT;
    }

    errorCode = my_atoi(pPtr + 9);
    if (errorCode != 200 && errorCode != 206)
    {
        TraceTxt("web reponse err errorCode = %d \r\n", errorCode);
        return 0 - errorCode;
    }
    return SDK_OK;
}

s32 libHttpAppendHeadInfo(HttpRequestAttr *httpRequestAttr, s8 *ip, s8 *port, u8 *data, u32 *dataLen, u32 dataMaxLen)
{
    char methodName[12] = {0};
    char contentType[128] = {0};
    char userAgent[128] = {0};
    char connection[12] = {0};
    char *httpHeadInfo = NULL;
    u32 httpHeadInfoMaxLen = 0;
    u32 headLen = 0;
    s32 ret = 0;

    httpHeadInfoMaxLen = *dataLen + 1024;
    httpHeadInfo = sdkGetMem(httpHeadInfoMaxLen);
    if (httpHeadInfo == NULL)
    {
        return LIB_HTTP_ERR_MALLOC;
    }

    memset(httpHeadInfo, 0x00, httpHeadInfoMaxLen);

    switch (httpRequestAttr->mMethod)
    {
    case HTTP_METHOD_GET:
        strcpy(methodName, "GET");
        break;

    case HTTP_METHOD_POST:
        strcpy(methodName, "POST");
        break;

    default:
        strcpy(methodName, "UNKNOWN");
        break;
    }

    switch (httpRequestAttr->mContentType)
    {
    case HTTP_CONTENT_JSON:
        strcpy(contentType, "application/json");
        break;

    case HTTP_CONTENT_TEXT:
        strcpy(contentType, "application/x-www-form-urlencoded;charset=UTF-8");
        break;

    case HTTP_CONTENT_FORM:
        strcpy(contentType, "multipart/form-data; boundary=");
        strcat(contentType, BOUNDARY);
        break;

    default:
        strcpy(contentType, "UNKNOWN");
        break;
    }

    switch (httpRequestAttr->mUserAgent)
    {
    case HTTP_AGENT_DEFAULT:
        strcpy(userAgent, "Apache-HttpClient/4.1.1 (java 1.5)");
        break;

    case HTTP_AGENT_DOWNLOAD:
        strcpy(userAgent, "GeneralDownloadApplication");
        break;

    default:
        strcpy(userAgent, "UNKNOWN");
        break;
    }

    strcpy(connection, httpRequestAttr->mTransmitAttr.mKeepLink ? "Keep-Alive" : "close");

    snprintf(httpHeadInfo, httpHeadInfoMaxLen, "%s %s HTTP/1.1\r\nHost:%s:%s\r\n", methodName, httpRequestAttr->mPath, ip, port);
    for (unsigned long long i = 0; i < sizeof(httpRequestAttr->mHeadKey) / sizeof(httpRequestAttr->mHeadKey[0]); i++)
    {
        if (httpRequestAttr->mHeadKey[i] != NULL && httpRequestAttr->mHeadVal[i] != NULL)
        {
            snprintf(httpHeadInfo + strlen(httpHeadInfo), httpHeadInfoMaxLen - strlen(httpHeadInfo), "%s: %s\r\n", httpRequestAttr->mHeadKey[i], httpRequestAttr->mHeadVal[i]);
        }
    }

    snprintf(httpHeadInfo + strlen(httpHeadInfo), httpHeadInfoMaxLen - strlen(httpHeadInfo), "Content-Type: %s\r\n", contentType);
    snprintf(httpHeadInfo + strlen(httpHeadInfo), httpHeadInfoMaxLen - strlen(httpHeadInfo), "User-Agent: %s\r\n", userAgent);
    snprintf(httpHeadInfo + strlen(httpHeadInfo), httpHeadInfoMaxLen - strlen(httpHeadInfo), "Connection: %s\r\n", connection);
    snprintf(httpHeadInfo + strlen(httpHeadInfo), httpHeadInfoMaxLen - strlen(httpHeadInfo), "Accept: %s\r\n", "*/*");
    // 当为下载文件时，data应该传Range: bytes=%d-%d
    if (httpRequestAttr->mUserAgent == HTTP_AGENT_DOWNLOAD)
    {
        snprintf(httpHeadInfo + strlen(httpHeadInfo), httpHeadInfoMaxLen - strlen(httpHeadInfo), "%s\r\n\r\n", (s8 *)data);
        memset(data, 0x00, *dataLen);
        *dataLen = strlen(httpHeadInfo);
    }
    else if (httpRequestAttr->mContentType == HTTP_CONTENT_FORM)
    {
        snprintf(httpHeadInfo + strlen(httpHeadInfo), httpHeadInfoMaxLen - strlen(httpHeadInfo), "Content-Length:%d\r\n\r\n", *dataLen);
        headLen = strlen(httpHeadInfo);
        memcpy(httpHeadInfo + headLen, data, *dataLen);
        headLen += *dataLen;
        memset(data, 0x00, *dataLen);
        *dataLen = headLen;
    }
    else
    {
        snprintf(httpHeadInfo + strlen(httpHeadInfo), httpHeadInfoMaxLen - strlen(httpHeadInfo), "Content-Length:%d\r\n\r\n", strlen((s8 *)data));
        snprintf(httpHeadInfo + strlen(httpHeadInfo), httpHeadInfoMaxLen - strlen(httpHeadInfo), "%s\r\n", (s8 *)data);
        memset(data, 0x00, *dataLen);
        *dataLen = strlen(httpHeadInfo);
    }
    if (*dataLen > dataMaxLen)
    {
        TraceTxt("err, dataLen = %d dataMaxLen = %d \r\n", *dataLen, dataMaxLen);
        ret = LIB_HTTP_ERR_SPACE;
        goto exit;
    }
    memcpy(data, httpHeadInfo, *dataLen);
    ret = SDK_OK;

exit:

    sdkFreeMem(httpHeadInfo);
    return ret;
}

static s32 onBuildHttpData(TransmitHttpData *transmitData)
{
    TransmitAddress *address = NULL;
    s8 domain[64 + 1] = {0};
    s8 port[5 + 1] = {0};
    s32 ret = 0;

    if (transmitData->mBuildHttpSendDataFunc != NULL)
    {
        if ((ret = transmitData->mBuildHttpSendDataFunc(transmitData->mHttpRequestAttr, transmitData->mSendData, transmitData->mSendDataLen,
                                                        &transmitData->mSendDataLen)) != SDK_OK)
        {
            return ret;
        }
    }

    address = transmitData->mTransmitAddress;
    snprintf(domain, sizeof(domain), "%s", address->mUseBackUp ? address->mBackupIP : address->mIP);
    snprintf(port, sizeof(port), "%s", address->mUseBackUp ? address->mBackupPort : address->mPort);

    if ((ret = libHttpAppendHeadInfo(transmitData->mHttpRequestAttr, domain, port, transmitData->mSendData,
                                     &transmitData->mSendDataLen, transmitData->mSendDataMaxLen)) != SDK_OK)
    {
        TraceTxt("append http head err ret = %d \r\n", ret);
        return ret;
    }
    if (transmitData->mHttpRequestAttr->mUserAgent != HTTP_AGENT_DOWNLOAD)
    {
        TraceTxt("send http data --->\r\n%s\r\n", transmitData->mSendData);
    }
    return SDK_OK;
}

static s32 onSendHttpDataSuccess(TransmitHttpData *transmitData)
{
    s32 ret = SDK_OK;

    // if (platform_http_get_transmit_listener()->mSendSuccessFunc != NULL)
    // {
    //     ret = platform_http_get_transmit_listener()->mSendSuccessFunc(transmitData);
    // }

    return ret;
}

static s32 onTransmitHttpStart(TransmitHttpData *transmitData)
{
    s32 ret = SDK_OK;

    // if (platform_http_get_transmit_listener()->mTransmitBefore != NULL)
    // {
    //     ret = platform_http_get_transmit_listener()->mTransmitBefore(transmitData);
    // }

    return ret;
}

static s32 onTransmitHttpEnd(TransmitHttpData *transmitData, bool sendSuccess, bool recvSuccess, s32 transmitRet)
{
    s32 ret = 0;

    if (transmitRet != SDK_OK)
    {
        return transmitRet;
    }

    /*
    if ((ret = isHttpResponseOk((s8 *)transmitData->mRevData)) != SDK_OK)
    {
        return ret;
    }
     */

    // if (platform_http_get_transmit_listener()->mTransmitEnd != NULL)
    // {
    //     ret = platform_http_get_transmit_listener()->mTransmitEnd(transmitData);
    // }

    return SDK_OK;
}

static u32 getHttpSendDataLenFunc(TransmitHttpData *transmitObject)
{
    return transmitObject->mSendDataLen;
}

static u8 *getHttpSendDataFunc(TransmitHttpData *transmitObject)
{
    return transmitObject->mSendData;
}

static u8 *getHttpRecvDataFunc(TransmitHttpData *transmitObject)
{
    return transmitObject->mRevData;
}

static void setHttpRecvDataLenFunc(TransmitHttpData *transmitObject, u32 recvDataLen)
{
    transmitObject->mRevDataLen = recvDataLen;
}

static u32 getHttpRecvDataMaxLenFunc(TransmitHttpData *transmitObject)
{
    return transmitObject->mRevDataMaxLen;
}

s32 libTransmitHttpBuildRequestAttr(HttpRequestAttr *attr, s8 *path, HttpRequestMethod method, HttpRequestContentType contentType, HttpRequestUserAgent userAgent)
{
    if (attr == NULL || path == NULL || strlen(path) == 0)
    {
        return LIB_HTTP_ERR_PARAM;
    }

    attr->mPath = sdkGetMem(strlen(path) + 1);
    if (attr->mPath == NULL)
    {
        return LIB_HTTP_ERR_MALLOC;
    }

    memset(attr->mPath, 0x00, strlen(path) + 1);
    strcpy(attr->mPath, path);
    attr->mMethod = method;
    attr->mContentType = contentType;
    attr->mUserAgent = userAgent;
    return SDK_OK;
}

void libTransmitHttpFreeRequestAttr(HttpRequestAttr *attr)
{
    if (attr == NULL || attr->mPath == NULL)
    {
        return;
    }
    sdkFreeMem(attr->mPath);
}

s32 libTransmitHttpBuildData(TransmitHttpData *data, u32 sendMaxLen, u32 recvMaxLen)
{
    if (data == NULL || sendMaxLen == 0 || recvMaxLen == 0)
    {
        return LIB_HTTP_ERR_PARAM;
    }

    data->mSendData = sdkGetMem(sendMaxLen);
    data->mRevData = sdkGetMem(recvMaxLen);

    if (data->mSendData == NULL || data->mRevData == NULL)
    {
        libTransmitHttpFreeData(data);
        return LIB_HTTP_ERR_MALLOC;
    }

    memset(data->mSendData, 0x00, sendMaxLen);
    memset(data->mRevData, 0x00, recvMaxLen);
    data->mSendDataMaxLen = sendMaxLen;
    data->mRevDataMaxLen = recvMaxLen;
    return SDK_OK;
}

void libTransmitHttpFreeData(TransmitHttpData *data)
{
    if (data == NULL)
    {
        return;
    }

    if (data->mSendData != NULL)
    {
        sdkFreeMem(data->mSendData);
        data->mSendData = NULL;
    }
    if (data->mRevData != NULL)
    {
        sdkFreeMem(data->mRevData);
        data->mRevData = NULL;
    }
}

s32 libTransmitHttpDelHeadInfo(s8 *httpData, u32 httpDataMaxLen)
{
    s8 *tempRevContentBuf = NULL;
    u32 contentLen = 0;
    u32 contentOffset = 0;
    s32 ret;

    ret = libHttpGetRecvDataContentLen(httpData, &contentLen, &contentOffset);
    if (ret != SDK_OK)
    {
        return LIB_HTTP_ERR_FORMAT;
    }
    // 去掉报文头和报文尾部数据
    tempRevContentBuf = httpData + contentOffset;
    memmove(httpData, tempRevContentBuf, contentLen);
    memset(httpData + contentLen, 0x00, httpDataMaxLen - contentLen);
    return contentLen;
}

s32 libHttpTransmit(TransmitAddress *address, HttpRequestAttr *attr, TransmitHttpData *data, BuildHttpSendDataFunc buildDataFunc)
{
    return libHttpTransmitById(NULL, address, attr, data, buildDataFunc, TRANSMIT_MODE_HTTP_NONE);
}

// این بخش جایگزین عملیات libHttpTransmitById در LibTransmitHttp.c می‌شود

s32 libHttpTransmitById(SocketInfo *socketInfo, TransmitAddress *address, HttpRequestAttr *attr, TransmitHttpData *data,
                        BuildHttpSendDataFunc buildDataFunc, TRANSMIT_MODE_HTTP transmitModeHttp)
{
    TransmitData transmitData = {0};
    TransmitCallback callback = {0};
    s32 ret;
    int retryCount = 0;
    const int MAX_RETRIES = 3;

    if (address == NULL || strlen(address->mPort) == 0 || strlen(address->mPort) == 0 || data == NULL)
    {
        return LIB_HTTP_ERR_PARAM;
    }

    data->mBuildHttpSendDataFunc = buildDataFunc;
    data->mTransmitMode = transmitModeHttp;
    data->mHttpRequestAttr = attr;
    data->mTransmitAddress = address;

    transmitData.mTransmitObject = (void *)data;
    transmitData.mGetSendDataFunc = (GetSendDataFunc)getHttpSendDataFunc;
    transmitData.mGetSendDataLenFunc = (GetSendDataLenFunc)getHttpSendDataLenFunc;
    transmitData.mGetRecvDataFunc = (GetRecvDataFunc)getHttpRecvDataFunc;
    transmitData.mGetRecvDataMaxLenFunc = (GetRecvDataMaxLenFunc)getHttpRecvDataMaxLenFunc;
    transmitData.mSetRecvDataLenFunc = (SetRecvDataLenFunc)setHttpRecvDataLenFunc;

    callback.mBuildSendData = (OnBuildSendData)onBuildHttpData;
    callback.mVerifyRecvDataFunc = libHttpIsRevComplete;
    callback.mOnTransmitStart = (OnTransmitStart)onTransmitHttpStart;
    callback.mOnTransmitEnd = (OnTransmitEnd)onTransmitHttpEnd;
    callback.mOnSendDataSuccess = (OnSendDataSuccess)onSendHttpDataSuccess;

    // سیستم تلاش مجدد برای درخواست‌های HTTP
    while (retryCount < MAX_RETRIES)
    {
        // پاکسازی بافرهای داده قبلی در تلاش‌های مجدد
        if (retryCount > 0)
        {
            TraceTxt("HTTP request retry %d of %d\r\n", retryCount + 1, MAX_RETRIES);
            // تاخیر قبل از تلاش مجدد، افزایش تصاعدی زمان انتظار
            sdkSysSleep(500 * retryCount);

            // پاکسازی داده‌های قبلی
            memset(data->mSendData, 0, data->mSendDataMaxLen);
            memset(data->mRevData, 0, data->mRevDataMaxLen);
            data->mSendDataLen = 0;
            data->mRevDataLen = 0;

            // اطمینان از بسته شدن اتصال قبلی
            if (socketInfo && socketInfo->socketId > 0)
            {
                libCommDestroyLinkById(socketInfo);
                socketInfo = NULL; // اجازه دهیم یکی جدید ایجاد شود
            }
        }

        ret = libTransmitById(socketInfo, address, &attr->mTransmitAttr, &transmitData, &callback);

        // اگر کاربر با کلید ESC عملیات را لغو کرده، از حلقه خارج می‌شویم
        if (ret == SDK_ESC)
        {
            TraceTxt("HTTP request cancelled by user\r\n");
            break;
        }

        // موفقیت، از حلقه خارج می‌شویم
        if (ret == SDK_OK)
        {
            break;
        }

        // برخی خطاها نیاز به تلاش مجدد ندارند
        if (ret == LIB_TRANSMIT_ERR_PARAM || ret == LIB_TRANSMIT_ERR_BUILD_DATA)
        {
            TraceTxt("HTTP request failed with non-retryable error: %d\r\n", ret);
            break;
        }

        // در غیر این صورت تلاش مجدد
        retryCount++;
        TraceTxt("HTTP request failed with error %d, will%s retry\r\n",
                 ret, (retryCount < MAX_RETRIES) ? "" : " not");
    }

    if (attr->mUserAgent != HTTP_AGENT_DOWNLOAD)
    {
        TraceTxt("http recv ret = %d \r\ndata = \r\n%s \r\n", ret, data->mRevData);
    }

    if (ret != SDK_OK)
    {
        TraceTxt("transmit http err after %d attempts, ret = %d \r\n", retryCount + 1, ret);
        return ret;
    }

    ret = libTransmitHttpDelHeadInfo((s8 *)data->mRevData, data->mRevDataMaxLen);
    if (ret <= 0)
    {
        TraceTxt("delete http head err, ret = %d \r\n", ret);
        return LIB_HTTP_ERR_FORMAT;
    }
    data->mRevDataLen = ret;
    return SDK_OK;
}

s32 libHttpIsRevComplete(const u8 *recvData, u32 recvLen)
{
    s32 ret;
    u32 contentLen = 0;
    u32 contentOffset = 0;

    // بررسی اولیه - آیا داده به اندازه کافی برای هدر HTTP وجود دارد؟
    if (recvLen < 16)
    {                   // حداقل هدر HTTP باید بیشتر از 16 بایت باشد
        return SDK_EQU; // بیشتر داده نیاز است
    }

    // بررسی اولیه - آیا داده‌های دریافتی پاسخ HTTP معتبر است؟
    if (!strstr((char *)recvData, "HTTP/1.1"))
    {
        TraceTxt("Invalid HTTP response format\r\n");
        return LIB_HTTP_ERR_FORMAT;
    }

    ret = libHttpGetRecvDataContentLen((s8 *)recvData, &contentLen, &contentOffset);
    if (ret == SDK_EQU)
    {
        return SDK_EQU;
    }
    else if (ret != SDK_OK)
    {
        return ret;
    }
    else
    {
        if (contentLen == 0 || (recvLen - contentOffset < contentLen))
        {
            // بررسی می‌کنیم که آیا هدرها کامل هستند
            if (strstr((char *)recvData, "\r\n\r\n"))
            {
                // هدرها کامل هستند، اما محتوا ناقص است
                if (recvLen >= contentOffset + contentLen / 2)
                {
                    // اگر حداقل نیمی از محتوا دریافت شده، می‌توانیم ادامه دهیم
                    TraceTxt("Headers complete, content partially received (%d/%d bytes)\r\n",
                             recvLen - contentOffset, contentLen);
                    // با این حال، هنوز نیاز به دریافت بیشتر داریم
                    return SDK_EQU;
                }
            }
            return SDK_EQU;
        }
        return SDK_OK;
    }
}

s32 libHttpGetRecvDataContentLen(s8 *recvBuf, u32 *contentLen, u32 *contentOffset)
{
    s8 *tempStr = NULL;
    s8 *tempContent = NULL;
    s8 asciiContentLen[6] = {0};
    s32 i = 0;

    if ((tempStr = strstr(recvBuf, "Content-Length")) != NULL)
    {
        tempContent = strstr(tempStr, "\r\n\r\n");
        if (tempContent == NULL)
        {
            return SDK_EQU;
        }
        for (i = 0; i < sizeof(asciiContentLen); i++)
        {
            // strlen("Content-Length: ") = 16
            if (tempStr[16 + i] == '\r' || tempStr[16 + i] == '\n')
            {
                break;
            }
            asciiContentLen[i] = tempStr[16 + i];
        }
        *contentLen = (u32)my_atoi(asciiContentLen);
        //\r\n\r\n，+4
        *contentOffset = tempContent - recvBuf + 4;
        return SDK_OK;
    }
    else if ((tempStr = strstr(recvBuf, "Transfer-Encoding: chunked")) != NULL)
    {
        tempContent = strstr(tempStr, "\r\n\r\n");
        if (tempContent == NULL)
        {
            return SDK_EQU;
        }

        if (strstr(tempContent + 4, "\r\n") == NULL)
        {
            return SDK_EQU;
        }
        for (i = 0; i < sizeof(asciiContentLen); i++)
        {
            // 4 is \r\n\r\n
            if (tempContent[4 + i] == '\r' || tempContent[4 + i] == '\n')
            {
                break;
            }
            asciiContentLen[i] = tempContent[4 + i];
        }
        *contentLen = (u32)libHex2dec(asciiContentLen);
        // tempContent include \r\n\r\n+asciiContentLen+\r\n, so need offset
        *contentOffset = tempContent - recvBuf + 4 + strlen(asciiContentLen) + 2;
        return SDK_OK;
    }
    else
    {
        if (strlen(recvBuf) > HEAD_MAX_LEN)
        {
            TraceTxt("err recv http header is too long --->\n%s ...\n", recvBuf);
            return LIB_HTTP_ERR_FORMAT;
        }
        else
        {
            return SDK_EQU;
        }
    }
}