#ifndef SDKEMV_H
#define SDKEMV_H

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

#include "ddiglobal.h"

#include "dllemvb.h"


#define ICC_SLOT_NO    0


#define    SDK_ICC_MANUAL       0x01                // support manual input
#define    SDK_ICC_MAG          0x02                // support swiping card
#define    SDK_ICC_ICC          0x04                // support contact
#define    SDK_ICC_RF           0x08                // support contactless
#define    SDK_ICC_SCAN         0x10

#define  SDK_SYS_RET_OK_MIN          (100)
#define SDK_SYS_RET_ERR_MAX          (-100)

typedef enum
{
    SDK_ICC_NOCARD = SDK_SYS_RET_ERR_MAX + (-1), // detected no card
    SDK_ICC_MORECARD = SDK_SYS_RET_ERR_MAX + (-2), // detected multiple cards
    SDK_ICC_BRUSH_ERR = SDK_SYS_RET_ERR_MAX + (-3), // swiping card error
    SDK_ICC_NODATA = SDK_SYS_RET_ERR_MAX + (-4), //no data
    SDK_ICC_OVER_LIMIT = SDK_SYS_RET_ERR_MAX + (-5), //over limit
    SDK_ICC_RESET_ERR = SDK_SYS_RET_ERR_MAX + (-6),  //reset error
    SDK_ICC_BAT_VOLTAGE_LOW = SDK_SYS_RET_ERR_MAX + (-7)  //low battery voltage
} SDK_ICC_RETURN;

typedef enum
{
    SDK_ICC_CPU,                                     // CPU card
    SDK_ICC_MOBILE,                                  //mobile phone card
    SDK_ICC_SAM,                                     // ATR baud rate is ISO/IEC 7816 srandard SAM card
    SDK_ICC_PSAM,                                    //ATR baud rate is the Ministry of Construction of China standard PSAM card
    SDK_ICC_MEMORY,                                  //emory card
    SDK_ICC_SLE4428,                                 //MEMORY CARD SLE4428
    SDK_ICC_SLE4442,                                 //MEMORY CARD SLE4442
    SDK_ICC_AT24Cxx,                                 //MEMORY CARD AT24Cxx
    SDK_ICC_AT24C01,                                 //MEMORY CARD AT24Cxx
    SDK_ICC_AT24C02,                                 //MEMORY CARD AT24Cxx
    SDK_ICC_AT24C04,                                 //MEMORY CARD AT24Cxx
    SDK_ICC_AT24C08,                                 //MEMORY CARD AT24Cxx
    SDK_ICC_AT24C16,                                 //MEMORY CARD AT24Cxx
    SDK_ICC_AT24C32,                                 //MEMORY CARD AT24Cxx
    SDK_ICC_AT24C64,                                 //MEMORY CARD AT24Cxx
    SDK_ICC_1604,                                    //MEMORY CARD AT88SC1604/IS23SC1604/AT88SC101/102
    SDK_ICC_1608,                                    //MEMORY CARD AT88SC1608/AT88SC153
    SDK_ICC_AT88SC153,                               //MEMORY CARD AT88SC153
    SDK_ICC_AT88SC1608,                              //MEMORY CARD AT88SC1608/
    SDK_ICC_MIFARE,                                  //MIFARE card
    SDK_ICC_CPU24,                                   //2.4G CPU
    SDK_ICC_PSAM_4,                                  
    SDK_ICC_AT88SC101,                               //MEMORY CARD AT88SC101
    SDK_ICC_AT88SC102,                               //MEMORY CARD AT88SC102
    SDK_ICC_AT88SC1604,                              //MEMORY CARD AT88SC1604
} SDK_ICC_CARDTYPE;                                  //card type



typedef enum
{
    SDK_ICC_PINMODE_ONLINE  = 0,
    SDK_ICC_PINMODE_OFFLINEPLAIN =   1,
    SDK_ICC_PINMODE_OFFLINEENC =   2,


}SDK_ICC_PINMODE;


typedef struct
{
    u8 ucCardMode;                                  // actual reading card mode: contactless, contact, swiping card, manual input
    SDK_ICC_CARDTYPE eCardType;                     // card type: such as CPU card / Sam card / Psam card / memory card / Mifare card
} SDK_ICC_PARAM;                                    // card parameters

