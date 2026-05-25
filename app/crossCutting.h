/*
 ============================================================================
  crossCutting.h
  Created on: Aug 29, 2024
  Author: Mo
 ============================================================================
 */
/**************************************************************************************/
#include "posInterface.h"
/**************************************************************************************/
#ifndef CROSS_CUTTING_H_
#define CROSS_CUTTING_H_
/**************************************************************************************/
#define SDK_MMI_NUMBER              0x00000001
#define SDK_MMI_SYMBOL              0x00000002
#define SDK_MMI_HEX                 0x00000004
#define SDK_MMI_LETTER              0x00000008
#define SDK_MMI_HZ                  0x00000010
#define SDK_MMI_LEFT                0x00000020
#define SDK_MMI_POINT               0x00000040
#define SDK_MMI_PWD                 0x00000080
#define SDK_MMI_TIME                0x00000100
#define SDK_MMI_MULTTASK            0x00000200
#define SDK_MMI_DISP                0x00000400
#define SDK_MMI_STROKE              0x00000800
#define SDK_MMI_HAND                0x00001000
#define SDK_MMI_NOINPUT_QUIT        0x00002000
#define SDK_MMI_SCAN                0x00040000
#define SDK_MMI_JDGBIT_TRUE         0x00800000
#define SDK_MMI_POWEROFFKEY         0x01000000
#define SDK_MMI_HEX_KEY             0x02000000
#define SDK_MMI_FARSI               0x04000000

#define SDK_MMI_PRICE               0x00004000
#define SDK_MMI_CELLPHONE           0x00008000
#define SDK_MMI_PDATE           	0x00010000
#define SDK_MMI_PTIME           	0x00020000
#define SDK_MMI_IPADDRESS           0x00080000
#define SDK_MMI_WIFIPASS            0x00100000

#define CLRBUF(szBuf)                           memset(szBuf, 0, sizeof(szBuf))
#define TraceTxt(fmt, arg...) 					pubDebugPrint(__FILE__, __FUNCTION__, __LINE__, fmt,##arg)
#define TraceExt(hex, hexlen, fmt, arg...)  	pubDebugPrintHex(__FILE__, __FUNCTION__, __LINE__, hex, hexlen, fmt,##arg)
#define TraceTrx(sqlTrx) 	                    pubDebugPrintTrx(__FILE__, __FUNCTION__, __LINE__, sqlTrx)
#define SetTrxStatus(trxStatus, recv, resp) 	pubUpdateTransactionStatus(__FILE__, __FUNCTION__, __LINE__, trxStatus, recv, resp)

void pubDebugPrint(const char *file, const char *func, const int line, const char *fmt, ...);
void pubDebugPrintHex(const char *file, const char *func, const int line, unsigned char *psData, int iDatalen, const char *fmt, ...);

int  pubReadSerialNo(char *serialNo, int len);

void pubRestart(void);
void pubPowerOff(void);
int  pubDealPowerOff(void);
int  pubKeyGet(bool forceBeep);

int  pubCheckLuhnAlgorithm(char *pan);
void pubPadRight(char *unpadded, int unpadlength, int len, char *padded, char p);
void pubPadLeft(char *unpadded, int unpadlength, int len, char *padded, char p);
int  pubRemoveLeadingZero(const char* input, char* output);
void pubRemoveIpAddressLeadingZero(char* str, int len, char* res);
void pubBytesToHexString(unsigned char* bytes, size_t buflen, char* retval);
void pubXor(unsigned char *src1, unsigned char *src2, int len);
void pubNumberToString(long long number, char* string);
void pubSplitAmount(char *input, char delim, char *output);
void pubCommaSeparatedValue(char *_value, char *commaSeparatedValue);
void pubGetSeparatedValue(char *orgStr);
void pubHexStringToBytes(char *inhex, int len, unsigned char *retval);
void pubRemoveSpaces(char *str);
void pubRemoveChars(char* str, char c);
int  pubStrStartsWith(char *data, char *subStr, int len2Compare);
void pubReverseStr2(char *in, int len, char *out);
void pubReverseStr3(char *in, int len, unsigned char *out);
void pubReverseStr1(char *str);
void pubReverseSeparatedStr(char *in, int len, char separator, char *out);
int  pubHex2data(unsigned char *data, const unsigned char *hexstring, unsigned int len);
void pubDivision(char dividend[], long divisor, char *quotient, long *remainder);
void pubMultiply (char a[], char b[], char m[]);
int pubIsAlNum(int ch);
void pubFormatPersianNumbers(const char *inputBuffer, char *outputBuffer);
int pubHex2Bin(char* hexData, int hexDataLen, unsigned char* binData, unsigned short binDataLen);
int pubAscToBcd(u8 *pbcDest, const char *pasSrc, u32 siSrclen);

