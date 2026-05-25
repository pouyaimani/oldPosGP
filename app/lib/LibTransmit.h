#ifndef _LIB_TRANSMIT_H_
#define _LIB_TRANSMIT_H_

#define LIB_TRANSMIT_ERR_BASE                       (-10200)
#define LIB_TRANSMIT_ERR_PARAM                      LIB_TRANSMIT_ERR_BASE + (-1)
#define LIB_TRANSMIT_ERR_FORMAT                     LIB_TRANSMIT_ERR_BASE + (-2)
#define LIB_TRANSMIT_ERR_TIMEOUT                    LIB_TRANSMIT_ERR_BASE + (-3)
#define LIB_TRANSMIT_ERR_CREATE_LINK                LIB_TRANSMIT_ERR_BASE + (-4)
#define LIB_TRANSMIT_ERR_SEND                       LIB_TRANSMIT_ERR_BASE + (-5)
#define LIB_TRANSMIT_ERR_RECV                       LIB_TRANSMIT_ERR_BASE + (-6)
#define LIB_TRANSMIT_ERR_LINK_BROKEN                LIB_TRANSMIT_ERR_BASE + (-7)
#define LIB_TRANSMIT_ERR_RECV_TIMEOUT               LIB_TRANSMIT_ERR_BASE + (-8)
#define LIB_TRANSMIT_ERR_RECV_FORMAT                LIB_TRANSMIT_ERR_BASE + (-9)
#define LIB_TRANSMIT_ERR_CREATE_LINK_TIMEOUT        LIB_TRANSMIT_ERR_BASE + (-10)
#define LIB_TRANSMIT_ERR_CREATE_PPP_TIMEOUT         LIB_TRANSMIT_ERR_BASE + (-11)
#define LIB_TRANSMIT_ERR_COMM_MODE                  LIB_TRANSMIT_ERR_BASE + (-12)
#define LIB_TRANSMIT_ERR_SPACE                      LIB_TRANSMIT_ERR_BASE + (-13)
#define LIB_TRANSMIT_ERR_MALLOC                     LIB_TRANSMIT_ERR_BASE + (-14)

/**
 * Method to get the length of the data to be sent
 * @param[in] transmitObject Transaction data object
 * @return Length of the data to be sent
 */
typedef u32 (*GetSendDataLenFunc)(void *transmitObject);

/**
 * Method to get the data to be sent
 * @param[in] transmitObject Transaction data object
 * @return Content of the data to be sent
 */
typedef u8 *(*GetSendDataFunc)(void *transmitObject);

/**
 * Method to get the received data
 * @param[in] transmitObject Transaction data object
 * @return Content of the received data
 */
typedef u8 *(*GetRecvDataFunc)(void *transmitObject);

/**
 * Method to set the length of the received data
 * @param[in] transmitObject Transaction data object
 * @param[out] recvDataLen Length of the received data
 */
typedef void (*SetRecvDataLenFunc)(void *transmitObject, u32 recvDataLen);

/**
 * Method to get the maximum length of the received data
 * @param[in] transmitObject Transaction data object
 * @return Maximum length of the received data
 */
typedef u32 (*GetRecvDataMaxLenFunc)(void *transmitObject);

/**
 * Method to set the response code
 * @param[in] transmitObject Transaction data object
 * @param[in] responseCode Response code
 */
typedef void (*SetResponseCodeFunc)(void *transmitObject, s32 responseCode);

typedef struct
{
    void *mTransmitObject;
    GetSendDataLenFunc mGetSendDataLenFunc;
    GetSendDataFunc mGetSendDataFunc;
    GetRecvDataFunc mGetRecvDataFunc;
    SetRecvDataLenFunc mSetRecvDataLenFunc;
    GetRecvDataMaxLenFunc mGetRecvDataMaxLenFunc;
} TransmitData;

typedef struct
{
    s8 mIP[64];                    
    s8 mPort[6];                   
    s8 mBackupIP[64];              
    s8 mBackupPort[6];             
    bool mUseBackUp;     
} TransmitAddress;

typedef struct
{
    bool mKeepLink;               
    bool mHideTransmitView;       
    bool mEnableCancelWhenRecvData;
    u8 mSocketType;               
    s8 mShowTextView[64];         
} TransmitAttr;

