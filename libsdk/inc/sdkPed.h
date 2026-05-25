/**
* @file  SdkPed.h
* @brief Key-related control functions
* @author   zzx
* @date     2021-07-06
* @copyright Shenzhen Trendit Technology Co., LTD.
*/

#include "ddiglobal.h"

#ifndef _SDK_PED_H_
#define _SDK_PED_H_

#define SDK_PED_OK                      0                                ///<PED function returns success
#define SDK_PED_ERR_BASE                -1500                            ///<PED function returns a failure start error
#define SDK_PED_ERR_INPUT               SDK_PED_ERR_BASE - 1             ///<Input parameter error
#define SDK_PED_ERR_TIMEOUT             SDK_PED_ERR_BASE - 2             ///<timeout
#define SDK_PED_ERR_CHECKVALUE          SDK_PED_ERR_BASE - 3             ///<Wrong test value

/**
 * Key Type
 */
typedef enum
{
    PED_KEY_TLK      = 0x01,    ///<The private key of the acquirer or POS operator, which is directly written by the acquirer or POS operator in a secure environment. There is only one key per PED terminal, and its index number is from 1 to 1
    PED_KEY_AES_TMK  = 0x02,    ///<Terminal Master Key, or Acquirer Master Key. There can be 10 such keys, and the index numbers are from 0 to 9. TMK can be directly written in a secure environment, directly written to TMK, and the way of distributing TWK through TMK is consistent with the key system of MK/SK.
    PED_KEY_TDES_TMK = 0x03,    ///<Terminal Master Key, or Acquirer Master Key. There can be 10 such keys, and the index numbers are from 0 to 9. TMK can be directly written in a secure environment, directly written to TMK, and the way of distributing TWK through TMK is consistent with the key system of MK/SK.
    PED_KEY_AES_TPK  = 0X04,    ///<After the application enters the PIN, calculate the PIN Block, the index number is from 0 to 9
    PED_KEY_TDES_TPK = 0X05,    ///<After the application enters the PIN, calculate the PIN Block, the index number is from 0 to 9
    PED_KEY_TAK      = 0x06,    ///<Used in application message communication, calculate MAC, index number from 0 to 9
    PED_KEY_TDK      = 0x07,    ///<For DES/TDES encrypted transmission or storage of sensitive data in applications, the index number is from 0 to 9
    PED_KEY_TDES_TIK = 0x10,    ///<TDES DUKPT Key is a key system with one key per transaction, and the working key [PIN, MAC] of each transaction is different. It introduces the concept of KSN [Key Serial Number], KSN is the key factor to realize one-time pad
    PED_KEY_AES_TIK  = 0x20,    ///<AES DUKPT Key is a key system with one key per transaction, and the working key [PIN, MAC] of each transaction is different. It introduces the concept of KSN [Key Serial Number], KSN is the key factor to realize one-time pad
} SDK_PED_KEY_TYPE;

/**
 * ped algorithm check value mode
 */
typedef enum
{
    PED_CHECK_MODE_PLAIN = 0x0,               ///<plaintext mode
    PED_CHECK_MODE_DES = 0x01,                 ///<des encryption mode
    PED_CHECK_MODE_AES = 0x20,                 ///<aes encryption mode
} SDK_PED_CHECK_VALUE_MODE;

/**
 * pinBlock algorithm
 */
typedef enum
{
    PED_PIN_ISO_9564_0,                 ///<only used for PED_KEY_TDES_TPK and PED_KEY_TDES_TIK
    PED_PIN_ISO_9564_1,                 ///<IC card offline plaintext PIN
    PED_PIN_ISO_9564_2,                 ///<IC card offline confidential text PIN
    PED_PIN_ISO_9564_3,                 ///<only used for PED_KEY_TDES_TPK and PED_KEY_TDES_TIK
    PED_PIN_ISO_9564_4,                 ///<only used for PED_KEY_AES_TPK and PED_KEY_AES_TIK
} SDK_PED_PIN_MODE;

/**
 * mac algorithm
 */
typedef enum
{
    PED_MAC_X99 = 0x0,                  ///<ANSI X9.9 specification
    PED_MAC_HFM,                        ///<Hypercom Fast Mode
    PED_MAC_X919,                       ///<ANSIX9.19 specification
    PED_MAC_TDESECB = 0x10,             ///<TDES ECB
    PED_MAC_AESECB = 0x20,              ///<AES ECB
} SDK_PED_MAC_MODE;

/**
 * account algorithm
 */
typedef enum{  
    PED_ACCOUNTALG_TDES_ENC_ECB = 0x10,     ///< TDES encrypt ECB (Data length divisible by 8)
    PED_ACCOUNTALG_AES_ENC_ECB  = 0x20,     ///< AES encrypt ECB (Data length divisible by 16)
    PED_ACCOUNTALG_TDES_DEC_ECB = 0x40,     ///< TDES decrypt ECB
    PED_ACCOUNTALG_AES_DEC_ECB  = 0x80      ///< AES decrypt ECB
}SDK_PED_ACCOUNT_ALG_MODE;

