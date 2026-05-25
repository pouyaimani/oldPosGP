/**
* @file  SdkPicc.h
* @brief Device contactless chip card related control functions
* @author   zzx
* @date     2021-07-01
* @copyright Shenzhen Trendit Technology Co., LTD.
*/

#include "ddiglobal.h"

#ifndef _SDK_PICC_H_
#define _SDK_PICC_H_

#include "SdkIcc.h"

#define SDK_PICC_OK                      0                           ///<PICC function returns success
#define SDK_PICC_ERR_BASE                -400                        ///<PICC function returns a failure start error
#define SDK_PICC_ERR_INPUT               SDK_PICC_ERR_BASE - 1        ///<Input parameter error
#define SDK_PICC_ERR_TIMEOUT             SDK_PICC_ERR_BASE - 2        ///<Timeout

/**
 * picc card detection status
 */
typedef enum
{
    PICC_NO_CARD = 1,                ///<no card
    PICC_CARD_TYPE_A,                ///<Type A card detected
    PICC_CARD_TYPE_B,                ///<Type B card detected
    PICC_CARD_TYPE_A_MEMORY,         ///<Type A Memory card detected
    PICC_CARD_TYPE_B_MEMORY,         ///<Type B Memory card detected
    PICC_CARD_TYPE_FELICA,           ///<Felica card detected
    PICC_CARD_TYPE_MORE,             ///<Multiple cards detected
} SDK_PICC_DETECT_RET;

/**
 * picc card deactivation mode
 */
typedef enum
{
    PICC_REMOVE_MODE_H = 0,                ///<Only send deactivation command to the card, not perform card removal detection
    PICC_REMOVE_MODE_R = 0,                ///<Send deactivation command to the card and perform card removal detection
    PICC_REMOVE_MODE_E = 0,                ///<EMV non-contact compliant card shift mode, reset carrier, and perform card shift detection
} SDK_PICC_REMOVE_MODE;

/**
 * picc card type
 */
typedef enum
{
    PICC_TYPE_A = 0x01,                ///<type A card
    PICC_TYPE_B = 0x02,                ///<type B card
    PICC_TYPE_FELICA = 0x04,           ///<FeliCa card
} SDK_PICC_TYPE;

/**
 * Open Contactless Card Module
 * @return @ref SDK_PICC_OK success
 * @attention This function must be called before calling other picc functions
 */
int32_t sdkPiccOpen(void);

/**
 * Close Contactless Card Module
 * @return @ref SDK_PICC_OK success
 */
int32_t sdkPiccClose(void);

/**
 *Power on the contactless card module and start the card search
 * @param [in] type card type,support multiple types,如：@ref PICC_TYPE_A | @ref PICC_TYPE_B
 * @return @ref SDK_PICC_OK success
 */
int32_t sdkPiccPowerOn(SDK_PICC_TYPE type);

/**
 * Detect whether there is a contactless card within the magnetic field
 * @return @ref PICC_CARD_TYPE_MORE with multiple cards
 * @return @ref PICC_CARD_TYPE_A With type A card
 * @return @ref PICC_CARD_TYPE_B With type B card
 * @return @ref PICC_CARD_TYPE_A_MEMORY With type A memory card
 * @return @ref PICC_CARD_TYPE_B_MEMORY With type B memory card
 * @return @ref PICC_CARD_TYPE_FELICA with FeliCa card
 * @return @ref PICC_NO_CARD with no card
 */
int32_t sdkPiccDetect(void);

/**
 * Contactless card operation function
 * @param[in] apduSend Data sent to the card
 * @param[out] apduResp Card response data
 * @return @ref SDK_PICC_OK successs
 * @return @ref SDK_PICC_ERR_INPUT Parameter error
 * @see sdkIccExchangeApdu
 */
int32_t sdkPiccExchangeApdu(const ApduSend *apduSend, ApduResp *apduResp);


int32_t sdkPiccRemove(SDK_PICC_REMOVE_MODE mode);



/**
 * Extended function, refer to the corresponding cmd to use
 * @param[in] cmd command
 * @param[in] paramIn Input parameter, you can pass in the address of the structure pointer
 * @param[out] paramOut Output parameter, you can pass in the address of the structure pointer
 * @return SDK_PICC_OK success，Others are error codes
 * @attention Subsequent expansion, not used yet
 */