typedef struct
{

    bool bIsIccMagCard;                              // there is ICC magcard
    u8 ucUIDLen;                                     // UID number length
    u8 ucUID[20];                                    // UID number data
    u8 ucCardLen;                                    // card number length
    u8 asCardNO[20];                                 // card number data
    u8 asExpiredDate[5];                             // card expired date(YYMM)(1950-2049)
    u8 ucTrack1Len;                                  // track 1 length
    u8 asTrack1Data[79 + 1];                         // track 1 valid data are 76 ASCII(7 bits)
    u8 ucTrack2Len;                                  // track 2 length
    u8 asTrack2Data[40 + 1];                         // track 2 data, the "=" in data also need add 0x37
    u8 ucTrack3Len;                                  // track 3 length
    u8 asTrack3Data[107 + 1];                        // track 3 data
}ATTRIBUTE SDK_ICC_CARDDATA;                         // card data

#define     SDK_ICC_CARDNO_MIN_NUM  13          // the minimum number of card number
#define     SDK_ICC_TIMER_AUTO    30000         // automatically return timer 30s
#define     SDK_ICC_TIMER_RESET   2000          // contactless reset time 2s

#define SDK_ICC_AID_NUM 200
#define SDK_ICC_CAPK_NUM 200

#define SDK_EMV_MAX_PATH 128
#define FILE_55FIELD_NAME "sdk55field"
#define FILE_55FIELD_LEN 1024


#define AIDSHIFTNUM    9
#define AIDFLAGOFFSET  510
#define AIDLEN         512
#define AIDENABLE      0x55
#define AIDDISABLE     0xFF
#define MAXAIDINDEX    SDK_ICC_AID_NUM


#define CAPKSHIFTNUM   9
#define CAPKFLAGOFFSET 510
#define CAPKLEN     512
#define CAPKENABLE  0x55
#define CAPKDISABLE 0xFF

//#define MAXCAPKINDEX 50

typedef struct _CAPKDATAINDEX
{
    u8 RID[5];
    u8 CAPKI;
    u8 ifusedflag;
} CAPKDATAINDEX;

typedef struct _AIDDATAINDEX
{
    u8 tradetypevalue;
    u8 AIDLen;
    u8 AID[16];              //5-16
    u8 ASI;                  //0-partial match up to the length;1-match exactly
    u8 ifusedflag;
} AIDDATAINDEX;



typedef enum
{
    SDK_ICC_TRANS_TYPE_PURCHASE = 0,
    SDK_ICC_TRANS_TYPE_CASH = 1,
    SDK_ICC_TRANS_TYPE_ADJUSTMENT = 2,
    SDK_ICC_TRANS_TYPE_PURCHASE_WITH_CASHBACK = 9,
    SDK_ICC_TRANS_TYPE_CASH_DISBURSEMENT = 0x17,
    SDK_ICC_TRANS_TYPE_REFUND = 0x20,
    SDK_ICC_TRANS_TYPE_BALANCE_INQUIRY = 0x31,
    SDK_ICC_TRANS_TYPE_IGNORE = 0xFF

} SDK_ICC_TRANS_TYPE;


typedef struct
{

    unsigned char tradetypevalue;
    unsigned char AidLen;
    unsigned char Aid[16];//5-16
    unsigned char Asi;  //Application Selection Indicator.0-needn't match exactly(partial match up to the length);1-match exactly
    unsigned char AppVerNum[2];
    unsigned char TacDefault[5];
    unsigned char TacOnline[5];
    unsigned char TacDecline[5];
    unsigned char FloorLimit[4];
    unsigned char Threshold[4];
    unsigned char MaxTargetPercent;
    unsigned char TargetPercent;
    unsigned char TermDDOLLen;
    unsigned char TermDDOL[128];
    unsigned char RandTransSel;      //Weather process the Random Transaction Selection(1-process)
    unsigned char VelocityCheck;     //Weather process the Velocity Checking


    unsigned char StatusCheckSupport;
    unsigned char ZeroAmountCheckAllowed;
    unsigned char ReaderCvmRequiredLimit[6];
    unsigned char ReaderContactlessTransactionLimit[6];
    unsigned char ReaderContactlessFloorLimit[6];
    unsigned char bRiskManDataExist;
    unsigned char RiskManData[8];
    unsigned char ZeroAmtAllowOffline;
    unsigned char reserved[256];

} SDK_ICC_EmvSysIni_STRUCT;

typedef struct
{
    unsigned char RID[5];
    unsigned char CAPKI;
    unsigned char HashInd;
    unsigned char ArithInd;
    unsigned char ModulLen;
    unsigned char Modul[248];
    unsigned char ExponentLen;
    unsigned char Exponent[3];
    unsigned char CheckSumLen;
    unsigned char CheckSum[20];
    unsigned char ExpireDate[4];
} SDK_ICC_CAPK_STRUCT;