/**
 * aes dukpt Key type, please refer to ANSI X9.24 specification document for more details
 */
typedef enum
{
    PED_AESDUKPT_KEYTYPE_2TDEA,
    PED_AESDUKPT_KEYTYPE_3TDEA,
    PED_AESDUKPT_KEYTYPE_AES128,
    PED_AESDUKPT_KEYTYPE_AES192,
    PED_AESDUKPT_KEYTYPE_AES256
} SDK_AES_DUKPT_KEY_TYPE;

/**
 * aes dukpt Key usage, please refer to the ANSI X9.24 specification document for more details
 */
typedef enum
{
    PED_AESDUKPT_USAGE_Key_Encryption_Key,
    PED_AESDUKPT_USAGE_PIN_Encryption,
    PED_AESDUKPT_USAGE_Message_Authentication_generation,
    PED_AESDUKPT_USAGE_Message_Authentication_verification,
    PED_AESDUKPT_USAGE_Message_Authentication_both_ways,
    PED_AESDUKPT_USAGE_Data_Encryption_encrypt,
    PED_AESDUKPT_USAGE_Data_Encryption_decrypt,
    PED_AESDUKPT_USAGE_Data_Encryption_both_ways,
    PED_AESDUKPT_USAGE_Key_Derivation,
    PED_AESDUKPT_USAGE_Key_Derivation_Initial_Key
} SDK_AES_DUKPT_KEY_USAGE;

/**
 * tdes dukpt Key usage, please refer to the ANSI X9.24 specification document for more details
 */
typedef enum
{
    PED_TDESDUKPT_USAGE_PIN_Encryption,
    PED_TDESDUKPT_USAGE_Message_Authentication_both_ways,
    PED_TDESDUKPT_USAGE_Message_Authentication_verification,
    PED_TDESDUKPT_USAGE_Data_Encryption_encrypt,
} SDK_TDES_DUKPT_KEY_USAGE;

/**
 * key information
 */
typedef struct
{
    uint8_t mKeyGroupIndex;             ///<Key group number, currently only 0 can be used
    SDK_PED_KEY_TYPE mSrcKeyType;       ///<The key type of the source key from which the key is distributed, must not be lower than the key level of the ucDstKeyType
    SDK_PED_KEY_TYPE mDestKeyType;      ///<key class for the destination key
    uint8_t mSrcKeyIndex;               ///<Disperse the source key index of the key
    uint8_t mDestKeyIndex;              ///<Destination Key Index
    uint8_t mDestKeyLen;                ///<Destination key length,8,16,24,32
    uint8_t mDestKey[256];              ///<Content of the write key
} PedKeyInfo;

/**
 * Key Checksum Information
 */
typedef struct
{
    SDK_PED_CHECK_VALUE_MODE mCheckMode;          ///<Check mode, 0 means plaintext, 1 means calculate DES/TDES encryption for 0x00 of 8 bytes, the first 4 bytes of the ciphertext is KCV
    uint8_t mCheckBuf[256];                       ///<Check data buffer
    uint32_t mCheckBufLen;                        ///<Check data buffer and data size
} PedKeyCheckValue;

/**
 * pin data
 */
typedef struct
{
    int32_t mPinBlockDataLen;   ///<pinblock Data Length
    uint8_t mPinbBockData[512]; ///<pinblock Data buffer
    uint8_t mKsnLen;            ///<ksn len
    uint8_t mKsn[32];           ///<ksn Data buffer (HEX format KSN)
} PedPinBlockData;

/**
 * mac data
 */
typedef struct
{
    int32_t mMacDataLen;        ///<macblock Data Length
    uint8_t mMacBlockData[256]; ///<macblock Data buffer
    uint8_t mKsnLen;            ///<ksn len
    uint8_t mKsn[32];           ///<ksn Data buffer (HEX format KSN)
} PedMacData;

/**
 * Account Data
 */
typedef struct
{
    int32_t mAccountDataLen;        ///<account Data Length
    uint8_t mAccountBlockData[256]; ///<account Data buffer
    uint8_t mKsnLen;                ///<ksn len
    uint8_t mKsn[32];               ///<ksn Data buffer (HEX format KSN)
} PedAccountData;

/**
 *Writes a key, including TLK, TMK and TWK writes, disperses, and optionally uses KCV to verify the correctness of the key.
 * @param[in] keyInfo Write key information
 * @param[in] checkValue validity value
 * @return @ref SDK_PED_OK success
 * @return @ref SDK_NET_ERR_INPUT Parameter error
 */