int32_t sdkPiccIoctl(uint8_t cmd, uintptr_t paramIn, uintptr_t paramOut);

typedef struct 
{
    /* BIT0 = 0, use single subcarrier (default); = 1, use dual subcarrier*/
    u8 bit0 : 1; 

    /* BIT1 = 0, use low data rate; = 1, use high data rate (default)*/
    u8 bit1 : 1; 

    /* BIT2 = 0, the upper four bits use segment A; = 1, the upper four bits use segment B;*/
    u8 bit2 : 1; 

    /* BIT3 = 0, no protocol extension; = 1, the protocol has been extended;*/
    u8 bit3 : 1;

    /*
    segment A (BIT2 = 0)
    BIT4 = 0, all VICCs are executable; = 1, only the selected VICC is executable
    segment B (BIT2 = 1)
    BIT4 = 0, all VICCs are executable; = 1, only AFI matching ones are executable
    */
    u8 bit4 : 1;

    /*
    segment A (BIT2 = 0)
    BIT5 = 0, the request does not include UID, all VICCs are executable; = 1, only VICCs with matching UID are executable
    segment B (BIT2 = 1)
    BIT5 = 0, slots = 16; = 1, slot = 1 (default);
    */
    u8 bit5 : 1;

    /*
    segment A (BIT2 = 0)
    BIT6 = 0, default 0;
    segment B (BIT2 = 1)
    BIT6 = 0, default 0;
    */
    u8 bit6 : 1;

    /*
    segment A (BIT2 = 0)
    BIT7 = 0, RFU reserved (default 0);
    segment B (BIT2 = 1)
    BIT7 = 0, RFU reserved (default 0);
    */
    u8 bit7 : 1;
}ISO15963_UID_REQ;

typedef struct 
{
    /*dsfidFlag=1:DSFID field appears (1 byte)*/
    u8 dsfidFlag : 1;

    /*afiFlag=1:AFI field appears (1 byte)*/
    u8 afiFlag : 1;

    /*viccFlag=1:VICC memory capacity field appears (2 bytes), blocks and blockSize*/
    u8 viccFlag : 1;

    /*icReferenceFlag=1:IC reference field appears*/
    u8 icReferenceFlag : 1;

    u8 reserve : 4;

    u8 uid[8];

    u8 dsfid;

    u8 afi;

    /*Total number of memory blocks*/
    u8 blocks;
    /*The number of bytes per block*/
    u8 blockSize;
    /*The specific meaning is determined by the IC manufacturer*/
    u8 icReference;
}ISO15963_SYSINFO_RSP;

typedef struct 
{
    u8 uid[8];
    u8 blockNo;
}ISO15963_SINGLE_BLOCK_REQ;

typedef struct 
{
    u8 uid[8];
    /*Starting block number*/
    u8 startBlockNo;
    /*number of blocks
    The actual number of read blocks = nuber + 1 */
    u8 number;
}ISO15963_MULTI_BLOCK_REQ;

/**
 * sdkPiccIoctl(SDK_PICC_15693VTAG_GETUID, 0, parmOut)
 * get the card UID
 * @param [out] parmOut card UID (8 Bytes)
 * @return @ref SDK_PICC_OK success
 */
#define SDK_PICC_15693VTAG_GETUID             DDI_RF_CTL_15693VTAG_GETUID

/**
 * sdkPiccIoctl(SDK_PICC_15693VTAG_QUIET, parmIn, 0)
 * set to quiet mode
 * @param [in] paramIn card UID
 * @return @ref SDK_PICC_OK success
 */
#define SDK_PICC_15693VTAG_QUIET              DDI_RF_CTL_15693VTAG_QUIET

/**
 * sdkPiccIoctl(SDK_PICC_15693VTAG_QUIET, parmIn, 0)
 * set to ready mode
 * @param [in] paramIn card UID
 * @return @ref SDK_PICC_OK success
 */
#define SDK_PICC_15693VTAG_READY              DDI_RF_CTL_15693VTAG_READY

