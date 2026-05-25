/*
 ============================================================================
 * pna_transactions.c
 *
 *  Created on: Nov 29, 2021
 *      Author: M. A. Sedaghat
 ============================================================================
 */
/**************************************************************************************/
#include "pna_transactions.h"
#include "../../crossCutting.h"
#include "../../business_common.h"
#include "../../business_pna.h"
#include "pna_iso8583.h"
#include "pna_iso8583_defs.h"
#include "../../messages.h"
#include "../../display.h"
#include "../../print.h"
#include "../../libUi.h"
/**************************************************************************************/
long setStanNumberPna(void)
{
	long iStan = 0;
	long iBach = 0;
	char temp[16] = {0};

	pubLoadTurnRow();

	iStan = my_atol(turnRow.StanNo);
	iBach = my_atol(turnRow.BachNo);
	TraceTxt("<======= turnRow.StanNo[%s] =======>", turnRow.StanNo);

	iStan++;
	if (iStan >= 999999)
	{
		iBach++;
		if (iBach >= 999999)
			iBach = 1;
		iStan = 1;
	}
	memset(temp, 0x00, sizeof(temp));
	sprintf(temp, "%ld", iBach);
	pubPadLeft(temp, strlen(temp), 6, turnRow.BachNo, '0');

	memset(temp, 0x00, sizeof(temp));
	sprintf(temp, "%ld", iStan);
	pubPadLeft(temp, strlen(temp), 6, turnRow.StanNo, '0');
	TraceTxt("<======= turnRow.StanNo[%s] =======>", turnRow.StanNo);
	pubSaveTurnRow();

	return iStan;
}
/************************************************************************************ */
extern FaraBasket faraBasket;
/**************************************************************************************/
static int checkMacReturn(SIPA_ISO8583_MSG *isoMessage, unsigned char *buffer, int keyIndex, int bufferSize)
{
	unsigned char *extractPointer = NULL;
	ISO_UINT16 extractLen;

	if (SIPA_ISO8583_MSG_HaveField(128, isoMessage))
	{
		int macCompare = 0;
		unsigned char asciiMac[8 + 1] = {0};
		char macReturn[8 + 1] = {0};

		SIPA_ISO8583_MSG_GetField_Bin(128, isoMessage, &extractPointer, &extractLen);
		memcpy(macReturn, (unsigned char *)extractPointer, extractLen);
		TraceTxt("[MacReturn (%d)] [%s]", extractLen, macReturn);

		memset(asciiMac, 0x00, sizeof(asciiMac));
		pedGetMacAscii(keyIndex, 16, buffer, bufferSize - 8, (char *)asciiMac);
		macCompare = memcmp(macReturn, asciiMac, 8);
		TraceTxt("MAC_COMPARE[%d]", macCompare);

		if (macCompare != 0)
		{
			TraceTxt("+++++++++++++ parseBalanceTransaction::mac:::::::::check mac failed !!!!\r\n");
			return SDK_SECURITY_ERR;
		}
		else
		{
			TraceTxt("+++++++++++++ parseBalanceTransaction::mac:::::::::check mac succeed !!!!\r\n");
		}
	}
	else
	{

		if (SIPA_ISO8583_MSG_HaveField(64, isoMessage))
		{
			int macCompare = 0;
			unsigned char asciiMac[8 + 1] = {0};
			char macReturn[8 + 1] = {0};

			SIPA_ISO8583_MSG_GetField_Bin(64, isoMessage, &extractPointer, &extractLen);
			memcpy(macReturn, (unsigned char *)extractPointer, extractLen);
			TraceTxt("[MacReturn (%d)] [%s]", extractLen, macReturn);

			memset(asciiMac, 0x00, sizeof(asciiMac));
			pedGetMacAscii(keyIndex, 16, buffer, bufferSize - 8, (char *)asciiMac);
			macCompare = memcmp(macReturn, asciiMac, 8);
			TraceTxt("MAC_COMPARE[%d]", macCompare);

			if (macCompare != 0)
			{
				TraceTxt("+++++++++++++ parseBalanceTransaction::mac:::::::::check mac failed !!!!\r\n");
				return SDK_SECURITY_ERR;
			}
			else
			{
				TraceTxt("+++++++++++++ parseBalanceTransaction::mac:::::::::check mac succeed !!!!\r\n");
			}
		}
		else
		{
			TraceTxt("+++++++++++++ parseBalanceTransaction::mac:::::::::NO MAC !!!!\r\n");
			return SDK_SECURITY_ERR;
		}
	}

	return SDK_OK;
}
static int unpackLtv(char *buffer, LtvStructInfo ltvStructInfo[])
{
	int c = 0;
	int i = 0;
	char lenc[3];
	char temp[512] = { 0 };

	//TraceTxt ("============> Buffer: %s", buffer);

	while (true)
	{
		//TraceTxt ("============> i: %d", i);
		CLRBUF (lenc);
		memcpy (lenc, buffer+c, 2);
		//TraceTxt ("============> lenc: %s", lenc);
		ltvStructInfo[i].len = my_atoi(lenc);
		//TraceTxt ("============> ltvStructInfo[%d].len : %d", i, ltvStructInfo[i].len);
		c += 2;
		if (ltvStructInfo[i].len == 0)
			break;
		CLRBUF(temp);
		memcpy(temp, buffer+c, ltvStructInfo[i].len*2);

		memcpy(ltvStructInfo[i].tag, temp, 2);
		memcpy(ltvStructInfo[i].data, temp+2, (ltvStructInfo[i].len*2)-2);

		//TraceTxt ("============> ltvStructInfo[%d].tag(%s) === > %s", i, ltvStructInfo[i].tag, ltvStructInfo[i].data);

		c += (ltvStructInfo[i].len*2);
		//TraceTxt ("============> c: %d", c);
		i++;
	}
	return i;
}

static void decodeMerchantDesc(char* buffer)
{
	int i;
	int count = 0;

	TraceTxt("size of buffer: %d", sizeof(buffer));

	LtvStructInfo ltvStructInfo[15];
	unsigned char tmpBuffer[512] = {0};
	unsigned char merchantFa[512] = {0};

	memset(ltvStructInfo, 0x00, sizeof(LtvStructInfo) * 15);
	
	TraceTxt("before unpackLtv");

	count = unpackLtv(buffer, ltvStructInfo);

	TraceTxt("Count is [%d]", count);

	for (i = 0; i < count; i++)
	{
		int tag = sdkatoi(ltvStructInfo[i].tag);
		TraceTxt("TAG [%d]", tag);
		switch (tag)
		{
		case 31:
		{
			int index = 0;
			memset(tmpBuffer, 0x00, sizeof(tmpBuffer));
			memset(config.MerchantName, 0x00, sizeof(config.MerchantName));
			pubHexStringToBytes(ltvStructInfo[i].data, ltvStructInfo[i].len - 1, tmpBuffer);
			do
			{
				//						TraceTxt("decodeMerchantDesc >> tmpBuffer[%d] >> %02X", index, tmpBuffer[index]);
				if ((tmpBuffer[index] == 0x5C) || (tmpBuffer[index] == 0x00))
				{
					TraceTxt("decodeMerchantDesc >> %02X >> BREAK", tmpBuffer[index]);
					break;
				}
				merchantFa[index] = tmpBuffer[index];
				index++;

			} while (1);
			merchantFa[index] = 0x00;
			TraceTxt("[*** merchantFa (%d) : %s ***]", index, merchantFa);
			convertStrNoNumber((char *)merchantFa, index, 0, 4, 5, config.MerchantName); // index, 0, 4, 5
			TraceTxt("[*** config.MerchantName (%d) : %s ***]", strlen(config.MerchantName), config.MerchantName);
			break;
		}
		case 32:
		{
			//					memset (config.MerchantAddress, 0x00, sizeof(config.MerchantAddress));
			//					convertStr (ltvStructInfo[i].data, strlen(ltvStructInfo[i].data), 0, config.MerchantAddress);
			break;
		}
		case 34:
		{
			memset(config.MerchantPhone, 0x00, sizeof(config.MerchantPhone));
			pubHexStringToBytes(ltvStructInfo[i].data, ltvStructInfo[i].len - 1, (unsigned char *)config.MerchantPhone);
			// strcpy (config.MerchantPhone, ltvStructInfo[i].data);
			TraceTxt(" &&&&&&&&&&&&&&&&&& ltvStructInfo[i].data [%s] len[%d] config.MerchantPhone [%s] &&&&&&&&&&&&&&&&&&&&&&& ",
					 ltvStructInfo[i].data, ltvStructInfo[i].len, config.MerchantPhone);
			break;
		}
		case 35:
		{
			//					memset (config.MerchantPostalCode, 0x00, sizeof(config.MerchantPostalCode));
			//					hexStringToBytes(ltvStructInfo[i].data, (unsigned char *)config.MerchantPostalCode);
			break;
		}
		case 50:
		{
			int ret = 0;
			int counter = 2;
			char part[2 + 1] = {0};
			int dateTime[6] = {0};
			unsigned char tempBuf[512] = {0};
			char switchDateTime[16] = {0};
			CLRBUF(tempBuf);
			CLRBUF(switchDateTime);
			TraceTxt("dateTime(%d) [%s]", ltvStructInfo[i].len, ltvStructInfo[i].data);
			pubHexStringToBytes(ltvStructInfo[i].data, ltvStructInfo[i].len - 1, tempBuf);
			memset(part, 0x00, sizeof(part));
			memcpy(part, tempBuf + counter, 2);
			dateTime[0] = my_atoi(part);
			counter += 2;
			memset(part, 0x00, sizeof(part));
			memcpy(part, tempBuf + counter, 2);
			dateTime[1] = my_atoi(part);
			counter += 2;
			memset(part, 0x00, sizeof(part));
			memcpy(part, tempBuf + counter, 2);
			dateTime[2] = my_atoi(part);
			counter += 2;
			memset(part, 0x00, sizeof(part));
			memcpy(part, tempBuf + counter, 2);
			dateTime[3] = my_atoi(part);
			counter += 2;
			memset(part, 0x00, sizeof(part));
			memcpy(part, tempBuf + counter, 2);
			dateTime[4] = my_atoi(part);
			counter += 2;
			memset(part, 0x00, sizeof(part));
			memcpy(part, tempBuf + counter, 2);
			dateTime[5] = my_atoi(part);
			counter += 2;
			ret = dtSetSystemDateTime(dateTime);
			TraceTxt("setSwitchDateTime::[%d] = dtSetSystemDateTime(%s);", ret, tempBuf); // sysSetDateTime(48320218); 20231212231334
			break;
		}
		case 41:
		{
			char temp[128] = {0};
			int pinLen = 0;
			unsigned char pinTemp[64];
			unsigned char pinBytes[32];
			unsigned char pinData[32];
			unsigned int outLen = 0;

			strcpy(temp, ltvStructInfo[i].data);
			pinLen = strlen(temp) / 2;
			TraceTxt("parseVoucherTransactionSIPA::temp[%s]pinLen[%d]", temp, pinLen);

			memset(pinTemp, 0x00, sizeof(pinTemp));
			memset(pinBytes, 0x00, sizeof(pinBytes));
			memset(pinData, 0x00, sizeof(pinData));

			pubHexStringToBytes(temp, pinLen, pinTemp); // Pin
			TraceExt(pinTemp, pinLen, "[Voucher PIN]");
			pinLen /= 2;
			pubHex2data(pinBytes, pinTemp, pinLen);
			TraceTxt("parseVoucherTransactionSIPA::pinLen[%d]", pinLen);
			TraceExt(pinBytes, pinLen, "[Voucher PIN Ex]");

			pedDecrypt(TDK_INDEX, pinBytes, 16, pinData);
			strcpy(currentTransaction.sqlTrx.PaymentId, (const char *)pinData);
			TraceExt(pinTemp, 16, "VoucherPin [%s]", currentTransaction.sqlTrx.PaymentId);
			break;
		}
		case 80:
		{
			memset(currentTransaction.sqlTrx.BillId, 0x00, sizeof(currentTransaction.sqlTrx.BillId));
			TraceTxt("Tag 80 [%s]", ltvStructInfo[i].data);
			pubHexStringToBytes(ltvStructInfo[i].data, ltvStructInfo[i].len - 1, currentTransaction.sqlTrx.BillId);
			TraceTxt("*****************************************");
			TraceTxt("FaraBILLID [%s]", currentTransaction.sqlTrx.BillId);
			TraceTxt("*****************************************");
			break;
		}

		case 40:
		{
			pubHexStringToBytes(ltvStructInfo[i].data, ltvStructInfo[i].len - 1, (unsigned char *)currentTransaction.sqlTrx.BillId);
			TraceTxt("VoucherSerial [%s]", currentTransaction.sqlTrx.BillId);
			break;
		}
		case 94:
		{
			setting.ForceTMS = 1;
			pubSaveSetting();
			break;
		}
		case 98:
		{
			memset(config.MerchantUniqueId, 0x00, sizeof(config.MerchantUniqueId));
			pubHexStringToBytes(ltvStructInfo[i].data, ltvStructInfo[i].len - 1, (unsigned char *)config.MerchantUniqueId);
			TraceTxt("*****************************************");
			TraceTxt("*****************************************");
			TraceTxt("config.MerchantUniqueId [%s]", config.MerchantUniqueId);
			TraceTxt("*****************************************");
			TraceTxt("*****************************************");
			pubSaveConfig();
			break;
		}
		case 99:
		{
			TraceTxt("TAG 99");
		}
		}

	} // for (i=0; i<count; i++)
}

static void processField48(SIPA_ISO8583_MSG *isoMessage)
{
	int setDatTime = 0;
	char f48[512] = {0};
	unsigned char *extractPointer = NULL;
	if (SIPA_ISO8583_MSG_HaveField(48, isoMessage) == 0)
		return;

	memset(f48, 0x00, sizeof(f48));
	SIPA_ISO8583_MSG_GetField_Str(48, isoMessage, (ISO_UINT8 **)&extractPointer);

	strcpy(f48, (const char *)extractPointer);

	TraceTxt("is going to decodeMerchantDesc(f48)");
	TraceTxt("f48 is : %s", f48);
	TraceTxt("sizeof f48: %d", sizeof(f48));

	decodeMerchantDesc(f48);

	TraceTxt("decodeMerchantDesc");

	pubSaveConfig();
}