#ifndef SDK_ICC_EMV_OK_BASE
#define SDK_ICC_EMV_OK_BASE (SDK_SYS_RET_OK_MIN + 100)     //(200)
#endif

#ifndef SDK_ICC_EMV_ERR_BASE
#define SDK_ICC_EMV_ERR_BASE (SDK_SYS_RET_ERR_MAX - 100)     //(-200)
#endif

typedef enum
{
    SDK_SeePhoneErr = (SDK_ICC_EMV_ERR_BASE - 36),    //seephone    
    SDK_Script72TimeOut = (SDK_ICC_EMV_ERR_BASE - 35),    // script timeout
    SDK_QpbocAuthNoPerformed = (SDK_ICC_EMV_ERR_BASE - 34),  // qpboc reader is not mutual authentication
    SDK_QpbocMoreCards = (SDK_ICC_EMV_ERR_BASE - 33),    // qpboc detect multiple cards
    SDK_QpbocNoCard = (SDK_ICC_EMV_ERR_BASE - 32),    // qpboc detect no card
    SDK_QpbocDDAAuthFail = (SDK_ICC_EMV_ERR_BASE - 31),    // qpboc data authentication error
    SDK_EcLackBalanceErr = (SDK_ICC_EMV_ERR_BASE - 30),    // e-cash balance lack
    SDK_QpbocReadLastLogErr = (SDK_ICC_EMV_ERR_BASE - 29),    // qpboc failed to read last record
    SDK_FixedAidAbsentErr = (SDK_ICC_EMV_ERR_BASE - 28),    // the specificed AID not exist
    SDK_ECLoadErr = (SDK_ICC_EMV_ERR_BASE - 27),    // e-cash load error
    SDK_ECNotSupportErr = (SDK_ICC_EMV_ERR_BASE - 26),    // not support e-cash trade
    SDK_AppExpiredErr = (SDK_ICC_EMV_ERR_BASE - 25),    // application expired
    SDK_AppEffectErr = (SDK_ICC_EMV_ERR_BASE - 24),    // application is not effective
    SDK_TryAnotherModeErr = (SDK_ICC_EMV_ERR_BASE - 23),    // use PBOC to handle
    SDK_TransNotAcceptErr = (SDK_ICC_EMV_ERR_BASE - 22),    // transaction is not accept
    SDK_TransTerminateErr = (SDK_ICC_EMV_ERR_BASE - 21),    // transaction terminated
    SDK_TransOfflineDeclineErr = (SDK_ICC_EMV_ERR_BASE - 20),    // transaction offline decline
    SDK_TransOnlineDeclineErr = (SDK_ICC_EMV_ERR_BASE - 19),    // transaction online decline
    SDK_CDAFormatErr = (SDK_ICC_EMV_ERR_BASE - 18),    // CDA data format error
    SDK_NoLogErr = (SDK_ICC_EMV_ERR_BASE - 17),    // no record
    SDK_AppSelectTryAgainErr = (SDK_ICC_EMV_ERR_BASE - 16),    // reselect application
    SDK_InitAppNotAcceptErr = (SDK_ICC_EMV_ERR_BASE - 15),    // application initialization is not accepted
    SDK_AppBlockErr = (SDK_ICC_EMV_ERR_BASE - 14),    // application is locked
    SDK_NeedMagCardErr = (SDK_ICC_EMV_ERR_BASE - 13),    // need magnetic card, fallback workflow
    SDK_AppTimeOutErr = (SDK_ICC_EMV_ERR_BASE - 12),    // read card overtime
    SDK_CardBlockErr = (SDK_ICC_EMV_ERR_BASE - 11),    // card lock
    SDK_CancelTransErr = (SDK_ICC_EMV_ERR_BASE - 10),    // cancel transaction
    SDK_NotAcceptErr = (SDK_ICC_EMV_ERR_BASE - 9),     // not accept service
    SDK_IccDataRedundErr = (SDK_ICC_EMV_ERR_BASE - 8),     // returned data reduplicated
    SDK_NoAppSelErr = (SDK_ICC_EMV_ERR_BASE - 7),     // no application to choose
    SDK_IccReturnErr = (SDK_ICC_EMV_ERR_BASE - 6),     // return data error
    SDK_IccCommandErr = (SDK_ICC_EMV_ERR_BASE - 5),     // return command error
    SDK_IccDataFormatErr = (SDK_ICC_EMV_ERR_BASE - 4),     // data format error
    SDK_OnlineDecline = (SDK_ICC_EMV_ERR_BASE - 3),     // online reject
    SDK_OfflineDecline = (SDK_ICC_EMV_ERR_BASE - 2),     // offline reject
    SDK_PSENotFoundErr = (SDK_ICC_EMV_ERR_BASE - 1),     // no PSE directory

    SDK_OfflineApprove = (SDK_ICC_EMV_OK_BASE + 1),      // offline approve
    SDK_OnlineApprove = (SDK_ICC_EMV_OK_BASE + 2),      // online approve
    SDK_OnlineWait = (SDK_ICC_EMV_OK_BASE + 3),      // online wait
    SDK_UserSelect = (SDK_ICC_EMV_OK_BASE + 4),      // select user
    SDK_ShowRandNum = (SDK_ICC_EMV_OK_BASE + 5),      // display random number
    SDK_NeedRefer = (SDK_ICC_EMV_OK_BASE + 6),      // need reference
    SDK_NeedReversal = (SDK_ICC_EMV_OK_BASE + 7),      // need reversal
    SDK_DispLog = (SDK_ICC_EMV_OK_BASE + 8),      // display log
    SDK_ReadLogEnd = (SDK_ICC_EMV_OK_BASE + 9),      // read the end of log
    SDK_TransOnlineApprove = (SDK_ICC_EMV_OK_BASE + 10),     // transaction online approved
    SDK_TransOfflineApprove = (SDK_ICC_EMV_OK_BASE + 11),     // transaction offline approved
    SDK_IccEasyFlow = (SDK_ICC_EMV_OK_BASE + 12),     // simplify flow
    SDK_ReadECBalance = (SDK_ICC_EMV_OK_BASE + 13),     // read e-cash balance
    SDK_TransOK_ARPCErr = (SDK_ICC_EMV_OK_BASE + 14),     // APRC error, but the card allow transaction success
    SDK_ICCNoCapk = (SDK_ICC_EMV_OK_BASE + 15),     // qpboc trans no CAPK
    SDK_OfflineNotSupport = (SDK_ICC_EMV_OK_BASE + 16),
    SDK_PAYWAVEIUPTRYAGAIN = (SDK_ICC_EMV_OK_BASE + 17)   //paywave IUP need try again
} SDK_EMV_RLT;