/**
 * sdkPiccIoctl(SDK_PICC_15693VTAG_SELECT, parmIn, 0)
 * select card
 * @param [in] paramIn card UID
 * @return @ref SDK_PICC_OK success
 */
#define SDK_PICC_15693VTAG_SELECT             DDI_RF_CTL_15693VTAG_SELECT

/**
 * sdkPiccIoctl(SDK_PICC_15693VTAG_GET_SYSINFO, paramIn, paramOut)
 * get card sysinfo
 * @param [in] paramIn card UID
 * @param [out] paramOut ISO15963_SYSINFO_RSP
 * @return @ref SDK_PICC_OK success
 */
#define SDK_PICC_15693VTAG_GET_SYSINFO        DDI_RF_CTL_15693VTAG_GET_SYSINFO

/**
 * sdkPiccIoctl(SDK_PICC_15693VTAG_GET_BLOCK_STAT, paramIn, paramOut)
 * get block status
 * @param [in] paramIn ISO15963_MULTI_BLOCK_REQ
 * @param [out] paramOut 1 byte data length N and N bytes data
 * @return @ref SDK_PICC_OK success
 */
#define SDK_PICC_15693VTAG_GET_BLOCK_STAT     DDI_RF_CTL_15693VTAG_GET_BLOCK_STAT

/**
 * sdkPiccIoctl(SDK_PICC_15693VTAG_SINGLE_B_READ, paramIn, paramOut)
 * read a single block data
 * @param [in] paramIn ISO15963_SINGLE_BLOCK_REQ
 * @param [out] paramOut 1 byte block status and blockSize(in ISO15963_SYSINFO_RSP struct) bytes data
 * @return @ref SDK_PICC_OK success
 */
#define SDK_PICC_15693VTAG_SINGLE_B_READ      DDI_RF_CTL_15693VTAG_SINGLE_B_READ

/**
 * sdkPiccIoctl(SDK_PICC_15693VTAG_SINGLE_B_WRITE, paramIn, 0)
 * write a single block data
 * @param [in] paramIn 8 bytes UID + 1 byte block number + 1 byte blockSize + blockcSize(in ISO15963_SYSINFO_RSP struct) bytes data
 * @return @ref SDK_PICC_OK success
 */
#define SDK_PICC_15693VTAG_SINGLE_B_WRITE     DDI_RF_CTL_15693VTAG_SINGLE_B_WRITE

/**
 * sdkPiccIoctl(SDK_PICC_15693VTAG_MULT_B_READ, paramIn, paramOut)
 * read multiple blocks of data
 * @param [in] paramIn ISO15963_MULTI_BLOCK_REQ
 * @param [out] paramOut N blockSize(in ISO15963_SYSINFO_RSP struct) bytes data
 * @return @ref SDK_PICC_OK success
 * This command may not be supported by some manufacturers' labels.
 */
#define SDK_PICC_15693VTAG_MULT_B_READ        DDI_RF_CTL_15693VTAG_MULT_B_READ 

/**
 * sdkPiccIoctl(SDK_PICC_15693VTAG_MULT_B_WRITE, paramIn, 0)
 * write a single block data
 * @param [in] paramIn 8 bytes UID + 1 byte start block number + 1 byte numbers + 2 bytes data length(numbers * blockSize) + N blockcSize(in ISO15963_SYSINFO_RSP struct) bytes data
 * @return @ref SDK_PICC_OK success
 * This command may not be supported by some manufacturers' labels.
 */
#define SDK_PICC_15693VTAG_MULT_B_WRITE       DDI_RF_CTL_15693VTAG_MULT_B_WRITE  

/**
 * sdkPiccIoctl(SDK_PICC_15693VTAG_LOCK_BLOCK, paramIn, 0)
 * lock a block
 * @param [in] paramIn ISO15963_SINGLE_BLOCK_REQ
 * @return @ref SDK_PICC_OK success
 */
#define SDK_PICC_15693VTAG_LOCK_BLOCK         DDI_RF_CTL_15693VTAG_LOCK_BLOCK   

/**
 * sdkPiccIoctl(SDK_PICC_15693VTAG_WRITE_AFI, paramIn, 0)
 * modify afi
 * @param [in] paramIn 8 bytes UID + 1 byte afi
 * @return @ref SDK_PICC_OK success
 */