/**
 * Create send data
 * @param[out] transmitData Generic transaction data
 * @return SDK_OK on success, other values on failure
 */
typedef s32 (*OnBuildSendData)(void *transmitData);

/**
 * Send data success
 * @param[in] transmitData Generic transaction data
 * @return SDK_OK on success, other values on failure
 */
typedef s32 (*OnSendDataSuccess)(void *transmitData);

/**
 * Callback before sending data
 * @param[in] send8583Bag 8583 data packet to be sent
 * @return SDK_OK on success, other values on failure
 */
typedef s32 (*OnTransmitStart)(void *transmitData);

/**
 * Callback after sending data
 * @param[in] transmitData Generic transaction data
 * @param[in] sendSuccess Whether sending was successful
 * @param[in] recvSuccess Whether receiving was successful
 * @param[in] transmitRet Transaction code
 * @return SDK_OK on success, other values on failure
 */
typedef s32 (*OnTransmitEnd)(void *transmitData, bool sendSuccess, bool recvSuccess, s32 transmitRet);

/**
 * Verify returned data
 * @param[in] revData Returned data
 * @param[in] revDataLen Length of returned data
 * @return SDK_OK on success, other values on failure
 */
typedef s32 (*VerifyRevDataFunc)(const u8 *revData, u32 revDataLen);

typedef struct
{
    OnBuildSendData mBuildSendData;         
    OnSendDataSuccess mOnSendDataSuccess;   
    OnTransmitStart mOnTransmitStart;       
    OnTransmitEnd mOnTransmitEnd;           
    VerifyRevDataFunc mVerifyRecvDataFunc;  
} TransmitCallback;

/**
 * Build transaction attribute related settings
 * @param[out] attr Transaction configuration attributes @ref TransmitAttr
 * @param[in] keepLink Whether to keep the connection
 * @param[in] hideView Whether to hide the display
 * @param[in] socketType Type of socket
 * @param[in] showText Display content
 * @return SDK_OK on success, other values on failure
 */
s32 libTransmitBuildAttr(TransmitAttr *attr, bool keepLink, bool hideView, u8 socketType, s8 *showText);

/**
 * Build transaction address related settings
 * @param[out] address Transaction address related settings @ref TransmitAddress
 * @param[in] asciiIP IP address
 * @param[in] port Port
 * @param[in] backupIP Backup IP address
 * @param[in] backupPort Backup port
 * @param[in] useBackupFirst Whether to use the backup first
 * @return SDK_OK on success, other values on failure
 */
s32 libTransmitBuildAddress(TransmitAddress *address, s8 *asciiIP, s8 *port, s8 *backupIP, s8 *backupPort, bool useBackupFirst);

/**
 * Online data transmission
 * @param[in] address Online address information @ref TransmitAddress
 * @param[in] attr Online attributes @ref TransmitAttr
 * @param[out] data Online data @ref TransmitData
 * @param[in] transmitCallback Structure of process monitoring functions @ref TransmitCallback
 * @return SDK_OK on success, otherwise the corresponding error code
 */
s32 libTransmit(TransmitAddress *address, TransmitAttr *attr, TransmitData *data, TransmitCallback *transmitCallback);

/**
 * Online data transmission
 * @param[in,out] socketInfo Socket information specified during communication @ref SocketInfo
 * @param[in] address Online address information @ref TransmitAddress
 * @param[in] attr Online attributes @ref TransmitAttr
 * @param[out] data Online data @ref TransmitData
 * @param[in] transmitCallback Structure of process monitoring functions @ref TransmitCallback
 * @return SDK_OK on success, otherwise the corresponding error code
 */
s32 libTransmitById(SocketInfo *socketInfo, TransmitAddress *address, TransmitAttr *attr, TransmitData *data, TransmitCallback *transmitCallback);

/**
 * Transaction creates a connection
 * @param socketInfo Socket object information @ref SocketInfo
 * @param address Transaction address @ref TransmitAddress
 * @param attr Transaction attribute configuration values @ref TransmitAttr
 * @return SDK_OK on success, other values on failure
 */
s32 libTransmitCreateLink(SocketInfo *socketInfo, TransmitAddress *address, TransmitAttr *attr);

#endif