#define SDK_ICC_TRANS_MAXNUM    300                 // the maximum record of emv transaction
typedef struct
{
    bool bIsFixed;                // TRUE: select the fixed AID; FALSE: do not select the fixed AID
    u8 uclen;                     // byte length of Aid
    u8 heAid[16];                 // Aid data
} SDK_ICC_FIXED_AID;

typedef enum
{
    SDK_ICC_ALL_FLOW = 1,               // intact flow
    SDK_ICC_EASY_FLOW = 2,               // simplified flow
    SDK_ICC_EC_QUERY = 3,               // query e-cash balance
    SDK_ICC_EC_LOAD = 4,               // load
    SDK_ICC_READLOG = 5                // read log
} SDK_ICC_FLOW_MODE;


typedef enum
{
    SDK_ICC_WAIT,
    SDK_ICC_OFFLINE_PIN_ERR,
    SDK_ICC_OFFLINE_PIN_SUC,
    SDK_ICC_INPUT_PIN_AGAIN
} SDK_ICC_PROMPT_TYPE;


typedef struct
{


    unsigned char  ucAmntAuth[6];     // Authorize amount(unsigned char), for cash back, the amount required to include the amount of ulAmntOther.
    unsigned char  ucAmntOther[6];    // Other amount(unsigned char)
    SDK_ICC_TRANS_TYPE  ucTransType;  // Transaction type'9C', 0-Consumer/Services 1-Cash/Cash back
    unsigned char  aucTransDate[3];   // Transaction Date YYMMDD
    unsigned char  aucTransTime[3];   // Transaction time HHMMSS


}SDK_ICC_TORNTRANSDATA;

