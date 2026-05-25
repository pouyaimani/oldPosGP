/*
 ============================================================================
  Name        : posInterface.h
  Created on: Aug 29, 2024
  Author: Mo
 ============================================================================
 */
/***************************************************************************/
#ifndef _POS_INTERFACE_H_
#define _POS_INTERFACE_H_
/***************************************************************************/
#ifdef __cplusplus
extern "C" {
#endif
/***************************************************************************/
// =========== toolchain/ndk/toolchains/arm-none-eabi-hf7.2.1/prebuilt/linux-x86/arm-none-eabi/include ===========
#define __USE_XOPEN
#define _GNU_SOURCE
#include "lvgl.h"
// #include "../lvgl/lvgl.h"
#include "lv_port_disp.h"
#include "lv_port_indev.h"
#include "sdkGlobal.h"
#include "sdk_mbedtls_ssl.h"
/***************************************************************************/
#define DEBUG_MODE
//#define TEST_ENVIRONMENT
#define APP_VER "VPNAP330000001"
//#define CHANGE_SERIAL			"T3335301003903" 
#define CHANGE_SERIAL			"T3065370041474"
//#define CHANGE_SERIAL			""  // kiccc "00052030305" // kiccc "T3065170001428" // sepehr(sigle)"T3065170001214" // pna,sepehr(multi), kiccc"T3065170005536" 
									// pna "T3335301003901" "T3060070001578" "T3065170000112" // Sepehr Operation [T3335301003905]
#define PNA_APP_VERSION			"09012604101R" // brand[09] model[02] date[2410] version[100] //105 -> 106 
                               
#define PNA_TMS_VERSION         "1.3.1" //Stable
#define PNA_RELEASE_DATE        "1405-02-02"
/***************************************************************************/
#define MAX_LEN_DATA			2048
#define MAX_TRX_COUNT			1000
#define FILE_TRANSACTIONS		"/mtd2/app_data"
#define FILE_SETTING			"/mtd0/setting.bin"
#define FILE_CONFIG				"/mtd0/config.bin"
#define FILE_TURNROW			"/mtd0/turnrow.bin"
#define FILE_IBAN				"/mtd0/iban.bin"
#define FILE_SHIFTS_INFO		"/mtd0/shifInfo.bin"
#define FILE_TEMP_TRX			"/mtd0/tmp_trx.bin"
#define FILE_TRX_IDX			"/mtd0/trxIdx.bin"
#define FILE_ACCOUNTS_INFO		"/mtd0/accounts.bin"
/***************************************************************************/
//app address in ram
#define MCU_BASE_ADDR  (0x1000000)
#define APP_START      (0xD8000)
#define APP_CORE_START (APP_START + 0x200)
//end
/***************************************************************************/
// #define MAX_FARA_GOODS_COUNT 5
// typedef enum FG_FARA_GUILDS
// {
// 	FG_GROCERIES = 1,
// 	FG_DAIRIES = 2,
// 	FG_PROTEINS = 3,

// }FaraGuilds;
// typedef struct FG_FARA_GOODS
// {
// 	FaraGuilds guild;
// 	char gName[64];
// 	char barCode[24];
// 	int  count;
// 	char gPrice[12+1];

// }FaraGoods;
// typedef struct FB_FARA_BASKET
// {
// 	FaraGoods faraGoods[MAX_FARA_GOODS_COUNT];
// 	char cPrice[12+1];

// }FaraBasket;
// FaraBasket faraBasket;

/***************************************************************************/
#define KEY_MASK_0          (0x01<<0)
#define KEY_MASK_1          (0x01<<1)
#define KEY_MASK_2          (0x01<<2)
#define KEY_MASK_3          (0x01<<3)
#define KEY_MASK_4          (0x01<<4)
#define KEY_MASK_5          (0x01<<5)
#define KEY_MASK_6          (0x01<<6)
#define KEY_MASK_7          (0x01<<7)
#define KEY_MASK_8          (0x01<<8)
#define KEY_MASK_9          (0x01<<9)
#define KEY_MASK_ENTER      (0x01<<10)
#define KEY_MASK_ESC        (0x01<<11)
#define KEY_MASK_UP         (0x01<<12)
#define KEY_MASK_DOWN       (0x01<<13)
#define KEY_MASK_FUNCTION   (0x01<<13)
#define KEY_MASK_CLEAR      (0x01<<15)
#define KEY_MASK_ALL        (0xFFFFFFFF)
/***************************************************************************/
#define FONT_SIZE_S		16
#define FONT_S 			&my_font_16
#define FONT_SIZE_M		20
#define FONT_M 			&my_font_20
#define FONT_SIZE_L		24
#define FONT_L 			&my_font_24
/***************************************************************************/
#define MAX_ITEMS 		20
#define STSBAR_HEIGHT   36
#define ROW_HEIGHT      33-1
#define TITLE_ROW		0
#define FIRST_MSG_ROW	1
#define SEC_MSG_ROW		2
#define THIRD_MSG_ROW	3
#define EDIT_ROW		4
#define DETAIL_ROW		5
#define BUTTONS_ROW		6

#define MESSAGE_TIMEOUT	1500
#define TICKET_TIMEOUT	6000
#define INFO_TIMEOUT	12000
#define MENU_TIMEOUT	30000
#define INPUT_TIMEOUT	30000
#define INPUTEX_TIMEOUT	45000
#define COMMU_TIMEOUT	30000
#define WIFI_TIMEOUT	60000
#define TRX_TIMEOUT		60000
/***************************************************************************/
#define BACK_COLOR			lv_color_make(0xFF, 0xFF, 0xFF)
#define FORE_COLOR			lv_color_make(0x00, 0x00, 0x00)
#define RED_COLOR			lv_color_make(0xFF, 0x10, 0x10)
#define LGREEN_COLOR		lv_color_make(0x4E, 0xDF, 0x5B)
#define DGREEN_COLOR		lv_color_make(0x63, 0xD4, 0x52)
#define BLUE_COLOR			lv_color_make(0xCD, 0x7B, 0x3E)
#define VIOLET_COLOR		lv_color_make(0x65, 0x2d, 0x90)
#define ORANGE_COLOR		lv_color_make(0x1E, 0x93, 0xF7)
#define SEPEHR_COLOR		lv_color_make(0x06, 0x87, 0xA1)
#define GRAY_COLOR			lv_color_make(0xC8, 0xC8, 0xC8)
#define BLACK_COLOR			lv_color_make(0x00, 0x00, 0x00)
/***************************************************************************/
#define TMK_INDEX	0
#define TK_INDEX	1
#define LTAK_INDEX	2
#define TAK_INDEX	3
#define TPK_INDEX	4
#define TDK_INDEX	5
#define TMP_INDEX	6
#define TMH_INDEX	7
/***************************************************************************/
// typedef enum ST_PSP
// {
// 	// PSP_NONE = 0,
// 	// AyrikTms : 037.152.187.148:8186
// 	PSP_AYRIK_PEP = 1,		// 185.060.032.039:7000 ; 021-23505 ; version
// 	PSP_AYRIK_PNA = 2,		// 087.107.134.121:7000 ; 021-48006 ; 4-version
// 	PSP_AYRIK_SEPEHR = 3,	// 193.003.031.051:7000 ; 1686      ; 6-version
// 	PSP_PEP = 4,			// 185.060.032.045:7003 ; 021-23505 ; 15010:tms
// 	PSP_PNA = 5,			// 087.107.134.151:5050 ; 021-48006 ; 087.107.134.209:1010:tms
// 	PSP_SEPEHR = 6,			// Test 81.12.3.26:16013; 1686		; 70:nii ; TMK [B8F8A0543046F1E4F8191D9B263B816E] 
// 							// Test SN1[T3065170005536]T1[22000572]M1[220000000000561]
//         					// Test SN2[T3065170001214]T2[22000682]M2[220000000000678]
// 							// Main 193.3.31.31:16009 ; 1686    ; 03:nii ; TMK [BFF475B57031109EBFF475B57031109E]
// 	PSP_KICCC = 7,			// LOGON:185.079.060.004:11113 ; TRX:217.218.063.100:17777 ; 8861 
// 							// V72_SN[00052030305]
// }PSP;



#define  SDK_TRX_ERR			-140
#define  SDK_CONFIG_ERR			SDK_TRX_ERR-1
#define  SDK_SECURITY_ERR		SDK_TRX_ERR-2
#define  SDK_MASTER_KEY_ERR		SDK_TRX_ERR-3
#define  SDK_TRX_REPEAT		    SDK_TRX_ERR-4

#define  SDK_COMM_ERR			-150
#define  SDK_COMM_CON_ERR		SDK_COMM_ERR-1
#define  SDK_COMM_SEND_ERR		SDK_COMM_ERR-2
#define  SDK_COMM_RECV_ERR		SDK_COMM_ERR-3
#define  SDK_COMM_ACTION_ERR	SDK_COMM_ERR-4


#define PRC_LOGON_PNA					"920000"
#define PRC_CONFIG_PNA					"930000"
#define PRC_BALANCE_INQUIRY_PNA			"310000"
#define PRC_PURCHASE_PNA				"000000"
#define	PRC_BILL_PAYMENT_PNA			"170000"
#define	PRC_VOUCHER_PNA					"180000"
#define	PRC_TOPUP_PNA					"220000"
#define PRC_LOGON_RKI_PNA				"600000"

enum
{
    PIN_NONE,
    PIN_NUM,
    PIN_CLEAR,
    PIN_ENTER,
    PIN_ESC,
    PIN_ERR,
};
/***************************************************************************/
#define 		FALSE 						0
#define 		TRUE 						1
#define 		BUFCLR(szBuf)            	memset(szBuf, 0, sizeof(szBuf))	// clear buffer
#define 		F_STR_ATOI(STR, BASE)       strtol(STR, NULL, BASE)
#define 		LENSTRUCT(arr) 				((int) (sizeof (arr) / sizeof (arr[0])))

#define         PRC_LOGON_PNA				"920000"
#define         PRC_CONFIG_PNA				"930000"
#define         PRC_BALANCE_INQUIRY_PNA		"310000"
#define         PRC_PURCHASE_PNA			"000000"
#define	        PRC_BILL_PAYMENT_PNA		"170000"
#define	        PRC_VOUCHER_PNA				"180000"
#define	        PRC_TOPUP_PNA				"220000"
#define         PRC_LOGON_RKI_PNA			"600000"
#define         PRC_KAHROBA_PURCHASE_PNA	"000000" // ToDo
#define         PRC_KAHROBA_BALANCE_PNA	    "310000"
#define         PRC_REFAHI_PURCHASE_PNA	    "690002"

// ToDo


#define 		GPRS_SIM_1 					0
#define 		GPRS_SIM_2					1

////////////////// posPlatform rtos ////////////////////
#define WIFI_IOCTL_GET_HISTORY_AP 0xff
#define WIFI_IOCTL_SET_HISTORY_AP 0xff
#define WIFI_IOCTL_DEL_HISTORY_AP 0xff
#define WIFI_IOCTL_GETWPASTATUS 0xff
#define WIFI_IOCTL_SET_WIFI_SLEEP 0xff

typedef struct wpa_status
{    
    char bssid[20];
    char ssid[128];
    int netid;
    char wpa_state[32];
    char ip[16];
    char mac[20];
    
}wifi_wpa_status_t;

//==================================================/

////////////////////////// FARA

#define SecRelControlInfo	"0800050202031500"

//==================================================/

typedef enum
{
	CL_NORMAL = 1,
	CL_SPECIFIC = 2,

} ChargeLevel;

typedef enum EN_OperatorCode
{
	OPCODE_MCI = 919,
	OPCODE_MTN = 935,
	OPCODE_RTL = 920,

} OperatorCode;

typedef enum
{
	OT_NONE = 0,
	OT_MCI = 1,
	OT_MTN = 2,
	OT_RTL = 3,

} OperatorType;
////////////////////////////////////////////////////////
typedef struct
{
    TerminalInfo tInfo;
    DeviceVersionInfo vInfo;

	bool gIsWifiExist;
	bool gIsGprsExist;
	bool gIsLedExist;
	bool gIsPrintExist;
	bool gIsAudioExist;
	bool gIsScannerExist;
	bool gIsDeviceDebug;
	bool gIsHalSupportSwitchCell;
	bool gIsBTExist;

} TerminalInformation;

typedef struct
{
	int index;
	char title[128];
	int enabled;
	long code;
	long price;
	unsigned int align;
} MenuItems;

typedef enum MT_MaskType
{
	MT_NONE = 0,

	MT_NUMBER = 1,
	MT_PRICE = 2,
	MT_CELLPHON = 3,
	MT_DATE = 4,
	MT_TIME = 5,
	MT_IP_ADDRESS = 6,
	MT_BRIGHTNESS = 7,
	MT_PURCHASE_ID = 8,

	MT_PASSWORD = 10,
	MT_PINBLOCK = 11,
	MT_WIFI_PASSWORD = 12,

} MaskType;

struct ST_TurnRow
{
	char BachNo[7];
	char StanNo[7];
	char LastStanNo[7];
	char OriginalStanNo[7];
};
typedef struct ST_TurnRow TurnRow;

typedef struct
{
	char iban[64];
	char bankName[64];
	int sharePercent;
} IbanInfo;

typedef struct
{
	char TerminalNo[16];
	char MerchantNo[32];
	char MerchantName[128];
	char MerchantPhone[32];
	char MerchantAddress[64];
	char MerchantPostalCode[16];
	char MerchantUniqueId[32];

	char VoucherTerminalNo[16];
	char VoucherMerchantNo[32];

	char firstTpdu[10+1];		// Balance, Purchase
	char secondTpdu[10+1];		// 3rd Party
	char thirdTpdu[10+1];		// Bill Payment
	char voucherTpdu[10+1];		// Voucher
	char topupTpdu[10+1];		// Topup
	char logonTpdu[10+1];

} Config;


typedef struct ST_Shift
{
	int  shiftId;
	char startDateTime[14+1];
	char stopDateTime[14+1];
}Shift;

typedef enum FAM_FixAmountMode
{
	FAM_Disabled = 0,
	FAM_List = 1,
	FAM_Fixed = 2,
	FAM_FixedCoefficient = 3,

} FixAmountMode;

typedef enum BT_BillPaymentType
{
	BPT_ONE_STEP = 0,
	BPT_TWO_STEP = 1
}BillPaymentType;

typedef enum ST_SwitchType
{
	SWT_MAIN_SWITCH = 0,
	SWT_TEST_SWITCH = 1,
	SWT_SUB_SWITCH = 2
}SwitchType;

typedef enum LT_LenType
{
	LT_HEX = 0x00,
	LT_BCD = 0x01,

}LenType;

typedef struct
{
	// NETWORK
	SOCKET_ROUTE connectionType;
	char SWIP[32];
	char SWPort[8];
	char TMSIP[32];
	char TMSPort[8];
//	ST_WIFI_LOGIN_PARAM stWifiParam;
	char DestNii[8];
	int useSsl;

	char LogonIP[32];
	char LogonPort[8];
	char ConfigIP[32];
	char ConfigPort[8];


	// SETTING
	int  Language;
	int  PowerSavingTimeout;
	char MerchantPass[16];
	char ManagerPass[16];
	char BrokeragePass[16];
	int  BalanceWage;
	int  IncompleteTransaction;
	int  autoPrintReceit;
	int  merchantReceit;
	int  merchantReceitTimeout;
	int  SoundVolume;
	int  failedTerminalTime;
	char thirdPartyId[32];
	int  touchStatus;
	int  ForceTMS;
	char LastUpdateDate[32];
	long LastUpdateRawTime;

	int Fara;


	// Imei : To be updated @Startup
	char Imei[32];
	char Imsi[32];
	char apn[32];

	// WiFi
	WifiAPInfo wifiApInfo;
	WifiAPPasswordInfo wifiAPPasswordInfo;

	// POWER_OFF
	int PowerOffTimeout;

	// TMS
	int ForceReset;

	// MinAutoPrintAmount
	long MinAutoPrintAmount;

	// PRINT
	int PrintStyle;

	// PC-POS
	int  pcPosSetting;

	int sqlTrxId;

	int DirectPurchase;
	int SupportPurchase;
	int SupportPurchaseId;
	int SupportBalance;
	int SupportBill;
	int SupportCharge;
	int SupportTopup;
	int SupportVoucher;

	FixAmountMode fixAmountMode;
	char FixAmount[120+11+1];

	int MaxAmountEnabled;
	char MaxAmount[12+1];

	int ShiftStatus;

	char AcquireIIN[11];

	int currentSimId;
	int screenLight;

	SwitchType switchType;
	LenType lenType;
	char accountTableVersion[16];
	BillPaymentType billPaymentType;
	char defaultPurchaseId[31];

} Setting;

typedef enum OP_ChargeOperator
{
    OP_MCI=1,
    OP_MTN=2,
    OP_WIMAX=3,
    OP_RIGHTEL=4

}ChargeOperator;

typedef enum CT_ChargeType
{
    CT_NORMAL_CHARGE=1,
    CT_WOW_CHARGE=2,
    CT_BILL_CHARGE=3,
    CT_GPRS_CHARGE=4,
    CT_GPRS_BULLETIN_CHARGE=5,
    CT_VOUCHER_CHARGE=6
}ChargeType;

typedef enum
{
	CT_NONE = 0,
	CT_TOPUP = 1,
	CT_VOUCHER = 2,

} ChargeTypeSimple;

typedef enum
{
	TT_UNDEFINED = 0,
	TT_PURCHASE = 1,
	TT_BALANCE = 2,
	TT_BILL_INQUIRY = 3,
	TT_BILL_PAYMENT = 4,
	TT_BILL_PAYMENT2 = 5,
	TT_VOUCHER_RESERVE = 6,
	TT_VOUCHER = 7,
	TT_VOUCHER_INQUIRY = 8,
	TT_TOPUP = 9,
	TT_RESET_PASSWORD = 10,

	TT_APPROVE = 50,
	TT_REVERSE = 51,

	TT_LOGON = 60,
	TT_CONFIG = 61,
	TT_LOGON_RKI1 = 62,
	TT_LOGON_RKI2 = 63,
	TT_LOGON_RKI3 = 64,
	TT_CHANGE_TERMINAL = 65,

	TT_KAHROBA_BALANCE = 66,
	TT_KAHROBA_PURCHASE = 67,
	TT_KAHROBA_APPROVE = 68,

	TT_REFAHI_INQUIRY = 77,
	TT_REFAHI_PURCHASE = 78,
	TT_REFAHI_REVERSE = 79,
	TT_REFAHI_INQUIRY_REVERSE = 80,

} TransactionType;

typedef enum
{
	TS_START = 0,
	TS_BUILD_REQUEST = 1,

	TS_REQUEST_SEND = 11,
	TS_REQUEST_RECIEVE = 12,

	TS_REQUEST_HAVE_RESPONSE = 3,

	TS_REQUEST_SUCCEED = 30,
	TS_REQUEST_SUCCEED_PRINT = 31,
	TS_REQUEST_SUCCEED_FINALIZED = 100,

	TS_REQUEST_FAILED = 35,
	TS_REQUEST_FAILED_PRINT = 36,
	TS_REQUEST_FAILED_FINALIZED = 101,

	TS_REQUEST_HAVE_NO_RESPONSE = 4,
	TS_REQUEST_REVERSE_PRINT_72H = 40,
	TS_REQUEST_REVERSE_FINALIZED = 110,

}TransactionStatus;

typedef struct ST_Kahroba
{
	char pan[24];		// Primary Account Number (max 19 digits)
	char track2[39];	// Track 2 data (as string)
	char expiryDate[5]; // Expiry date (YYMM)

	char aid[15];				 // Application Identifier (AID)
	char arqc[17];				 // Application Request Cryptogram
	char cid[3];				 // Cryptogram Information Data
	char atc[5];				 // Application Transaction Counter
	char unpredictableNumber[9]; // Unpredictable Number
	char aip[5];				 // Application Interchange Profile
	char issuerAppData[41];		 // Issuer Application Data

	char formFactorIndicator[9]; // Form Factor Indicator
	char par[41];				 // Payment Account Reference
	char tokenRequestorID[13];	 // Token Requestor ID
	char last4DigitsPAN[5];		 // Last 4 digits of PAN

	unsigned char emvData[1024]; // EMV data for field 55
	int emvDataLength;			 // Length of EMV data

	int requirePin;			   // CVM requirement: 1 = PIN required, 0 = not
	int dailyTransactionCount; // Daily transaction counter

	char amount[13]; // Transaction amount in Rial
	char balance[13];

	char authCode[7];		// Field 38
	char rrn[13];			// Field 37
	char responseCode[3];	// Field 39
	char terminalStatus[3]; // مثلا برای ذخیره Field 25

	char field116[64];

	int hasPinBlock;                 // PIN Block availability flag
    
    char transactionType[3];
    unsigned char pinBlock[8];       // PIN Block (8 bytes) - برای ذخیره PIN Block
    int pinVerified;                 // PIN verification status: 1 = verified, 0 = not verified
    char cvmMethod[3];  

} Kahroba;

typedef struct ST_SqlTrx
{
	int id;

	char ProcessCode[6+1];
	char MaskedPan[16+1];
	char PurchaseId[31];
	char Amount[12+1];
	char PriceWithDiscount[12+1];
	char STAN[6+1];
	char Trace[6+1];
	char DateTime[14+1];
	long long RawTime;
	char RRN[12+1];
	char BillId[24];
	char PaymentId[24];
	unsigned long companyId;
	char companyName[64]; // 116 kahroba
	char CellphonNumber[11+1]; // For Kahroba
	ChargeLevel chargeLevel;
	char AccountIndex[8];
	char AccountCaption[32+1];
	char ResponseCode[2+1];

	TransactionStatus  Status;
}SqlTrx;

typedef struct
{
	char MTI[4+1];
	unsigned char PinBlock[8];
	char Track2[38+1];
	char BalanceAvailable[12+1];
	char Date[8+1];
	char Time[6+1];
	char PrivateData[128];
	char Bit61[256];
	char Bit63[128];


	SqlTrx sqlTrx;
	Kahroba kahroba;
} Transaction;


typedef struct
{
	int purchaseCount;
	int billPaymentCount;
	int voucherCount;
	int topupCount;
	int faraCount;

	long long purchaseSum;
	long long billPaymentSum;
	long long voucherSum;
	long long topupSum;
	long long faraSum;


}TransactionTotal;

typedef enum EN_QueryType
{
	QT_STAN = 1,
	QT_RRN = 2,
	QT_LAST_ID = 3,
	QT_LAST_QUERY = 4,
	QT_DEL_TOP_N = 5,
	QT_DEL_ALL = 6,
	QT_TOTAL = 7,
	QT_MICRO = 8,
	QT_SUMMARY = 9,
	QT_INSERT = 10,
	QT_TRACE = 11,
	QT_DAILY = 12,

}QueryType;
typedef enum EN_TransactionFilter
{
	TF_ALL = 1,
	TF_PURCHASE = 2,
	TF_BILL = 3,
	TF_TOPUP = 4,
	TF_VOUCHER = 5,
	TF_CHARGE = 6,
	TF_REFAHI_PURCHASE = 8,

}TransactionFilter;
typedef struct ST_QueryComponents
{
	QueryType qt;
	TransactionFilter trxFilter;
	char whereClause[128];
	char fromDt[32];
	char toDt[32];
	int index;
	SqlTrx sqlTrx;
	int topN;
	int titleId;
	int shiftId;
	int dateChanged;
	TransactionTotal trxTotal;
	int comprehensive;
}QueryComponents;


typedef struct
{
	int len;
	char tag[4];
	char data[256];
} LtvStructInfo;


/***************************************************************************/
#define SECP256K1_P  "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFEFFFFFC2F"
#define SECP256K1_N  "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFEBAAEDCE6AF48A03BBFD25E8CD0364141"
#define SECP256K1_GX "79BE667EF9DCBBAC55A06295CE870B07029BFCDB2DCE28D959F2815B16F81798"
#define SECP256K1_GY "483ADA7726A3C4655DA4FBFC0E1108A8FD17B448A68554199C47D08FFB10D4B8"


/* This macro defines the word size in bytes of the array that constitues the big-number data structure. */
#ifndef WORD_SIZE
#define WORD_SIZE 4 //2 test_123
#endif

/* Size of big-numbers in bytes */
#define BN_ARRAY_SIZE    (64 / WORD_SIZE)

/* Here comes the compile-time specialization for how large the underlying array size should be. */
/* The choices are 1, 2 and 4 bytes in size with uint32, uint64 for WORD_SIZE==4, as temporary. */
#ifndef WORD_SIZE
// #error Must define WORD_SIZE to be 1, 2, 4
#elif (WORD_SIZE == 1)
  /* Data type of array in structure */
#define DTYPE                    uint8_t
/* bitmask for getting MSB */
#define DTYPE_MSB                ((DTYPE_TMP)(0x80))
/* Data-type larger than DTYPE, for holding intermediate results of calculations */
#define DTYPE_TMP                uint32_t
/* sprintf format string */
#define SPRINTF_FORMAT_STR       "%.02x"
#define SSCANF_FORMAT_STR        "%2hhx"
/* Max value of integer type */
#define MAX_VAL                  ((DTYPE_TMP)0xFF)
#elif (WORD_SIZE == 2)
#define DTYPE                    uint16_t
#define DTYPE_TMP                uint32_t
#define DTYPE_MSB                ((DTYPE_TMP)(0x8000))
#define SPRINTF_FORMAT_STR       "%.04x"
#define SSCANF_FORMAT_STR        "%4hx"
#define MAX_VAL                  ((DTYPE_TMP)0xFFFF)
#elif (WORD_SIZE == 4)
#define DTYPE                    uint32_t
#define DTYPE_TMP                uint64_t
#define DTYPE_MSB                ((DTYPE_TMP)(0x80000000))
#define SPRINTF_FORMAT_STR       "%.08x"
#define SSCANF_FORMAT_STR        "%8x"
#define MAX_VAL                  ((DTYPE_TMP)0xFFFFFFFF)
#endif
#ifndef DTYPE
// #error DTYPE must be defined to uint8_t, uint16_t uint32_t or whatever
#endif


/* Custom assert macro - easy to disable */
#define require(p, msg)

typedef struct bn {
    DTYPE array[BN_ARRAY_SIZE];
    int sign;
} bn;

/* Tokens returned by bignum_cmp() for value comparison */
enum { SMALLER = -1, EQUAL = 0, LARGER = 1 };

typedef struct ST_ECCPoint
{
    bn X;
    bn Y;
} ECCPoint;

typedef struct RKI_RemoteKeyInjection
{
	char otpValPos[32];
	unsigned char otpHashPos[40+1];
	ECCPoint g_public_point;
	bn g_private_key;
	int posPublicLen;
	unsigned char posPublic[128];
	int nmpkPublicLen;
	unsigned char nmpkPublic[128];
	int tkPublicLen;
	unsigned char tkPublic[128];

	unsigned char macKey[16];
	unsigned char transferKey[16];
	unsigned char masterToken[8];
	unsigned char otpHashServer[40+1];

} RemoteKeyInjection;

typedef struct ST_AccountInfo
{
	char accountIndex[6+1];
	char accountCaption[32+1];

}AccountInfo;

/***************************************************************************/
extern int sockFd;
extern TerminalInformation terminalInfo;
extern Config config;
extern Setting setting;
extern TurnRow turnRow;
extern Transaction currentTransaction;
extern s32 gSocket;
extern RemoteKeyInjection rki;
extern AccountInfo accountInfo[20];
extern int selectedAccount;
extern char releaseDate[10+1];

extern int serverSocketConnected;
extern char serverSocketPAN[16+1];
/***************************************************************************/
#define PRINT_HEAP_INFO libPrintFreeHeap(__func__, __LINE__);
/***************************************************************************/
void initRam(void);
void lvgl_init(void);
void libPrintFreeHeap(const char *func, int line);
/***************************************************************************/
void sysGetTerminalInfo(void);
void sysGetSystemTime(unsigned char *pTime);
int  sysSetDateTime(unsigned char *pTime);
int  sysReadSn(char *sn, int size);
int  sysSetDeviceVolume(int volume);
void sysBeep(void);
void sysBeepOk(void);
void sysBeef(int f, int t);
void sysBeepErr(void);
void sysSleep(unsigned int ms);
int  sysGetBatteryMeter(int *status, int *percent);
int  sysStandby(void);
void sysPowerOff(void);
void sysReboot(void);
unsigned int sysGetTicks(void);
unsigned int sysTimerSet(unsigned char timerNo, unsigned int cnts);
unsigned int sysTimerCheck(unsigned char ucTimerNo);
/***************************************************************************/
int magnetOpen(void);
int magnetClose(void);
int magnetRead(char* track2Data, int *track2Len);
/***************************************************************************/
void kbFlush(void);
int  kbGetKey(void);
/***************************************************************************/
int tpOpen(void);
int tpFlush(void);
int tpRead(int *tpx, int *tpy);
int tpClose(void);
/***************************************************************************/
int fileExist(const char* fileName);
int fileGetSize(const char* fileName);
int fileDelete(const char* fileName);
int fileRead(const char* fileName, unsigned char* data, unsigned int offset, unsigned int *len);
int fileWrite(const char* fileName, unsigned char* data, unsigned int len);
int fileInsert(const char* fileName, unsigned char* data, unsigned int offset, unsigned int len);
int fileAppend(const char* fileName, unsigned char* data, unsigned int len);
int fileOverWrite(const char* fileName, unsigned char* data, unsigned int len);
/***************************************************************************/
int prnOpen(void);
int prnClose(void);
int prnStatus(void);
int prnSetFont(const void *font);
int prnFeedPaper(int pixel);
int prnSetGray(int grayLevel);
int prnSetLineSpace(int lineGap);
int prnPrintImage(const uint8_t *imageBuf, int width, int height);
int prnPrintText(PRINT_ALIGN mAlign, bool mBold, PRINT_REVERSE mReverse, int fontSize, const char *text);
int32_t prnPrintTexts(bool mBold, PRINT_REVERSE mReverse, int fontSize, const char *text1, const char *text2);
int32_t prnPrintStart(void);
/***************************************************************************/
int pedPlainKeyInject(SDK_PED_KEY_TYPE destKeyType, int keyIndex, void *keyData, int keyLen);
int pedEncryptedKeyInject(int masterIndex, int keyIndex, void *keyData, int keyLen);
int pedMasterKeyInject(int mKeyId, void *keyData, int keyLen);
int pedWorkingKeyInject(int mKeyId, SDK_PED_KEY_TYPE destKeyType, int wKeyId, void *keyData, int keyLen);
int pedMacKeyInject(int mKeyId, int wKeyId, void *keyData, int keyLen);
int pedPinKeyInject(int mKeyId, int wKeyId, void *keyData, int keyLen);
int pedDataKeyInject(int mKeyId, int wKeyId, void *keyData, int keyLen);
int pedGetKcv(SDK_PED_KEY_TYPE keyType, unsigned char keyIndex, unsigned char *kcv);
int pedEncrypt(int wKeyId, void *buffer, int bufLen, void *encryptedData);
int pedDecrypt(int wKeyId, void *buffer, int bufLen, void *decryptedData);
int pedClearKeys(int clrMaster, int keyLen);
int pedGetMacBytes(int keyIndex, int keyLen, u8* data, s32 dataLen, u8* mac);
int pedGetMacAscii(int keyIndex, int keyLen, u8* data, s32 dataLen, u8* mac);
static int appGetPin(void);
int getPinBlock (const u8 *dataIn, u32 dataInLen, int timeoutMs, u8 *dataOut);
int pedTest(void);
/***************************************************************************/
int commSetMode(SOCKET_ROUTE commMode, int arg);
SOCKET_ROUTE commGetMode(void);
s32 commCreatePPP(u32 overtime, bool hideCommDisp);
s32 commSetup(s32 *socketID, char *swip, char *swport, bool mHideCommuDisp);
void commGetSimId(s8 *simId);
void commGetGprsStationInfo(BaseStationInfo *stInfo);
void commGetWirelessInfo(wireless_net_info_t *netInfo);
int commGetModuleInfo(char *imei);

int commGetSimInfo(char *imsi);


s32 commScanWifiAp(WifiAPInfo *apInfos, u32 *scanApNum);
s32 commPollWifiConnectStatus(void);

void commGetWifiInfo(wifi_net_info_t *wpaStatus, s32 *rssi);

int commOpenSocket(char *_ip, u16 _port, int _ssl, int _tms, int *socketId);
int commOpenSsl(int socketId, char *_ip);
int commCloseSocket(int *socketId);
int commCloseSsl(void);

int checkSimCardStatus(void);
int commCellularConnect(void);

int commSend(int32_t *socketId, const uint8_t *data, uint32_t dataLen, uint32_t timeOut);
int commRecv(int32_t *socketId, uint8_t *data, uint32_t dataLen);

/**************************************************************************************/
void scrSetRowHeight(int _rowHeight);

s32 scrSetScreenLight(u32 value);

void scrClearScreen(void);
void scrBrushScreen(void);
void scrDrawLine(int x, int y, int width, int height, lv_color_t color);
void scrClearRect(int x, int y, int width, int height, lv_color_t bcolor, lv_color_t fcolor);
lv_obj_t *scrDrawRect(int x, int y, int width, int height, lv_font_t *font, lv_color_t bcolor, lv_color_t fcolor, char *text);
void scrUpdateRectText(lv_obj_t *label, lv_color_t fcolor, char *text);

int  scrPrint(int row, int col, char* text, int atr, lv_font_t *font, lv_color_t bgcolor, lv_color_t fgcolor);
int  scrPrintTransparent(int row, int col, char* text, int align, lv_font_t *font, lv_color_t fgcolor);
int  scrPrintWithIndex(int row, int col, char* text, int index, int align, lv_font_t *font, lv_color_t fgcolor);
int setTextColorWithIndex(int idx, int veryFirstItemsCount, lv_color_t fgcolor, int refresh);
void scrPrintCombinedTransparent(int row, char* text1, char* text2, lv_font_t *font, lv_color_t fgcolor, int brushScreen);
int  scrPrintCombined(int row, char* text1, char* text2, lv_font_t *font, lv_color_t bgcolor, lv_color_t fgcolor);
void scrShowPicture(const void *src, int x, int y, int refresh);
int scrPrintTransparentEx(int row, char* text, lv_font_t *font, lv_color_t fgcolor);
/**************************************************************************************/
s32 sdkSHA1(u8 *pheSrc, u32 siLen, u8 *pheDest);
s32 sdkSHA256(u8 *pheSrc, u32 siLen, u8 *pheDest);
/**************************************************************************************/

int sdkatoi(const char *str);
int sdkisspace(char c);
int sdkisdigit(int c);
long sdkatol(const char *nptr);
int toLower(int c);
int sdkHexStrtoi(char s[]);

void zeros_to_stars(char *s);

#endif /* _POS_INTERFACE_H_ */