#define SDK_PICC_15693VTAG_WRITE_AFI          DDI_RF_CTL_15693VTAG_WRITE_AFI    

/**
 * sdkPiccIoctl(SDK_PICC_15693VTAG_LOCK_AFI, paramIn, 0)
 * lock afi
 * @param [in] paramIn 8 bytes UID
 * @return @ref SDK_PICC_OK success
 */
#define SDK_PICC_15693VTAG_LOCK_AFI           DDI_RF_CTL_15693VTAG_LOCK_AFI     

/**
 * sdkPiccIoctl(SDK_PICC_15693VTAG_WRITE_DSFID, paramIn, 0)
 * modify dsfid
 * @param [in] paramIn 8 bytes UID + 1 byte dsfid
 * @return @ref SDK_PICC_OK success
 */
#define SDK_PICC_15693VTAG_WRITE_DSFID        DDI_RF_CTL_15693VTAG_WRITE_DSFID

/**
 * sdkPiccIoctl(SDK_PICC_15693VTAG_LOCK_DSFID, paramIn, 0)
 * lock dsfid
 * @param [in] paramIn 8 bytes UID
 * @return @ref SDK_PICC_OK success
 */
#define SDK_PICC_15693VTAG_LOCK_DSFID         DDI_RF_CTL_15693VTAG_LOCK_DSFID   

/**
 * sdkPiccIoctl(SDK_PICC_FELICA_POLLING, 0, paramOut)
 * This command is used by felica to find the card and request the card IDm\PMm\Syscode
 * @param [out] paramOut 8 bytes IDm + 2 bytes code + 6 bytes maximum response delay corresponding to each command
 * @return @ref SDK_PICC_OK success
 */
#define	SDK_PICC_FELICA_POLLING               DDI_RF_CTL_FELICA_POLLING

/**
 * sdkPiccIoctl(SDK_PICC_FELICA_REQ_SERVICE, 0, paramOut)
 * This command is used by felica to find the card and request the card IDm\PMm\Syscode
 * @param [out] paramOut 8 bytes IDm + 2 bytes code + 6 bytes maximum response delay corresponding to each command
 * @return @ref SDK_PICC_OK success
 */
#define	SDK_PICC_FELICA_REQ_SERVICE           DDI_RF_CTL_FELICA_REQ_SERVICE

#define	SDK_PICC_FELICA_REQ_RESPONSE          DDI_RF_CTL_FELICA_REQ_RESPONSE

#define	SDK_PICC_FELICA_R_WHITOUT_ENCRYPTION  DDI_RF_CTL_FELICA_R_WHITOUT_ENCRYPTION

#define	SDK_PICC_FELICA_W_WHITOUT_ENCRYPTION  DDI_RF_CTL_FELICA_W_WHITOUT_ENCRYPTION

#define	SDK_PICC_FELICA_W_WHIT_ENCRYPTION     DDI_RF_CTL_FELICA_W_WHIT_ENCRYPTION

#define	SDK_PICC_FELICA_R_WHIT_ENCRYPTION     DDI_RF_CTL_FELICA_R_WHIT_ENCRYPTION

#define	SDK_PICC_FELICA_W_WHIT_ENCRYPTION_V2  DDI_RF_CTL_FELICA_W_WHIT_ENCRYPTION_V2

#define	SDK_PICC_FELICA_R_WHIT_ENCRYPTION_V2  DDI_RF_CTL_FELICA_R_WHIT_ENCRYPTION_V2

#define	SDK_PICC_FELICA_AUTH                  DDI_RF_CTL_FELICA_AUTH

#define	SDK_PICC_FELICA_AUTH_V2               DDI_RF_CTL_FELICA_AUTH_V2

#define	SDK_PICC_FELICA_RESET_MODE            DDI_RF_CTL_FELICA_RESET_MODE

#define	SDK_PICC_FELICA_REQ_CARD_VER          DDI_RF_CTL_FELICA_REQ_CARD_VER

#define	SDK_PICC_FELICA_REQ_SYSCODE           DDI_RF_CTL_FELICA_REQ_SYSCODE

#endif