typedef struct
{

    unsigned char  ucAmntAuth[6];     // Authorize amount(unsigned char), for cash back, the amount required to include the amount of ulAmntOther.
    unsigned char  ucAmntOther[6];    // Other amount(unsigned char)
    unsigned char  ucTransNo[4];      // Transaction Sequence Counter(4 BYTE)
    SDK_ICC_TRANS_TYPE  ucTransType;     // Transaction type'9C', 0-Consumer/Services 1-Cash/Cash back
    unsigned char  aucTransDate[3]; // Transaction Date YYMMDD
    unsigned char  aucTransTime[3]; // Transaction time HHMMSS
    ICC_KERNEL_ID uckernelid;
    SDK_ICC_FLOW_MODE eFlowMode;              // 01 intact flow; 02 simplified flow; 03 query balancd; 04:load; 05:read log
    SDK_ICC_FIXED_AID stFixedAid;             // whether to choose fixed AID


    s32 (*callbackDispCardOut)(void);                     // display take away the card, after InitialApp the qpboc just be used
    s32 (*callbackInputPWD)(u8 ucPINTryCount, u8 ucIccEncryptWay, u8 *pheCreditPwd);    // enter password
    s32 (*callbackDispCandAppList)(u8 ucCandAppNum, u8 **pheCandApp);
    s32 (*callbackDispPromptData)(unsigned char ePromptType);// Display prompt information according to ePromptType
    s32 (*callbackUnionpayPBOCCredentialVerify)(void);// verify ID card, return value: 0 ->pass verification; not 0 ->failed to verify
    s32 (*callbackEmvProcessRefer)(u8 ucSource);
    s32 (*callbackTornTransRecoverData)(SDK_ICC_TORNTRANSDATA *torntrans);
    s32 (*callbackDiscoverOperatorSpecExtendlog)(void);
    s32 (*CallbackDiscoverDPasOperatorSpecProcessBeforeGPO)(void);
    s32 (*CallbackDiscoverOperatorSpecPostComplete)(void);
    s32 (*CallbackAppConfigTagSets)(void);
	s32 (*CallbackDataExchange)(void);

} SDK_ICC_TRADE_PARAM;


typedef enum
{
    // Environment:                     Operating Control
    // Financial Institution(F)  Merchant(M)  Cardholder(C)
    // All Server (SERVER):
    // Only online(ON)                        11      21          --
    // The offline have the ability to online(ON_OFF) 12    22        --
    // Only offline(OFF)               13     23          --
    //
    // Self-service(SELF):
    // Only online(ON)                 14     24      34
    // The offline have the ability to online(ON_OFF) 15  25      35
    // Only offline(OFF)                16        26      36
    // Remarks: The terminals which type is '14','15','16' and have cash payment ability(subjoin terminal performance byte 1, 'cash' bit = '1') can be regard as ATM
    // other type terminals cannot be regard as ATM
        SDK_ICC_F_SERVER_ON = 0x11,
    SDK_ICC_F_SERVER_ON_OFF = 0x12,
    SDK_ICC_F_SERVER_OFF = 0x13,
    SDK_ICC_F_SELF_ON = 0x14,
    SDK_ICC_F_SELF_ON_OFF = 0x15,
    SDK_ICC_F_SELF_OFF = 0x16,
    SDK_ICC_M_SERVER_ON = 0x21,
    SDK_ICC_M_SERVER_ON_OFF = 0x22,
    SDK_ICC_M_SERVER_OFF = 0x23,
    SDK_ICC_M_SELF_ON = 0x24,
    SDK_ICC_M_SELF_ON_OFF = 0x25,
    SDK_ICC_M_SELF_OFF = 0x26,
    SDK_ICC_C_SELF_ON = 0x34,
    SDK_ICC_C_SELF_ON_OFF = 0x35,
    SDK_ICC_C_SELF_OFF = 0x36
} SDK_ICC_TERM_TYPE;



