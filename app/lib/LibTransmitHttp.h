#ifndef _LIB_HTTP_H_
#define _LIB_HTTP_H_

#include "LibTransmit.h"
#include "posInterface.h"

#define HEAD_MAX_LEN            4096 

#define BOUNDARY                 "----ZnGpDtePMx0KrHh_G0X99Yef9r8JZsRJSXC----"

#define LIB_HTTP_ERR_BASE                   (-10300)
#define LIB_HTTP_ERR_PARAM              LIB_HTTP_ERR_BASE + (-1)
#define LIB_HTTP_ERR_FORMAT             LIB_HTTP_ERR_BASE + (-2)
#define LIB_HTTP_ERR_TIMEOUT            LIB_HTTP_ERR_BASE + (-3)
#define LIB_HTTP_ERR_MALLOC             LIB_HTTP_ERR_BASE + (-4)
#define LIB_HTTP_ERR_SPACE              LIB_HTTP_ERR_BASE + (-5)
#define LIB_HTTP_ERR_JSON               LIB_HTTP_ERR_BASE + (-6)
#define LIB_HTTP_ERR_TRANSMIT           LIB_HTTP_ERR_BASE + (-7)


typedef enum
{
    TRANSMIT_MODE_HTTP_NONE,
    TRANSMIT_MODE_HTTP_RECORD,
    TRANSMIT_MODE_HTTP_REVERSAL,
} TRANSMIT_MODE_HTTP;

typedef enum
{
    HTTP_METHOD_POST,
    HTTP_METHOD_GET,
} HttpRequestMethod;

typedef enum
{
    HTTP_CONTENT_JSON,
    HTTP_CONTENT_TEXT,
    HTTP_CONTENT_FORM,
} HttpRequestContentType;

typedef enum
{
    HTTP_AGENT_DEFAULT,
    HTTP_AGENT_DOWNLOAD,
} HttpRequestUserAgent;

/**
 *
 */
typedef struct
{
    s8 *mPath;                                   
    HttpRequestMethod mMethod;                   
    HttpRequestContentType mContentType;         
    HttpRequestUserAgent mUserAgent;             
    TransmitAttr mTransmitAttr;                  
    char *mHeadKey[5];
    char *mHeadVal[5];
} HttpRequestAttr;

typedef s32 (*BuildHttpSendDataFunc)(HttpRequestAttr *requestAttr, u8 *sendData, u32 sendDataMaxLen, u32 *sendDataLen);

typedef struct
{
    TransactionType mTransType;
    u8 *mSendData;                    
    u32 mSendDataMaxLen;              
    u32 mSendDataLen;                 
    u8 *mRevData;                     
    u32 mRevDataMaxLen;               
    u32 mRevDataLen;                  
    s8 mErrCode[12];                  
    s8 mErrMsg[128];                  
    TRANSMIT_MODE_HTTP mTransmitMode;
    BuildHttpSendDataFunc mBuildHttpSendDataFunc;
    HttpRequestAttr *mHttpRequestAttr;
    TransmitAddress *mTransmitAddress;
} TransmitHttpData;

extern s32 libTransmitHttpBuildRequestAttr(HttpRequestAttr *attr, s8 *path, HttpRequestMethod method, HttpRequestContentType contentType, HttpRequestUserAgent userAgent);

extern void libTransmitHttpFreeRequestAttr(HttpRequestAttr *attr);

extern s32 libTransmitHttpBuildData(TransmitHttpData *data, u32 sendMaxLen, u32 recvMaxLen);

extern void libTransmitHttpFreeData(TransmitHttpData *data);

extern s32 libHttpAppendHeadInfo(HttpRequestAttr *httpRequestAttr, s8 *ip, s8 *port, u8 *data, u32 *dataLen, u32 dataMaxLen);

extern s32 libTransmitHttpDelHeadInfo(s8 *httpData, u32 httpDataMaxLen);

extern s32 libHttpTransmit(TransmitAddress *address, HttpRequestAttr *attr, TransmitHttpData *data, BuildHttpSendDataFunc buildDataFunc);

extern s32 libHttpTransmitById(SocketInfo *socketInfo, TransmitAddress *address, HttpRequestAttr *attr, TransmitHttpData *data, BuildHttpSendDataFunc buildDataFunc, TRANSMIT_MODE_HTTP transmitModeHttp);

extern s32 libHttpIsRevComplete(const u8 *recvData, u32 recvLen);

extern s32 libHttpGetRecvDataContentLen(s8 *recvBuf, u32 *contentLen, u32 *contentOffset);



#endif