int32_t sdkPedWriteKey(const PedKeyInfo *keyInfo, const PedKeyCheckValue *checkValue);

/**
 * Write a DUKPT key, including PED_KEY_TDES_TIK, PED_KEY_AES_TIK writing, dispersal, and optionally use KCV to verify the correctness of the key.
 * @param[in] keyInfo Written key information
 * @param[in] ksnLen ksn Length
 * @param[in] ksn Initial ksn
 * @param[in] checkValue validity value
 * @return @ref SDK_PED_OK success
 * @return @ref SDK_NET_ERR_INPUT Parameter error
 */
int32_t sdkPedWriteDukpt(uint32_t ksnLen, const uint8_t *ksn, const PedKeyInfo *keyInfo, const PedKeyCheckValue *checkValue);

/**
 * Enter cardholder PIN entry mode
 * @param[in] keyGroupIndex Key group number, currently only 0 available
 * @param[in] keyType TPK Key Type
 * @param[in] keyIndex TPK Key Index
 * @param[in] mode pinBlock Algorithm
 * @param[in] bypassEnable Whether to allow skipping by pressing the confirmation key
 * @param[in] minLen Min. input length
 * @param[in] maxLen Max. input length
 * @param[in] timeout timeout time(ms)
 * @return @ref SDK_PED_OK success
 * @attention After entering this mode, press the numeric keys to return @ref KEY_VALUE_UP value, other keys are the original key value
 * @attention \a keyGroupIndex Currently only 0
 */
int32_t sdkPedEnterPinInputMode(uint8_t keyGroupIndex, uint8_t keyType, uint8_t keyIndex, SDK_PED_PIN_MODE mode,
                                uint8_t bypassEnable, uint8_t minLen, uint8_t maxLen, uint32_t timeout);

/**
 * Exit cardholder PIN entry mode
 * @return @ref SDK_PED_OK success
 */
int32_t sdkPedExitPinInputMode(void);

/**
 * Calculate PIN block
 * @param[in] keyGroupIndex Key group number, currently only 0 available
 * @param[in] keyType TPK Key Type
 * @param[in] keyIndex TPK Key Index
 * @param[in] mode pinBlock Algorithm
 * @param[in] deriveKeyType \a keyType = @ref PED_KEY_AES_TIK when used, using ANSI X9.24 algorithm to disperse the PIN block encryption key
 * @param[in] dataIn When \a mode is IC card offline encryption PIN, the data format of \a dataIn is as follows:
 @verbatim
 Struct
 {
     u8 m_cardrandomnumber[8];
     u8 pkmodlen;
     u8 pkmode[pkmodlen];
     u8 pkexplen;
     u8 pkexp[pkexplen];
 }
 @endverbatim
 *                       When \a mode is online encryption PIN, \a dataIn is PANBLOCK. Refer to the way of calculating PAN when PIN encryption algorithm of different formats is used.
 * @param[in] dataInLen Data Length
 * @param[out] pinDataOut The calculated PinBlock
 * @return @ref SDK_PED_OK
 * @attention \a keyGroupIndex Currently only 0
 */
int32_t sdkPedGetPinBlock(uint8_t keyGroupIndex, SDK_PED_KEY_TYPE keyType, uint8_t keyIndex, SDK_PED_PIN_MODE mode, SDK_AES_DUKPT_KEY_TYPE deriveKeyType,
                          const uint8_t *dataIn, uint32_t dataInLen, PedPinBlockData *pinDataOut);

/**
 * calculate MAC
 * @param[in] keyGroupIndex Key group number, currently only 0 available
 * @param[in] macKeyType @ref PED_KEY_TDES_TIK, @ref PED_KEY_AES_TIK, @ref PED_KEY_TAK
 * @param[in] macKeyIndex Reference the index range for each key
 * @param[in] mode MAC Algorithm, @ref SDK_PED_MAC_MODE
 * @param[in] deriveKeyType used when \a macKeyType = @ref PED_KEY_AES_TIK
 * @param[in] deriveKeyUsage \a macKeyType = @ref PED_KEY_AES_TIK refer @ref SDK_AES_DUKPT_KEY_USAGE
                       <pre>\a macKeyType = @ref PED_KEY_TDES_TIK refer @ref SDK_TDES_DUKPT_KEY_USAGE</pre>
 * @param[in] dataIn calculate MAC data input
 * @param[in] dataInLen used when \a macKeyType = @ref PED_KEY_AES_TIK
 * @param[out] macDataOut MAC ciphertext data output
 * @return @ref SDK_PED_OK success
 * @attention \a keyGroupIndex Currently only 0
 * @details The MAC key specified by \a macKeyIndex is used to perform MAC calculation on \a dataIn with the algorithm specified by \a mode, and the result is output to \a macDataOut.
 */