typedef struct
{

    u8 asIFDSerialNo[8];         // "9F1E"   IFD Serial Number
    u8 asTerminalNo[9];         // terminal number "9F1C"
    u8 heMerchCateCode[2];      // merchant code "9F15"
    u8 asMerchantNo[16];        // merchant number "9F16"
    u8 asMerchantName[129];      // merchant name "9F4E"
    u8 bcCountryCode[2];        // country code "9F1A"
    u8 bcTransCurcyCode[2];     // transaction currency code "5F2A"
    u8 ucTransCurcyExp;         // transaction currency exponent "5F36"
    u8 heTermTransPredicable[4];// terminal transaction predicable "9F66"
    u8 heTermCapab[3];          // terminal capability "9F33"
    u8 heTermAddCapab[5];       // terminal additional capability "9F40"
    u8 bcTransReferCurcyCode[2];   //Transaction Reference Currency Code  "9F3c"
    u8 ucTransReferCurcyExp;       //Transaction Reference Currency  exponent "9F3D"
    u8 bcForceOnline;           //Force online flag
    SDK_ICC_TERM_TYPE eTermType;// termianl type "9F35"
    bool bIsSupportQPBOC;
    bool bIsSupportPAYWAVE;
    bool bIsSupportPAYPASS;
    u8 bcPaypassMerchantCustData[20];   //Paypass Merchant Custom Data  "9F7C"
    u8 bcPaypassCardDataInputCapability;  //paypass Card Data Input Capability "DF8117"
    u8 bcPaypassSecurityCapability;       //paypass security Capability "DF811F"
    u8 ucCVMCap_CVMReq;                 // paypass CVM Capability ? CVM Required  DF8118
    u8 ucCVMCap_NoCVMReq;               // paypass CVM Capability ? No CVM Required DF8119
    u8 ucMagCVMCap_CVMReq;              // paypass Mag-stripe CVM Capability ? CVM Required  DF811E
    u8 ucMagCVMCap_NoCVMReq;            // paypass Mag-stripe CVM Capability ? No CVM Required DF812C
    u8 ucPaypassKernerCfg;              // paypass Kernel Configuration DF811B
    bool bIsSupportPaywaveDRLCheck;
    bool bIsSupportDISCOVERDPAS;
    bool bIsSupportEXPRESSPAY;
    bool bIsSupportPUREPAY; 
    bool bIsSupportDeferAuthor;
    u8 heDiscoverTermTransPredicable[4];    //discover terminal transaction predicable "9F66"
    u8 heExpressEnhancedCtlRdCap[4];        //express Enhanced Contactless Reader Capabilities
    u8 hePureTermClsCap[5];                 //pure Contactless Application/Kernel Capabilities
    bool bIsSupportMIR;                 // MIR kernel support flag
    
    
} SDK_ICC_CFG_READERPARAM;


// 20130702
typedef struct
{
    unsigned char ucAidLen;
    unsigned char asAid[16];//5-16
    unsigned char ucAppLabelLen;
    unsigned char asAppLabel[16];
    unsigned char ucPreferNameLen;
    unsigned char asPreferName[16];
    unsigned char ucPriority; //tag'87'
    unsigned char ucLangPreferLen;
    unsigned char asLangPrefer[8];//2-8
    unsigned char ucIcti; //Issuer Code Table Index.lang used for display app list according to ISO8859.but not include Chinese,Korea,etc.
    unsigned char ucICTILen;
    unsigned char ucAidInTermLen;
    unsigned char asAidInTerm[16];
    unsigned char ucKernelIdentifierLen;
    unsigned char asKernelIdentifier[8];    //Kernel Identifier   20121217
    unsigned char ucReqKernelID;

} SDK_ICC_AIDLIST;



typedef struct {

    unsigned char RID[5];
    unsigned char CAPKI;
    unsigned char CERTSerial[3];

}SDK_ICC_IPK_REVOKE;


#define PAYWAVEAPPPROGIDNUM 10
#define PAYWAVEAPPPROGIDLEN 16

typedef struct _SDK_PAYWAVE_READERLIMITSET
{
    u8 AppProgIDlen;
    u8 AppProgID[PAYWAVEAPPPROGIDLEN];
    u8 StatusCheckSupFlag;
    u8 ZeroAmtAllowedFlag;       //1: Option 1   2:Option 2
    u8 ClsTransLimitEnableFlag;
    u8 ClsCVMLimitEnableFlag;
    u8 ClsFloorLimitEnableFlag;
    u8 ReaderClsTransLimit[6];
    u8 ReaderClsCVMLimit[6];
    u8 ReaderClsFloorLimit[6];

} SDK_PAYWAVE_READERLIMITSET;

typedef struct
{
    struct _SDK_PAYWAVE_READERLIMITSET paywavereaderlimitparam[PAYWAVEAPPPROGIDNUM];

} SDK_PAYWAVE_READERLIMITSETS;

typedef struct _PAYDATA
{

    SDK_ICC_PARAM *pstIccParam;
    SDK_ICC_TRADE_PARAM *pstIccTradeParam;
    u8 ContactCardStatus;
    u8 bIsPaypassTornLog;
    u8 ubcPaypassTornAmount[6];
    u8 ubcPaypassTornAmountOther[6];
    SDK_ICC_TRADE_PARAM tradebakIccParam;
    SDK_ICC_TRADE_PARAM tradebakIccTradeParam;


} PAYDATA;


typedef struct _PAYDATA_APP_ICCPARAM
{
    
    SDK_ICC_PARAM pstIccParam;
    SDK_ICC_TRADE_PARAM pstIccTradeParam;
    
}PAYDATA_APP_ICCPARAM;

