/**
* @file  SdkIcc.h
* @brief Device contact chip card related control functions
* @author   zzx
* @date     2021-07-01
* @copyright Shenzhen Trendit Technology Co., LTD.
*/

#include "ddiglobal.h"

#ifndef _SDK_ICC_H_
#define _SDK_ICC_H_

#define SDK_ICC_OK                      0                           ///<ICC function returns success
#define SDK_ICC_ERR_BASE                -300                        ///<ICC function returns failure start error
#define SDK_ICC_ERR_INPUT               SDK_ICC_ERR_BASE - 1        ///<input parameter error
#define SDK_ICC_ERR_TIMEOUT             SDK_ICC_ERR_BASE - 2        ///<time out
#define SDK_ICC_ERR_NOCARD              SDK_ICC_ERR_BASE - 3        ///<no card

/**
 * icc ioctl cmd
 */
#define	SDK_ICC_SLE4442_CTL_RESET		DDI_SLE4442_CTL_RESET		///SLE4442 reset
#define	SDK_ICC_SLE4442_CTL_READ		DDI_SLE4442_CTL_READ		///SLE4442 read
#define	SDK_ICC_SLE4442_CTL_WRITE		DDI_SLE4442_CTL_WRITE		///SLE4442 write
#define	SDK_ICC_SLE4442_CTL_WPROTECT	DDI_SLE4442_CTL_WPROTECT	///SLE4442 write protect
#define	SDK_ICC_SLE4442_CTL_READEC		DDI_SLE4442_CTL_READEC		///SLE4442 read error counter
#define	SDK_ICC_SLE4442_CTL_VERIFY		DDI_SLE4442_CTL_VERIFY		///SLE4442 verify password
#define	SDK_ICC_SLE4442_CTL_UPDATESC	DDI_SLE4442_CTL_UPDATESC	///SLE4442 update password

/**
 * Card detection status
 */
typedef enum
{
    ICC_NO_CARD = 0,        ///<no card
    ICC_HAS_CARD,           ///<with card
} SDK_ICC_DETECT_RET;

/**
 * IC card power-on reset response data
 */
typedef struct
{
    uint32_t mAtrLen;    ///<Data length
    uint8_t mAtr[256];   ///<data buffer
} IccAtr;

/**
 * apdu send data structure
 *
 */
typedef struct
{
    uint8_t mCommand[4];            ///<{CLA,INS,P1,P2}
    uint32_t mLc;                   ///<length of mDataIn
    uint8_t mDataIn[512];           ///<Data to be sent to the IC card
    uint32_t mLe;                   ///<Expected to return the length of the data, the actual length of the returned data. The card return is related to the specific command, here is only the expected length, the actual return length can be obtained by mLenOut of the response structure parameter
} ApduSend;

/**
 * apdu response data structure
 */
typedef struct
{
    uint32_t mLenOut;               ///<Actual return length of mDataOut
    uint8_t mDataOut[512];          ///<Data returned from IC card
    uint32_t mSWA;                  ///<Status byte 1
    uint32_t mSWB;                  ///<Status byte 2
} ApduResp;

/**
 * Open the ICC device
 * @param[in] slot card holder No.，0：IC card holder No.，1：PSAM card holder No.
 * @return @ref SDK_ICC_OK success，others fail
 * @details Open the IC card module specified by \a slot
 * @attention This function must be called before calling other icc functions
 */
int32_t sdkIccOpen(uint32_t slot);

/**
 * Close the ICC device
 * @param[in] slot card holder No.，0：IC card holder No.，1：PSAM card holder No.
 * @return @ref SDK_ICC_OK success，others fail
 * @details Close the IC card module specified by \a slot
 */
int32_t sdkIccClose(uint32_t slot);

/**
 * Power up the card on the deck
 * @param[in] slot card holder No.，0：IC card holder No.，1：PSAM card holder No.
 * @param[out] atr ic card reset response data
 * @return @ref SDK_ICC_OK success，others fail
 * @details The IccAtr structure is as follows:
@verbatim
typedef struct
{
    uint32_t mAtrLen;
    uint8_t mAtr[256];
} IccAtr;
@endverbatim
 * @details \a mAtrLen : \a mAtr Actual length
 * @details \a mAtr :Reset data, length varies by card
 */
int32_t sdkIccPowerOn(uint32_t slot, IccAtr *atr);

/**
 * Power off the card in the card holder
 * @param[in] slot card holder No.，0：IC card holder No.，1：PSAM card holder No.
 * @return @ref SDK_ICC_OK success，others fail
 */
int32_t sdkIccPowerOff(uint32_t slot);

/**
 * IC card detection
 * @param[in] slot card holder No.，0：IC card holder No.，1：PSAM card holder No.
 * @return @ref ICC_NO_CARD with card
 * @return @ref ICC_HAS_CARD no card
 * @details Call this function to determine if a card event has occurred on the \a slot card holder
 */
int32_t sdkIccDetect(uint32_t slot);

/**
 * IC card operation function
 * @param[in] slot card holder No.，0：ICC card holder No.
 * @param[in] apduSend Data sent to the card
 * @param[out] apduResp Card response data
 * @see ApduSend ApduResp
 * @return @ref SDK_ICC_OK success
 * @return @ref SDK_ICC_ERR_INPUT Parameter error
 * @details ApduSend The structure has the following form:
@verbatim
typedef struct
{
    uint8_t mCommand[4];
    uint32_t mLc;
    uint8_t mDataIn[512];
    uint32_t mLe;
} ApduSend;
@endverbatim
 * @details \a mCommand[] :{CLA,INS,P1,P2}
 * @details \a mLc : \a mDataIn length
 * @details \a mDataIn[] :Data to be sent to the IC card
 * @details \a mLe :The length of the expected return data, the actual return data length The card return is related to the specific command, here is just the expected length, the actual return length can be obtained by mLenOut of the response structure parameter
 * @details Case1： \a mLc =0; \a mLe =0
 * @details No data is sent or returned
 * @details Case2: \a mLc =0; \a mLe >0
 * @details If the number of data expected to be returned by the terminal is unknown in practical applications, \a mLe = 256; otherwise, it is a definite value.
 * @details Case3: \a mLc >0; \a mLe =0
 * @details Data sent but no expected data returned
 * @details Case4: \a mLc >0; \a mLe >0
 * @details If the number of data expected to be returned by the terminal is unknown in the actual application, \a mLe = 256; otherwise, it is a definite value.
 * @attention Since \a mLe = 0 means no data return is required, in practice, if \a mLe = 0 in the command to be sent, \a mLe = 256 should be set.
 * @details ApduResp The structure form is as follows:
@verbatim
typedef struct
{
    uint32_t mLenOut;
    uint8_t mDataOut[512];
    uint32_t mSWA;
    uint32_t mSWB;
} ApduResp;
@endverbatim
 * @details \a mLenOut :The actual return length of mDataOut
 * @details \a mDataOut :Data returned from IC card
 * @details \a mSWA :Status byte 1
 * @details \a mSWB :Status byte 2
 */
int32_t sdkIccExchangeApdu(uint32_t slot, const ApduSend *apduSend, ApduResp *apduResp);

/**
 * Extended functions, refer to the corresponding cmd use
 * @param[in] cmd command
 * @param[in] paramIn Input parameter, can be passed into the structure pointer address
 * @param[out] paramOut Output parameters, which can be passed into the structure pointer address
 * @return SDK_ICC_OK success
 * @attention Subsequent extensions, not currently in use
 */
int32_t sdkIccIoctl(uint8_t cmd, uintptr_t paramIn, uintptr_t paramOut);

#endif