int32_t sdkPedGetMac(uint8_t keyGroupIndex, SDK_PED_KEY_TYPE macKeyType, uint8_t macKeyIndex, SDK_PED_MAC_MODE mode, SDK_AES_DUKPT_KEY_TYPE deriveKeyType,
                     uint8_t deriveKeyUsage, const uint8_t *dataIn, uint32_t dataInLen, PedMacData *macDataOut);

/**
 * Encrypted account data
 * @param[in] keyGroupIndex Key group number, currently only 0 available
 * @param[in] tdkKeyType @ref PED_KEY_TDES_TIK, @ref PED_KEY_AES_TIK, @ref PED_KEY_TDK
 * @param[in] tdkKeyIndex Reference the index range for each key
 * @param[in] mode Encryption algorithms, @ref SDK_PED_ACCOUNT_ALG_MODE
 * @param[in] deriveKeyType  used when \a tdkKeyType = @ref PED_KEY_AES_TIK
 * @param[in] deriveKeyUsage  \a tdkKeyType = @ref PED_KEY_AES_TIK refer @ref SDK_AES_DUKPT_KEY_USAGE
                         <pre>\a tdkKeyType = @ref PED_KEY_TDES_TIK refer @ref SDK_TDES_DUKPT_KEY_USAGE</pre>
 * @param[in] dataIn The account data to be encrypted
 * @param[in] dataInLen The length of \a dataIn, maximum 256, to do the ECB encryption algorithm, you need to do the data length according to the corresponding algorithm to make up
 * @param[out] accountDataOut account Ciphertext data output
 * @return @ref SDK_PED_OK success
 * @attention \a keyGroupIndex Currently only 0
 * @details The tdk key specified by \a tdkKeyIndex is used to encrypt \a dataIn with the algorithm specified by \a mode, and the result is output to \a accountDataOut.
 */
int32_t
sdkPedEncryptAccountData(uint8_t keyGroupIndex, SDK_PED_KEY_TYPE tdkKeyType, uint8_t tdkKeyIndex, SDK_PED_ACCOUNT_ALG_MODE mode, SDK_AES_DUKPT_KEY_TYPE deriveKeyType,
                         uint8_t deriveKeyUsage, uint8_t *dataIn, uint32_t dataInLen, PedAccountData *accountDataOut);

/**
 * When using TDES DUKPT, each time you start a transaction you have to first disperse the key associated with this transaction.
 * @param[in] keyGroupIndex Key group number, currently only 0 available
 * @param[in] tdesDukptKeyIndex Key Index
 * @param[in] mode Algorithm-0
 * @param[in] dataIn Input Data
 * @param[in] dataInLen \a dataIn length
 * @return @ref SDK_PED_OK success
 * @attention \a keyGroupIndex Currently only 0
 */
int32_t sdkPedRegenTdesDukptKey(uint8_t keyGroupIndex, uint8_t tdesDukptKeyIndex, uint8_t mode, uint8_t *dataIn, uint32_t dataInLen);

/**
 * When using AES DUKPT, each time you start a transaction you have to first disperse the key associated with this transaction.
 * @param[in] keyGroupIndex Key group number, currently only 0 available
 * @param[in] aesDukptKeyIndex Key Index
 * @param[in] mode Algorithm-0
 * @param[in] dataIn Input data
 * @param[in] dataInLen \a dataIn length
 * @return @ref SDK_PED_OK success
 * @attention \a keyGroupIndex Currently only 0
 */
int32_t sdkPedRegenAesDukptKey(uint8_t keyGroupIndex, uint8_t aesDukptKeyIndex, uint8_t mode, uint8_t *dataIn, uint32_t dataInLen);

/**
 * Obtain the KCV value of the key for key verification by both sides of the conversation, encrypt a piece of data with the specified key and the algorithm, and return part of the data ciphertext.
 * @param[in] keyGroupIndex Key group number, currently only 0 available
 * @param[in] keyType Key Type
 * @param[in] keyIndex Key Index
 * @param[out] kcvOut Key Data Check Value
 * @return @ref SDK_PED_OK success
 * @attention \a keyGroupIndex Currently only 0
 */
int32_t sdkPedGetKcv(uint8_t keyGroupIndex, SDK_PED_KEY_TYPE keyType, uint8_t keyIndex, PedKeyCheckValue *kcvOut);

/**
 * Extended functions, refer to the corresponding cmd use
 * @param[in] cmd command
 * @param[in] paramIn Input parameter, which can be passed into the structure pointer address
 * @param[out] paramOut Output parameters, which can be passed into the structure pointer address
 * @return SDK_PED_OK success，Others are error codes
 * @attention Subsequent extensions, not yet used
 */
int32_t sdkPedIoctl(uint8_t cmd, uintptr_t paramIn, uintptr_t paramOut);

#endif