typedef struct _SDK_ICC_TRADE_RESULTVALUE
{
    
    unsigned char POSEntryMode;
    unsigned char TVR[5];
    unsigned char TSI[2];
    unsigned char KernelID;
    unsigned char CurrentTransType;
    unsigned char bNeedSignature;
    unsigned char bNeedOnlinePIN;
    unsigned char TransResult;
    
}SDK_ICC_TRADE_RESULTVALUE;





typedef struct _SDK_EXPRESSPAY_DRL_PARAM
{
    
    unsigned char SetId;
	unsigned char TransLimitpreset;
	unsigned char TransLimit[6];
    unsigned char FloorLimitpreset;
	unsigned char FloorLimit[6];
	unsigned char CVMLimitpreset;
	unsigned char CVMLimit[6];
    
    
}SDK_EXPRESSPAY_DRL_PARAM;



#define SDK_EXPRESSPAY_DRLSETSMAXNUM 16
typedef struct _SDK_EXPRESSPAY_DRL_PARAMSETS
{
    
    unsigned char DRLSupport;
    struct _SDK_EXPRESSPAY_DRL_PARAM DefaultDRLSet;
    unsigned char DRLSetsNum;
	struct _SDK_EXPRESSPAY_DRL_PARAM DRLSets[SDK_EXPRESSPAY_DRLSETSMAXNUM];
    
    
}SDK_EXPRESSPAY_DRL_PARAMSETS;



typedef struct _SDK_ENTRYPOINT_OUTPARAMETERSET
{   
    
	unsigned char OutcomeParSet[9];
	unsigned char status;
	unsigned char start;
	unsigned char CVM;
	unsigned char UIRequestOnOutPresent;
	unsigned char UIRequestOnRestartPresent;
	unsigned char DataRecordPresent;
	unsigned char DisDataPresent;
	unsigned char ReceiptinoutParameter;
	unsigned char AIPinoutParameter;
	unsigned char FieldoffinoutParameter;
	unsigned char RemovalTimeoutinoutParameter[2];
	unsigned char OnlineResDatainoutParameter;
    
}SDK_ENTRYPOINT_OUTPARAMETERSET;


typedef struct _SDK_ENTRYPOINT_USERINTERFACEREQDATA
{
    
	unsigned char MessageID;
	unsigned char Status;
	unsigned char HoldTime[3];
	unsigned char LanguagePreference[8];
	unsigned char ValueQualifier;
	unsigned char value[6];
	unsigned char CurrencyCode[2];
	unsigned char LanguagePreferenceLen;
    
}SDK_ENTRYPOINT_USERINTERFACEREQDATA;



extern AIDDATAINDEX gAidIndex[MAXAIDINDEX];

extern s32 sdkIccGetOnlineData(u8 ucOnlineResult, u8 *pasRspCode, u8 *pheIssuerAuthData, s32 siIssuerAuthDataLen, u8 *pucScript, s32 siScriptLen);

extern s32 sdkIccGetECQueryMsg(u8 *pbcFirstCurrencyCode, u8 *pbcFirstBalance, u8 *pbcSecondCurrencyCode, u8 *pbcSecondBalance);

extern s32 sdkIccDealEmvFlow(const SDK_ICC_TRADE_PARAM *pstIccTradeParam, const SDK_ICC_PARAM *pstIccParam);
extern s32 sdkIccTransFlow1(SDK_ICC_TRADE_PARAM *pstIccTradeParam, SDK_ICC_PARAM *pstIccParam);
extern s32 sdkIccTransFlow2(const SDK_ICC_TRADE_PARAM *pstIccTradeParam, const SDK_ICC_PARAM *pstIccParam);

extern s32 sdkMagReadData(SDK_ICC_PARAM *pstIccParam, SDK_ICC_CARDDATA *pstCardData);

extern s32 sdkIccGetCardData(SDK_ICC_CARDDATA *pstCardData);




extern void sdkInitEMV(void);


extern s32 sdkIccLoadDefaultAidList(const SDK_ICC_EmvSysIni_STRUCT *aidList, s32 aidNum);
extern s32 sdkIccAddAnyAIDList(const SDK_ICC_EmvSysIni_STRUCT *pstInAIDList, s32 siAIDNum);
extern s32 sdkIccGetAnyAIDList(s32 siStartIndex, s32 siAIDNum, SDK_ICC_EmvSysIni_STRUCT *pstOutAIDList, s32 *psiOutAIDNum);
extern s32 sdkIccGetAIDListNum(s32 *psiInAIDListNum);
extern s32 sdkIccDelOneAID(const u8 tradetypevalue, const u8 *pheInAID, s32 siAIDLen);
extern void sdkIccDelAllAIDLists(void);
extern s32 sdkIccLoadAIDList(void);