void dtGetYear(char* year);
long *dtShamsiToMilady(long _in[], long out[]);
long *dtMiladyToShamsi(long _in[], long out[]);
void dtGetSystemDateTime(int _output[]);
int dtSetSystemDateTime(int _input[]);
void dtGetWeekDay(char *_date, char *_weekDay);
void dtGetDateTime(char *dateTime);
void dtGetMiladyDateTime(char *date ,char * time);
void dtGetDateTimePersian(char* pdt);
void dtGetDateTimeWeekDayPersian(char* pdt, char* wd, int mode);
void dtGetDateTimeWeekDayPersian2(char* pdt, char* wd, int mode);

void dtExtractDateTime(char *dateTime, char *shamsiDate, int dateOnly);
void dtExtractTransactionDateTime(char *miladiDateTime/*yyyyMMddHHmmss*/, char *shamsiDateTime, int displayMode);
void dtExtractMiladiFromShamsi(char *dateTime, int len);

int  kbWaitAnyKey(unsigned int timeOutMs);
int  kbWaitKeys(uint32_t waitKeys, unsigned int timeOutMs);
int  kbWaitEnterAndEscKey(unsigned int timeOutMs);

int checkLastTransactionStatus(int *incompleteExists);
int checkLastTransactionStatusEmpty(void) ;

int pubIranSystemToArabic1256(unsigned char * data, int dataLen, unsigned char * newStringBytes);

int pubGetResponseCodeDescription(int responseCode, char* description);

int pubLoadSetting(void);
int pubSaveSetting(void);
int pubRemoveSetting(void);
int pubLoadConfig(void);
int pubSaveConfig(void);
int pubRemoveConfig(void);
int pubLoadTurnRow(void);
int pubSaveTurnRow(void);
int pubResetTurnRow(void);
int pubRemoveIbans(void);
int pubSetIbans(IbanInfo ibanInfo[], int ibanCount, int remove);
int pubGetIbans(IbanInfo ibanInfo[]);
int pubLoadAccountInfo(void);
int pubSaveAccountInfo(AccountInfo accountInfo);
int pubRemoveAccountInfo(void);
int pubRemoveShiftFile(void);
int pubSaveShiftFile(Shift *shift);
int pubReadLastShift(Shift *shift);
int pubReadShift(int id, Shift *shift);
int pubUpdateLastShift(Shift shift);

lv_color_t getColor(int row, lv_color_t color);

int pubLoadTempTrx(void);
int pubSaveTempTrx(void);
int pubRemoveTempTrx(void);

int pubAddTransaction(SqlTrx sqlTrx);
int pubGetTransactionCount(void);
int pubRemoveTransactions(void);
int pubGetLastTransaction(QueryComponents *qc);
int pubGetTransactions(QueryComponents *qc);
int pubGetTotalTransactions(QueryComponents *qc);
int pubGetTotalTransactionsMicro(QueryComponents *qc);

void pubDebugPrintTrx(const char *file, const char *func, const int line, SqlTrx trx);
void pubUpdateTransactionStatus(const char *file, const char *func, const int line, TransactionStatus transactionStatus, int receive, int response);

int pubGetKcv(int keyIndex, unsigned char *kcv);

int pubGetWiFiPassword(int row, int minLen, int maxLen, int timeout, unsigned char *data);

int detectSmartCard(void);
int closeSmartCard(void);
int smartCardAction(char *pin, unsigned char *encryptedFactoryKey, unsigned char *encryptedMasterKey, unsigned char *encryptedKcv);
int extractKeys(unsigned char *encryptedFactoryKey, unsigned char *encryptedMasterKey, unsigned char *encryptedKcv);

int pubCheckBillId(char* billId, char *billType);
int pubCheckPaymentId(char *paymentId, char *billId, char *amount);

int asc2Int(char *s);
int convertToInt(char *inData, int fixLen);
long convertToLong(char *inData, int fixLen);
double convertToDouble(char *inData, int fixLen);
long long convertToLongLong(char* instr);

int pubExtractTrack(char *track2Data, int track2Len);
char *pubGetAppVersion(char *appVersion);

int my_atoi(const char *str);
long my_atol(const char *nptr);
/**************************************************************************************/
#endif /* CROSS_CUTTING_H_ */