static int setRrn(SIPA_ISO8583_MSG *isoMessage)
{
	int result = SDK_OK;
	unsigned char *extractPointer = NULL;

	if (SIPA_ISO8583_MSG_HaveField(37, isoMessage)) // RRN
	{
		SIPA_ISO8583_MSG_GetField_Str(37, isoMessage, &extractPointer);
		strcpy(currentTransaction.sqlTrx.RRN, (const char *)extractPointer);
	}
	else
	{
		result = SDK_TRX_ERR;
	}

	if (SIPA_ISO8583_MSG_HaveField(38, isoMessage)) // Trace
	{
		SIPA_ISO8583_MSG_GetField_Str(38, isoMessage, &extractPointer);
		strcpy(currentTransaction.sqlTrx.Trace, (const char *)extractPointer);
	}

	return result;
}
static int setBalanceValue(SIPA_ISO8583_MSG *isoMessage)
{
	int result = SDK_OK;
	unsigned char *extractPointer = NULL;

	if (SIPA_ISO8583_MSG_HaveField(4, isoMessage)) // BALANCE
	{
		char balance[13] = {0};
		memset(currentTransaction.sqlTrx.Amount, 0x00, sizeof(currentTransaction.sqlTrx.Amount));
		SIPA_ISO8583_MSG_GetField_Str(4, isoMessage, (ISO_UINT8 **)&extractPointer);
		strcpy(balance, (const char *)extractPointer);
		pubRemoveLeadingZero(balance, currentTransaction.sqlTrx.Amount);
		TraceTxt("balance : %s, Balance : %s", balance, currentTransaction.sqlTrx.Amount);
	}
	else
	{
		result = SDK_TRX_ERR;
	}

	return result;
}
static void decodeBalanceValue(char *str)
{
	int index = 0;
	char accountType[3] = {0};
	char balanceType[3] = {0};
	char currency[5] = {0};
	char debitType[2] = {0};
	char balance[13] = {0};

	TraceTxt("decodeBalanceValue::str[%s]", str);

	memcpy(accountType, str + index, 2);
	index += 2;
	memcpy(balanceType, str + index, 2);
	index += 2;
	memcpy(currency, str + index, 3);
	index += 3;
	memcpy(debitType, str + index, 1);
	index += 1;
	memcpy(balance, str + index, 12);
	index += 12;

	if (strcmp(balanceType, "01") == 0)
	{
		memset(currentTransaction.sqlTrx.Amount, 0x00, sizeof(currentTransaction.sqlTrx.Amount));
		pubRemoveLeadingZero(balance, currentTransaction.sqlTrx.Amount);
		TraceTxt("decodeBalanceValue::==> balance[%s]", currentTransaction.sqlTrx.Amount);
	}
	else if (strcmp(balanceType, "02") == 0)
	{
		memset(currentTransaction.BalanceAvailable, 0x00, sizeof(currentTransaction.BalanceAvailable));
		pubRemoveLeadingZero(balance, currentTransaction.BalanceAvailable);
		TraceTxt("decodeBalanceValue::==> BalanceAvailable[%s]", currentTransaction.BalanceAvailable);
	}
}
static int setBalanceAvailableValue(SIPA_ISO8583_MSG *isoMessage)
{
	int result = SDK_OK;
	unsigned char *extractPointer = NULL;

	if (SIPA_ISO8583_MSG_HaveField(54, isoMessage)) // FULL BALANCE
	{
		char fullBalance[64] = {0};
		memset(currentTransaction.sqlTrx.Amount, 0x00, sizeof(currentTransaction.sqlTrx.Amount));
		memset(currentTransaction.BalanceAvailable, 0x00, sizeof(currentTransaction.BalanceAvailable));

		SIPA_ISO8583_MSG_GetField_Str(54, isoMessage, &extractPointer);
		strcpy(fullBalance, (char *)extractPointer);
		TraceTxt("setBalanceAvailableValuePEP [%s]", fullBalance);

		decodeBalanceValue(fullBalance);
		decodeBalanceValue(fullBalance + 20);
	}
	else
	{
		result = SDK_TRX_ERR;
	}

	return result;
}
static int checkResponseCode(SIPA_ISO8583_MSG *isoMessage, const char *msg, int setResponseCode)
{
	int result = 91;
	unsigned char *extractPointer = NULL;

	if (SIPA_ISO8583_MSG_HaveField(39, isoMessage))
	{
		SIPA_ISO8583_MSG_GetField_Str(39, isoMessage, &extractPointer);
		result = convertToInt((char *)extractPointer, -1);
		if (setResponseCode)
		{
			memset(currentTransaction.sqlTrx.ResponseCode, 0x00, sizeof(currentTransaction.sqlTrx.ResponseCode));
			sprintf(currentTransaction.sqlTrx.ResponseCode, "%02d", result);
		}
	}
	else
	{
		result = SDK_TRX_ERR;
	}
	TraceTxt("************** [%s] : %d", msg, result);

	return result;
}
static int setWorkingKeys(SIPA_ISO8583_MSG *isoMessage)
{
	int result = SDK_OK;

	if (SIPA_ISO8583_MSG_HaveField(62, isoMessage))
	{
		unsigned char *extractPointer = NULL;
		ISO_UINT16 extractLen = 0;
		int macResult, pinResult, dataResult;
		char keys[128];
		unsigned char tmpKey[16];
		int keyLen = 16;

		CLRBUF(keys);
		SIPA_ISO8583_MSG_GetField_Bin(62, isoMessage, &extractPointer, &extractLen);
		memcpy(keys, extractPointer, extractLen);
		TraceExt((unsigned char *)keys, extractLen, "++++ Keys(%d) ++++", extractLen);

		memset(tmpKey, 0x00, sizeof(tmpKey));
		memcpy(tmpKey, keys + 00, keyLen);
		pinResult = pedPinKeyInject(TMK_INDEX, TPK_INDEX, tmpKey, keyLen);
		TraceExt(tmpKey, 16, "************** inject_pin_key::Result[%d]", pinResult);

		memset(tmpKey, 0x00, sizeof(tmpKey));
		memcpy(tmpKey, keys + 16, keyLen);
		macResult = pedMacKeyInject(TMK_INDEX, TAK_INDEX, tmpKey, keyLen);
		TraceExt(tmpKey, 16, "************** inject_mac_key::Result[%d]", macResult);

		memset(tmpKey, 0x00, sizeof(tmpKey));
		memcpy(tmpKey, keys + 32, keyLen);
		dataResult = pedDataKeyInject(TMK_INDEX, TDK_INDEX, tmpKey, keyLen);
		TraceExt(tmpKey, 16, "************** inject_data_key::Result[%d]", dataResult);

		if ((macResult == SDK_PED_OK) && (pinResult == SDK_PED_OK) && (dataResult == SDK_PED_OK))
			result = SDK_OK;
	}
	else
	{
		result = SDK_TRX_ERR;
	}

	return result;
}
static int setWorkingKeysRKI(SIPA_ISO8583_MSG *isoMessage)
{
	int result = SDK_OK;

	if (SIPA_ISO8583_MSG_HaveField(62, isoMessage)) // FULL BALANCE
	{
		unsigned char *extractPointer = NULL;
		ISO_UINT16 extractLen = 0;
		int macResult, pinResult, dataResult;
		char keys[128];
		unsigned char tmpKey[16];
		int keyLen = 16;

		CLRBUF(keys);
		SIPA_ISO8583_MSG_GetField_Bin(62, isoMessage, &extractPointer, &extractLen);
		memcpy(keys, extractPointer, extractLen);
		TraceExt((unsigned char *)keys, extractLen, "++++ Keys(%d) ++++", extractLen);

		memset(tmpKey, 0x00, sizeof(tmpKey));
		memcpy(tmpKey, keys + 00, keyLen);
		macResult = pedMacKeyInject(TMK_INDEX, TAK_INDEX, tmpKey, keyLen);
		TraceExt(tmpKey, 16, "************** inject_mac_key::Result[%d]", macResult);

		memset(tmpKey, 0x00, sizeof(tmpKey));
		memcpy(tmpKey, keys + 16, keyLen);
		pinResult = pedPinKeyInject(TMK_INDEX, TPK_INDEX, tmpKey, keyLen);
		TraceExt(tmpKey, 16, "************** inject_pin_key::Result[%d]", pinResult);

		memset(tmpKey, 0x00, sizeof(tmpKey));
		memcpy(tmpKey, keys + 32, keyLen);
		dataResult = pedDataKeyInject(TMK_INDEX, TDK_INDEX, tmpKey, keyLen);
		TraceExt(tmpKey, 16, "************** inject_data_key::Result[%d]", dataResult);

		if ((macResult == SDK_PED_OK) && (pinResult == SDK_PED_OK) && (dataResult == SDK_PED_OK))
			result = SDK_OK;
	}
	else
	{
		result = SDK_TRX_ERR;
	}

	return result;
}
/**************************************************************************************/
static void setTransactionDateTime(char *_date, char *_time, char *_dateTime, long long *_rawTime)
{
	int dt[6];
	memset(dt, 0x00, sizeof(dt));
	dtGetSystemDateTime(dt);

	struct tm st =
		{
			.tm_sec = dt[5],
			.tm_min = dt[4],
			.tm_hour = dt[3],
			.tm_mday = dt[2],
			.tm_mon = dt[1] - 1,			// 0-based so 6 is July
			.tm_year = dt[0] + 2000 - 1900, // 1900 + or -
			.tm_isdst = 0};
	*_rawTime = mktime(&st);

	sprintf(_time, "%02d%02d%02d", dt[3], dt[4], dt[5]);
	sprintf(_date, "20%02d%02d%02d", dt[0], dt[1], dt[2]);
	sprintf(_dateTime, "20%02d%02d%02d%02d%02d%02d", dt[0], dt[1], dt[2], dt[3], dt[4], dt[5]);
	TraceTxt("===============>>>>>>> getTransactionDateAndTimeX::_time[%s]", _time);
	TraceTxt("===============>>>>>>> getTransactionDateAndTimeX::_date[%s]", _date);
	TraceTxt("===============>>>>>>> getTransactionDateAndTimeX::_dateTime[%s]", _dateTime);
}
static void getTransactionDateAndTime(char *_date, char *_time)
{
	int dateTime[8];

	memset(dateTime, 0x00, sizeof(dateTime));
	dtGetSystemDateTime(dateTime);
	sprintf(_time, "%02d%02d%02d", dateTime[3], dateTime[4], dateTime[5]);
	sprintf(_date, "%02d%02d", dateTime[1], dateTime[2]);
}
static void getTransactionDateAndTimeFull(char *_date, char *_time, char *_dateTime)
{
	int dt[8];

	memset(dt, 0x00, sizeof(dt));
	dtGetSystemDateTime(dt);
	sprintf(_time, "%02d%02d%02d", dt[3], dt[4], dt[5]);
	sprintf(_date, "%02d%02d", dt[1], dt[2]);

	// struct tm st =
	// 			{
	// 				.tm_sec = dt[5],
	//                 .tm_min = dt[4] - 30,
	//                 .tm_hour = dt[3] - 3,
	//                 .tm_mday = dt[2],
	//                 .tm_mon = dt[1] - 1, // 0-based so 6 is July
	//                 .tm_year = dt[0] + 2000 - 1900, // 1900 + or -
	//                 .tm_isdst = 0
	// 			};
	// time_t t = mktime(&st);
	// sprintf(_dateTime, "%04d%02d%02d%02d%02d%02d", st.tm_year, st.tm_mon, st.tm_mday, st.tm_hour, st.tm_min, st.tm_sec);
	sprintf(_dateTime, "%02d%02d%02d%02d%02d", dt[1], dt[2], dt[3], dt[4], dt[5]);
}
/**************************************************************************************/
static void setCommonLtv(char *deviceSerial, const char *version, int iLang, char *buff)
{
	int len = 0;
	char temp[128] = {0};
	char pack[128] = {0};
	char buffer[128] = {0};
	char model[64] = {0};

	len = strlen(deviceSerial);
	pubBytesToHexString((unsigned char *)deviceSerial, len, temp);
	len += 1;
	sprintf(pack, "%02d01%s", len, temp);
	strcpy(buffer, pack);

	memset(temp, 0x00, sizeof(temp));
	memset(pack, 0x00, sizeof(pack));
	len = strlen(version);
	pubBytesToHexString((unsigned char *)version, len, temp);
	len += 1;
	sprintf(pack, "%02d02%s", len, temp);
	strcat(buffer, pack);

	memset(pack, 0x00, sizeof(pack));
	sprintf(pack, "0203%s", (iLang == 1) ? "31" : "30");
	strcat(buffer, pack);

	memset(model, 0x00, sizeof(model));
	memset(temp, 0x00, sizeof(temp));
	memset(pack, 0x00, sizeof(pack));
	strcpy(model, "T32G");
	len = strlen(model);
	pubBytesToHexString((unsigned char *)model, len, temp);
	len += 1;
	sprintf(pack, "%02d04%s", len, temp);
	strcat(buffer, pack);

	sprintf(buff, "%s", buffer);
}
static void setVoucherLtv(char *deviceSerial, const char *version, int iLang, char *voucherCode, char *buff)
{
	int len = 0;
	char temp[128] = {0};
	char pack[128] = {0};
	char buffer[128] = {0};
	char model[64] = {0};

	len = strlen(deviceSerial);
	pubBytesToHexString((unsigned char *)deviceSerial, len, temp);
	len += 1;
	sprintf(pack, "%02d01%s", len, temp);
	strcpy(buffer, pack);

	memset(temp, 0x00, sizeof(temp));
	memset(pack, 0x00, sizeof(pack));
	len = strlen(version);
	pubBytesToHexString((unsigned char *)version, len, temp);
	len += 1;
	sprintf(pack, "%02d02%s", len, temp);
	strcat(buffer, pack);

	memset(pack, 0x00, sizeof(pack));
	sprintf(pack, "0203%s", (iLang == 1) ? "31" : "30");
	strcat(buffer, pack);

#if defined REMOTE_KEY_INJECTION
	memset(model, 0x00, sizeof(model));
	memset(temp, 0x00, sizeof(temp));
	memset(pack, 0x00, sizeof(pack));
	strcpy(model, "TrenditT3");
	len = strlen(model);
	pubBytesToHexString((unsigned char *)model, len, temp);
	len += 1;
	sprintf(pack, "%02d04%s", len, temp);
	strcat(buffer, pack);
#endif

	memset(temp, 0x00, sizeof(temp));
	memset(pack, 0x00, sizeof(pack));
	len = strlen(voucherCode);
	pubBytesToHexString((unsigned char *)voucherCode, len, temp);
	len += 1;
	sprintf(pack, "%02d14%s", len, temp);
	strcat(buffer, pack);

	sprintf(buff, "%s", buffer);
}
static void setTopupLtv(char *deviceSerial, const char *version, int iLang, char *voucherCode, char *cellNumber, char *buff)
{
	int len = 0;
	char temp[128] = {0};
	char pack[128] = {0};
	char buffer[128] = {0};
	char model[64] = {0};

	len = strlen(deviceSerial);
	pubBytesToHexString((unsigned char *)deviceSerial, len, temp);
	len += 1;
	sprintf(pack, "%02d01%s", len, temp);
	strcpy(buffer, pack);

	memset(temp, 0x00, sizeof(temp));
	memset(pack, 0x00, sizeof(pack));
	len = strlen(version);
	pubBytesToHexString((unsigned char *)version, len, temp);
	len += 1;
	sprintf(pack, "%02d02%s", len, temp);
	strcat(buffer, pack);

	memset(pack, 0x00, sizeof(pack));
	sprintf(pack, "0203%s", (iLang == 1) ? "31" : "30");
	strcat(buffer, pack);

#if defined REMOTE_KEY_INJECTION
	memset(model, 0x00, sizeof(model));
	memset(temp, 0x00, sizeof(temp));
	memset(pack, 0x00, sizeof(pack));
	strcpy(model, "TrenditT3");
	len = strlen(model);
	pubBytesToHexString((unsigned char *)model, len, temp);
	len += 1;
	sprintf(pack, "%02d04%s", len, temp);
	strcat(buffer, pack);
#endif

	memset(temp, 0x00, sizeof(temp));
	memset(pack, 0x00, sizeof(pack));
	len = strlen(voucherCode);
	pubBytesToHexString((unsigned char *)voucherCode, len, temp);
	len += 1;
	sprintf(pack, "%02d14%s", len, temp);
	strcat(buffer, pack);

	memset(temp, 0x00, sizeof(temp));
	memset(pack, 0x00, sizeof(pack));
	len = strlen(cellNumber);
	pubBytesToHexString((unsigned char *)cellNumber, len, temp);
	len += 1;
	sprintf(pack, "%02d08%s", len, temp);
	strcat(buffer, pack);

	sprintf(buff, "%s", buffer);
}
static void setBillLtv(char *deviceSerial, const char *version, int iLang, char *billId, char *billPayment, char *buff)
{
	int len = 0;
	char temp[128] = {0};
	char pack[128] = {0};
	char buffer[128] = {0};
	char model[64] = {0};

	len = strlen(deviceSerial);
	pubBytesToHexString((unsigned char *)deviceSerial, len, temp);
	len += 1;
	sprintf(pack, "%02d01%s", len, temp);
	strcpy(buffer, pack);

	memset(temp, 0x00, sizeof(temp));
	memset(pack, 0x00, sizeof(pack));
	len = strlen(version);
	pubBytesToHexString((unsigned char *)version, len, temp);
	len += 1;
	sprintf(pack, "%02d02%s", len, temp);
	strcat(buffer, pack);

	memset(pack, 0x00, sizeof(pack));
	sprintf(pack, "0203%s", (iLang == 1) ? "31" : "30");
	strcat(buffer, pack);

#if defined REMOTE_KEY_INJECTION
	memset(model, 0x00, sizeof(model));
	memset(temp, 0x00, sizeof(temp));
	memset(pack, 0x00, sizeof(pack));
	strcpy(model, "TrenditT3");
	len = strlen(model);
	pubBytesToHexString((unsigned char *)model, len, temp);
	len += 1;
	sprintf(pack, "%02d04%s", len, temp);
	strcat(buffer, pack);
#endif

	memset(temp, 0x00, sizeof(temp));
	memset(pack, 0x00, sizeof(pack));
	len = strlen(billId);
	pubBytesToHexString((unsigned char *)billId, len, temp);
	len += 1;
	sprintf(pack, "%02d06%s", len, temp);
	strcat(buffer, pack);

	memset(temp, 0x00, sizeof(temp));
	memset(pack, 0x00, sizeof(pack));
	len = strlen(billPayment);
	pubBytesToHexString((unsigned char *)billPayment, len, temp);
	len += 1;
	sprintf(pack, "%02d07%s", len, temp);
	strcat(buffer, pack);
	//**/	posInterface.lcdClear(); posInterface.lcdPrintf("BillLTV : %s", buffer); helperInterface.waitForKey();
	sprintf(buff, "%s", buffer);
}
static int setRefahiLtv(char *buff)
{
	int count = 0;
	char partialBuffer[256] = { 0 };
	char partialPack[256] = { 0 };
	char wholeBuffer[999] = { 0 };
	int i = 0;
	int j = 0;
	int index = 0;

	memset (wholeBuffer, 0x00, sizeof(wholeBuffer));

	for (j=0; j<10; j++)
	{
		if (index >= MAX_FARA_GOODS_COUNT)
		{
			TraceTxt("##### FINISH #####");
			break;
		}

		memset (partialBuffer, 0x00, sizeof(partialBuffer));
		for (i=index; i<MAX_FARA_GOODS_COUNT; i++)
		{
			if (faraBasket.faraGoods[i].count > 0)
			{
				char tmp[16] = { 0 };
				sprintf (tmp, "%d", faraBasket.faraGoods[i].count);
				TraceTxt("count [%s]", tmp);
				strcat (partialBuffer, faraBasket.faraGoods[i].barCode);
				strcat (partialBuffer, "@");
				strcat (partialBuffer, tmp);
				strcat (partialBuffer, "@");
				strcat (partialBuffer, faraBasket.faraGoods[i].gPrice);
				strcat (partialBuffer, "#");
				TraceTxt("partialBuffer [%s]", partialBuffer);

				count++;
			}

			index++;

			if (count % 3 == 0)
				break;

		} // for (i=index; i<MAX_FARA_GOODS_COUNT; i++)

		if (strlen(partialBuffer) > 0)
		{
			// ToDoo : Check the length to mmake sure it doesn't exceed 99.
			char temp[999] = { 0 };
			int len = strlen(partialBuffer);
			memset (temp, 0x00, sizeof(temp));
			pubBytesToHexString((unsigned char *)partialBuffer, len, temp);
			TraceTxt("temp(%d)[%s]", len, temp);
			len += 1;
			sprintf (partialPack, "%02d82%s", len, temp);
			TraceTxt("partialPack [%s]", partialPack);
			strcat(buff, partialPack);
		}

	} // for (j=0; j<10; j++)

	return count;
}
static void setRefahiLtvInquiry(char *deviceSerial, char *version, int iLang, char *buff)
{
	int len = 0;
	char temp[999] = { 0 };
	char pack[999] = { 0 };
	char buffer[999] = { 0 };
	char model[64] = { 0 };
	int i = 0;
	char faraBuffer[999] = { 0 };

	len = strlen(deviceSerial);
	pubBytesToHexString((unsigned char *)deviceSerial, len, temp);
	len += 1;
	sprintf (pack, "%02d01%s", len, temp);
	strcpy(buffer, pack);

	memset (temp, 0x00, sizeof(temp));
	memset (pack, 0x00, sizeof(pack));
	len = strlen(version);
	pubBytesToHexString((unsigned char *)version, len, temp);
	len += 1;
	sprintf (pack, "%02d02%s", len, temp);
	strcat(buffer, pack);

	memset (pack, 0x00, sizeof(pack));
	sprintf (pack, "0203%s", (iLang == 1)? "31" : "30");
	strcat(buffer, pack);

	// if (mgrRkiEnabled == 1)
	{
		memset (model, 0x00, sizeof(model));
		memset (temp, 0x00, sizeof(temp));
		memset (pack, 0x00, sizeof(pack));
		strcpy (model, "T32G");
		len = strlen(model);
		pubBytesToHexString((unsigned char *)model, len, temp);
		len += 1;
		sprintf (pack, "%02d04%s", len, temp);
		strcat(buffer, pack);
	}


	i = setRefahiLtv(faraBuffer);
	if (i>0)
		strcat (buffer, faraBuffer);


	sprintf (buff, "%s", buffer);
}
static void setRefahiLtvPurchase(char *deviceSerial, char *version, int iLang, char *govVocher, char *buff)
{
	int len = 0;
	char temp[999] = { 0 };
	char pack[999] = { 0 };
	char buffer[999] = { 0 };
	char model[64] = { 0 };
	int i = 0;
	char faraBuffer[999] = { 0 };

	len = strlen(deviceSerial);
	pubBytesToHexString((unsigned char *)deviceSerial, len, temp);
	len += 1;
	sprintf (pack, "%02d01%s", len, temp);
	strcpy(buffer, pack);

	memset (temp, 0x00, sizeof(temp));
	memset (pack, 0x00, sizeof(pack));
	len = strlen(version);
	pubBytesToHexString((unsigned char *)version, len, temp);
	len += 1;
	sprintf (pack, "%02d02%s", len, temp);
	strcat(buffer, pack);

	memset(pack, 0x00, sizeof(pack));
	sprintf(pack, "0203%s", (iLang == 1) ? "31" : "30");
	strcat(buffer, pack);

	memset(model, 0x00, sizeof(model));
	memset(temp, 0x00, sizeof(temp));
	memset(pack, 0x00, sizeof(pack));
	strcpy(model, "TrenditT3");
	len = strlen(model);
	pubBytesToHexString((unsigned char *)model, len, temp);
	len += 1;
	sprintf(pack, "%02d04%s", len, temp);
	strcat(buffer, pack);

	memset (temp, 0x00, sizeof(temp));
	memset (pack, 0x00, sizeof(pack));
	len = strlen(govVocher);
	pubBytesToHexString((unsigned char *)govVocher, len, temp);
	len += 1;
	sprintf (pack, "%02d80%s", len, temp);
	strcat(buffer, pack);

	i = setRefahiLtv(faraBuffer);
	
	if (i>0)
		strcat (buffer, faraBuffer);


	sprintf (buff, "%s", buffer);
}
/**************************************************************************************/
static int checkRki1Data(SIPA_ISO8583_MSG *isoMessage)
{
	unsigned char *extractPointer = NULL;
	if (SIPA_ISO8583_MSG_HaveField(60, isoMessage))
	{
		SIPA_ISO8583_MSG_GetField_Str(60, isoMessage, &extractPointer);
		rki.nmpkPublicLen = strlen((char *)extractPointer);
		CLRBUF(rki.nmpkPublic);
		memcpy(rki.nmpkPublic, extractPointer, rki.nmpkPublicLen);
		TraceExt(rki.nmpkPublic, rki.nmpkPublicLen, "[[nmpkPublic(%d)]]", rki.nmpkPublicLen);
	}
	else
	{
		TraceTxt("+++++++++++++ NMPK_PUBLIC doesn't Exists !!!!");
		return SDK_TRX_ERR;
	}
	if (SIPA_ISO8583_MSG_HaveField(61, isoMessage))
	{
		SIPA_ISO8583_MSG_GetField_Str(61, isoMessage, &extractPointer);
		rki.tkPublicLen = strlen((char *)extractPointer);
		CLRBUF(rki.tkPublic);
		memcpy(rki.tkPublic, extractPointer, rki.tkPublicLen);
		TraceExt(rki.tkPublic, rki.tkPublicLen, "[[tkPublic]](%d)]]", rki.tkPublicLen);
	}
	else
	{
		TraceTxt("+++++++++++++ TK_PUBLIC doesn't Exists !!!!");
		return SDK_TRX_ERR;
	}
	if (SIPA_ISO8583_MSG_HaveField(62, isoMessage))
	{
		int length = 0;
		SIPA_ISO8583_MSG_GetField_Str(62, isoMessage, &extractPointer);
		length = strlen((char *)extractPointer);
		CLRBUF(rki.masterToken);
		memcpy(rki.masterToken, extractPointer, length);
		TraceExt(rki.masterToken, length, "[[MasterToken]](%d)]]", length);
	}
	else
	{
		TraceTxt("+++++++++++++ TK_PUBLIC doesn't Exists !!!!");
		return SDK_TRX_ERR;
	}
	return SDK_OK;
}
static int checkIinData(SIPA_ISO8583_MSG *isoMessage)
{
	unsigned char *extractPointer = NULL;
    ISO_UINT16 length = 0;
    if (SIPA_ISO8583_MSG_HaveField(32, isoMessage))
    {
        char acquirerIIN[11];

        CLRBUF(acquirerIIN);
        SIPA_ISO8583_MSG_GetField_Bin(32, isoMessage, &extractPointer, &length);
        memcpy(acquirerIIN, extractPointer, length);
        TraceTxt("[[ acquirerIIN (%d)(%s) ]]", length, acquirerIIN);
        
        CLRBUF(setting.AcquireIIN);
        memcpy(setting.AcquireIIN, extractPointer, length);
        setting.AcquireIIN[length] = '\0';  
        
        TraceTxt("[[ setting.AcquireIIN (%d)(%s) ]]", strlen(setting.AcquireIIN), setting.AcquireIIN);
        pubSaveSetting();
    }
    //else
    //{
    //    TraceTxt("+++++++++++++ TK_PUBLIC doesn't Exists !!!!");
    //   return SDK_TRX_ERR;
    //}
    return SDK_OK;
}
/**************************************************************************************/
static int getLogonTransaction(char *privateData, unsigned char *packBuf)
{
	int result;
	SIPA_ISO8583_HANDLER isoHandler;
	SIPA_ISO8583_MSG isoMsg;
	ISO_UINT16 packedSize;
	ISO_UINT8 packBufTemp[MAX_LEN_DATA];
	char _date[5], _time[7];
	char dump[MAX_LEN_DATA];
	unsigned int val;
	unsigned char nii[2];
	unsigned char asciiMac[8 + 1] = {0};

	memset(_time, 0, sizeof(_time));
	memset(_date, 0, sizeof(_date));
	getTransactionDateAndTime(_date, _time);
	TraceTxt("DT(%s - %s)", _date, _time);
	setStanNumberPna();
	TraceTxt("STAN");

	CLRBUF(asciiMac);

	/* get ISO-8583 handler */
	SIPA_ISO8583_DEFS_GetHandler(&isoHandler);
	/* initialise ISO message */
	SIPA_ISO8583_MSG_Init(NULL, 0, &isoMsg);
	//
	// Populate/Pack message
	//
	/* set ISO message fields */
	(void)SIPA_ISO8583_MSG_SetField_Str(0, (const ISO_UINT8 *)"0800", &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(3, (const ISO_UINT8 *)"920000", &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(11, (const ISO_UINT8 *)turnRow.StanNo, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(12, (const ISO_UINT8 *)_time, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(13, (const ISO_UINT8 *)_date, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(24, (const ISO_UINT8 *)setting.DestNii, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(48, (const ISO_UINT8 *)privateData, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(53, (const ISO_UINT8 *)SecRelControlInfo, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Bin(64, asciiMac, 8, &isoMsg);

	/* pack ISO message */
	(void)SIPA_ISO8583_MSG_Pack(&isoHandler, &isoMsg, packBufTemp, &packedSize);
	TraceTxt("PACK");

	/* Create MAC */
	memset(asciiMac, 0x00, sizeof(asciiMac));
	pedGetMacAscii(LTAK_INDEX, 16, packBufTemp, packedSize - 8, (char *)asciiMac);
	/* pack ISO message Again */
	(void)SIPA_ISO8583_MSG_SetField_Bin(64, asciiMac, 8, &isoMsg);
	SIPA_ISO8583_MSG_Pack(&isoHandler, &isoMsg, packBufTemp, &packedSize);

	SIPA_ISO8583_MSG_Dump(&isoHandler, &isoMsg, dump);
	TraceTxt(dump);

	/* free ISO message */
	SIPA_ISO8583_MSG_Free(&isoMsg);

	memset(packBuf, 0x00, MAX_LEN_DATA);

	/* create heaer */
	val = F_STR_ATOI(setting.DestNii, 10);
	memset(nii, 0x00, sizeof(nii));
	memcpy(nii, (unsigned char *)&val, 2);
	packBuf[2] = 0x60;
	packBuf[3] = nii[1]; // 0x01;
	packBuf[4] = nii[0]; // 0x18;
	packBuf[5] = 0x00;
	packBuf[6] = 0x00;

	memcpy(packBuf + 7, packBufTemp, packedSize);
	packedSize += 5;

	packBuf[0] = packedSize / 256;
	packBuf[1] = packedSize % 256;

	result = packedSize + 2;
	return result;
}
static int parseLogonTransaction(unsigned char *packBuf)
{
	int result = 91;
	SIPA_ISO8583_HANDLER isoHandler;
	SIPA_ISO8583_MSG isoMsg;
	ISO_UINT16 packedSize;
	ISO_UINT8 packBufTemp[MAX_LEN_DATA];
	char dump[MAX_LEN_DATA];

	/*
	 MASTER		917862ab54de7c916091b5c9a7de0189
	 PIN		d15d58bb29135b15f56025b2accc027f
	 MAC		f876114e0cf7c40dbeaf75b785accf0c
	 DATA		498de4bc8b32a43369ebdbaab20b8e0b
	*/

	packedSize = packBuf[0] * 256 + packBuf[1]; // 485
	packedSize = packedSize - 5;				// without header
	memset(packBufTemp, 0x00, sizeof(packBufTemp));
	memcpy(packBufTemp, packBuf + 7, packedSize);

	/* get ISO-8583 handler */
	SIPA_ISO8583_DEFS_GetHandler(&isoHandler);

	/* initialise ISO message */
	SIPA_ISO8583_MSG_Init(NULL, 0, &isoMsg);

	/* unpack ISO message */
	(void)SIPA_ISO8583_MSG_Unpack(&isoHandler, packBufTemp, packedSize, &isoMsg);

	SIPA_ISO8583_MSG_Dump(&isoHandler, &isoMsg, dump);
	TraceTxt(dump);

#if defined CHECK_LOGON_MAC
	result = checkMacReturn(&isoMsg, packBufTemp, TAK_INDEX, packedSize);
	if (result != SDK_OK)
		return result;
#endif

	processField48(&isoMsg);

	result = checkResponseCode(&isoMsg, "parseLogon", 0);
	if (result == 0)
	{

		result = setWorkingKeys(&isoMsg);
		TraceTxt("RESULT is [%d]", result);
		if (result == SDK_OK)
		{
			memset(config.TerminalNo, 0x00, sizeof(config.TerminalNo));
			strcpy(config.TerminalNo, (char *)isoMsg.field[41].ptr);
			TraceTxt("************** TerminalNo : %s", config.TerminalNo);

			pubSaveConfig();
			result = 0;
		}
		else
		{
			result = SDK_MASTER_KEY_ERR;
		}

	} // check Field39 is/isn't empty

	/* free ISO message */
	SIPA_ISO8583_MSG_Free(&isoMsg);

	return result;
}
/**************************************************************************************/
static int getLogonRki1Transaction(char *privateData, unsigned char *packBuf)
{
	int result;
	SIPA_ISO8583_HANDLER isoHandler;
	SIPA_ISO8583_MSG isoMsg;
	ISO_UINT16 packedSize;
	ISO_UINT8 packBufTemp[MAX_LEN_DATA];
	char _date[5], _time[7], _dateTime[10 + 1];
	char dump[MAX_LEN_DATA];
	unsigned int val;
	unsigned char nii[2];
	unsigned char asciiMac[8 + 1] = {0};

	memset(_time, 0, sizeof(_time));
	memset(_date, 0, sizeof(_date));
	getTransactionDateAndTimeFull(_date, _time, _dateTime);
	TraceTxt("DT[%s](%s - %s)", _dateTime, _date, _time);
	setStanNumberPna();

	memset(asciiMac, 0x00, sizeof(asciiMac));

	/* get ISO-8583 handler */
	SIPA_ISO8583_DEFS_GetHandler(&isoHandler);
	/* initialise ISO message */
	SIPA_ISO8583_MSG_Init(NULL, 0, &isoMsg);
	//
	// Populate/Pack message
	//
	/* set ISO message fields */
	(void)SIPA_ISO8583_MSG_SetField_Str(0, (const ISO_UINT8 *)"0800", &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(3, (const ISO_UINT8 *)"600000", &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(7, (const ISO_UINT8 *)_dateTime, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(11, (const ISO_UINT8 *)turnRow.StanNo, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(12, (const ISO_UINT8 *)_time, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(13, (const ISO_UINT8 *)_date, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(25, (const ISO_UINT8 *)"00", &isoMsg); // Normal PresentMent
	(void)SIPA_ISO8583_MSG_SetField_Str(48, (const ISO_UINT8 *)privateData, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Bin(60, (const ISO_UINT8 *)rki.posPublic, rki.posPublicLen, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Bin(62, (const ISO_UINT8 *)rki.otpHashPos, 20, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Bin(64, asciiMac, 8, &isoMsg);

	/* pack ISO message */
	(void)SIPA_ISO8583_MSG_Pack(&isoHandler, &isoMsg, packBufTemp, &packedSize);

	/* Create MAC */
	pedGetMacAscii(LTAK_INDEX, 16, packBufTemp, packedSize - 8, (char *)asciiMac);

	/* pack ISO message Again */
	(void)SIPA_ISO8583_MSG_SetField_Bin(64, asciiMac, 8, &isoMsg);
	SIPA_ISO8583_MSG_Pack(&isoHandler, &isoMsg, packBufTemp, &packedSize);

	SIPA_ISO8583_MSG_Dump(&isoHandler, &isoMsg, dump);
	TraceTxt(dump);

	/* free ISO message */
	SIPA_ISO8583_MSG_Free(&isoMsg);

	memset(packBuf, 0x00, MAX_LEN_DATA);

	/* create heaer */
	val = F_STR_ATOI(setting.DestNii, 10);
	memset(nii, 0x00, sizeof(nii));
	memcpy(nii, (unsigned char *)&val, 2);
	packBuf[2] = 0x60;
	packBuf[3] = nii[1]; // 0x03; // 0x01;
	packBuf[4] = nii[0]; // 0x02; // 0x18;
	packBuf[5] = 0x00;
	packBuf[6] = 0x00;

	memcpy(packBuf + 7, packBufTemp, packedSize);
	packedSize += 5;

	packBuf[0] = packedSize / 256;
	packBuf[1] = packedSize % 256;

	result = packedSize + 2;
	return result;
}
static int parseLogonRki1Transaction(unsigned char *packBuf)
{
	int result = 91;
	SIPA_ISO8583_HANDLER isoHandler;
	SIPA_ISO8583_MSG isoMsg;
	ISO_UINT16 packedSize;
	ISO_UINT8 packBufTemp[MAX_LEN_DATA];
	char dump[MAX_LEN_DATA];

	packedSize = packBuf[0] * 256 + packBuf[1];
	packedSize = packedSize - 5; // without header
	memset(packBufTemp, 0x00, sizeof(packBufTemp));
	memcpy(packBufTemp, packBuf + 7, packedSize);

	/* get ISO-8583 handler */
	SIPA_ISO8583_DEFS_GetHandler(&isoHandler);

	/* initialise ISO message */
	SIPA_ISO8583_MSG_Init(NULL, 0, &isoMsg);

	/* unpack ISO message */
	(void)SIPA_ISO8583_MSG_Unpack(&isoHandler, packBufTemp, packedSize, &isoMsg);

	SIPA_ISO8583_MSG_Dump(&isoHandler, &isoMsg, dump);
	TraceTxt(dump);

	result = checkMacReturn(&isoMsg, packBufTemp, LTAK_INDEX, packedSize);
	// if (result != SDK_OK)
	// 	return result;

	processField48(&isoMsg);

	result = checkResponseCode(&isoMsg, "parseLogonRki#1", 0);
	if (result == 0)
	{
		memset(config.TerminalNo, 0x00, sizeof(config.TerminalNo));
		strcpy(config.TerminalNo, (char *)isoMsg.field[41].ptr);
		TraceTxt("************** TerminalNo : %s", config.TerminalNo);
		memset(config.MerchantNo, 0x00, sizeof(config.MerchantNo));
		strcpy(config.MerchantNo, (char *)isoMsg.field[42].ptr);
		TraceTxt("************** MerchantNo : %s", config.MerchantNo);
		pubSaveConfig();

		result = checkRki1Data(&isoMsg);
		if (result == SDK_TRX_ERR)
			return result;

		result = checkIinData(&isoMsg);

	} // check Field39 is/isn't empty

	/* free ISO message */
	SIPA_ISO8583_MSG_Free(&isoMsg);

	return result;
}
/**************************************************************************************/
static int getLogonRki2Transaction(char *privateData, unsigned char *packBuf)
{
	int result;
	SIPA_ISO8583_HANDLER isoHandler;
	SIPA_ISO8583_MSG isoMsg;
	ISO_UINT16 packedSize;
	ISO_UINT8 packBufTemp[MAX_LEN_DATA];
	char _date[5], _time[7], _dateTime[10 + 1];
	char dump[MAX_LEN_DATA];
	unsigned int val;
	unsigned char nii[2];
	unsigned char asciiMac[8 + 1] = {0};

	memset(_time, 0, sizeof(_time));
	memset(_date, 0, sizeof(_date));
	getTransactionDateAndTimeFull(_date, _time, _dateTime);
	TraceTxt("DT[%s](%s - %s)", _dateTime, _date, _time);
	setStanNumberPna();

	memset(asciiMac, 0x00, sizeof(asciiMac));

	/* get ISO-8583 handler */
	SIPA_ISO8583_DEFS_GetHandler(&isoHandler);
	/* initialise ISO message */
	SIPA_ISO8583_MSG_Init(NULL, 0, &isoMsg);
	//
	// Populate/Pack message
	//
	/* set ISO message fields */
	(void)SIPA_ISO8583_MSG_SetField_Str(0, (const ISO_UINT8 *)"0820", &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(3, (const ISO_UINT8 *)"600000", &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(7, (const ISO_UINT8 *)_dateTime, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(11, (const ISO_UINT8 *)turnRow.StanNo, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(12, (const ISO_UINT8 *)_time, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(13, (const ISO_UINT8 *)_date, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(24, (const ISO_UINT8 *)setting.DestNii, &isoMsg);	 // NII : Normal PresentMent
	(void)SIPA_ISO8583_MSG_SetField_Str(32, (const ISO_UINT8 *)setting.AcquireIIN, &isoMsg); // IIN
	(void)SIPA_ISO8583_MSG_SetField_Str(41, (const ISO_UINT8 *)config.TerminalNo, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(48, (const ISO_UINT8 *)privateData, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Bin(62, (const ISO_UINT8 *)rki.otpHashServer, 20, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Bin(64, asciiMac, 8, &isoMsg);

	/* pack ISO message */
	(void)SIPA_ISO8583_MSG_Pack(&isoHandler, &isoMsg, packBufTemp, &packedSize);

	/* Create MAC */
	pedGetMacAscii(LTAK_INDEX, 16, packBufTemp, packedSize - 8, (char *)asciiMac);

	/* pack ISO message Again */
	(void)SIPA_ISO8583_MSG_SetField_Bin(64, asciiMac, 8, &isoMsg);
	SIPA_ISO8583_MSG_Pack(&isoHandler, &isoMsg, packBufTemp, &packedSize);

	SIPA_ISO8583_MSG_Dump(&isoHandler, &isoMsg, dump);
	TraceTxt(dump);

	/* free ISO message */
	SIPA_ISO8583_MSG_Free(&isoMsg);

	memset(packBuf, 0x00, MAX_LEN_DATA);

	/* create heaer */
	val = F_STR_ATOI(setting.DestNii, 10);
	memset(nii, 0x00, sizeof(nii));
	memcpy(nii, (unsigned char *)&val, 2);
	packBuf[2] = 0x60;
	packBuf[3] = nii[1]; // 0x03; // 0x01;
	packBuf[4] = nii[0]; // 0x02; // 0x18;
	packBuf[5] = 0x00;
	packBuf[6] = 0x00;

	memcpy(packBuf + 7, packBufTemp, packedSize);
	packedSize += 5;

	packBuf[0] = packedSize / 256;
	packBuf[1] = packedSize % 256;

	result = packedSize + 2;
	return result;
}
static int parseLogonRki2Transaction(unsigned char *packBuf)
{
	int result = 91;
	SIPA_ISO8583_HANDLER isoHandler;
	SIPA_ISO8583_MSG isoMsg;
	ISO_UINT16 packedSize;
	ISO_UINT8 packBufTemp[MAX_LEN_DATA];
	char dump[MAX_LEN_DATA];

	packedSize = packBuf[0] * 256 + packBuf[1];
	packedSize = packedSize - 5; // without header
	memset(packBufTemp, 0x00, sizeof(packBufTemp));
	memcpy(packBufTemp, packBuf + 7, packedSize);

	/* get ISO-8583 handler */
	SIPA_ISO8583_DEFS_GetHandler(&isoHandler);

	/* initialise ISO message */
	SIPA_ISO8583_MSG_Init(NULL, 0, &isoMsg);

	/* unpack ISO message */
	(void)SIPA_ISO8583_MSG_Unpack(&isoHandler, packBufTemp, packedSize, &isoMsg);

	SIPA_ISO8583_MSG_Dump(&isoHandler, &isoMsg, dump);
	TraceTxt(dump);

	result = checkMacReturn(&isoMsg, packBufTemp, LTAK_INDEX, packedSize);
	// if (result != SDK_OK)
	// 	return result;

	processField48(&isoMsg);

	result = checkResponseCode(&isoMsg, "parseLogonRki#2", 0);
	if (result == 0)
	{

		// ToDo
		result = SDK_OK;

	} // check Field39 is/isn't empty

	/* free ISO message */
	SIPA_ISO8583_MSG_Free(&isoMsg);

	return result;
}
/**************************************************************************************/
static int getLogonRki3Transaction(char *privateData, unsigned char *packBuf)
{
	int result;
	SIPA_ISO8583_HANDLER isoHandler;
	SIPA_ISO8583_MSG isoMsg;
	ISO_UINT16 packedSize;
	ISO_UINT8 packBufTemp[MAX_LEN_DATA];
	char _date[5], _time[7], _dateTime[11];
	char dump[MAX_LEN_DATA];
	unsigned int val;
	unsigned char nii[2];
	unsigned char asciiMac[8 + 1] = {0};

	memset(_time, 0, sizeof(_time));
	memset(_date, 0, sizeof(_date));
	getTransactionDateAndTimeFull(_date, _time, _dateTime);
	TraceTxt("DT[%s](%s - %s)", _dateTime, _date, _time);
	setStanNumberPna();

	memset(asciiMac, 0x00, sizeof(asciiMac));

	/* get ISO-8583 handler */
	SIPA_ISO8583_DEFS_GetHandler(&isoHandler);
	/* initialise ISO message */
	SIPA_ISO8583_MSG_Init(NULL, 0, &isoMsg);
	//
	// Populate/Pack message
	//
	/* set ISO message fields */
	(void)SIPA_ISO8583_MSG_SetField_Str(0, (const ISO_UINT8 *)"0800", &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(3, (const ISO_UINT8 *)"610000", &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(7, (const ISO_UINT8 *)_dateTime, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(11, (const ISO_UINT8 *)turnRow.StanNo, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(12, (const ISO_UINT8 *)_time, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(13, (const ISO_UINT8 *)_date, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(24, (const ISO_UINT8 *)setting.DestNii, &isoMsg);	 // NII : Normal PresentMent
	(void)SIPA_ISO8583_MSG_SetField_Str(32, (const ISO_UINT8 *)setting.AcquireIIN, &isoMsg); // IIN
	(void)SIPA_ISO8583_MSG_SetField_Str(41, (const ISO_UINT8 *)config.TerminalNo, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(48, (const ISO_UINT8 *)privateData, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Bin(62, (const ISO_UINT8 *)rki.otpHashServer, 20, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Bin(64, asciiMac, 8, &isoMsg);

	/* pack ISO message */
	(void)SIPA_ISO8583_MSG_Pack(&isoHandler, &isoMsg, packBufTemp, &packedSize);

	/* Create MAC */
	pedGetMacAscii(LTAK_INDEX, 16, packBufTemp, packedSize - 8, (char *)asciiMac);

	/* pack ISO message Again */
	(void)SIPA_ISO8583_MSG_SetField_Bin(64, asciiMac, 8, &isoMsg);
	SIPA_ISO8583_MSG_Pack(&isoHandler, &isoMsg, packBufTemp, &packedSize);

	SIPA_ISO8583_MSG_Dump(&isoHandler, &isoMsg, dump);
	TraceTxt(dump);

	/* free ISO message */
	SIPA_ISO8583_MSG_Free(&isoMsg);

	memset(packBuf, 0x00, MAX_LEN_DATA);

	/* create heaer */
	val = F_STR_ATOI(setting.DestNii, 10);
	memset(nii, 0x00, sizeof(nii));
	memcpy(nii, (unsigned char *)&val, 2);
	packBuf[2] = 0x60;
	packBuf[3] = nii[1]; // 0x03; // 0x01;
	packBuf[4] = nii[0]; // 0x02; // 0x18;
	packBuf[5] = 0x00;
	packBuf[6] = 0x00;

	memcpy(packBuf + 7, packBufTemp, packedSize);
	packedSize += 5;

	packBuf[0] = packedSize / 256;
	packBuf[1] = packedSize % 256;

	result = packedSize + 2;
	return result;
}
static int parseLogonRki3Transaction(unsigned char *packBuf)
{
	int result = 91;
	SIPA_ISO8583_HANDLER isoHandler;
	SIPA_ISO8583_MSG isoMsg;
	ISO_UINT16 packedSize;
	ISO_UINT8 packBufTemp[MAX_LEN_DATA];
	char dump[MAX_LEN_DATA];

	packedSize = packBuf[0] * 256 + packBuf[1];
	packedSize = packedSize - 5; // without header
	memset(packBufTemp, 0x00, sizeof(packBufTemp));
	memcpy(packBufTemp, packBuf + 7, packedSize);

	/* get ISO-8583 handler */
	SIPA_ISO8583_DEFS_GetHandler(&isoHandler);

	/* initialise ISO message */
	SIPA_ISO8583_MSG_Init(NULL, 0, &isoMsg);

	/* unpack ISO message */
	(void)SIPA_ISO8583_MSG_Unpack(&isoHandler, packBufTemp, packedSize, &isoMsg);

	SIPA_ISO8583_MSG_Dump(&isoHandler, &isoMsg, dump);
	TraceTxt(dump);

	result = checkMacReturn(&isoMsg, packBufTemp, LTAK_INDEX, packedSize);
	// if (result != SDK_OK)
	// 	return result;

	processField48(&isoMsg);

	result = checkResponseCode(&isoMsg, "parseLogonRki#3", 0);
	if (result == 0)
	{

		result = setWorkingKeysRKI(&isoMsg);
		TraceTxt("RESULT is [%d]", result);
		if (result == SDK_OK)
		{
			result = 0;
		}
		else
		{
			result = SDK_MASTER_KEY_ERR;
		}

	} // check Field39 is/isn't empty

	/* free ISO message */
	SIPA_ISO8583_MSG_Free(&isoMsg);

	return result;
}
/**************************************************************************************/
static int getConfigTransaction(char *privateData, unsigned char *packBuf)
{
	int result = 0;
	SIPA_ISO8583_HANDLER isoHandler;
	SIPA_ISO8583_MSG isoMsg;
	ISO_UINT16 packedSize;
	ISO_UINT8 packBufTemp[MAX_LEN_DATA];
	char _date[5], _time[7];
	char dump[MAX_LEN_DATA];
	unsigned int val;
	unsigned char nii[2];
	unsigned char asciiMac[8 + 1] = {0};

	memset(_time, 0, sizeof(_time));
	memset(_date, 0, sizeof(_date));
	getTransactionDateAndTime(_date, _time);
	setStanNumberPna();

	SIPA_ISO8583_DEFS_GetHandler(&isoHandler);
	/* initialise ISO message */
	SIPA_ISO8583_MSG_Init(NULL, 0, &isoMsg);
	//
	// Populate/Pack message
	//
	/* set ISO message fields */
	(void)SIPA_ISO8583_MSG_SetField_Str(0, (const ISO_UINT8 *)"0100", &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(3, (const ISO_UINT8 *)"930000", &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(11, (const ISO_UINT8 *)turnRow.StanNo, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(12, (const ISO_UINT8 *)_time, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(13, (const ISO_UINT8 *)_date, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(24, (const ISO_UINT8 *)setting.DestNii, &isoMsg);
#if defined REMOTE_KEY_INJECTION
	(void)SIPA_ISO8583_MSG_SetField_Str(32, (const ISO_UINT8 *)setting.AcquireIIN, &isoMsg); // IIN
#endif
	(void)SIPA_ISO8583_MSG_SetField_Str(41, (const ISO_UINT8 *)config.TerminalNo, &isoMsg); // "44253550"
	(void)SIPA_ISO8583_MSG_SetField_Str(48, (const ISO_UINT8 *)privateData, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(53, (const ISO_UINT8 *)SecRelControlInfo, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Bin(64, asciiMac, 8, &isoMsg);

	/* pack ISO message */
	(void)SIPA_ISO8583_MSG_Pack(&isoHandler, &isoMsg, packBufTemp, &packedSize);

	//	TraceExt(packBufTemp, packedSize, "17 => [%d] ", packedSize);

	/* Create MAC */
	memset(asciiMac, 0x00, sizeof(asciiMac));
	pedGetMacAscii(TAK_INDEX, 16, packBufTemp, packedSize - 8, (char *)asciiMac);

	/* pack ISO message Again */
	(void)SIPA_ISO8583_MSG_SetField_Bin(64, asciiMac, 8, &isoMsg);
	SIPA_ISO8583_MSG_Pack(&isoHandler, &isoMsg, packBufTemp, &packedSize);

	SIPA_ISO8583_MSG_Dump(&isoHandler, &isoMsg, dump);
	TraceTxt(dump);

	/* free ISO message */
	SIPA_ISO8583_MSG_Free(&isoMsg);

	memset(packBuf, 0x00, MAX_LEN_DATA);

	/* create heaer */
	val = F_STR_ATOI(setting.DestNii, 10);
	memset(nii, 0x00, sizeof(nii));
	memcpy(nii, (unsigned char *)&val, 2);
	packBuf[2] = 0x60;
	packBuf[3] = nii[1]; // 0x01;
	packBuf[4] = nii[0]; // 0x18;
	packBuf[5] = 0x00;
	packBuf[6] = 0x00;

	memcpy(packBuf + 7, packBufTemp, packedSize);
	packedSize += 5;

	packBuf[0] = packedSize / 256;
	packBuf[1] = packedSize % 256;

	result = packedSize + 2;
	return result;
}
static int parseConfigTransaction(unsigned char *packBuf)
{
	int result = 91;
	SIPA_ISO8583_HANDLER isoHandler;
	SIPA_ISO8583_MSG isoMsg;
	ISO_UINT16 packedSize;
	ISO_UINT8 packBufTemp[MAX_LEN_DATA];
	char dump[MAX_LEN_DATA];

	packedSize = packBuf[0] * 256 + packBuf[1]; // 485
	packedSize = packedSize - 5;				// without header
	memset(packBufTemp, 0x00, sizeof(packBufTemp));
	memcpy(packBufTemp, packBuf + 7, packedSize);

	/* get ISO-8583 handler */
	SIPA_ISO8583_DEFS_GetHandler(&isoHandler);

	/* initialise ISO message */
	SIPA_ISO8583_MSG_Init(NULL, 0, &isoMsg);

	/* unpack ISO message */
	(void)SIPA_ISO8583_MSG_Unpack(&isoHandler, packBufTemp, packedSize, &isoMsg);

	SIPA_ISO8583_MSG_Dump(&isoHandler, &isoMsg, dump);
	
	TraceTxt(dump);

	checkIinData(&isoMsg);

	processField48(&isoMsg);

	result = checkMacReturn(&isoMsg, packBufTemp, TAK_INDEX, packedSize);
	if (result != SDK_OK)
		return result;

	result = checkResponseCode(&isoMsg, "parseConfig", 0);
	if (result == 0)
	{

		memset(config.MerchantNo, 0x00, sizeof(config.MerchantNo));
		strcpy(config.MerchantNo, (char *)isoMsg.field[42].ptr);
		TraceTxt("************** MerchantNo : %s", config.MerchantNo);
		pubSaveConfig();

		// processField48(&isoMsg);

	} // check Field39 is/isn't empty

	/* free ISO message */
	SIPA_ISO8583_MSG_Free(&isoMsg);

	return result;
}
/**************************************************************************************/
static int getBalanceTransaction(unsigned char *packBuf)
{
	int result = 0;
	SIPA_ISO8583_HANDLER isoHandler;
	SIPA_ISO8583_MSG isoMsg;
	ISO_UINT16 packedSize;
	ISO_UINT8 packBufTemp[MAX_LEN_DATA];
	char dump[MAX_LEN_DATA];
	unsigned int val;
	unsigned char nii[2];
	unsigned char asciiMac[8 + 1] = {0};
	char pan[16 + 1] = {0};

	memset(pan, 0x00, sizeof(pan));
	memcpy(pan, currentTransaction.Track2, 16);
	setTransactionDateTime(currentTransaction.Date, currentTransaction.Time, currentTransaction.sqlTrx.DateTime, &currentTransaction.sqlTrx.RawTime);
	setStanNumberPna();
	sprintf(currentTransaction.sqlTrx.STAN, "%s", turnRow.StanNo);

	SIPA_ISO8583_DEFS_GetHandler(&isoHandler);
	/* initialise ISO message */
	SIPA_ISO8583_MSG_Init(NULL, 0, &isoMsg);
	//
	// Populate/Pack message
	//
	/* set ISO message fields */
	(void)SIPA_ISO8583_MSG_SetField_Str(0, (const ISO_UINT8 *)currentTransaction.MTI, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(2, (const ISO_UINT8 *)pan, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(3, (const ISO_UINT8 *)currentTransaction.sqlTrx.ProcessCode, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(11, (const ISO_UINT8 *)currentTransaction.sqlTrx.STAN, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(12, (const ISO_UINT8 *)currentTransaction.Time, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(13, (const ISO_UINT8 *)currentTransaction.Date + 4, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(22, (const ISO_UINT8 *)"021", &isoMsg); // POS : Magnetic Strip(02), PIN Entry Capability(1)
	(void)SIPA_ISO8583_MSG_SetField_Str(24, (const ISO_UINT8 *)setting.DestNii, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(25, (const ISO_UINT8 *)"14", &isoMsg);
#if defined REMOTE_KEY_INJECTION
	(void)SIPA_ISO8583_MSG_SetField_Str(32, (const ISO_UINT8 *)setting.AcquireIIN, &isoMsg); // IIN
#else
	if (strlen(setting.AcquireIIN) != 0)
		(void)SIPA_ISO8583_MSG_SetField_Str(32, (const ISO_UINT8 *)setting.AcquireIIN, &isoMsg);
	else
		(void)SIPA_ISO8583_MSG_SetField_Str(32, (const ISO_UINT8 *)"000000000", &isoMsg);
#endif

	(void)SIPA_ISO8583_MSG_SetField_Str(35, (const ISO_UINT8 *)currentTransaction.Track2, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(41, (const ISO_UINT8 *)config.TerminalNo, &isoMsg); // "44253550"
	(void)SIPA_ISO8583_MSG_SetField_Str(42, (const ISO_UINT8 *)config.MerchantNo, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(48, (const ISO_UINT8 *)currentTransaction.PrivateData, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Bin(52, (const ISO_UINT8 *)currentTransaction.PinBlock, 8, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(53, (const ISO_UINT8 *)SecRelControlInfo, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Bin(64, asciiMac, 8, &isoMsg);

	/* pack ISO message */
	result = SIPA_ISO8583_MSG_Pack(&isoHandler, &isoMsg, packBufTemp, &packedSize);
	TraceTxt("SIPA_ISO8583_MSG_Pack is [%d]", result);
	if (result != 0)
		return -1;

	/* Create MAC */
	memset(asciiMac, 0x00, sizeof(asciiMac));
	pedGetMacAscii(TAK_INDEX, 16, packBufTemp, packedSize - 8, (char *)asciiMac);

	/* pack ISO message Again */
	(void)SIPA_ISO8583_MSG_SetField_Bin(64, asciiMac, 8, &isoMsg);
	result = SIPA_ISO8583_MSG_Pack(&isoHandler, &isoMsg, packBufTemp, &packedSize);
	TraceTxt("SIPA_ISO8583_MSG_Pack is [%d]", result);
	if (result != 0)
		return -1;

	SIPA_ISO8583_MSG_Dump(&isoHandler, &isoMsg, dump);
	TraceTxt(dump);

	/* free ISO message */
	SIPA_ISO8583_MSG_Free(&isoMsg);

	memset(packBuf, 0x00, MAX_LEN_DATA);

	/* create heaer */
	val = F_STR_ATOI(setting.DestNii, 10);
	memset(nii, 0x00, sizeof(nii));
	memcpy(nii, (unsigned char *)&val, 2);
	packBuf[2] = 0x60;
	packBuf[3] = nii[1]; // 0x01;
	packBuf[4] = nii[0]; // 0x18;
	packBuf[5] = 0x00;
	packBuf[6] = 0x00;

	memcpy(packBuf + 7, packBufTemp, packedSize);
	packedSize += 5;

	packBuf[0] = packedSize / 256;
	packBuf[1] = packedSize % 256;

	result = packedSize + 2;
	return result;
}
static int parseBalanceTransaction(unsigned char *packBuf)
{
	int result = 91;
	SIPA_ISO8583_HANDLER isoHandler;
	SIPA_ISO8583_MSG isoMsg;
	ISO_UINT16 packedSize;
	ISO_UINT8 packBufTemp[MAX_LEN_DATA];
	char dump[MAX_LEN_DATA];

	packedSize = packBuf[0] * 256 + packBuf[1]; // 485
	packedSize = packedSize - 5;				// without header
	memset(packBufTemp, 0x00, sizeof(packBufTemp));
	memcpy(packBufTemp, packBuf + 7, packedSize);

	/* get ISO-8583 handler */
	SIPA_ISO8583_DEFS_GetHandler(&isoHandler);

	/* initialise ISO message */
	SIPA_ISO8583_MSG_Init(NULL, 0, &isoMsg);

	/* unpack ISO message */
	(void)SIPA_ISO8583_MSG_Unpack(&isoHandler, packBufTemp, packedSize, &isoMsg);

	SIPA_ISO8583_MSG_Dump(&isoHandler, &isoMsg, dump);
	TraceTxt(dump);

	processField48(&isoMsg);

	result = checkMacReturn(&isoMsg, packBufTemp, TAK_INDEX, packedSize);
	if (result != SDK_OK)
		return result;

	setRrn(&isoMsg);
	if (result != SDK_OK)
		return result;

	result = checkResponseCode(&isoMsg, "parseBalance", 1);
	if (result == 0)
	{
		result = setBalanceAvailableValue(&isoMsg);
		if (result != SDK_OK)
		{
			result = setBalanceValue(&isoMsg);
			if (result != SDK_OK)
				return result;
			else
				result = 0;
		}

	} // check Field39 is/isn't empty

	/* free ISO message */
	SIPA_ISO8583_MSG_Free(&isoMsg);

	return result;
}
/**************************************************************************************/
static int getPurchaseTransaction(unsigned char *packBuf)
{
	int result = 0;
	SIPA_ISO8583_HANDLER isoHandler;
	SIPA_ISO8583_MSG isoMsg;
	ISO_UINT16 packedSize;
	ISO_UINT8 packBufTemp[MAX_LEN_DATA];
	unsigned char asciiMac[8 + 1] = {0};
	char dump[MAX_LEN_DATA];
	unsigned int val;
	unsigned char nii[2];

	setTransactionDateTime(currentTransaction.Date, currentTransaction.Time, currentTransaction.sqlTrx.DateTime, &currentTransaction.sqlTrx.RawTime);
	setStanNumberPna();
	memset(currentTransaction.sqlTrx.STAN, 0x00, sizeof(currentTransaction.sqlTrx.STAN));
	sprintf(currentTransaction.sqlTrx.STAN, "%s", turnRow.StanNo);

	/* get ISO-8583 handler */
	SIPA_ISO8583_DEFS_GetHandler(&isoHandler);

	/* initialise ISO message */
	SIPA_ISO8583_MSG_Init(NULL, 0, &isoMsg);

	/* set ISO message fields */
	(void)SIPA_ISO8583_MSG_SetField_Str(0, (const ISO_UINT8 *)currentTransaction.MTI, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(2, (const ISO_UINT8 *)currentTransaction.sqlTrx.MaskedPan, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(3, (const ISO_UINT8 *)currentTransaction.sqlTrx.ProcessCode, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(4, (const ISO_UINT8 *)currentTransaction.sqlTrx.Amount, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(11, (const ISO_UINT8 *)currentTransaction.sqlTrx.STAN, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(12, (const ISO_UINT8 *)currentTransaction.Time, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(13, (const ISO_UINT8 *)currentTransaction.Date + 4, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(22, (const ISO_UINT8 *)"021", &isoMsg);			  // POS : Magnetic Strip(02), PIN Entry Capability(1)
	(void)SIPA_ISO8583_MSG_SetField_Str(24, (const ISO_UINT8 *)setting.DestNii, &isoMsg); // NII
	(void)SIPA_ISO8583_MSG_SetField_Str(25, (const ISO_UINT8 *)"14", &isoMsg);
#if defined REMOTE_KEY_INJECTION
	(void)SIPA_ISO8583_MSG_SetField_Str(32, (const ISO_UINT8 *)setting.AcquireIIN, &isoMsg); // IIN
#else
	if (strlen(setting.AcquireIIN) != 0)
		(void)SIPA_ISO8583_MSG_SetField_Str(32, (const ISO_UINT8 *)setting.AcquireIIN, &isoMsg);
	else
		(void)SIPA_ISO8583_MSG_SetField_Str(32, (const ISO_UINT8 *)"000000000", &isoMsg);

#endif

	(void)SIPA_ISO8583_MSG_SetField_Str(35, (const ISO_UINT8 *)currentTransaction.Track2, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(41, (const ISO_UINT8 *)config.TerminalNo, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(42, (const ISO_UINT8 *)config.MerchantNo, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(48, (const ISO_UINT8 *)currentTransaction.PrivateData, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(49, (const ISO_UINT8 *)"364", &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Bin(52, (const ISO_UINT8 *)currentTransaction.PinBlock, 8, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(53, (const ISO_UINT8 *)SecRelControlInfo, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Bin(64, asciiMac, 8, &isoMsg);

	/* pack ISO message */
	result = SIPA_ISO8583_MSG_Pack(&isoHandler, &isoMsg, packBufTemp, &packedSize);
	TraceTxt("SIPA_ISO8583_MSG_Pack is [%d]", result);
	if (result != 0)
		return -1;

	/* Create MAC */
	memset(asciiMac, 0x00, sizeof(asciiMac));
	pedGetMacAscii(TAK_INDEX, 16, packBufTemp, packedSize - 8, (char *)asciiMac);

	/* pack ISO message Again */
	(void)SIPA_ISO8583_MSG_SetField_Bin(64, asciiMac, 8, &isoMsg);
	result = SIPA_ISO8583_MSG_Pack(&isoHandler, &isoMsg, packBufTemp, &packedSize);
	TraceTxt("SIPA_ISO8583_MSG_Pack is [%d]", result);
	if (result != 0)
		return -1;

	/** dump */
	SIPA_ISO8583_MSG_Dump(&isoHandler, &isoMsg, dump);
	TraceTxt(dump);

	/* free ISO message */
	SIPA_ISO8583_MSG_Free(&isoMsg);

	memset(packBuf, 0x00, MAX_LEN_DATA);

	/* create heaer */
	val = F_STR_ATOI(setting.DestNii, 10);
	memset(nii, 0x00, sizeof(nii));
	memcpy(nii, (unsigned char *)&val, 2);
	packBuf[2] = 0x60;
	packBuf[3] = nii[1]; // 0x01;
	packBuf[4] = nii[0]; // 0x18;
	packBuf[5] = 0x00;
	packBuf[6] = 0x00;

	memcpy(packBuf + 7, packBufTemp, packedSize);
	packedSize += 5;

	packBuf[0] = packedSize / 256;
	packBuf[1] = packedSize % 256;

	result = packedSize + 2;
	return result;
}
static int parsePurchaseTransaction(unsigned char *packBuf)
{
	int result = 91;
	SIPA_ISO8583_HANDLER isoHandler;
	SIPA_ISO8583_MSG isoMsg;
	ISO_UINT16 packedSize;
	ISO_UINT8 packBufTemp[MAX_LEN_DATA];
	char dump[MAX_LEN_DATA];

	packedSize = packBuf[0] * 256 + packBuf[1]; // 485
	packedSize = packedSize - 5;				// without header
	memset(packBufTemp, 0x00, sizeof(packBufTemp));
	memcpy(packBufTemp, packBuf + 7, packedSize);

	/* get ISO-8583 handler */
	SIPA_ISO8583_DEFS_GetHandler(&isoHandler);

	/* initialise ISO message */
	SIPA_ISO8583_MSG_Init(NULL, 0, &isoMsg);

	/* unpack ISO message */
	(void)SIPA_ISO8583_MSG_Unpack(&isoHandler, packBufTemp, packedSize, &isoMsg);

	SIPA_ISO8583_MSG_Dump(&isoHandler, &isoMsg, dump);
	TraceTxt(dump);

	processField48(&isoMsg);

	result = checkMacReturn(&isoMsg, packBufTemp, TAK_INDEX, packedSize);
	if (result != SDK_OK)
		return result;

	setRrn(&isoMsg);
	if (result != SDK_OK)
		return result;

	result = checkResponseCode(&isoMsg, "parsePurchase", 1);
	if (result == 0)
	{
		// Nothing ToDo
	} // check Field39 is/isn't empty

	/* free ISO message */
	SIPA_ISO8583_MSG_Free(&isoMsg);

	return result;
}
/**************************************************************************************/
static int getApproveTransaction(unsigned char *packBuf)
{
	int result = 0;
	SIPA_ISO8583_HANDLER isoHandler;
	SIPA_ISO8583_MSG isoMsg;
	ISO_UINT16 packedSize;
	ISO_UINT8 packBufTemp[MAX_LEN_DATA];
	unsigned char asciiMac[8 + 1] = {0};
	char dump[MAX_LEN_DATA];
	unsigned int val;
	unsigned char nii[2];
	char _date[8 + 1], _time[6 + 1], _dateTime[14 + 1];
	long long _rawTime;

	setTransactionDateTime(_date, _time, _dateTime, &_rawTime);
	setStanNumberPna();


	/* get ISO-8583 handler */
	SIPA_ISO8583_DEFS_GetHandler(&isoHandler);

	/* initialise ISO message */
	SIPA_ISO8583_MSG_Init(NULL, 0, &isoMsg);

	/* set ISO message fields */
	(void)SIPA_ISO8583_MSG_SetField_Str(0, (const ISO_UINT8 *)"0220", &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(3, (const ISO_UINT8 *)currentTransaction.sqlTrx.ProcessCode, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(4, (const ISO_UINT8 *)currentTransaction.sqlTrx.Amount, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(11, (const ISO_UINT8 *)turnRow.StanNo, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(12, (const ISO_UINT8 *)_time, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(13, (const ISO_UINT8 *)_date + 4, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(24, (const ISO_UINT8 *)setting.DestNii, &isoMsg);
#if defined REMOTE_KEY_INJECTION
	(void)SIPA_ISO8583_MSG_SetField_Str(32, (const ISO_UINT8 *)setting.AcquireIIN, &isoMsg); // IIN
#else
	if (strlen(setting.AcquireIIN) != 0)
		(void)SIPA_ISO8583_MSG_SetField_Str(32, (const ISO_UINT8 *)setting.AcquireIIN, &isoMsg);
	else
		(void)SIPA_ISO8583_MSG_SetField_Str(32, (const ISO_UINT8 *)"000000000", &isoMsg);
#endif

	(void)SIPA_ISO8583_MSG_SetField_Str(37, (const ISO_UINT8 *)currentTransaction.sqlTrx.RRN, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(41, (const ISO_UINT8 *)config.TerminalNo, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(42, (const ISO_UINT8 *)config.MerchantNo, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(49, (const ISO_UINT8 *)"364", &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(53, (const ISO_UINT8 *)"0800030202031500", &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Bin(64, asciiMac, 8, &isoMsg);

	/* pack ISO message */
	result = SIPA_ISO8583_MSG_Pack(&isoHandler, &isoMsg, packBufTemp, &packedSize);
	TraceTxt("SIPA_ISO8583_MSG_Pack is [%d]", result);
	if (result != 0)
		return -1;

	/* Create MAC */
	memset(asciiMac, 0x00, sizeof(asciiMac));
	pedGetMacAscii(TAK_INDEX, 16, packBufTemp, packedSize - 8, (char *)asciiMac);

	/* pack ISO message Again */
	(void)SIPA_ISO8583_MSG_SetField_Bin(64, asciiMac, 8, &isoMsg);
	result = SIPA_ISO8583_MSG_Pack(&isoHandler, &isoMsg, packBufTemp, &packedSize);
	TraceTxt("SIPA_ISO8583_MSG_Pack is [%d]", result);
	if (result != 0)
		return -1;

	/** dump */
	SIPA_ISO8583_MSG_Dump(&isoHandler, &isoMsg, dump);
	TraceTxt(dump);

	/* free ISO message */
	SIPA_ISO8583_MSG_Free(&isoMsg);

	memset(packBuf, 0x00, MAX_LEN_DATA);

	/* create heaer */
	val = F_STR_ATOI(setting.DestNii, 10);
	memset(nii, 0x00, sizeof(nii));
	memcpy(nii, (unsigned char *)&val, 2);
	packBuf[2] = 0x60;
	packBuf[3] = nii[1]; // 0x01;
	packBuf[4] = nii[0]; // 0x18;
	packBuf[5] = 0x00;
	packBuf[6] = 0x00;

	memcpy(packBuf + 7, packBufTemp, packedSize);
	packedSize += 5;

	packBuf[0] = packedSize / 256;
	packBuf[1] = packedSize % 256;

	result = packedSize + 2;
	return result;
}
static int parseApproveTransaction(unsigned char *packBuf)
{
	int result = 91;
	SIPA_ISO8583_HANDLER isoHandler;
	SIPA_ISO8583_MSG isoMsg;
	ISO_UINT16 packedSize;
	ISO_UINT8 packBufTemp[MAX_LEN_DATA];
	char dump[MAX_LEN_DATA];

	packedSize = packBuf[0] * 256 + packBuf[1]; // 485
	packedSize = packedSize - 5;				// without header
	memset(packBufTemp, 0x00, sizeof(packBufTemp));
	memcpy(packBufTemp, packBuf + 7, packedSize);

	/* get ISO-8583 handler */
	SIPA_ISO8583_DEFS_GetHandler(&isoHandler);

	/* initialise ISO message */
	SIPA_ISO8583_MSG_Init(NULL, 0, &isoMsg);

	/* unpack ISO message */
	(void)SIPA_ISO8583_MSG_Unpack(&isoHandler, packBufTemp, packedSize, &isoMsg);

	SIPA_ISO8583_MSG_Dump(&isoHandler, &isoMsg, dump);
	TraceTxt(dump);

	result = checkMacReturn(&isoMsg, packBufTemp, TAK_INDEX, packedSize);
	if (result != SDK_OK)
		return result;

	result = checkResponseCode(&isoMsg, "parseApprove", 0);
	if (result == 0)
	{
		// Nothing ToDo
	} // check Field39 is/isn't empty

	/* free ISO message */
	SIPA_ISO8583_MSG_Free(&isoMsg);

	return result;
}
/**************************************************************************************/
static int getReverseTransaction(unsigned char *packBuf)
{
	int result = 0;
	SIPA_ISO8583_HANDLER isoHandler;
	SIPA_ISO8583_MSG isoMsg;
	ISO_UINT16 packedSize;
	ISO_UINT8 packBufTemp[MAX_LEN_DATA];
	unsigned char asciiMac[8 + 1] = {0};
	char dump[MAX_LEN_DATA];
	unsigned int val;
	unsigned char nii[2];
	char bit90[42 + 1] = {0};
	char issuerInn[6 + 1] = {0};
	char _date[8 + 1], _time[6 + 1], _dateTime[14 + 1];
	long long _rawTime;

	setTransactionDateTime(_date, _time, _dateTime, &_rawTime);
	setStanNumberPna();
    
	
	memset(issuerInn, 0x00, sizeof(issuerInn));
	TraceTxt("companyName bit90: %s", currentTransaction.sqlTrx.companyName);
	if(strlen(currentTransaction.sqlTrx.MaskedPan) != 0)
		memcpy(issuerInn, currentTransaction.sqlTrx.MaskedPan, 6);
	else
		memcpy(issuerInn, currentTransaction.sqlTrx.companyName, 6);

	memset(bit90, 0x00, sizeof(bit90));
	strcpy(bit90, "0200");								   // 0~4
	strcat(bit90, currentTransaction.sqlTrx.STAN);		   // 4~10
	strcat(bit90, currentTransaction.sqlTrx.DateTime + 4); // 10~20

#if defined REMOTE_KEY_INJECTION
	strcat(bit90, setting.AcquireIIN); // AcquireIIN  20~31
#else
	if (strlen(setting.AcquireIIN) != 0)
	{
		char paddedIIN[12];
		snprintf(paddedIIN, sizeof(paddedIIN), "%011s", setting.AcquireIIN);
		strcat(bit90, paddedIIN);
	}
	else
		strcat(bit90, "00000000000");
#endif

	strcat(bit90, "00000");
	strcat(bit90, issuerInn); // 31~42

	/* get ISO-8583 handler */
	SIPA_ISO8583_DEFS_GetHandler(&isoHandler);

	/* initialise ISO message */
	SIPA_ISO8583_MSG_Init(NULL, 0, &isoMsg);

	/* set ISO message fields */
	(void)SIPA_ISO8583_MSG_SetField_Str(0, (const ISO_UINT8 *)"0420", &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(3, (const ISO_UINT8 *)currentTransaction.sqlTrx.ProcessCode, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(4, (const ISO_UINT8 *)currentTransaction.sqlTrx.Amount, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(11, (const ISO_UINT8 *)turnRow.StanNo, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(12, (const ISO_UINT8 *)_time, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(13, (const ISO_UINT8 *)_date + 4, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(24, (const ISO_UINT8 *)setting.DestNii, &isoMsg);
#if defined REMOTE_KEY_INJECTION
	(void)SIPA_ISO8583_MSG_SetField_Str(32, (const ISO_UINT8 *)setting.AcquireIIN, &isoMsg); // IIN
#else
	if (strlen(setting.AcquireIIN) != 0)
		(void)SIPA_ISO8583_MSG_SetField_Str(32, (const ISO_UINT8 *)setting.AcquireIIN, &isoMsg);
	else
		(void)SIPA_ISO8583_MSG_SetField_Str(32, (const ISO_UINT8 *)"000000000", &isoMsg);
#endif
	(void)SIPA_ISO8583_MSG_SetField_Str(41, (const ISO_UINT8 *)config.TerminalNo, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(42, (const ISO_UINT8 *)config.MerchantNo, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(49, (const ISO_UINT8 *)"364", &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(53, (const ISO_UINT8 *)"0800050202031500", &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(90, (const ISO_UINT8 *)bit90, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Bin(128, asciiMac, 8, &isoMsg);

	/* pack ISO message */
	result = SIPA_ISO8583_MSG_Pack(&isoHandler, &isoMsg, packBufTemp, &packedSize);
	TraceTxt("SIPA_ISO8583_MSG_Pack is [%d]", result);
	if (result != 0)
		return -1;

	/* Create MAC */
	memset(asciiMac, 0x00, sizeof(asciiMac));
	pedGetMacAscii(TAK_INDEX, 16, packBufTemp, packedSize - 8, (char *)asciiMac);

	/* pack ISO message Again */
	(void)SIPA_ISO8583_MSG_SetField_Bin(128, asciiMac, 8, &isoMsg);
	result = SIPA_ISO8583_MSG_Pack(&isoHandler, &isoMsg, packBufTemp, &packedSize);
	TraceTxt("SIPA_ISO8583_MSG_Pack is [%d]", result);
	if (result != 0)
		return -1;

	/** dump */
	SIPA_ISO8583_MSG_Dump(&isoHandler, &isoMsg, dump);
	TraceTxt(dump);

	/* free ISO message */
	SIPA_ISO8583_MSG_Free(&isoMsg);

	memset(packBuf, 0x00, MAX_LEN_DATA);

	/* create heaer */
	val = F_STR_ATOI(setting.DestNii, 10);
	memset(nii, 0x00, sizeof(nii));
	memcpy(nii, (unsigned char *)&val, 2);
	packBuf[2] = 0x60;
	packBuf[3] = nii[1]; // 0x01;
	packBuf[4] = nii[0]; // 0x18;
	packBuf[5] = 0x00;
	packBuf[6] = 0x00;

	memcpy(packBuf + 7, packBufTemp, packedSize);
	packedSize += 5;

	packBuf[0] = packedSize / 256;
	packBuf[1] = packedSize % 256;

	result = packedSize + 2;
	return result;
}
static int parseReverseTransaction(unsigned char *packBuf)
{
	int result = 91;
	SIPA_ISO8583_HANDLER isoHandler;
	SIPA_ISO8583_MSG isoMsg;
	ISO_UINT16 packedSize;
	ISO_UINT8 packBufTemp[MAX_LEN_DATA];
	char dump[MAX_LEN_DATA];

	packedSize = packBuf[0] * 256 + packBuf[1]; // 485
	packedSize = packedSize - 5;				// without header
	memset(packBufTemp, 0x00, sizeof(packBufTemp));
	memcpy(packBufTemp, packBuf + 7, packedSize);

	/* get ISO-8583 handler */
	SIPA_ISO8583_DEFS_GetHandler(&isoHandler);

	/* initialise ISO message */
	SIPA_ISO8583_MSG_Init(NULL, 0, &isoMsg);

	/* unpack ISO message */
	(void)SIPA_ISO8583_MSG_Unpack(&isoHandler, packBufTemp, packedSize, &isoMsg);

	SIPA_ISO8583_MSG_Dump(&isoHandler, &isoMsg, dump);
	TraceTxt(dump);

	result = checkMacReturn(&isoMsg, packBufTemp, TAK_INDEX, packedSize);
	if (result != SDK_OK)
		return result;

	result = checkResponseCode(&isoMsg, "parseReverse", 0);
	if (result == 0)
	{
		// Nothing ToDo
	} // check Field39 is/isn't empty

	/* free ISO message */
	SIPA_ISO8583_MSG_Free(&isoMsg);

	return result;
}
/**************************************************************************************/
static int getBillPaymentTransaction(unsigned char *packBuf)
{
	int result = 0;
	SIPA_ISO8583_HANDLER isoHandler;
	SIPA_ISO8583_MSG isoMsg;
	ISO_UINT16 packedSize;
	ISO_UINT8 packBufTemp[MAX_LEN_DATA];
	unsigned char asciiMac[8 + 1] = {0};
	char dump[MAX_LEN_DATA];
	unsigned int val;
	unsigned char nii[2];

	setTransactionDateTime(currentTransaction.Date, currentTransaction.Time, currentTransaction.sqlTrx.DateTime, &currentTransaction.sqlTrx.RawTime);
	setStanNumberPna();
	memset(currentTransaction.sqlTrx.STAN, 0x00, sizeof(currentTransaction.sqlTrx.STAN));
	sprintf(currentTransaction.sqlTrx.STAN, "%s", turnRow.StanNo);

	/* get ISO-8583 handler */
	SIPA_ISO8583_DEFS_GetHandler(&isoHandler);

	/* initialise ISO message */
	SIPA_ISO8583_MSG_Init(NULL, 0, &isoMsg);

	/* set ISO message fields */
	(void)SIPA_ISO8583_MSG_SetField_Str(0, (const ISO_UINT8 *)currentTransaction.MTI, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(2, (const ISO_UINT8 *)currentTransaction.sqlTrx.MaskedPan, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(3, (const ISO_UINT8 *)currentTransaction.sqlTrx.ProcessCode, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(4, (const ISO_UINT8 *)currentTransaction.sqlTrx.Amount, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(11, (const ISO_UINT8 *)currentTransaction.sqlTrx.STAN, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(12, (const ISO_UINT8 *)currentTransaction.Time, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(13, (const ISO_UINT8 *)currentTransaction.Date + 4, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(22, (const ISO_UINT8 *)"021", &isoMsg);			  // POS : Magnetic Strip(02), PIN Entry Capability(1)
	(void)SIPA_ISO8583_MSG_SetField_Str(24, (const ISO_UINT8 *)setting.DestNii, &isoMsg); // NII
	(void)SIPA_ISO8583_MSG_SetField_Str(25, (const ISO_UINT8 *)"14", &isoMsg);
#if defined REMOTE_KEY_INJECTION
	(void)SIPA_ISO8583_MSG_SetField_Str(32, (const ISO_UINT8 *)setting.AcquireIIN, &isoMsg); // IIN
#else
	if (strlen(setting.AcquireIIN) != 0)
		(void)SIPA_ISO8583_MSG_SetField_Str(32, (const ISO_UINT8 *)setting.AcquireIIN, &isoMsg);
	else
		(void)SIPA_ISO8583_MSG_SetField_Str(32, (const ISO_UINT8 *)"000000000", &isoMsg);
#endif

	(void)SIPA_ISO8583_MSG_SetField_Str(35, (const ISO_UINT8 *)currentTransaction.Track2, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(41, (const ISO_UINT8 *)config.TerminalNo, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(42, (const ISO_UINT8 *)config.MerchantNo, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(48, (const ISO_UINT8 *)currentTransaction.PrivateData, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(49, (const ISO_UINT8 *)"364", &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Bin(52, (const ISO_UINT8 *)currentTransaction.PinBlock, 8, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(53, (const ISO_UINT8 *)"0800030202031500", &isoMsg);

	(void)SIPA_ISO8583_MSG_SetField_Bin(64, asciiMac, 8, &isoMsg);

	/* pack ISO message */
	result = SIPA_ISO8583_MSG_Pack(&isoHandler, &isoMsg, packBufTemp, &packedSize);
	TraceTxt("SIPA_ISO8583_MSG_Pack is [%d]", result);
	if (result != 0)
		return -1;

	/* Create MAC */
	memset(asciiMac, 0x00, sizeof(asciiMac));
	pedGetMacAscii(TAK_INDEX, 16, packBufTemp, packedSize - 8, (char *)asciiMac);

	/* pack ISO message Again */
	(void)SIPA_ISO8583_MSG_SetField_Bin(64, asciiMac, 8, &isoMsg);
	result = SIPA_ISO8583_MSG_Pack(&isoHandler, &isoMsg, packBufTemp, &packedSize);
	TraceTxt("SIPA_ISO8583_MSG_Pack is [%d]", result);
	if (result != 0)
		return -1;

	/** dump */
	SIPA_ISO8583_MSG_Dump(&isoHandler, &isoMsg, dump);
	TraceTxt(dump);

	/* free ISO message */
	SIPA_ISO8583_MSG_Free(&isoMsg);

	memset(packBuf, 0x00, MAX_LEN_DATA);

	/* create heaer */
	val = F_STR_ATOI(setting.DestNii, 10);
	memset(nii, 0x00, sizeof(nii));
	memcpy(nii, (unsigned char *)&val, 2);
	packBuf[2] = 0x60;
	packBuf[3] = nii[1]; // 0x01;
	packBuf[4] = nii[0]; // 0x18;
	packBuf[5] = 0x00;
	packBuf[6] = 0x00;

	memcpy(packBuf + 7, packBufTemp, packedSize);
	packedSize += 5;

	packBuf[0] = packedSize / 256;
	packBuf[1] = packedSize % 256;

	result = packedSize + 2;
	return result;
}
static int parseBillPaymentTransaction(unsigned char *packBuf)
{
	int result = 91;
	SIPA_ISO8583_HANDLER isoHandler;
	SIPA_ISO8583_MSG isoMsg;
	ISO_UINT16 packedSize;
	ISO_UINT8 packBufTemp[MAX_LEN_DATA];
	char dump[MAX_LEN_DATA];

	packedSize = packBuf[0] * 256 + packBuf[1]; // 485
	packedSize = packedSize - 5;				// without header
	memset(packBufTemp, 0x00, sizeof(packBufTemp));
	memcpy(packBufTemp, packBuf + 7, packedSize);

	/* get ISO-8583 handler */
	SIPA_ISO8583_DEFS_GetHandler(&isoHandler);

	/* initialise ISO message */
	SIPA_ISO8583_MSG_Init(NULL, 0, &isoMsg);

	/* unpack ISO message */
	(void)SIPA_ISO8583_MSG_Unpack(&isoHandler, packBufTemp, packedSize, &isoMsg);

	SIPA_ISO8583_MSG_Dump(&isoHandler, &isoMsg, dump);
	TraceTxt(dump);

	processField48(&isoMsg);

	result = checkMacReturn(&isoMsg, packBufTemp, TAK_INDEX, packedSize);
	if (result != SDK_OK)
		return result;

	setRrn(&isoMsg);
	if (result != SDK_OK)
		return result;

	result = checkResponseCode(&isoMsg, "parseBillPayment", 1);
	if (result == 0)
	{
		// Nothing ToDo
	} // check Field39 is/isn't empty

	/* free ISO message */
	SIPA_ISO8583_MSG_Free(&isoMsg);

	return result;
}
/**************************************************************************************/
static int getVoucherTransaction(unsigned char *packBuf)
{
	int result = 0;
	SIPA_ISO8583_HANDLER isoHandler;
	SIPA_ISO8583_MSG isoMsg;
	ISO_UINT16 packedSize;
	ISO_UINT8 packBufTemp[MAX_LEN_DATA];
	unsigned char asciiMac[8 + 1] = {0};
	char dump[MAX_LEN_DATA];
	unsigned int val;
	unsigned char nii[2];

	setTransactionDateTime(currentTransaction.Date, currentTransaction.Time, currentTransaction.sqlTrx.DateTime, &currentTransaction.sqlTrx.RawTime);
	setStanNumberPna();
	memset(currentTransaction.sqlTrx.STAN, 0x00, sizeof(currentTransaction.sqlTrx.STAN));
	sprintf(currentTransaction.sqlTrx.STAN, "%s", turnRow.StanNo);

	/* get ISO-8583 handler */
	SIPA_ISO8583_DEFS_GetHandler(&isoHandler);

	/* initialise ISO message */
	SIPA_ISO8583_MSG_Init(NULL, 0, &isoMsg);

	/* set ISO message fields */
	(void)SIPA_ISO8583_MSG_SetField_Str(0, (const ISO_UINT8 *)currentTransaction.MTI, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(2, (const ISO_UINT8 *)currentTransaction.sqlTrx.MaskedPan, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(3, (const ISO_UINT8 *)currentTransaction.sqlTrx.ProcessCode, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(4, (const ISO_UINT8 *)currentTransaction.sqlTrx.Amount, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(11, (const ISO_UINT8 *)currentTransaction.sqlTrx.STAN, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(12, (const ISO_UINT8 *)currentTransaction.Time, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(13, (const ISO_UINT8 *)currentTransaction.Date + 4, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(22, (const ISO_UINT8 *)"021", &isoMsg);			  // POS : Magnetic Strip(02), PIN Entry Capability(1)
	(void)SIPA_ISO8583_MSG_SetField_Str(24, (const ISO_UINT8 *)setting.DestNii, &isoMsg); // NII
	(void)SIPA_ISO8583_MSG_SetField_Str(25, (const ISO_UINT8 *)"14", &isoMsg);
#if defined REMOTE_KEY_INJECTION
	(void)SIPA_ISO8583_MSG_SetField_Str(32, (const ISO_UINT8 *)setting.AcquireIIN, &isoMsg); // IIN
#else
	if (strlen(setting.AcquireIIN) != 0)
		(void)SIPA_ISO8583_MSG_SetField_Str(32, (const ISO_UINT8 *)setting.AcquireIIN, &isoMsg);
	else
		(void)SIPA_ISO8583_MSG_SetField_Str(32, (const ISO_UINT8 *)"000000000", &isoMsg);
#endif
	(void)SIPA_ISO8583_MSG_SetField_Str(35, (const ISO_UINT8 *)currentTransaction.Track2, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(41, (const ISO_UINT8 *)config.TerminalNo, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(42, (const ISO_UINT8 *)config.MerchantNo, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(48, (const ISO_UINT8 *)currentTransaction.PrivateData, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(49, (const ISO_UINT8 *)"364", &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Bin(52, (const ISO_UINT8 *)currentTransaction.PinBlock, 8, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(53, (const ISO_UINT8 *)"0800030202031500", &isoMsg);

	(void)SIPA_ISO8583_MSG_SetField_Bin(64, asciiMac, 8, &isoMsg);

	/* pack ISO message */
	result = SIPA_ISO8583_MSG_Pack(&isoHandler, &isoMsg, packBufTemp, &packedSize);
	TraceTxt("SIPA_ISO8583_MSG_Pack is [%d]", result);
	if (result != 0)
		return -1;

	/* Create MAC */
	memset(asciiMac, 0x00, sizeof(asciiMac));
	pedGetMacAscii(TAK_INDEX, 16, packBufTemp, packedSize - 8, (char *)asciiMac);

	/* pack ISO message Again */
	(void)SIPA_ISO8583_MSG_SetField_Bin(64, asciiMac, 8, &isoMsg);
	result = SIPA_ISO8583_MSG_Pack(&isoHandler, &isoMsg, packBufTemp, &packedSize);
	TraceTxt("SIPA_ISO8583_MSG_Pack is [%d]", result);
	if (result != 0)
		return -1;

	/** dump */
	SIPA_ISO8583_MSG_Dump(&isoHandler, &isoMsg, dump);
	TraceTxt(dump);

	/* free ISO message */
	SIPA_ISO8583_MSG_Free(&isoMsg);

	memset(packBuf, 0x00, MAX_LEN_DATA);

	/* create heaer */
	val = F_STR_ATOI(setting.DestNii, 10);
	memset(nii, 0x00, sizeof(nii));
	memcpy(nii, (unsigned char *)&val, 2);
	packBuf[2] = 0x60;
	packBuf[3] = nii[1]; // 0x01;
	packBuf[4] = nii[0]; // 0x18;
	packBuf[5] = 0x00;
	packBuf[6] = 0x00;

	memcpy(packBuf + 7, packBufTemp, packedSize);
	packedSize += 5;

	packBuf[0] = packedSize / 256;
	packBuf[1] = packedSize % 256;

	result = packedSize + 2;
	return result;
}
static int parseVoucherTransaction(unsigned char *packBuf)
{
	int result = 91;
	SIPA_ISO8583_HANDLER isoHandler;
	SIPA_ISO8583_MSG isoMsg;
	ISO_UINT16 packedSize;
	ISO_UINT8 packBufTemp[MAX_LEN_DATA];
	char dump[MAX_LEN_DATA];

	packedSize = packBuf[0] * 256 + packBuf[1]; // 485
	packedSize = packedSize - 5;				// without header
	memset(packBufTemp, 0x00, sizeof(packBufTemp));
	memcpy(packBufTemp, packBuf + 7, packedSize);

	/* get ISO-8583 handler */
	SIPA_ISO8583_DEFS_GetHandler(&isoHandler);

	/* initialise ISO message */
	SIPA_ISO8583_MSG_Init(NULL, 0, &isoMsg);

	/* unpack ISO message */
	(void)SIPA_ISO8583_MSG_Unpack(&isoHandler, packBufTemp, packedSize, &isoMsg);

	SIPA_ISO8583_MSG_Dump(&isoHandler, &isoMsg, dump);
	TraceTxt(dump);

	processField48(&isoMsg);

	result = checkMacReturn(&isoMsg, packBufTemp, TAK_INDEX, packedSize);
	if (result != SDK_OK)
		return result;

	setRrn(&isoMsg);
	if (result != SDK_OK)
		return result;

	result = checkResponseCode(&isoMsg, "parseVoucher", 1);
	if (result == 0)
	{
		//		processField48(&isoMsg);

	} // check Field39 is/isn't empty

	/* free ISO message */
	SIPA_ISO8583_MSG_Free(&isoMsg);

	return result;
}
/**************************************************************************************/
static int getTopupTransaction(unsigned char *packBuf)
{
	int result = 0;
	SIPA_ISO8583_HANDLER isoHandler;
	SIPA_ISO8583_MSG isoMsg;
	ISO_UINT16 packedSize;
	ISO_UINT8 packBufTemp[MAX_LEN_DATA];
	unsigned char asciiMac[8 + 1] = {0};
	char dump[MAX_LEN_DATA];
	unsigned int val;
	unsigned char nii[2];

	setTransactionDateTime(currentTransaction.Date, currentTransaction.Time, currentTransaction.sqlTrx.DateTime, &currentTransaction.sqlTrx.RawTime);
	setStanNumberPna();
	memset(currentTransaction.sqlTrx.STAN, 0x00, sizeof(currentTransaction.sqlTrx.STAN));
	sprintf(currentTransaction.sqlTrx.STAN, "%s", turnRow.StanNo);

	/* get ISO-8583 handler */
	SIPA_ISO8583_DEFS_GetHandler(&isoHandler);

	/* initialise ISO message */
	SIPA_ISO8583_MSG_Init(NULL, 0, &isoMsg);

	/* set ISO message fields */
	(void)SIPA_ISO8583_MSG_SetField_Str(0, (const ISO_UINT8 *)currentTransaction.MTI, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(2, (const ISO_UINT8 *)currentTransaction.sqlTrx.MaskedPan, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(3, (const ISO_UINT8 *)currentTransaction.sqlTrx.ProcessCode, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(4, (const ISO_UINT8 *)currentTransaction.sqlTrx.Amount, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(11, (const ISO_UINT8 *)currentTransaction.sqlTrx.STAN, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(12, (const ISO_UINT8 *)currentTransaction.Time, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(13, (const ISO_UINT8 *)currentTransaction.Date + 4, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(22, (const ISO_UINT8 *)"021", &isoMsg);			  // POS : Magnetic Strip(02), PIN Entry Capability(1)
	(void)SIPA_ISO8583_MSG_SetField_Str(24, (const ISO_UINT8 *)setting.DestNii, &isoMsg); // NII
	(void)SIPA_ISO8583_MSG_SetField_Str(25, (const ISO_UINT8 *)"14", &isoMsg);
#if defined REMOTE_KEY_INJECTION
	(void)SIPA_ISO8583_MSG_SetField_Str(32, (const ISO_UINT8 *)setting.AcquireIIN, &isoMsg); // IIN
#else
	if (strlen(setting.AcquireIIN) != 0)
		(void)SIPA_ISO8583_MSG_SetField_Str(32, (const ISO_UINT8 *)setting.AcquireIIN, &isoMsg);
	else
		(void)SIPA_ISO8583_MSG_SetField_Str(32, (const ISO_UINT8 *)"000000000", &isoMsg);
#endif
	(void)SIPA_ISO8583_MSG_SetField_Str(35, (const ISO_UINT8 *)currentTransaction.Track2, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(41, (const ISO_UINT8 *)config.TerminalNo, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(42, (const ISO_UINT8 *)config.MerchantNo, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(48, (const ISO_UINT8 *)currentTransaction.PrivateData, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(49, (const ISO_UINT8 *)"364", &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Bin(52, (const ISO_UINT8 *)currentTransaction.PinBlock, 8, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(53, (const ISO_UINT8 *)"0800030202031500", &isoMsg);

	(void)SIPA_ISO8583_MSG_SetField_Bin(64, asciiMac, 8, &isoMsg);

	/* pack ISO message */
	result = SIPA_ISO8583_MSG_Pack(&isoHandler, &isoMsg, packBufTemp, &packedSize);
	TraceTxt("SIPA_ISO8583_MSG_Pack is [%d]", result);
	if (result != 0)
		return -1;

	/* Create MAC */
	memset(asciiMac, 0x00, sizeof(asciiMac));
	pedGetMacAscii(TAK_INDEX, 16, packBufTemp, packedSize - 8, (char *)asciiMac);

	/* pack ISO message Again */
	(void)SIPA_ISO8583_MSG_SetField_Bin(64, asciiMac, 8, &isoMsg);
	result = SIPA_ISO8583_MSG_Pack(&isoHandler, &isoMsg, packBufTemp, &packedSize);
	TraceTxt("SIPA_ISO8583_MSG_Pack is [%d]", result);
	if (result != 0)
		return -1;

	/** dump */
	SIPA_ISO8583_MSG_Dump(&isoHandler, &isoMsg, dump);
	TraceTxt(dump);

	/* free ISO message */
	SIPA_ISO8583_MSG_Free(&isoMsg);

	memset(packBuf, 0x00, MAX_LEN_DATA);

	/* create heaer */
	val = F_STR_ATOI(setting.DestNii, 10);
	memset(nii, 0x00, sizeof(nii));
	memcpy(nii, (unsigned char *)&val, 2);
	packBuf[2] = 0x60;
	packBuf[3] = nii[1]; // 0x01;
	packBuf[4] = nii[0]; // 0x18;
	packBuf[5] = 0x00;
	packBuf[6] = 0x00;

	memcpy(packBuf + 7, packBufTemp, packedSize);
	packedSize += 5;

	packBuf[0] = packedSize / 256;
	packBuf[1] = packedSize % 256;

	result = packedSize + 2;
	return result;
}
static int parseTopupTransaction(unsigned char *packBuf)
{
	int result = 91;
	SIPA_ISO8583_HANDLER isoHandler;
	SIPA_ISO8583_MSG isoMsg;
	ISO_UINT16 packedSize;
	ISO_UINT8 packBufTemp[MAX_LEN_DATA];
	char dump[MAX_LEN_DATA];

	packedSize = packBuf[0] * 256 + packBuf[1]; // 485
	packedSize = packedSize - 5;				// without header
	memset(packBufTemp, 0x00, sizeof(packBufTemp));
	memcpy(packBufTemp, packBuf + 7, packedSize);

	/* get ISO-8583 handler */
	SIPA_ISO8583_DEFS_GetHandler(&isoHandler);

	/* initialise ISO message */
	SIPA_ISO8583_MSG_Init(NULL, 0, &isoMsg);

	/* unpack ISO message */
	(void)SIPA_ISO8583_MSG_Unpack(&isoHandler, packBufTemp, packedSize, &isoMsg);

	SIPA_ISO8583_MSG_Dump(&isoHandler, &isoMsg, dump);
	TraceTxt(dump);

	processField48(&isoMsg);

	result = checkMacReturn(&isoMsg, packBufTemp, TAK_INDEX, packedSize);
	if (result != SDK_OK)
		return result;

	setRrn(&isoMsg);
	if (result != SDK_OK)
		return result;

	result = checkResponseCode(&isoMsg, "parseTopup", 1);
	if (result == 0)
	{
		// Nothing ToDo

	} // check Field39 is/isn't empty

	/* free ISO message */
	SIPA_ISO8583_MSG_Free(&isoMsg);

	return result;
}
/**************************************************************************************/
static int getKahrobaPurchaseTransaction(unsigned char *packBuf)
{

	int result = 0;
	SIPA_ISO8583_HANDLER isoHandler;
	SIPA_ISO8583_MSG isoMsg;
	ISO_UINT16 packedSize;
	ISO_UINT8 packBufTemp[MAX_LEN_DATA];
	unsigned char asciiMac[8 + 1] = {0};
	char dump[MAX_LEN_DATA];
	unsigned int val;
	unsigned char nii[2];
	char posEntryMode[4] = "021"; // مقدار پیش‌فرض
	char pan[24] = {0};
	int panLength = strlen(currentTransaction.kahroba.pan);

	char filed25[2];
	char filed32[11];

	memset(filed25, 0x00, 2);
	memset(filed32, 0x00, 10);

	memset(pan, 0x00, sizeof(pan));

	// if(panLength % 2 != 0)
	// {
	// 	pubPadRight(currentTransaction.kahroba.pan, panLength , panLength + 1 , pan, '0');
	// 	TraceTxt("in if condition: %s", pan);
	// }
	// else
	// {
	strcpy(pan, currentTransaction.kahroba.pan);

	// }

	setTransactionDateTime(currentTransaction.Date, currentTransaction.Time, currentTransaction.sqlTrx.DateTime, &currentTransaction.sqlTrx.RawTime);

	setStanNumberPna();
	memset(currentTransaction.sqlTrx.STAN, 0x00, sizeof(currentTransaction.sqlTrx.STAN));
	sprintf(currentTransaction.sqlTrx.STAN, "%s", turnRow.StanNo);

	SIPA_ISO8583_DEFS_GetHandler(&isoHandler);

	SIPA_ISO8583_MSG_Init(NULL, 0, &isoMsg);

	TraceExt(currentTransaction.kahroba.emvData, currentTransaction.kahroba.emvDataLength, "EMV Data(%d)", currentTransaction.kahroba.emvDataLength);

	(void)SIPA_ISO8583_MSG_SetField_Str(0, (const ISO_UINT8 *)currentTransaction.MTI, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(2, (const ISO_UINT8 *)pan, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(3, (const ISO_UINT8 *)currentTransaction.sqlTrx.ProcessCode, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(4, (const ISO_UINT8 *)currentTransaction.kahroba.amount, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(11, (const ISO_UINT8 *)currentTransaction.sqlTrx.STAN, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(12, (const ISO_UINT8 *)currentTransaction.Time, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(13, (const ISO_UINT8 *)currentTransaction.Date + 4, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(22, (const ISO_UINT8 *)"070", &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(23, (const ISO_UINT8 *)"000", &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(24, (const ISO_UINT8 *)setting.DestNii, &isoMsg); // NII
	(void)SIPA_ISO8583_MSG_SetField_Str(25, (const ISO_UINT8 *)"00", &isoMsg);
#if defined REMOTE_KEY_INJECTION
	(void)SIPA_ISO8583_MSG_SetField_Str(32, (const ISO_UINT8 *)setting.AcquireIIN, &isoMsg); // IIN
#else
	if (strlen(setting.AcquireIIN) != 0)
		(void)SIPA_ISO8583_MSG_SetField_Str(32, (const ISO_UINT8 *)setting.AcquireIIN, &isoMsg);
	else                                                            
		(void)SIPA_ISO8583_MSG_SetField_Str(32, (const ISO_UINT8 *)"000000000", &isoMsg);
#endif
	(void)SIPA_ISO8583_MSG_SetField_Str(35, (const ISO_UINT8 *)currentTransaction.kahroba.track2, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(41, (const ISO_UINT8 *)config.TerminalNo, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(42, (const ISO_UINT8 *)config.MerchantNo, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(48, (const ISO_UINT8 *)currentTransaction.PrivateData, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(49, (const ISO_UINT8 *)"364", &isoMsg);
	if (strlen(currentTransaction.kahroba.pinBlock) != 0)
		(void)SIPA_ISO8583_MSG_SetField_Bin(52, (const ISO_UINT8 *)currentTransaction.kahroba.pinBlock, 8, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(53, (const ISO_UINT8 *)"0800030202031500", &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Bin(55, (const ISO_UINT8 *)currentTransaction.kahroba.emvData, currentTransaction.kahroba.emvDataLength, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(116, (const ISO_UINT8 *)"73000d02116", &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Bin(128, asciiMac, 8, &isoMsg);

	result = SIPA_ISO8583_MSG_Pack(&isoHandler, &isoMsg, packBufTemp, &packedSize);
	TraceTxt("SIPA_ISO8583_MSG_Pack is (%d) [%d]", packedSize, result);
	if (result != 0)
		return -1;

	/* Create MAC */
	memset(asciiMac, 0x00, sizeof(asciiMac));
	pedGetMacAscii(TAK_INDEX, 16, packBufTemp, packedSize - 8, (char *)asciiMac);

	/* pack ISO message Again */
	(void)SIPA_ISO8583_MSG_SetField_Bin(128, asciiMac, 8, &isoMsg);
	result = SIPA_ISO8583_MSG_Pack(&isoHandler, &isoMsg, packBufTemp, &packedSize);
	TraceTxt("SIPA_ISO8583_MSG_Pack is [%d]", result);
	if (result != 0)
		return -1;

	/** dump */
	SIPA_ISO8583_MSG_Dump(&isoHandler, &isoMsg, dump);
	TraceTxt(dump);


	/* free ISO message */
	SIPA_ISO8583_MSG_Free(&isoMsg);


	memset(packBuf, 0x00, MAX_LEN_DATA);


	/* create heaer */
	val = F_STR_ATOI(setting.DestNii, 10);
	memset(nii, 0x00, sizeof(nii));
	memcpy(nii, (unsigned char *)&val, 2);
	packBuf[2] = 0x60;
	packBuf[3] = nii[1]; // 0x01;
	packBuf[4] = nii[0]; // 0x18;
	packBuf[5] = 0x00;
	packBuf[6] = 0x00;


	memcpy(packBuf + 7, packBufTemp, packedSize);
	packedSize += 5;

	packBuf[0] = packedSize / 256;
	packBuf[1] = packedSize % 256;

	result = packedSize + 2;


	return result;
}
static int parseKahrobaPurchaseTransaction(unsigned char *packBuf)
{
	int result = 91;
	SIPA_ISO8583_HANDLER isoHandler;
	SIPA_ISO8583_MSG isoMsg;
	ISO_UINT16 packedSize;
	ISO_UINT8 packBufTemp[MAX_LEN_DATA];
	char dump[MAX_LEN_DATA];
	unsigned char *extractPointer = NULL;

	// Calculate actual ISO8583 data size (excluding 2-byte length and 5-byte header)
	packedSize = packBuf[0] * 256 + packBuf[1];
	packedSize = packedSize - 5;
	memset(packBufTemp, 0x00, sizeof(packBufTemp));
	memcpy(packBufTemp, packBuf + 7, packedSize);

	// Initialize handler and unpack message
	SIPA_ISO8583_DEFS_GetHandler(&isoHandler);
	SIPA_ISO8583_MSG_Init(NULL, 0, &isoMsg);
	SIPA_ISO8583_MSG_Unpack(&isoHandler, packBufTemp, packedSize, &isoMsg);

	// Optional: ISO8583 Message Dump
	SIPA_ISO8583_MSG_Dump(&isoHandler, &isoMsg, dump);
	TraceTxt(dump);

	// Process field 48 if needed
	processField48(&isoMsg);

	// MAC Validation
	result = checkMacReturn(&isoMsg, packBufTemp, TAK_INDEX, packedSize);
	TraceTxt("MAC RESULT KAHROBA: %d", result);

	setRrn(&isoMsg);
	if (result != SDK_OK)
		return result;

	TraceTxt("Here is 2674 - MAC validation passed");

	// Extract RRN (Field 37) - روش صحیح
	if (SIPA_ISO8583_MSG_HaveField(37, &isoMsg))
	{
		memset(currentTransaction.sqlTrx.RRN, 0x00, sizeof(currentTransaction.sqlTrx.RRN));
		SIPA_ISO8583_MSG_GetField_Str(37, &isoMsg, &extractPointer);
		strcpy(currentTransaction.sqlTrx.RRN, (const char *)extractPointer);
		TraceTxt("RRN: %s", currentTransaction.sqlTrx.RRN);
	}

	// Extract Authorization Code (Field 38) - روش صحیح
	if (SIPA_ISO8583_MSG_HaveField(38, &isoMsg))
	{
		memset(currentTransaction.kahroba.authCode, 0x00, sizeof(currentTransaction.kahroba.authCode));
		SIPA_ISO8583_MSG_GetField_Str(38, &isoMsg, &extractPointer);
		strcpy(currentTransaction.kahroba.authCode, (const char *)extractPointer);
		TraceTxt("Auth Code: %s", currentTransaction.kahroba.authCode);
	}

	// Extract Balance (Field 54) - روش صحیح
	if (SIPA_ISO8583_MSG_HaveField(54, &isoMsg))
	{
		memset(currentTransaction.kahroba.balance, 0x00, sizeof(currentTransaction.kahroba.balance));
		SIPA_ISO8583_MSG_GetField_Str(54, &isoMsg, &extractPointer);
		strcpy(currentTransaction.kahroba.balance, (const char *)extractPointer);
		TraceTxt("Balance: %s", currentTransaction.kahroba.balance);
	}

	if (SIPA_ISO8583_MSG_HaveField(116, &isoMsg))
	{
		memset(currentTransaction.kahroba.field116, 0x00, sizeof(currentTransaction.kahroba.field116));
		SIPA_ISO8583_MSG_GetField_Str(116, &isoMsg, &extractPointer);
		strcpy(currentTransaction.kahroba.field116, (const char *)extractPointer);
		TraceTxt("Field116: %s", currentTransaction.kahroba.field116);
	}

	// Extract Response Code (Field 39) using existing function
	result = checkResponseCode(&isoMsg, "parseKahrobaPurchase", 1);
	TraceTxt("Response Code Result: %d", result);

	// Optional: Parse EMV Response (Field 55)
	if (SIPA_ISO8583_MSG_HaveField(55, &isoMsg))
	{
		ISO_UINT16 emvRespLen = 0;
		unsigned char *emvRespPointer = NULL;

		if (SIPA_ISO8583_MSG_GetField_Bin(55, &isoMsg, &emvRespPointer, &emvRespLen) == 0 && emvRespLen > 0)
		{
			memcpy(currentTransaction.kahroba.emvData, emvRespPointer, emvRespLen);
			currentTransaction.kahroba.emvDataLength = emvRespLen;
			TraceExt(emvRespPointer, emvRespLen, "EMV Response (Field 55)");
		}
	}

	if (result == 0)
	{
		// Transaction approved (00)
		TraceTxt("Kahroba Purchase Transaction Approved");
	}

	// Free ISO message memory
	SIPA_ISO8583_MSG_Free(&isoMsg);

	return result;
}
/**************************************************************************************/
static int getApproveKahrobaPurchaseTransaction(unsigned char *packBuf)
{
	int result = 0;
	SIPA_ISO8583_HANDLER isoHandler;
	SIPA_ISO8583_MSG isoMsg;
	ISO_UINT16 packedSize;
	ISO_UINT8 packBufTemp[MAX_LEN_DATA];
	unsigned char asciiMac[8 + 1] = {0};
	char dump[MAX_LEN_DATA];
	unsigned int val;
	unsigned char nii[2];
	char posEntryMode[4] = "021"; // مقدار پیش‌فرض
	char pan[24] = {0};
	int panLength = strlen(currentTransaction.kahroba.pan);

	char filed25[2];
	char filed32[11];

	memset(filed25, 0x00, 2);
	memset(filed32, 0x00, 10);

	memset(pan, 0x00, sizeof(pan));

	// if(panLength % 2 != 0)
	// {
	// 	pubPadRight(currentTransaction.kahroba.pan, panLength , panLength + 1 , pan, '0');
	// 	TraceTxt("in if condition: %s", pan);
	// }
	// else
	// {
	strcpy(pan, currentTransaction.kahroba.pan);
	TraceTxt("in else condition: %s", pan);

	// }

	setTransactionDateTime(currentTransaction.Date, currentTransaction.Time, currentTransaction.sqlTrx.DateTime, &currentTransaction.sqlTrx.RawTime);
	setStanNumberPna();
	memset(currentTransaction.sqlTrx.STAN, 0x00, sizeof(currentTransaction.sqlTrx.STAN));
	sprintf(currentTransaction.sqlTrx.STAN, "%s", turnRow.StanNo);

	SIPA_ISO8583_DEFS_GetHandler(&isoHandler);

	SIPA_ISO8583_MSG_Init(NULL, 0, &isoMsg);

	TraceExt(currentTransaction.kahroba.emvData, currentTransaction.kahroba.emvDataLength, "EMV Data(%d)", currentTransaction.kahroba.emvDataLength);

	(void)SIPA_ISO8583_MSG_SetField_Str(0, (const ISO_UINT8 *)"0220", &isoMsg);
	// (void)SIPA_ISO8583_MSG_SetField_Str(2,  (const ISO_UINT8 *)pan, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(3, (const ISO_UINT8 *)currentTransaction.sqlTrx.ProcessCode, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(4, (const ISO_UINT8 *)currentTransaction.kahroba.amount, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(11, (const ISO_UINT8 *)currentTransaction.sqlTrx.STAN, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(12, (const ISO_UINT8 *)currentTransaction.Time, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(13, (const ISO_UINT8 *)currentTransaction.Date + 4, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(22, (const ISO_UINT8 *)"070", &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(23, (const ISO_UINT8 *)"000", &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(24, (const ISO_UINT8 *)setting.DestNii, &isoMsg); // NII
	(void)SIPA_ISO8583_MSG_SetField_Str(25, (const ISO_UINT8 *)"00", &isoMsg);
#if defined REMOTE_KEY_INJECTION
	(void)SIPA_ISO8583_MSG_SetField_Str(32, (const ISO_UINT8 *)setting.AcquireIIN, &isoMsg); // IIN
#else
	if (strlen(setting.AcquireIIN) != 0)
		(void)SIPA_ISO8583_MSG_SetField_Str(32, (const ISO_UINT8 *)setting.AcquireIIN, &isoMsg);
	else
		(void)SIPA_ISO8583_MSG_SetField_Str(32, (const ISO_UINT8 *)"000000000", &isoMsg);
#endif	// (void)SIPA_ISO8583_MSG_SetField_Str(35, (const ISO_UINT8 *)currentTransaction.kahroba.track2, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(37, (const ISO_UINT8 *)currentTransaction.sqlTrx.RRN, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(41, (const ISO_UINT8 *)config.TerminalNo, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(42, (const ISO_UINT8 *)config.MerchantNo, &isoMsg);
	//(void)SIPA_ISO8583_MSG_SetField_Str(48, (const ISO_UINT8 *)currentTransaction.PrivateData, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(49, (const ISO_UINT8 *)"364", &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(53, (const ISO_UINT8 *)"0800030202031500", &isoMsg);
	//(void)SIPA_ISO8583_MSG_SetField_Bin(55, (const ISO_UINT8 *)currentTransaction.kahroba.emvData, currentTransaction.kahroba.emvDataLength, &isoMsg);
	//(void)SIPA_ISO8583_MSG_SetField_Str(116, (const ISO_UINT8 *)"73000d02116", &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Bin(64, asciiMac, 8, &isoMsg);

	result = SIPA_ISO8583_MSG_Pack(&isoHandler, &isoMsg, packBufTemp, &packedSize);
	TraceTxt("SIPA_ISO8583_MSG_Pack is (%d) [%d]", packedSize, result);
	if (result != 0)
		return -1;

	/* Create MAC */
	memset(asciiMac, 0x00, sizeof(asciiMac));
	pedGetMacAscii(TAK_INDEX, 16, packBufTemp, packedSize - 8, (char *)asciiMac);

	/* pack ISO message Again */
	(void)SIPA_ISO8583_MSG_SetField_Bin(64, asciiMac, 8, &isoMsg);
	result = SIPA_ISO8583_MSG_Pack(&isoHandler, &isoMsg, packBufTemp, &packedSize);
	TraceTxt("SIPA_ISO8583_MSG_Pack is [%d]", result);
	if (result != 0)
		return -1;

	TraceTxt("1. packSize is :%d", packedSize);
	/** dump */
	SIPA_ISO8583_MSG_Dump(&isoHandler, &isoMsg, dump);
	TraceTxt(dump);

	TraceTxt("2. packSize is :%d", packedSize);

	/* free ISO message */
	SIPA_ISO8583_MSG_Free(&isoMsg);

	TraceTxt("3. packSize is :%d", packedSize);

	memset(packBuf, 0x00, MAX_LEN_DATA);

	TraceTxt("4. packSize is :%d", packedSize);

	/* create heaer */
	val = F_STR_ATOI(setting.DestNii, 10);
	memset(nii, 0x00, sizeof(nii));
	memcpy(nii, (unsigned char *)&val, 2);
	packBuf[2] = 0x60;
	packBuf[3] = nii[1]; // 0x01;
	packBuf[4] = nii[0]; // 0x18;
	packBuf[5] = 0x00;
	packBuf[6] = 0x00;

	TraceTxt("5. packSize is :%d", packedSize);

	memcpy(packBuf + 7, packBufTemp, packedSize);
	packedSize += 5;

	packBuf[0] = packedSize / 256;
	packBuf[1] = packedSize % 256;

	result = packedSize + 2;

	TraceTxt("6. packSize is :%d", packedSize);

	return result;
}
static int parseApproveKahrobaPurchaseTransaction(unsigned char *packBuf)
{
	int result = 91;
	SIPA_ISO8583_HANDLER isoHandler;
	SIPA_ISO8583_MSG isoMsg;
	ISO_UINT16 packedSize;
	ISO_UINT8 packBufTemp[MAX_LEN_DATA];
	char dump[MAX_LEN_DATA];
	unsigned char *extractPointer = NULL;

	// Extract actual ISO8583 data (excluding header)
	packedSize = packBuf[0] * 256 + packBuf[1];
	packedSize = packedSize - 5;
	memset(packBufTemp, 0x00, sizeof(packBufTemp));
	memcpy(packBufTemp, packBuf + 7, packedSize);

	// Init ISO handler and message
	SIPA_ISO8583_DEFS_GetHandler(&isoHandler);
	SIPA_ISO8583_MSG_Init(NULL, 0, &isoMsg);

	// Unpack the message
	(void)SIPA_ISO8583_MSG_Unpack(&isoHandler, packBufTemp, packedSize, &isoMsg);
	SIPA_ISO8583_MSG_Dump(&isoHandler, &isoMsg, dump);
	TraceTxt(dump);

	// Optional: parse field 48 if needed
	processField48(&isoMsg);

	// Check MAC
	result = checkMacReturn(&isoMsg, packBufTemp, TAK_INDEX, packedSize);
	if (result != SDK_OK)
		return result;


	// Extract RRN (Field 37) - روش صحیح
	if (SIPA_ISO8583_MSG_HaveField(37, &isoMsg))
	{
		memset(currentTransaction.sqlTrx.RRN, 0x00, sizeof(currentTransaction.sqlTrx.RRN));
		SIPA_ISO8583_MSG_GetField_Str(37, &isoMsg, &extractPointer);
		strcpy(currentTransaction.sqlTrx.RRN, (const char *)extractPointer);
		TraceTxt("RRN: %s", currentTransaction.sqlTrx.RRN);
	}

	// Extract Authorization Code (Field 38) - روش صحیح
	if (SIPA_ISO8583_MSG_HaveField(38, &isoMsg))
	{
		memset(currentTransaction.kahroba.authCode, 0x00, sizeof(currentTransaction.kahroba.authCode));
		SIPA_ISO8583_MSG_GetField_Str(38, &isoMsg, &extractPointer);
		strcpy(currentTransaction.kahroba.authCode, (const char *)extractPointer);
		TraceTxt("Auth Code: %s", currentTransaction.kahroba.authCode);
	}

	// Extract Balance (Field 54) if available - روش صحیح
	if (SIPA_ISO8583_MSG_HaveField(54, &isoMsg))
	{
		memset(currentTransaction.kahroba.balance, 0x00, sizeof(currentTransaction.kahroba.balance));
		SIPA_ISO8583_MSG_GetField_Str(54, &isoMsg, &extractPointer);
		strcpy(currentTransaction.kahroba.balance, (const char *)extractPointer);
		TraceTxt("Balance: %s", currentTransaction.kahroba.balance);
	}

	// Extract EMV Response (Field 55) if available - روش صحیح
	if (SIPA_ISO8583_MSG_HaveField(55, &isoMsg))
	{
		ISO_UINT16 emvRespLen = 0;
		unsigned char *emvRespPointer = NULL;

		if (SIPA_ISO8583_MSG_GetField_Bin(55, &isoMsg, &emvRespPointer, &emvRespLen) == 0 && emvRespLen > 0)
		{
			memcpy(currentTransaction.kahroba.emvData, emvRespPointer, emvRespLen);
			currentTransaction.kahroba.emvDataLength = emvRespLen;
			TraceExt(emvRespPointer, emvRespLen, "EMV Response (Field 55)");
		}
	}

	// Final response code check using existing function
	result = checkResponseCode(&isoMsg, "parseKahrobaApprove", 1);

	if (result == 0)
	{
		// Approved (Response Code == "00")
		TraceTxt("Kahroba Approve Transaction Approved");
	}

	// Cleanup
	SIPA_ISO8583_MSG_Free(&isoMsg);

	return result;
}
/**************************************************************************************/
static int getKahrobaBalanceTransaction(unsigned char *packBuf)
{

	int result = 0;
	SIPA_ISO8583_HANDLER isoHandler;
	SIPA_ISO8583_MSG isoMsg;
	ISO_UINT16 packedSize;
	ISO_UINT8 packBufTemp[MAX_LEN_DATA];
	unsigned char asciiMac[8 + 1] = {0};
	char dump[MAX_LEN_DATA];
	unsigned int val;
	unsigned char nii[2];
	char posEntryMode[4] = "021"; // مقدار پیش‌فرض
	char pan[24] = {0};
	int panLength = strlen(currentTransaction.kahroba.pan);

	char filed25[2];
	char filed32[11];

	memset(filed25, 0x00, 2);
	memset(filed32, 0x00, 10);

	memset(pan, 0x00, sizeof(pan));

	strcpy(pan, currentTransaction.kahroba.pan);
	TraceTxt("in else condition: %s", pan);

	setTransactionDateTime(currentTransaction.Date, currentTransaction.Time, currentTransaction.sqlTrx.DateTime, &currentTransaction.sqlTrx.RawTime);
	setStanNumberPna();
	memset(currentTransaction.sqlTrx.STAN, 0x00, sizeof(currentTransaction.sqlTrx.STAN));
	sprintf(currentTransaction.sqlTrx.STAN, "%s", turnRow.StanNo);

	SIPA_ISO8583_DEFS_GetHandler(&isoHandler);

	SIPA_ISO8583_MSG_Init(NULL, 0, &isoMsg);

	TraceExt(currentTransaction.kahroba.emvData, currentTransaction.kahroba.emvDataLength, "EMV Data(%d)", currentTransaction.kahroba.emvDataLength);

	(void)SIPA_ISO8583_MSG_SetField_Str(0, (const ISO_UINT8 *)currentTransaction.MTI, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(2, (const ISO_UINT8 *)pan, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(3, (const ISO_UINT8 *)currentTransaction.sqlTrx.ProcessCode, &isoMsg);
	//(void)SIPA_ISO8583_MSG_SetField_Str(4,  (const ISO_UINT8 *)currentTransaction.kahroba.amount, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(11, (const ISO_UINT8 *)currentTransaction.sqlTrx.STAN, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(12, (const ISO_UINT8 *)currentTransaction.Time, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(13, (const ISO_UINT8 *)currentTransaction.Date + 4, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(22, (const ISO_UINT8 *)"021", &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(23, (const ISO_UINT8 *)"000", &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(24, (const ISO_UINT8 *)setting.DestNii, &isoMsg); // NII
	(void)SIPA_ISO8583_MSG_SetField_Str(25, (const ISO_UINT8 *)"14", &isoMsg);
#if defined REMOTE_KEY_INJECTION
	(void)SIPA_ISO8583_MSG_SetField_Str(32, (const ISO_UINT8 *)setting.AcquireIIN, &isoMsg); // IIN
#else
	if (strlen(setting.AcquireIIN) != 0)
		(void)SIPA_ISO8583_MSG_SetField_Str(32, (const ISO_UINT8 *)setting.AcquireIIN, &isoMsg);
	else
		(void)SIPA_ISO8583_MSG_SetField_Str(32, (const ISO_UINT8 *)"000000000", &isoMsg);
#endif
	(void)SIPA_ISO8583_MSG_SetField_Str(35, (const ISO_UINT8 *)currentTransaction.kahroba.track2, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(41, (const ISO_UINT8 *)config.TerminalNo, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(42, (const ISO_UINT8 *)config.MerchantNo, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(48, (const ISO_UINT8 *)currentTransaction.PrivateData, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(49, (const ISO_UINT8 *)"364", &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Bin(52, (const ISO_UINT8 *)currentTransaction.kahroba.pinBlock, 8, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(53, (const ISO_UINT8 *)"0800030202031500", &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Bin(55, (const ISO_UINT8 *)currentTransaction.kahroba.emvData, currentTransaction.kahroba.emvDataLength, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(116, (const ISO_UINT8 *)"73000d02116", &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Bin(128, asciiMac, 8, &isoMsg);

	result = SIPA_ISO8583_MSG_Pack(&isoHandler, &isoMsg, packBufTemp, &packedSize);
	TraceTxt("SIPA_ISO8583_MSG_Pack is (%d) [%d]", packedSize, result);
	if (result != 0)
		return -1;

	/* Create MAC */
	memset(asciiMac, 0x00, sizeof(asciiMac));
	pedGetMacAscii(TAK_INDEX, 16, packBufTemp, packedSize - 8, (char *)asciiMac);

	/* pack ISO message Again */
	(void)SIPA_ISO8583_MSG_SetField_Bin(128, asciiMac, 8, &isoMsg);
	result = SIPA_ISO8583_MSG_Pack(&isoHandler, &isoMsg, packBufTemp, &packedSize);
	TraceTxt("SIPA_ISO8583_MSG_Pack is [%d]", result);
	if (result != 0)
		return -1;

	/** dump */
	SIPA_ISO8583_MSG_Dump(&isoHandler, &isoMsg, dump);
	TraceTxt(dump);


	/* free ISO message */
	SIPA_ISO8583_MSG_Free(&isoMsg);


	memset(packBuf, 0x00, MAX_LEN_DATA);


	/* create heaer */
	val = F_STR_ATOI(setting.DestNii, 10);
	memset(nii, 0x00, sizeof(nii));
	memcpy(nii, (unsigned char *)&val, 2);
	packBuf[2] = 0x60;
	packBuf[3] = nii[1]; // 0x01;
	packBuf[4] = nii[0]; // 0x18;
	packBuf[5] = 0x00;
	packBuf[6] = 0x00;


	memcpy(packBuf + 7, packBufTemp, packedSize);
	packedSize += 5;

	packBuf[0] = packedSize / 256;
	packBuf[1] = packedSize % 256;

	result = packedSize + 2;

	TraceTxt("6. packSize is :%d", packedSize);

	return result;
}
static int parseKahrobaBalanceTransaction(unsigned char *packBuf)
{
	int result = 91;
	SIPA_ISO8583_HANDLER isoHandler;
	SIPA_ISO8583_MSG isoMsg;
	ISO_UINT16 packedSize;
	ISO_UINT8 packBufTemp[MAX_LEN_DATA];
	char dump[MAX_LEN_DATA];
	unsigned char *extractPointer = NULL;

	packedSize = packBuf[0] * 256 + packBuf[1]; // 485
	packedSize = packedSize - 5;				// without header
	memset(packBufTemp, 0x00, sizeof(packBufTemp));
	memcpy(packBufTemp, packBuf + 7, packedSize);

	/* get ISO-8583 handler */
	SIPA_ISO8583_DEFS_GetHandler(&isoHandler);

	/* initialise ISO message */
	SIPA_ISO8583_MSG_Init(NULL, 0, &isoMsg);

	/* unpack ISO message */
	(void)SIPA_ISO8583_MSG_Unpack(&isoHandler, packBufTemp, packedSize, &isoMsg);

	SIPA_ISO8583_MSG_Dump(&isoHandler, &isoMsg, dump);
	TraceTxt(dump);

	processField48(&isoMsg);

	result = checkMacReturn(&isoMsg, packBufTemp, TAK_INDEX, packedSize);
	if (result != SDK_OK)
		return result;

	setRrn(&isoMsg);
	if (result != SDK_OK)
		return result;

	result = checkResponseCode(&isoMsg, "parseBalance", 1);
	if (result == 0)
	{
		if (SIPA_ISO8583_MSG_HaveField(2, &isoMsg))
		{
			memset(currentTransaction.kahroba.field116, 0x00, sizeof(currentTransaction.kahroba.field116));
			SIPA_ISO8583_MSG_GetField_Str(2, &isoMsg, &extractPointer);
			strcpy(currentTransaction.kahroba.field116, (const char *)extractPointer);	
			zeros_to_stars(currentTransaction.kahroba.field116);
		}
		result = setBalanceAvailableValue(&isoMsg);
		if (result != SDK_OK)
		{
			result = setBalanceValue(&isoMsg);
			if (result != SDK_OK)
				return result;
			else
				result = 0;
		}

	

	} // check Field39 is/isn't empty

	/* free ISO message */
	SIPA_ISO8583_MSG_Free(&isoMsg);

	return result;
}
/**************************************************************************************/
static int getRefahiInquiryTransaction(unsigned char *packBuf)
{
	int result = 0;
	SIPA_ISO8583_HANDLER isoHandler;
	SIPA_ISO8583_MSG isoMsg;
	ISO_UINT16 packedSize;
	ISO_UINT8 packBufTemp[MAX_LEN_DATA];
	unsigned char asciiMac[8 + 1] = {0};
	char dump[MAX_LEN_DATA];
	unsigned int val;
	unsigned char nii[2];
	char pan[16 + 1] = {0};
	char iin[11 + 1];

	memset(pan, 0x00, sizeof(pan));
	memcpy(pan, currentTransaction.Track2, 16);

	setTransactionDateTime(currentTransaction.Date, currentTransaction.Time, currentTransaction.sqlTrx.DateTime, &currentTransaction.sqlTrx.RawTime);
	setStanNumberPna();
	memset(currentTransaction.sqlTrx.STAN, 0x00, sizeof(currentTransaction.sqlTrx.STAN));
	sprintf(currentTransaction.sqlTrx.STAN, "%s", turnRow.StanNo);

	/* get ISO-8583 handler */
	SIPA_ISO8583_DEFS_GetHandler(&isoHandler);

	/* initialise ISO message */
	SIPA_ISO8583_MSG_Init(NULL, 0, &isoMsg);

	TraceTxt("Before Pack");



	/* set ISO message fields */
	(void)SIPA_ISO8583_MSG_SetField_Str(0, (const ISO_UINT8 *)currentTransaction.MTI, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(2, (const ISO_UINT8 *)pan, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(3, (const ISO_UINT8 *)currentTransaction.sqlTrx.ProcessCode, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(4, (const ISO_UINT8 *)currentTransaction.sqlTrx.Amount, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(11, (const ISO_UINT8 *)currentTransaction.sqlTrx.STAN, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(12, (const ISO_UINT8 *)currentTransaction.Time, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(13, (const ISO_UINT8 *)currentTransaction.Date + 4, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(22, (const ISO_UINT8 *)"021", &isoMsg);			  // POS : Magnetic Strip(02), PIN Entry Capability(1)
	(void)SIPA_ISO8583_MSG_SetField_Str(24, (const ISO_UINT8 *)setting.DestNii, &isoMsg); // NII
	(void)SIPA_ISO8583_MSG_SetField_Str(25, (const ISO_UINT8 *)"14", &isoMsg);			  // 00 : Normal PresentMent
#if defined REMOTE_KEY_INJECTION
	(void)SIPA_ISO8583_MSG_SetField_Str(32, (const ISO_UINT8 *)setting.AcquireIIN, &isoMsg); // IIN
#else
	if (strlen(setting.AcquireIIN) != 0)
		(void)SIPA_ISO8583_MSG_SetField_Str(32, (const ISO_UINT8 *)setting.AcquireIIN, &isoMsg);
	else
		(void)SIPA_ISO8583_MSG_SetField_Str(32, (const ISO_UINT8 *)"000000000", &isoMsg);
#endif
	(void)SIPA_ISO8583_MSG_SetField_Str(35, (const ISO_UINT8 *)currentTransaction.Track2, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(41, (const ISO_UINT8 *)config.TerminalNo, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(42, (const ISO_UINT8 *)config.MerchantNo, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(48, (const ISO_UINT8 *)currentTransaction.PrivateData, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(49, (const ISO_UINT8 *)"364", &isoMsg);
	//(void)SIPA_ISO8583_MSG_SetField_Bin(52, (const ISO_UINT8 *)currentTransaction.PinBlock, 8, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(53, (const ISO_UINT8 *)"0800030202031500", &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Bin(64, asciiMac, 8, &isoMsg);

	/* pack ISO message */
	SIPA_ISO8583_MSG_Pack(&isoHandler, &isoMsg, packBufTemp, &packedSize);
	TraceTxt("SIPA_ISO8583_MSG_Pack is (%d) [%d]", packedSize, result);

	TraceTxt("Before MAC [%d] [%s] [%d]", result, packBufTemp, packedSize);

	memset(asciiMac, 0x00, sizeof(asciiMac));
	pedGetMacAscii(TAK_INDEX, 16, packBufTemp, packedSize - 8, (char *)asciiMac);

	/* pack ISO message Again */
	
	(void)SIPA_ISO8583_MSG_SetField_Bin(64, asciiMac, 8, &isoMsg);
	result = SIPA_ISO8583_MSG_Pack(&isoHandler, &isoMsg, packBufTemp, &packedSize);
	TraceTxt("SIPA_ISO8583_MSG_Pack is [%d]", result);
	if (result != 0)
		return -1;


	/** dump */
	SIPA_ISO8583_MSG_Dump(&isoHandler, &isoMsg, dump);
	TraceTxt(dump);

	/* free ISO message */
	SIPA_ISO8583_MSG_Free(&isoMsg);

	memset(packBuf, 0x00, MAX_LEN_DATA);

	/* create heaer */
	val = F_STR_ATOI(setting.DestNii, 10);
	memset(nii, 0x00, sizeof(nii));
	memcpy(nii, (unsigned char *)&val, 2);
	packBuf[2] = 0x60;
	packBuf[3] = nii[1]; // 0x01;
	packBuf[4] = nii[0]; // 0x18;
	packBuf[5] = 0x00;
	packBuf[6] = 0x00;

	memcpy(packBuf + 7, packBufTemp, packedSize);
	packedSize += 5;

	packBuf[0] = packedSize / 256;
	packBuf[1] = packedSize % 256;

	result = packedSize + 2;
	return result;
}
static int getRefahiPurchaseTransaction(unsigned char *packBuf)
{
	int result = 0;
	SIPA_ISO8583_HANDLER isoHandler;
	SIPA_ISO8583_MSG isoMsg;
	ISO_UINT16 packedSize;
	ISO_UINT8 packBufTemp[MAX_LEN_DATA];
	unsigned char asciiMac[8] = {0};
	char dump[MAX_LEN_DATA];
	unsigned int val;
	unsigned char nii[2];
	char pan[16 + 1] = {0};
	char iin[11 + 1];

	long long price = 0;
	long long credit = 0;
	long long creditReduced = 0;
	char temp[12 + 1] = {0};
	char cardPrice[12 + 1] = {0};


	CLRBUF(temp);

	pubRemoveLeadingZero(currentTransaction.sqlTrx.Amount, temp);

	price = convertToLongLong(temp);

	CLRBUF(temp);

	pubRemoveLeadingZero(faraBasket.cPrice, temp);
	
	credit = convertToLongLong(temp);
	
	creditReduced = price - credit;
	
	CLRBUF(temp);
	
	sprintf (temp, "%lld", creditReduced);
	
	pubPadLeft(temp, strlen(temp), 12, cardPrice, '0');
	
	memcpy(currentTransaction.sqlTrx.Amount, cardPrice, sizeof(cardPrice));

	memset(pan, 0x00, sizeof(pan));
	memcpy(pan, currentTransaction.Track2, 16);

	setTransactionDateTime(currentTransaction.Date, currentTransaction.Time, currentTransaction.sqlTrx.DateTime, &currentTransaction.sqlTrx.RawTime);
	setStanNumberPna();
	memset(currentTransaction.sqlTrx.STAN, 0x00, sizeof(currentTransaction.sqlTrx.STAN));
	sprintf(currentTransaction.sqlTrx.STAN, "%s", turnRow.StanNo);

	/* get ISO-8583 handler */
	SIPA_ISO8583_DEFS_GetHandler(&isoHandler);

	/* initialise ISO message */
	SIPA_ISO8583_MSG_Init(NULL, 0, &isoMsg);

	TraceExt(currentTransaction.PinBlock, 8, "PurchaseTransaction : ");

	/* set ISO message fields */
	(void)SIPA_ISO8583_MSG_SetField_Str(0, (const ISO_UINT8 *)currentTransaction.MTI, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(2, (const ISO_UINT8 *)pan, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(3, (const ISO_UINT8 *)currentTransaction.sqlTrx.ProcessCode, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(4, (const ISO_UINT8 *)cardPrice, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(11, (const ISO_UINT8 *)currentTransaction.sqlTrx.STAN, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(12, (const ISO_UINT8 *)currentTransaction.Time, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(13, (const ISO_UINT8 *)currentTransaction.Date + 4, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(22, (const ISO_UINT8 *)"021", &isoMsg);			  // POS : Magnetic Strip(02), PIN Entry Capability(1)
	(void)SIPA_ISO8583_MSG_SetField_Str(24, (const ISO_UINT8 *)setting.DestNii, &isoMsg); // NII
	(void)SIPA_ISO8583_MSG_SetField_Str(25, (const ISO_UINT8 *)"14", &isoMsg);			  // 00 : Normal PresentMent
#if defined REMOTE_KEY_INJECTION
	(void)SIPA_ISO8583_MSG_SetField_Str(32, (const ISO_UINT8 *)setting.AcquireIIN, &isoMsg); // IIN
#else
	if (strlen(setting.AcquireIIN) != 0)
		(void)SIPA_ISO8583_MSG_SetField_Str(32, (const ISO_UINT8 *)setting.AcquireIIN, &isoMsg);
	else
		(void)SIPA_ISO8583_MSG_SetField_Str(32, (const ISO_UINT8 *)"000000000", &isoMsg);
#endif
	(void)SIPA_ISO8583_MSG_SetField_Str(35, (const ISO_UINT8 *)currentTransaction.Track2, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(41, (const ISO_UINT8 *)config.TerminalNo, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(42, (const ISO_UINT8 *)config.MerchantNo, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(48, (const ISO_UINT8 *)currentTransaction.PrivateData, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(49, (const ISO_UINT8 *)"364", &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Bin(52, (const ISO_UINT8 *)currentTransaction.PinBlock, 8, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(53, (const ISO_UINT8 *)SecRelControlInfo, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Bin(64, asciiMac, 8, &isoMsg);

	/* pack ISO message */
	SIPA_ISO8583_MSG_Pack(&isoHandler, &isoMsg, packBufTemp, &packedSize);

	/* Create MAC */
	result = pedGetMacAscii(TAK_INDEX, 16, packBufTemp, packedSize - 8, (char*) asciiMac);

	/* pack ISO message Again */
	(void)SIPA_ISO8583_MSG_SetField_Bin(64, asciiMac, 8, &isoMsg);
	SIPA_ISO8583_MSG_Pack(&isoHandler, &isoMsg, packBufTemp, &packedSize);

	/** dump */
	SIPA_ISO8583_MSG_Dump(&isoHandler, &isoMsg, dump);
	TraceTxt(dump);

	/* free ISO message */
	SIPA_ISO8583_MSG_Free(&isoMsg);

	memset(packBuf, 0x00, MAX_LEN_DATA);

	/* create heaer */
	val = F_STR_ATOI(setting.DestNii, 10);
	memset(nii, 0x00, sizeof(nii));
	memcpy(nii, (unsigned char *)&val, 2);
	packBuf[2] = 0x60;
	packBuf[3] = nii[1]; // 0x01;
	packBuf[4] = nii[0]; // 0x18;
	packBuf[5] = 0x00;
	packBuf[6] = 0x00;

	memcpy(packBuf + 7, packBufTemp, packedSize);
	packedSize += 5;

	packBuf[0] = packedSize / 256;
	packBuf[1] = packedSize % 256;

	result = packedSize + 2;
	return result;
}
static int getRefahiReverseTransaction(unsigned char *packBuf)
{
	int result = 0;
	SIPA_ISO8583_HANDLER isoHandler;
	SIPA_ISO8583_MSG isoMsg;
	ISO_UINT16 packedSize;
	ISO_UINT8 packBufTemp[MAX_LEN_DATA];
	char _date[5], _time[7], _dateTime[10 + 1];
	unsigned char asciiMac[8] = {0};
	char dump[MAX_LEN_DATA];
	unsigned int val;
	unsigned char nii[2];
	char bit90[42 + 1] = {0};
	char issuerInn[6 + 1] = {0};

	getTransactionDateAndTimeFull(_date, _time, _dateTime);

	memset(issuerInn, 0x00, sizeof(issuerInn));
	memcpy(issuerInn, currentTransaction.sqlTrx.MaskedPan, 6);

	memset(bit90, 0x00, sizeof(bit90));
	strcpy(bit90, "0200");								   // 0~4
								   // 0~4
	strcat(bit90, currentTransaction.sqlTrx.STAN);		   // 4~10
	strcat(bit90, currentTransaction.sqlTrx.DateTime + 4); // 10~20

#if defined REMOTE_KEY_INJECTION
	strcat(bit90, setting.AcquireIIN); // AcquireIIN  20~31
#else
	if (strlen(setting.AcquireIIN) != 0)
	{
		char paddedIIN[12];
		snprintf(paddedIIN, sizeof(paddedIIN), "%011s", setting.AcquireIIN);
		strcat(bit90, paddedIIN);
	}
	else
		strcat(bit90, "00000000000");
#endif
		
	strcat(bit90, "00000");
	strcat(bit90, issuerInn); // 31~42


	/* get ISO-8583 handler */
	SIPA_ISO8583_DEFS_GetHandler(&isoHandler);

	/* initialise ISO message */
	SIPA_ISO8583_MSG_Init(NULL, 0, &isoMsg);

	/* set ISO message fields */
	(void)SIPA_ISO8583_MSG_SetField_Str(0, (const ISO_UINT8 *)"0120", &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(3, (const ISO_UINT8 *)currentTransaction.sqlTrx.ProcessCode, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(4, (const ISO_UINT8 *)currentTransaction.sqlTrx.Amount, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(11, (const ISO_UINT8 *)currentTransaction.sqlTrx.STAN, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(12, (const ISO_UINT8 *)currentTransaction.Time, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(13, (const ISO_UINT8 *)currentTransaction.Date + 4, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(22, (const ISO_UINT8 *)"021", &isoMsg);			  // POS : Magnetic Strip(02), PIN Entry Capability(1)
	(void)SIPA_ISO8583_MSG_SetField_Str(24, (const ISO_UINT8 *)setting.DestNii, &isoMsg); // NII
	(void)SIPA_ISO8583_MSG_SetField_Str(25, (const ISO_UINT8 *)"14", &isoMsg);			  // 00 : Normal PresentMent
#if defined REMOTE_KEY_INJECTION
	(void)SIPA_ISO8583_MSG_SetField_Str(32, (const ISO_UINT8 *)setting.AcquireIIN, &isoMsg); // IIN
#else
	if (strlen(setting.AcquireIIN) != 0)
		(void)SIPA_ISO8583_MSG_SetField_Str(32, (const ISO_UINT8 *)setting.AcquireIIN, &isoMsg);
	else
		(void)SIPA_ISO8583_MSG_SetField_Str(32, (const ISO_UINT8 *)"000000000", &isoMsg);
#endif
	(void)SIPA_ISO8583_MSG_SetField_Str(35, (const ISO_UINT8 *)currentTransaction.Track2, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(41, (const ISO_UINT8 *)config.TerminalNo, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(42, (const ISO_UINT8 *)config.MerchantNo, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(49, (const ISO_UINT8 *)"364", &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Bin(52, (const ISO_UINT8 *)currentTransaction.PinBlock, 8, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(53, (const ISO_UINT8 *)SecRelControlInfo, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(90, (const ISO_UINT8 *)bit90, &isoMsg);
	//(void)SIPA_ISO8583_MSG_SetField_Str(100, (const ISO_UINT8 *)iin, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Bin(128, asciiMac, 8, &isoMsg);

	/* pack ISO message */
	SIPA_ISO8583_MSG_Pack(&isoHandler, &isoMsg, packBufTemp, &packedSize);

	/* Create MAC */
	result = pedGetMacAscii(TAK_INDEX, 16, packBufTemp, packedSize - 8, (char*) asciiMac);

	/* pack ISO message Again */
	(void)SIPA_ISO8583_MSG_SetField_Bin(128, asciiMac, 8, &isoMsg);
	SIPA_ISO8583_MSG_Pack(&isoHandler, &isoMsg, packBufTemp, &packedSize);

	/** dump */
	SIPA_ISO8583_MSG_Dump(&isoHandler, &isoMsg, dump);
	TraceTxt(dump);

	/* free ISO message */
	SIPA_ISO8583_MSG_Free(&isoMsg);

	memset(packBuf, 0x00, MAX_LEN_DATA);

	/* create heaer */
	val = F_STR_ATOI(setting.DestNii, 10);
	memset(nii, 0x00, sizeof(nii));
	memcpy(nii, (unsigned char *)&val, 2);
	packBuf[2] = 0x60;
	packBuf[3] = nii[1]; // 0x01;
	packBuf[4] = nii[0]; // 0x18;
	packBuf[5] = 0x00;
	packBuf[6] = 0x00;

	memcpy(packBuf + 7, packBufTemp, packedSize);
	packedSize += 5;

	packBuf[0] = packedSize / 256;
	packBuf[1] = packedSize % 256;

	result = packedSize + 2;
	return result;
}
static int getRefahiReversInquiryTransaction(unsigned char *packBuf)
{
	int result = 0;
	SIPA_ISO8583_HANDLER isoHandler;
	SIPA_ISO8583_MSG isoMsg;
	ISO_UINT16 packedSize;
	ISO_UINT8 packBufTemp[MAX_LEN_DATA];
	char _date[5], _time[7], _dateTime[10 + 1];
	unsigned char asciiMac[8] = {0};
	char dump[MAX_LEN_DATA];
	unsigned int val;
	unsigned char nii[2];
	char bit90[42 + 1] = {0};
	char issuerInn[6 + 1] = {0};

	getTransactionDateAndTimeFull(_date, _time, _dateTime);

	memset(issuerInn, 0x00, sizeof(issuerInn));
	memcpy(issuerInn, currentTransaction.sqlTrx.MaskedPan, 6);

	memset(bit90, 0x00, sizeof(bit90));

	strcpy(bit90, "0100");								   // 0~4
	strcat(bit90, currentTransaction.sqlTrx.STAN);		   // 4~10
	strcat(bit90, currentTransaction.sqlTrx.DateTime + 4); // 10~20

#if defined REMOTE_KEY_INJECTION
	strcat(bit90, setting.AcquireIIN); // AcquireIIN  20~31
#else
	if (strlen(setting.AcquireIIN) != 0)
	{
		char paddedIIN[12];
		snprintf(paddedIIN, sizeof(paddedIIN), "%011s", setting.AcquireIIN);
		strcat(bit90, paddedIIN);
	}
	else
		strcat(bit90, "00000000000");
#endif
		
	strcat(bit90, "00000");
	strcat(bit90, issuerInn); // 31~42


	/* get ISO-8583 handler */
	SIPA_ISO8583_DEFS_GetHandler(&isoHandler);

	/* initialise ISO message */
	SIPA_ISO8583_MSG_Init(NULL, 0, &isoMsg);

	/* set ISO message fields */
	(void)SIPA_ISO8583_MSG_SetField_Str(0, (const ISO_UINT8 *)"0120", &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(3, (const ISO_UINT8 *)currentTransaction.sqlTrx.ProcessCode, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(4, (const ISO_UINT8 *)currentTransaction.sqlTrx.Amount, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(11, (const ISO_UINT8 *)currentTransaction.sqlTrx.STAN, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(12, (const ISO_UINT8 *)currentTransaction.Time, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(13, (const ISO_UINT8 *)currentTransaction.Date + 4, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(22, (const ISO_UINT8 *)"021", &isoMsg);			  // POS : Magnetic Strip(02), PIN Entry Capability(1)
	(void)SIPA_ISO8583_MSG_SetField_Str(24, (const ISO_UINT8 *)setting.DestNii, &isoMsg); // NII
	(void)SIPA_ISO8583_MSG_SetField_Str(25, (const ISO_UINT8 *)"14", &isoMsg);			  // 00 : Normal PresentMent
#if defined REMOTE_KEY_INJECTION
	(void)SIPA_ISO8583_MSG_SetField_Str(32, (const ISO_UINT8 *)setting.AcquireIIN, &isoMsg); // IIN
#else
	if (strlen(setting.AcquireIIN) != 0)
		(void)SIPA_ISO8583_MSG_SetField_Str(32, (const ISO_UINT8 *)setting.AcquireIIN, &isoMsg);
	else
		(void)SIPA_ISO8583_MSG_SetField_Str(32, (const ISO_UINT8 *)"000000000", &isoMsg);
#endif
	(void)SIPA_ISO8583_MSG_SetField_Str(35, (const ISO_UINT8 *)currentTransaction.Track2, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(41, (const ISO_UINT8 *)config.TerminalNo, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(42, (const ISO_UINT8 *)config.MerchantNo, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(49, (const ISO_UINT8 *)"364", &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Bin(52, (const ISO_UINT8 *)currentTransaction.PinBlock, 8, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(53, (const ISO_UINT8 *)SecRelControlInfo, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Str(90, (const ISO_UINT8 *)bit90, &isoMsg);
	//(void)SIPA_ISO8583_MSG_SetField_Str(100, (const ISO_UINT8 *)iin, &isoMsg);
	(void)SIPA_ISO8583_MSG_SetField_Bin(128, asciiMac, 8, &isoMsg);

	/* pack ISO message */
	SIPA_ISO8583_MSG_Pack(&isoHandler, &isoMsg, packBufTemp, &packedSize);

	/* Create MAC */
	result = pedGetMacAscii(TAK_INDEX, 16, packBufTemp, packedSize - 8, (char*) asciiMac);

	/* pack ISO message Again */
	(void)SIPA_ISO8583_MSG_SetField_Bin(128, asciiMac, 8, &isoMsg);
	SIPA_ISO8583_MSG_Pack(&isoHandler, &isoMsg, packBufTemp, &packedSize);

	/** dump */
	SIPA_ISO8583_MSG_Dump(&isoHandler, &isoMsg, dump);
	TraceTxt(dump);

	/* free ISO message */
	SIPA_ISO8583_MSG_Free(&isoMsg);

	memset(packBuf, 0x00, MAX_LEN_DATA);

	/* create heaer */
	val = F_STR_ATOI(setting.DestNii, 10);
	memset(nii, 0x00, sizeof(nii));
	memcpy(nii, (unsigned char *)&val, 2);
	packBuf[2] = 0x60;
	packBuf[3] = nii[1]; // 0x01;
	packBuf[4] = nii[0]; // 0x18;
	packBuf[5] = 0x00;
	packBuf[6] = 0x00;

	memcpy(packBuf + 7, packBufTemp, packedSize);
	packedSize += 5;

	packBuf[0] = packedSize / 256;
	packBuf[1] = packedSize % 256;

	result = packedSize + 2;
	return result;
}

static int parseRefahiInquiryTransaction(unsigned char *packBuf)
{
	int result = 91;
	SIPA_ISO8583_HANDLER isoHandler;
	SIPA_ISO8583_MSG isoMsg;
	ISO_UINT16 packedSize;
	ISO_UINT8 packBufTemp[MAX_LEN_DATA];
	char dump[MAX_LEN_DATA];

	packedSize = packBuf[0] * 256 + packBuf[1]; // 485
	packedSize = packedSize - 5;				// without header
	memset(packBufTemp, 0x00, sizeof(packBufTemp));
	memcpy(packBufTemp, packBuf + 7, packedSize);

	/* get ISO-8583 handler */
	SIPA_ISO8583_DEFS_GetHandler(&isoHandler);

	/* initialise ISO message */
	SIPA_ISO8583_MSG_Init(NULL, 0, &isoMsg);

	/* unpack ISO message */
	(void)SIPA_ISO8583_MSG_Unpack(&isoHandler, packBufTemp, packedSize, &isoMsg);

	SIPA_ISO8583_MSG_Dump(&isoHandler, &isoMsg, dump);
	TraceTxt(dump);

	result = setRrn(&isoMsg);
	if (result != SDK_OK)
		return result;

	//processField48(&isoMsg);

	result = checkMacReturn(&isoMsg, packBufTemp, TAK_INDEX, packedSize);
	if (result != SDK_OK)
		return result;

	processField48(&isoMsg);

	result = checkResponseCode(&isoMsg, "parseRefahiInquiryTransaction", 0);
	if (result == 0)
	{

		// Nothing ToDo
		if (SIPA_ISO8583_MSG_HaveField(5, &isoMsg)) // RRN
		{
			unsigned char *extractPointer = NULL;

			SIPA_ISO8583_MSG_GetField_Str(5, &isoMsg, &extractPointer);
			strcpy(faraBasket.cPrice, (const char *)extractPointer);
			TraceTxt("FaraBasket CPRICE: %s", faraBasket.cPrice);
		}
		else
		{
			CLRBUF(faraBasket.cPrice);
		}

	} // check Field39 is/isn't empty

	/* free ISO message */
	SIPA_ISO8583_MSG_Free(&isoMsg);

	return result;
}
static int parseRefahiPurchaseTransaction(unsigned char *packBuf)
{
	int result = 91;
	SIPA_ISO8583_HANDLER isoHandler;
	SIPA_ISO8583_MSG isoMsg;
	ISO_UINT16 packedSize;
	ISO_UINT8 packBufTemp[MAX_LEN_DATA];
	char dump[MAX_LEN_DATA];

	packedSize = packBuf[0] * 256 + packBuf[1]; // 485
	packedSize = packedSize - 5;				// without header
	memset(packBufTemp, 0x00, sizeof(packBufTemp));
	memcpy(packBufTemp, packBuf + 7, packedSize);

	/* get ISO-8583 handler */
	SIPA_ISO8583_DEFS_GetHandler(&isoHandler);

	/* initialise ISO message */
	SIPA_ISO8583_MSG_Init(NULL, 0, &isoMsg);

	/* unpack ISO message */
	(void)SIPA_ISO8583_MSG_Unpack(&isoHandler, packBufTemp, packedSize, &isoMsg);

	SIPA_ISO8583_MSG_Dump(&isoHandler, &isoMsg, dump);
	TraceTxt(dump);

	result = checkMacReturn(&isoMsg, packBufTemp, TAK_INDEX, packedSize);
	if (result != SDK_OK)
		return result;

	processField48(&isoMsg);

	result = checkResponseCode(&isoMsg, "parseRefahiPurchaseTransaction", 1);
	if (result == 0)
	{
		// Nothing ToDo
	} // check Field39 is/isn't empty

	/* free ISO message */
	SIPA_ISO8583_MSG_Free(&isoMsg);

	return result;
}
static int parseRefahiReverseTransaction(unsigned char *packBuf)
{
	int result = 91;
	SIPA_ISO8583_HANDLER isoHandler;
	SIPA_ISO8583_MSG isoMsg;
	ISO_UINT16 packedSize;
	ISO_UINT8 packBufTemp[MAX_LEN_DATA];
	char dump[MAX_LEN_DATA];

	packedSize = packBuf[0] * 256 + packBuf[1]; // 485
	packedSize = packedSize - 5;				// without header
	memset(packBufTemp, 0x00, sizeof(packBufTemp));
	memcpy(packBufTemp, packBuf + 7, packedSize);

	/* get ISO-8583 handler */
	SIPA_ISO8583_DEFS_GetHandler(&isoHandler);

	/* initialise ISO message */
	SIPA_ISO8583_MSG_Init(NULL, 0, &isoMsg);

	/* unpack ISO message */
	(void)SIPA_ISO8583_MSG_Unpack(&isoHandler, packBufTemp, packedSize, &isoMsg);

	SIPA_ISO8583_MSG_Dump(&isoHandler, &isoMsg, dump);
	TraceTxt(dump);

	result = checkMacReturn(&isoMsg, packBufTemp, TAK_INDEX, packedSize);
	if (result != SDK_OK)
		return result;

	result = checkResponseCode(&isoMsg, "parseRefahiReverseTransaction", 0);
	if (result == 0)
	{
		// Nothing ToDo
	} // check Field39 is/isn't empty

	/* free ISO message */
	SIPA_ISO8583_MSG_Free(&isoMsg);

	return result;
}
/**************************************************************************************/
int tryConnect(int titleId, char *ip, char *port, int useSsl, int *socketId)
{
	int result = 0;
	char _ip[32] = {0};
	u16 _port = 0;

	_port = sdkatoi(port);
	pubRemoveIpAddressLeadingZero(ip, strlen(ip), _ip);

	createPageGeneric(BACKEMPTY, titleId, 20, -1, "", "", "", 0, NULL);

	// drawPageId(titleId, 20/*Connecting ... */, FILE_BACK_EMPTY, 0);
	result = commOpenSocket(_ip, _port, useSsl, 0, socketId);
	TraceTxt("[%d] = commOpenSocket(%s, %d, %d) ==> [%d]", result, _ip, _port, useSsl, *socketId);

	if ((result != SDK_OK) && (setting.connectionType == SOCKET_ROUTE_WIFI))
		return result;

	if (result != SDK_OK)
	{
		int selectedSimIndex = -1;

		if (setting.useSsl)
			commCloseSsl();
		commCloseSocket(&sockFd);

		/*
		 * open airplane
		 *
		 * ret == 0-->open success,
		 * ret != 0-->open fail
		 */
		result = sdkCellularIoctl(DDI_GPRS_CTL_OPEN_AIRPLANE, 0, 0);
		TraceTxt("[%d]=sdkCellularIoctl(DDI_GPRS_CTL_OPEN_AIRPLANE, 0, 0);", result);
		sysSleep(2000);

		/*
		 * close airplane
		 * ret == 0-->open success,
		 * ret != 0-->open fail
		 */
		result = sdkCellularIoctl(DDI_GPRS_CTL_CLOSE_AIRPLANE, 0, 0);
		TraceTxt("[%d]=sdkCellularIoctl(DDI_GPRS_CTL_CLOSE_AIRPLANE, 0, 0);", result);
		sysSleep(10000);

		// Create Again
		result = commSetMode(SOCKET_ROUTE_CELLULAR, selectedSimIndex);
		TraceTxt("*****************************************");
		TraceTxt("***** [%d] = commSetMode(SOCKET_ROUTE_CELLULAR, %d); *****", result, selectedSimIndex);
		TraceTxt("*****************************************");

		result = commCellularConnect();
		TraceTxt("*****************************************");
		TraceTxt("***** [%d] = commCellularConnect(); *****", result);
		TraceTxt("*****************************************");

		result = commOpenSocket(_ip, _port, useSsl, 0, socketId);
		TraceTxt("[%d] = commOpenSocket(%s, %d, %d) ==> [%d]", result, _ip, _port, useSsl, *socketId);

		if (result != SDK_OK)
			return result;
	}

	if (useSsl)
	{
		result = commOpenSsl(*socketId, _ip);
		if (result == -2)
		{
			commCloseSsl();
		}
		if (result < 0)
		{
			commCloseSocket(socketId);
		}
	}
	if (result == 0)
		result = SDK_OK;
	return result;
}
int trxAction(int *socketId, unsigned char *sendData, int sendDataLen, unsigned char *recvData, unsigned short *recvDataLen, int titleId)
{
	int result = SDK_OK;
	int len = 0;
	int lenR = 0;
	unsigned int rcvTimer = 5;

	stSetLinkIcon(TRUE);

	if (currentTransaction.sqlTrx.Status == TS_BUILD_REQUEST)
	{
		SetTrxStatus(TS_BUILD_REQUEST, -1, -1);
	}

	createPageGeneric(BACKEMPTY, titleId, 36, -1, "", "", "", 0, NULL);
	// drawPageId(titleId, 36/*Sending Data ...*/, FILE_BACK_EMPTY, 0);

	result = commSend(socketId, sendData, sendDataLen, COMMU_TIMEOUT);
	TraceTxt("***************** netSend => [%d] *****************", result);
	if (result <= 0)
	{
		sysBeepErr();
		createPageGeneric(BACKEMPTY, titleId, 127, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		// drawPageId(titleId, 127/*Connection Failed*/, FILE_BACK_EMPTY, MESSAGE_TIMEOUT);
		if (setting.useSsl)
			commCloseSsl();
		commCloseSocket(socketId);
		stSetLinkIcon(FALSE);
		return SDK_COMM_SEND_ERR;
	}

	TraceExt(sendData, sendDataLen, "### [SEND]::LEN[%d]", sendDataLen);

	if (currentTransaction.sqlTrx.Status == TS_REQUEST_SEND)
	{
		SetTrxStatus(TS_REQUEST_SEND, -1, -1);
	}

	createPageGeneric(BACKEMPTY, titleId, 37, -1, "", "", "", 0, NULL);
	// drawPageId(titleId, 37/*Receiving Data ...*/, FILE_BACK_EMPTY, 0);

	sysTimerSet(rcvTimer, COMMU_TIMEOUT);
	len = 2;
	while (1)
	{
		lenR = commRecv(socketId, recvData, len);
		// TraceTxt("### sdkNetSocketRecv::len[%d]lenR[%d]", len, lenR);

		// if (lenR == 0)
		// {
		// 	TraceTxt("### CommRxd_Api result is ZERO!");
		// 	break;
		// }
		if (result < 0)
		{
			sysSleep(100);
			continue;
		}

		if (lenR == len)
			break;

		// sysSleep(500);

		if (sysTimerCheck(rcvTimer) <= 0)
		{
			TraceTxt("### Timeout Expired!");
			break;
		}

	} // while (1)

	TraceTxt("### sdkNetSocketRecv::len[%d]lenR[%d]", len, lenR);
	if (lenR != len)
	{
		sysBeepErr();
		createPageGeneric(BACKEMPTY, titleId, 127, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		// drawPageId(titleId, 127/*Connection Failed*/, FILE_BACK_EMPTY, MESSAGE_TIMEOUT);
		if (setting.useSsl)
			commCloseSsl();
		commCloseSocket(socketId);
		stSetLinkIcon(FALSE);
		return SDK_COMM_RECV_ERR;
	}

	len = recvData[0] * 256 + recvData[1];
	TraceTxt("OTHER ==>> len[%d]", len);
	TraceExt(recvData, 2, "### RECV_LEN is [%d] len is [%d]", lenR, len);

	sysTimerSet(rcvTimer, COMMU_TIMEOUT);
	lenR = 0;
	while (1)
	{
		// ToDo : result = netRecv(recvData+2+lenR, len-lenR, 0);
		result = commRecv(socketId, recvData + 2 + lenR, len - lenR);
		// TraceTxt("### CommRxd_Api::len[%d]result[%d]", len, result);

		// if (result == 0)
		// {
		// 	TraceTxt("### CommRxd_Api result is ZERO!");
		// 	break;
		// }
		if (result < 0)
		{
			sysSleep(100);
			continue;
		}

		lenR += result;
		// TraceTxt("### sdkNetSocketRecv::len[%d]lenR[%d]", len, lenR);
		if (lenR == len)
			break;

		if (sysTimerCheck(rcvTimer) <= 0)
		{
			TraceTxt("### Timeout Expired!");
			break;
		}

	} // while (1)

	if (lenR != len)
	{
		sysBeepErr();
		createPageGeneric(BACKEMPTY, titleId, 127, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		// drawPageId(titleId, 127/*Connection Failed*/, FILE_BACK_EMPTY, MESSAGE_TIMEOUT);
		if (setting.useSsl)
			commCloseSsl();
		commCloseSocket(socketId);
		stSetLinkIcon(FALSE);
		return SDK_COMM_RECV_ERR;
	}

	*recvDataLen = len + 2;
	TraceExt(recvData, *recvDataLen, "### RECV_DATA(%d)", *recvDataLen);
	// ToDo : commCloseSocket(socketId);

	if ((*recvDataLen) <= 0 || (*recvDataLen) >= 1024)
	{
		stSetLinkIcon(FALSE);
		return SDK_COMM_ERR;
	}

	stSetLinkIcon(FALSE);
	return SDK_OK;
}
/**************************************************************************************/
int doTransaction(TransactionType tt)
{
	int result = 91;
	int packetLen = 0;
	unsigned short recvLen = 0;
	unsigned char pack[MAX_LEN_DATA] = {0};
	unsigned char recv[MAX_LEN_DATA] = {0};
	int titleId = 0;
	char serialNo[32] = {0};
	int useSsl = setting.useSsl;

	TraceTxt("START Transaction(%d)", tt);
	pubReadSerialNo(serialNo, sizeof(serialNo));

	switch (tt)
	{
	case TT_BALANCE:
		titleId = 2; // Balance
		break;
	case TT_PURCHASE:
		titleId = 3; // Purchase
		break;
	case TT_BILL_PAYMENT:
		titleId = 56; // Bill Payment
		break;
	case TT_VOUCHER:
		titleId = 64; // Voucher Charge
		break;
	case TT_TOPUP:
		titleId = 65; // Topup Charge
		break;
	case TT_APPROVE:
		titleId = 35; // Settlement
		break;
	case TT_REVERSE:
		titleId = 149; // Reversal
		break;
	case TT_LOGON:
		titleId = 288; // Initial Config
		break;
	case TT_CONFIG:
		titleId = 195; // Merchant Inf
		break;
	case TT_LOGON_RKI1:
	case TT_LOGON_RKI2:
	case TT_LOGON_RKI3:
		titleId = 197; // Key Injection
		break;

	case TT_KAHROBA_PURCHASE:
		titleId = 3;
		break;

	case TT_KAHROBA_BALANCE:
		titleId = 2;
		break;

	case TT_KAHROBA_APPROVE:
		titleId = 35; // Settlement
		break;

	default:
		break;

	} // switch (tt)

	if (sockFd < 0)
	{
		result = tryConnect(titleId, setting.SWIP, setting.SWPort, useSsl, &sockFd);
		if (result != SDK_OK)
			return SDK_COMM_CON_ERR;
	}

	memset(pack, 0x00, sizeof(pack));
	memset(recv, 0x00, sizeof(recv));

	switch (tt)
	{
	/*+++++++++++++++++++++++++++++++++*/
	case TT_BALANCE:
	{

		titleId = 2; // Balance
		strcpy(currentTransaction.sqlTrx.ProcessCode, PRC_BALANCE_INQUIRY_PNA);
		strcpy(currentTransaction.MTI, "0100");
		setCommonLtv(serialNo, PNA_APP_VERSION, 0 /*language*/, currentTransaction.PrivateData);
		packetLen = getBalanceTransaction(pack);
		TraceTxt("getBalanceTransaction(%d)", packetLen);
		break;
	}
	/*+++++++++++++++++++++++++++++++++*/
	case TT_PURCHASE:
	{
		titleId = 3; // Purchase
		strcpy(currentTransaction.sqlTrx.ProcessCode, PRC_PURCHASE_PNA);
		strcpy(currentTransaction.MTI, "0200");
		setCommonLtv(serialNo, PNA_APP_VERSION, 0 /*language*/, currentTransaction.PrivateData);
		packetLen = getPurchaseTransaction(pack);
		TraceTxt("getPurchaseTransaction(%d)", packetLen);
		SetTrxStatus(TS_START, -1, -1);
		break;
	}
	/*+++++++++++++++++++++++++++++++++*/
	case TT_KAHROBA_PURCHASE:
	{
		titleId = 3; // Purchase
		strcpy(currentTransaction.sqlTrx.ProcessCode, PRC_KAHROBA_PURCHASE_PNA);
		strcpy(currentTransaction.MTI, "0200");
		setCommonLtv(serialNo, PNA_APP_VERSION, 0 /*language*/, currentTransaction.PrivateData);
		packetLen = getKahrobaPurchaseTransaction(pack);
		TraceTxt("After getKahrobaPurchaseTransaction");
		TraceTxt("getPurchaseTransaction(%d)", packetLen);
		SetTrxStatus(TS_START, -1, -1);
		break;
	}
	/*+++++++++++++++++++++++++++++++++*/
	case TT_KAHROBA_BALANCE:
	{
		titleId = 3; // Purchase
		strcpy(currentTransaction.sqlTrx.ProcessCode, PRC_KAHROBA_BALANCE_PNA);
		strcpy(currentTransaction.MTI, "0100");
		setCommonLtv(serialNo, PNA_APP_VERSION, 0 /*language*/, currentTransaction.PrivateData);
		packetLen = getKahrobaBalanceTransaction(pack);
		TraceTxt("After getKahrobaPurchaseTransaction");
		TraceTxt("getPurchaseTransaction(%d)", packetLen);
		break;
	}
	/*+++++++++++++++++++++++++++++++++*/
	case TT_KAHROBA_APPROVE:
	{
		titleId = 35; // Settlement
		packetLen = getApproveKahrobaPurchaseTransaction(pack);
		TraceTxt("getApproveTransaction(%d)", packetLen);
		break;
	}
	/*+++++++++++++++++++++++++++++++++*/
	case TT_BILL_PAYMENT:
	{
		titleId = 56; // Bill Payment
		strcpy(currentTransaction.sqlTrx.ProcessCode, PRC_BILL_PAYMENT_PNA);
		strcpy(currentTransaction.MTI, "0200");
		setBillLtv(serialNo, PNA_APP_VERSION, 0 /*language*/, currentTransaction.sqlTrx.BillId, currentTransaction.sqlTrx.PaymentId, currentTransaction.PrivateData);
		packetLen = getBillPaymentTransaction(pack);
		TraceTxt("getBillPaymentTransaction(%d)", packetLen);
		SetTrxStatus(TS_START, -1, -1);
		break;
	}
	/*+++++++++++++++++++++++++++++++++*/
	case TT_VOUCHER:
	{
		titleId = 64; // Voucher Charge
		strcpy(currentTransaction.sqlTrx.ProcessCode, PRC_VOUCHER_PNA);
		strcpy(currentTransaction.MTI, "0200");
		setVoucherLtv(serialNo, PNA_APP_VERSION, 0 /*language*/, currentTransaction.sqlTrx.BillId, currentTransaction.PrivateData);
		packetLen = getVoucherTransaction(pack);
		TraceTxt("getVoucherTransaction(%d)", packetLen);
		SetTrxStatus(TS_START, -1, -1);
		break;
	}
	/*+++++++++++++++++++++++++++++++++*/
	case TT_TOPUP:
	{
		titleId = 65; // Topup Charge
		strcpy(currentTransaction.sqlTrx.ProcessCode, PRC_TOPUP_PNA);
		strcpy(currentTransaction.MTI, "0200");
		setTopupLtv(serialNo, PNA_APP_VERSION, 0 /*language*/, currentTransaction.sqlTrx.BillId, currentTransaction.sqlTrx.CellphonNumber, currentTransaction.PrivateData);
		packetLen = getTopupTransaction(pack);
		TraceTxt("getTopupTransaction(%d)", packetLen);
		SetTrxStatus(TS_START, -1, -1);
		break;
	}
	/*+++++++++++++++++++++++++++++++++*/
	case TT_APPROVE:
	{
		titleId = 35; // Settlement
		packetLen = getApproveTransaction(pack);
		TraceTxt("getApproveTransaction(%d)", packetLen);
		break;
	}
	/*+++++++++++++++++++++++++++++++++*/
	case TT_REVERSE:
	{
		titleId = 149; // Reversal
		packetLen = getReverseTransaction(pack);
		TraceTxt("getReverseTransaction(%d)", packetLen);
		break;
	}
	/*+++++++++++++++++++++++++++++++++*/
	case TT_LOGON:
	{
		char privateData[128] = {0};

		titleId = 165; // Key Exchange
		setCommonLtv(serialNo, PNA_APP_VERSION, 0 /*language*/, privateData);
		TraceTxt("LOGON TLV(%s)", privateData);
		packetLen = getLogonTransaction(privateData, pack);
		TraceTxt("getLogonTransaction[%d]\r\n", packetLen);

		break;
	}
	/*+++++++++++++++++++++++++++++++++*/
	case TT_CONFIG:
	{
		char privateData[128] = {0};
		titleId = 195; // Get Merchant Inf.
		setCommonLtv(serialNo, PNA_APP_VERSION, 0 /*language*/, privateData);
		packetLen = getConfigTransaction(privateData, pack);
		TraceTxt("getConfigTransaction[%d]\r\n", packetLen);
		break;
	}
	/*+++++++++++++++++++++++++++++++++*/
	case TT_LOGON_RKI1:
	{
		char privateData[128] = {0};

		titleId = 418; // Key Injection - First Step
		setCommonLtv(serialNo, PNA_APP_VERSION, 0 /*language*/, privateData);
		TraceTxt("LOGON_RKI#1 TLV(%s)", privateData);
		packetLen = getLogonRki1Transaction(privateData, pack);
		TraceTxt("getLogonTransactionRKI#1[%d]\r\n", packetLen);

		break;
	}
	/*+++++++++++++++++++++++++++++++++*/
	case TT_LOGON_RKI2:
	{
		char privateData[128] = {0};

		titleId = 419; // Key Injection - Second Step
		setCommonLtv(serialNo, PNA_APP_VERSION, 0 /*language*/, privateData);
		TraceTxt("LOGON_RKI#2 TLV(%s)", privateData);
		packetLen = getLogonRki2Transaction(privateData, pack);
		TraceTxt("getLogonTransactionRKI#2[%d]\r\n", packetLen);

		break;
	}
	/*+++++++++++++++++++++++++++++++++*/
	case TT_LOGON_RKI3:
	{
		char privateData[128] = {0};

		titleId = 420; // Key Injection - Third Step
		setCommonLtv(serialNo, PNA_APP_VERSION, 0 /*language*/, privateData);
		TraceTxt("LOGON_RKI#3 TLV(%s)", privateData);
		packetLen = getLogonRki3Transaction(privateData, pack);
		TraceTxt("getLogonTransaction[%d]RKI#3\r\n", packetLen);

		break;
	}
	/*+++++++++++++++++++++++++++++++++*/
	case TT_REFAHI_INQUIRY:
	{
		strcpy(currentTransaction.sqlTrx.ProcessCode, "690002");
		strcpy(currentTransaction.MTI, "0100");
		setRefahiLtvInquiry(serialNo, PNA_APP_VERSION, 0 /*language*/, currentTransaction.PrivateData);
		packetLen = getRefahiInquiryTransaction(pack);
		TraceTxt("getPurchaseTransaction(%d)", packetLen);
		break;
	}
	/*+++++++++++++++++++++++++++++++++*/
	case TT_REFAHI_PURCHASE:
	{
		strcpy(currentTransaction.sqlTrx.ProcessCode, "690002");
		strcpy(currentTransaction.MTI, "0200");
		TraceTxt("Fara BILL ID: %s",  currentTransaction.sqlTrx.BillId);
		setRefahiLtvPurchase(serialNo, PNA_APP_VERSION, 0 /*language*/, currentTransaction.sqlTrx.BillId, currentTransaction.PrivateData);
		packetLen = getRefahiPurchaseTransaction(pack);
		TraceTxt("getPurchaseTransaction(%d)", packetLen);
		SetTrxStatus(TS_START, -1, -1);

		break;
	}
	/*+++++++++++++++++++++++++++++++++*/
	case TT_REFAHI_REVERSE:
	{
		strcpy(currentTransaction.sqlTrx.ProcessCode, "690002");
		//		strcpy(currentTransaction.MTI, "0120");
		//		setRefahiLtv(serialNo, APAPP_VERSION, 0/*language*/, currentTransaction.PrivateData);
		strcpy(currentTransaction.PrivateData, "");
		packetLen = getRefahiReverseTransaction(pack);
		TraceTxt("getRefahiReverseTransaction(%d)", packetLen);
		break;
	}
	/*+++++++++++++++++++++++++++++++++*/
	case TT_REFAHI_INQUIRY_REVERSE:
	{
		strcpy(currentTransaction.sqlTrx.ProcessCode, "690002");
		//		strcpy(currentTransaction.MTI, "0120");
		//		setRefahiLtv(serialNo, APAPP_VERSION, 0/*language*/, currentTransaction.PrivateData);
		strcpy(currentTransaction.PrivateData, "");
		packetLen = getRefahiReversInquiryTransaction(pack);
		TraceTxt("getRefahiReverseTransaction(%d)", packetLen);
		break;
	}

	default:
		break;
		/*+++++++++++++++++++++++++++++++++*/
	} // switch (tt)

	if (packetLen <= 0)
		return SDK_TRX_ERR;

	/*+++++++++++++++++++++++++++++++++*/
	result = trxAction(&sockFd, pack, packetLen, recv, &recvLen, titleId);
	TraceTxt("########### trxAction::recvLen[%d]result[%d] ###########", recvLen, result);
	/*+++++++++++++++++++++++++++++++++*/

	if (recvLen > 0)
	{
		switch (tt)
		{

		case TT_BALANCE:
		{
			result = parseBalanceTransaction(recv);
			TraceTxt("parseBalanceTransaction(%s):%d", currentTransaction.sqlTrx.RRN, result);
			break;
		}
		/*+++++++++++++++++++++++++++++++++*/
		case TT_PURCHASE:
		{
			SetTrxStatus(TS_REQUEST_RECIEVE, 1, -1);
			result = parsePurchaseTransaction(recv);
			TraceTxt("parsePurchaseTransaction(%s):%d", currentTransaction.sqlTrx.RRN, result);
			SetTrxStatus(currentTransaction.sqlTrx.Status, 1, result);
			break;
		}
		/*+++++++++++++++++++++++++++++++++*/
		case TT_KAHROBA_PURCHASE:
		{
			SetTrxStatus(TS_REQUEST_RECIEVE, 1, -1);
			result = parseKahrobaPurchaseTransaction(recv);
			TraceTxt("parseKahrobaPurchaseTransaction(%s):%d", currentTransaction.sqlTrx.RRN, result);
			SetTrxStatus(currentTransaction.sqlTrx.Status, 1, result);
			break;
		}
		/*+++++++++++++++++++++++++++++++++*/
		case TT_KAHROBA_BALANCE:
		{
			result = parseKahrobaBalanceTransaction(recv);
			TraceTxt("parseKahrobaBalanceTransaction(%s):%d", currentTransaction.sqlTrx.RRN, result);

			break;
		}
		/*+++++++++++++++++++++++++++++++++*/
		case TT_KAHROBA_APPROVE:
		{
			result = parseApproveKahrobaPurchaseTransaction(recv);
			TraceTxt("parseApproveTransaction(%s):%d", currentTransaction.sqlTrx.RRN, result);
			if ((result == 0) || (result == 2) ||
				(result == 25) || (result == 34) ||
				(result == 9) || (result == 12) ||
				(result == 77) || (result >= 80))
			{
				SetTrxStatus(currentTransaction.sqlTrx.Status, -1, -1); // TS_REQUEST_SUCCEED_FINALIZED
				pubAddTransaction(currentTransaction.sqlTrx);
				pubRemoveTempTrx();
			}
			break;
		}
		/*+++++++++++++++++++++++++++++++++*/
		case TT_BILL_PAYMENT:
		{
			SetTrxStatus(TS_REQUEST_RECIEVE, 1, -1);
			result = parseBillPaymentTransaction(recv);
			TraceTxt("parsePaymentTransaction(%s):%d", currentTransaction.sqlTrx.RRN, result);
			SetTrxStatus(currentTransaction.sqlTrx.Status, 1, result);
			break;
		}
		/*+++++++++++++++++++++++++++++++++*/
		case TT_VOUCHER:
		{
			SetTrxStatus(TS_REQUEST_RECIEVE, 1, -1);
			result = parseVoucherTransaction(recv);
			TraceTxt("parseVoucherTransaction(%s):%d", currentTransaction.sqlTrx.RRN, result);
			SetTrxStatus(currentTransaction.sqlTrx.Status, 1, result);
			break;
		}
		/*+++++++++++++++++++++++++++++++++*/
		case TT_TOPUP:
		{
			SetTrxStatus(TS_REQUEST_RECIEVE, 1, -1);
			result = parseTopupTransaction(recv);
			TraceTxt("parseTopupTransaction(%s):%d", currentTransaction.sqlTrx.RRN, result);
			SetTrxStatus(currentTransaction.sqlTrx.Status, 1, result);
			break;
		}
		/*+++++++++++++++++++++++++++++++++*/
		case TT_APPROVE:
		{
			result = parseApproveTransaction(recv);
			TraceTxt("parseApproveTransaction(%s):%d", currentTransaction.sqlTrx.RRN, result);
			if ((result == 0) || (result == 2) ||
				(result == 25) || (result == 34) ||
				(result == 9) || (result == 12) ||
				(result == 77) || (result >= 80))
			{
				SetTrxStatus(currentTransaction.sqlTrx.Status, -1, -1); // TS_REQUEST_SUCCEED_FINALIZED
				pubAddTransaction(currentTransaction.sqlTrx);
				pubRemoveTempTrx();
			}
			break;
		}
		/*+++++++++++++++++++++++++++++++++*/
		case TT_REVERSE:
		{
			result = parseReverseTransaction(recv);
			TraceTxt("parseReverseTransaction(%s):%d", currentTransaction.sqlTrx.RRN, result);
			if ((result == 0) || (result == 2) ||
				(result == 25) || (result == 34) ||
				(result == 9) || (result == 12) ||
				(result == 77) || (result >= 80))
			{
				SetTrxStatus(currentTransaction.sqlTrx.Status, -1, -1); // TS_REQUEST_REVERSE_FINALIZED
				// DoNot Add Failed : pubAddTransaction(currentTransaction.sqlTrx);
				pubRemoveTempTrx();
			}
			break;
		}
		/*+++++++++++++++++++++++++++++++++*/
		case TT_LOGON:
		{
			result = parseLogonTransaction(recv);
			TraceTxt("parseLogonTransaction[%d]", result);
			break;
		}
		/*+++++++++++++++++++++++++++++++++*/
		case TT_CONFIG:
		{
			result = parseConfigTransaction(recv);
			TraceTxt("parseConfigTransaction[%d]", result);
			break;
		}
		/*+++++++++++++++++++++++++++++++++*/
		case TT_LOGON_RKI1:
		{
			result = parseLogonRki1Transaction(recv);
			TraceTxt("parseLogonRki1Transaction[%d]", result);
			break;
		}
		/*+++++++++++++++++++++++++++++++++*/
		case TT_LOGON_RKI2:
		{
			result = parseLogonRki2Transaction(recv);
			TraceTxt("parseLogonRki2Transaction[%d]", result);
			break;
		}
		/*+++++++++++++++++++++++++++++++++*/
		case TT_LOGON_RKI3:
		{
			result = parseLogonRki3Transaction(recv);
			TraceTxt("parseLogonRki3Transaction[%d]", result);
			break;
		}
			/*+++++++++++++++++++++++++++++++++*/
		case TT_REFAHI_INQUIRY:
		{
			result = parseRefahiInquiryTransaction(recv);
			TraceTxt("parseRefahiInquiryTransaction(%s):%d", currentTransaction.sqlTrx.RRN, result);
			break;
		}
		/*+++++++++++++++++++++++++++++++++*/
		case TT_REFAHI_PURCHASE:
		{
			// TS_REQUEST_HAVE_RESPONSE
			SetTrxStatus(TS_REQUEST_RECIEVE, 1, -1);
			result = parseRefahiPurchaseTransaction(recv);
			TraceTxt("parseRefahiPurchaseTransaction(%s):%d", currentTransaction.sqlTrx.RRN, result);
			SetTrxStatus(currentTransaction.sqlTrx.Status, 1, result);

			break;
		}
		/*+++++++++++++++++++++++++++++++++*/
		case TT_REFAHI_REVERSE:
		{

			result = parseRefahiReverseTransaction(recv);
			TraceTxt("parseRefahiReverseTransaction(%s):%d", currentTransaction.sqlTrx.RRN, result);
			break;
		}
		/*+++++++++++++++++++++++++++++++++*/
		case TT_REFAHI_INQUIRY_REVERSE:
		{

			result = parseRefahiReverseTransaction(recv);
			TraceTxt("parseRefahiReverseTransaction(%s):%d", currentTransaction.sqlTrx.RRN, result);
			break;
		}
		/*+++++++++++++++++++++++++++++++++*/
		
		default:
			break;
			/*+++++++++++++++++++++++++++++++++*/
		} // switch (tt)
	}

	// if (useSsl)	commCloseSsl();
	// commCloseSocket(&socketId);

	closePreInitializedSocket();

	return result;
}
/**************************************************************************************/
void testTrx(void)
{
	char buffer[2048] = {0};
	int len = getKahrobaPurchaseTransaction(buffer);
	TraceExt(buffer, len, "len is %d", len);
	LOG_D_HEX("buf", buffer, sizeof(buffer));

	//len = getKahrobaPurchaseTransaction2(buffer);
	//TraceExt(buffer, len, "len is %d", len);
}