extern s32 sdkIccLoadDefaultCAPKList(const SDK_ICC_CAPK_STRUCT *capkList, s32 capkNum);
extern s32 sdkIccAddAnyCAPKList(const SDK_ICC_CAPK_STRUCT *pstInCAPKList, s32 siCAPKNum);
extern s32 sdkIccGetAnyCAPKList(s32 siStartIndex, s32 siCAPKNum, SDK_ICC_CAPK_STRUCT *pstOutCAPKList, s32 *psiOutCAPKNum);
extern s32 sdkIccGetCAPKListNum(s32 *psiInCAPKListNum);
extern s32 sdkIccDelOneCAPK(const u8 *pheInRID, s32 siCAPKIndex);
extern void sdkIccDelAllCAPKLists(void);
extern s32 sdkIccLoadCAPKList(void);


extern s32 sdkIccAddIpkRevocList(SDK_ICC_IPK_REVOKE *iccipkrevoke);
extern s32 sdkIccDeleteIpkRevocList(SDK_ICC_IPK_REVOKE *iccipkrevoke);
extern void sdkIccDeleteAllIpkRevocList(void);


extern s32 sdkIccReadTLV(const u8 *pheTag, u8 *pheOutData, s32 *psiOutLen);
extern s32 sdkIccCfgTLV(const u8 *pheTag, u8 *pheTagData, u32 psiTagDataLen);
extern void sdkIccGetMagCardData(void);

extern s32 sdkIccCfgReaderParam(SDK_ICC_CFG_READERPARAM *pstCfgReaderParam);
extern s32 sdkIccGetReaderParam(SDK_ICC_CFG_READERPARAM *pstCfgReaderParam);

extern s32 sdkPaywaveAddReaderLimitSet(SDK_PAYWAVE_READERLIMITSET *paywavereaderlimitparam);
extern s32 sdkPaywaveDeleteReaderLimitSet(SDK_PAYWAVE_READERLIMITSET *paywavereaderlimitparam);
extern void sdkPaywaveDeleteAllReaderLimitSet(void);
extern s32 sdkPaywaveIUPFlow(SDK_ICC_TRADE_PARAM *pstIccTradeParam, SDK_ICC_PARAM *pstIccParam);

extern void sdkIccGetTradeResultGlbValue(SDK_ICC_TRADE_RESULTVALUE *icctradereslutvalue);

extern s32 sdkIccSetOnlineRspData(unsigned char *RspCode, unsigned char
        *AuthCode, int AuthCodeLen, unsigned char *IAuthData, int
        IAuthDataLen, unsigned char *script71, int Script71Len, unsigned char *script72, int Script72Len);

extern s32 sdkIccGetScriptResult(s32 *psiScriptResultLen, u8 *pheScriptResult);



extern void sdkEmvEntryPoint_Init(void);



extern void sdkExpressPayDRLSetsInit(void);
extern s32 sdkExpressPayDRLSetsInjectDefault(SDK_EXPRESSPAY_DRL_PARAM *defaultdrlset);
extern s32 sdkExpressPayDRLSetsInjectSpec(SDK_EXPRESSPAY_DRL_PARAM *drlsets, s32 drlsetsnum);
extern void sdkIccGetOutcome(SDK_ENTRYPOINT_OUTPARAMETERSET *outcome);
extern void sdkIccGetUIRequestOnOut(SDK_ENTRYPOINT_USERINTERFACEREQDATA *uirequestonout);
extern void sdkIccGetUIRequestOnRestart(SDK_ENTRYPOINT_USERINTERFACEREQDATA *uirequestonrestart);
extern bool sdkIccCheckIfneedSecondTap(void);
extern s32 sdkContactlessSendTapProcessFlow(SDK_ICC_TRADE_PARAM *pstIccTradeParam, SDK_ICC_PARAM *pstIccParam);
extern s32 sdkPurePaySndTapFlowGetTransResult(s32 *transresult);

extern u8 sdkIccGetSelectedKernelID(void);
extern void sdkEmvDebug(u8 flag);
extern void sdkIccTransFreeAllMem(void);
extern void sdkEmvSetAppDir(char *path);


#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */


#endif

