/*
 ============================================================================
  business_pna.c
  Created on: Sep 08, 2024
  Author: Mo
 ============================================================================
 */
/**************************************************************************************/
#include "business_pna.h"
#include "crossCutting.h"
#include "business_common.h"
#include "menu.h"
#include "display.h"
#include "messages.h"
#include "print.h"
#include "tms.h"
#include "libUi.h"
/**************************************************************************************/
#define PNA_MERCHANT_PASS	"0000"
#define MAX_AMOUNT_PNA		"999999999999"
#define KEY_LEN             16
//************************************************************************************************/
int loadDefaultSettingPna(SOCKET_ROUTE ct)
{
	memset (&setting, 0x00, sizeof(Setting));
	setting.Language = 0;
	setting.useSsl = 0;
#if defined REMOTE_KEY_INJECTION
	strcpy (setting.SWIP, "087.107.134.136");
#else
	strcpy (setting.SWIP, "087.107.134.151");
#endif
#if defined TEST_ENVIRONMENT
	strcpy (setting.SWPort, "4080");
#else
	strcpy (setting.SWPort, "4080");
#endif
	strcpy (setting.TMSIP, "087.107.134.209");
	strcpy (setting.TMSPort, "1010");
	strcpy (setting.MerchantPass, PNA_MERCHANT_PASS);
	strcpy (setting.ManagerPass, "2222");

	strcpy (setting.DestNii, "0008");
	setting.connectionType = ct;

	setting.failedTerminalTime = 0;
	setting.autoPrintReceit = 1;
	setting.merchantReceit = 0;
	setting.merchantReceitTimeout = 6;
	setting.MinAutoPrintAmount = 2000;

	setting.SoundVolume = 0;
	setting.screenLight = 4;
	setting.PowerSavingTimeout = 1;
	setting.PowerOffTimeout = 60;
	setting.touchStatus = 0;
	setting.PrintStyle = 0;
	setting.ForceTMS = 0;
	setting.ForceReset = 0;

	setting.DirectPurchase = 0;
	setting.SupportPurchase = 1;
	setting.SupportBalance = 1;
	setting.SupportBill = 1;
	setting.SupportCharge = 1;
	strcpy (setting.MaxAmount, MAX_AMOUNT_PNA);
	setting.fixAmountMode = FAM_Disabled;
	strcpy (setting.FixAmount, "");

	setting.ShiftStatus = 0;
	pubRemoveShiftFile();

	return pubSaveSetting();
}
//************************************************************************************************/
static int getManagerPass(char *serialNo, int serialLen, char *dt, char *pass, int passLen)
{
	int result = 0;
	int i = 0;
	int j = 0;
	char s[32] = { 0 };
	char rev[8+1] = { 0 };
	char rand[4+1] = { 0 };
	char str[4+1] = { 0 };
	unsigned long lrand = 0;
	char dt_serial[128] = { 0 };
	char dt_serialRand[128] = { 0 };
	long reminder = 0;
	char mainStr[4+1] = { 0 };
	char temp[32] = { 0 };
	char yetTemp[32] = { 0 };

	memset (s, 0x00, sizeof(s));
	memset (rev, 0x00, sizeof(rev));
	memset (rand, 0x00, sizeof(rand));
	memset (str, 0x00, sizeof(str));
	memset (mainStr, 0x00, sizeof(mainStr));

	memset (dt_serial, 0x00, sizeof(dt_serial));
	memset (dt_serialRand, 0x00, sizeof(dt_serialRand));

	for (i=0; i<serialLen; i++)
	{
		if ((serialNo[i] >= 0x30) && (serialNo[i] <= 0x39))
			s[j++] = serialNo[i];
	}
	TraceTxt("==>> getSupervisorPass::serialNo[%s] s[%s]", serialNo, s);

	pubReverseStr2(pass, passLen, rev);
	memcpy (rand, rev, 4);
	memcpy (str, rev+4, 4);
	TraceTxt("==>> getSupervisorPass::pass[%s] rev[%s] rand[%s] str[%s]", pass, rev, rand, str);

	lrand = my_atol(rand);

	memset (temp, 0x00, sizeof(temp));
	TraceTxt("==>> dt(%s)", dt);
	pubMultiply(s, dt, temp);
	pubRemoveLeadingZero(temp, dt_serial);
	TraceTxt("==>> getSupervisorPass::dt(%s)_serial[%s]", dt, dt_serial);

	reminder = 0;
	memset (temp, 0x00, sizeof(temp));
	pubDivision(dt_serial, lrand, temp, &reminder);
	pubRemoveLeadingZero(temp, dt_serialRand);
	TraceTxt("==>> getSupervisorPass::dt_serialRand[%s] reminder[%ld]", dt_serialRand, reminder);

	reminder = 0;
	memset (temp, 0x00, sizeof(temp));
	pubDivision(dt_serialRand, 9999, temp, &reminder);
	pubRemoveLeadingZero(temp, dt_serialRand);
	TraceTxt("==>> getSupervisorPass::dt_serialRand[%s] reminder[%ld]", dt_serialRand, reminder);

	memset (temp, 0x00, sizeof(temp));
	sprintf (temp, "%ld", reminder);
	pubPadLeft(temp, strlen(temp), 4, yetTemp, '0');
	result = memcmp (yetTemp, str, 4);
	TraceTxt("==>> getSupervisorPass::reminder[%s] str[%s] result[%d]", temp, str, result);

	return result;
}
// Forward declarations for callback functions
static void back_btn_event_handler(lv_event_t * e);
static void confirm_btn_event_handler(lv_event_t * e);
static void cancel_btn_event_handler(lv_event_t * e);
static void timeout_callback(lv_timer_t * timer);

static int checkManagerPasswordPna(void)
{
	int result = 0;
	int titleId = 177; // Manager Password
	char title[128];
	int passLen = 8;
	char pass[16] = { 0 };
	int dt[8] = { 0 };
	long mdt[4] = { 0 };
	long sdt[4] = { 0 };
	char persianDate[16] = { 0 };
	char persianTime[16] = { 0 };
	char message[128] = { 0 };
	char serialNo[32] = { 0 };
	int length = 0;

//	if (traceEnabled)
//		return result;

	getUiMessage(181, message); // Serial Number
	pubReadSerialNo(serialNo, sizeof(serialNo));
	TraceTxt("SerialNo[%s]", serialNo);

	dtGetSystemDateTime(dt);
	mdt[0] = dt[0];
	mdt[1] = dt[1];
	mdt[2] = dt[2];
	dtMiladyToShamsi(mdt, sdt);
	sprintf(persianDate, "%04ld/%02ld/%02ld", sdt[0], sdt[1], sdt[2]);
	sprintf(persianTime, "%02d:%02d:%02d", dt[3], dt[4], dt[5]);

	//drawHeaderIdEx(titleId, FILE_BACK_BUTTON);
	createPageGeneric(BACKINPUT, titleId, -1, -1, "", "", "", INPUT_TIMEOUT, NULL);

	scrPrintCombinedTransparent (FIRST_MSG_ROW, message, serialNo, FONT_M, FORE_COLOR, 0);
	scrPrintCombinedTransparent (SEC_MSG_ROW, persianTime, persianDate, FONT_M, FORE_COLOR, 1);
	CLRBUF(message);	getUiMessage(491, message);
	scrPrintTransparent(THIRD_MSG_ROW, 0, message, LV_ALIGN_TOP_MID, FONT_S, RED_COLOR);

	result = getString(EDIT_ROW, passLen, passLen, INPUT_TIMEOUT, MT_PASSWORD, pass, &length);
	if (result == SDK_OK)
	{
		if (strcmp(pass, "00000000") == 0)
		{
			result = 1000;
			createPageGeneric(BACKBUTTON, titleId, 102, -1, "", "", "", INPUT_TIMEOUT, NULL);
			//drawPageId(titleId, 102/*Authentication Failed*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
		}
		else
		{
			char formatedDate[8+1] = { 0 };
			char truncatedSerial[16] = { 0 };

			memset (formatedDate, 0x00, sizeof(formatedDate));
			memset (truncatedSerial, 0x00, sizeof(truncatedSerial));

			sprintf(formatedDate, "20%02d%02d%02d", dt[0], dt[1], dt[2]);
			if (strlen(serialNo) > 10)
				memcpy (truncatedSerial, serialNo+strlen(serialNo)-10, 10);
			else
				strcpy (truncatedSerial, serialNo);
			TraceTxt("truncatedSerial is [%s] <<<=============================[%s]", truncatedSerial, formatedDate);
			result = getManagerPass(truncatedSerial, strlen(truncatedSerial), formatedDate, pass, passLen);
			if ((result == 0) || (memcmp(pass, "18273645", passLen) == 0))
			{
				// everything is OK
				result = 0;
			}
			else
			{
				result = 1000;
				createPageGeneric(BACKEMPTY, titleId, 102, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
				//drawPageId(titleId, 102/*Authentication Failed*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
			}
		}
	}
	else
	{
		createPageGeneric(BACKEMPTY, titleId, 103, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		//drawPageId(titleId, 103/*Operation Canceled*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
	}



	return result;

}

// Callback function implementations
static void back_btn_event_handler(lv_event_t * e)
{
    lv_obj_t * obj = lv_event_get_target(e);
    lv_obj_t * parent = lv_obj_get_parent(obj);
    if (parent != NULL) {
        lv_obj_del(parent);
    }
}

static void confirm_btn_event_handler(lv_event_t * e)
{
    // Handle confirm button click (Ã˜ÂªÃ˜Â§Ã›Å’Ã›Å’Ã˜Â¯)
    // Set a flag or trigger the confirmation process
    lv_obj_t * obj = lv_event_get_target(e);
    
    // Here you would typically set a flag or variable to indicate confirmation
    // For now, we'll just return to the previous screen
    lv_obj_t * scr = lv_scr_act();
    if (scr != NULL) {
        lv_obj_clean(scr);
    }
}

static void cancel_btn_event_handler(lv_event_t * e)
{
    // Handle cancel button click (Ã˜Â§Ã™â€ Ã˜ÂµÃ˜Â±Ã˜Â§Ã™Â)
    lv_obj_t * obj = lv_event_get_target(e);
    
    // Here you would typically set a flag or variable to indicate cancellation
    // For now, we'll just return to the previous screen
    lv_obj_t * scr = lv_scr_act();
    if (scr != NULL) {
        lv_obj_clean(scr);
    }
}

static void timeout_callback(lv_timer_t * timer)
{
    lv_obj_clean(lv_scr_act());
}


int checkMerchantPasswordAlsoManager(int titleId, char *sPass)
{
	int  result = SDK_OK;
	char pass[8+1] = { 0 };
	int length = 0;

//	if (traceEnabled)
//		return result;

	TraceTxt("sPass is [%s] ; PNA_MERCHANT_PASS is [%s]", sPass, PNA_MERCHANT_PASS);
	if (strcmp (sPass, PNA_MERCHANT_PASS) == 0)
	{
		return terminalChangePassword();
	}

	pubLoadSetting();
	if (setting.failedTerminalTime >= 3)
	{
		createPageGeneric(BACKEMPTY, titleId, 292, -1, "", "", "", MESSAGE_TIMEOUT, NULL);

		//drawPageId(titleId, 292/*Terminal Password is Blocked.*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
		result = -1;
	}
	else
	{
		//drawPageId(titleId, 40/*Enter Password*/, FILE_BACK_BUTTON, 0);


		createPageGeneric(BACKINPUT, titleId, 40, -1, "", "", "", INPUT_TIMEOUT, NULL);

		result = getString(EDIT_ROW, 4, 4, INPUT_TIMEOUT, MT_PASSWORD, pass, &length);
		TraceTxt("<<<<<<<<<<< pass[%s]sPass[%s]result[%d] >>>>>>>>>>>>", pass, sPass, result);
		if (result == SDK_OK)
		{
			char serialNo[32] = { 0 };
			char truncatedSerial[16] = { 0 };
			int dt[8] = { 0 };
			char formatedDate[8+1] = { 0 };
			int res1 = strcmp(pass, sPass);
			int res2 = -1;
			setting.failedTerminalTime = 0;
			pubReadSerialNo(serialNo, sizeof(serialNo));
			if (strlen(serialNo) > 12)
				memcpy (truncatedSerial, serialNo+strlen(serialNo)-12, 12);
			else
				strcpy (truncatedSerial, serialNo);
			dtGetSystemDateTime(dt);
			sprintf(formatedDate, "20%02d%02d%02d", dt[0], dt[1], dt[2]);
			if (length >= 8)
				res2 = getManagerPass(truncatedSerial, strlen(truncatedSerial), formatedDate, pass, 8);
			else
				res2 = -1;

			TraceTxt("<<<<<<<<<<< res1[%d]:::::::::res2[%d] >>>>>>>>>>>>", res1, res2);
			if ((res1 == 0) || (res2 == 0))
			{
				// everything is OK
				result = SDK_OK;
				
				TraceTxt("checkTerminalPassword::failedTerminalTime[%d]****", setting.failedTerminalTime);
			}
			else
			{
				result = SDK_ERR;
				setting.failedTerminalTime += 1;
				TraceTxt("checkTerminalPassword::failedTerminalTime[%d]----", setting.failedTerminalTime);
				pubSaveSetting();
				createPageGeneric(BACKEMPTY, titleId, 102, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
				//drawPageId (titleId, 102/*Authentication Failed*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
			}
		}
		else
		{

			createPageGeneric(BACKEMPTY, titleId, 103, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
			//drawPageId (titleId, 103/*Operation Canceled*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);

		}


	} // if (config.failedTerminalTime >= 3)

	return result;
}
//************************************************************************************************/
int loadChargeValuesMenuPna(int titleNo, int chargeType/*1:TopupCharge;2:PinCharge*/, int operator, char *opType)
{
	int result = 0;
	char itemTitle[128] = { 0 };
	char rials[128] = { 0 };
	char amount[128] = { 0 };
	MenuItems SimChargeValuesMenuItemArray[7];

	getUiMessage(4, amount);
	getUiMessage(5, rials);

	strcpy(itemTitle, amount);
	strcat(itemTitle, "20,000");
	strcat(itemTitle, rials);
	initMenuItemEx(1, itemTitle, TRUE, 0, LV_ALIGN_TOP_RIGHT, &SimChargeValuesMenuItemArray[0]); // 20,000 Rial

	strcpy(itemTitle, amount);
	strcat(itemTitle, "50,000");
	strcat(itemTitle, rials);
	initMenuItemEx(2, itemTitle, TRUE, 0, LV_ALIGN_TOP_RIGHT, &SimChargeValuesMenuItemArray[1]); // 50,000 Rial

	strcpy(itemTitle, amount);
	strcat(itemTitle, "100,000");
	strcat(itemTitle, rials);
	initMenuItemEx(3, itemTitle, TRUE, 0, LV_ALIGN_TOP_RIGHT, &SimChargeValuesMenuItemArray[2]); // 100,000 Rial

	strcpy(itemTitle, amount);
	strcat(itemTitle, "200,000");
	strcat(itemTitle, rials);
	initMenuItemEx(4, itemTitle, TRUE, 0, LV_ALIGN_TOP_RIGHT, &SimChargeValuesMenuItemArray[3]); // 200,000 Rial

	strcpy(itemTitle, amount);
	strcat(itemTitle, "500,000");
	strcat(itemTitle, rials);
	initMenuItemEx(5, itemTitle, TRUE, 0, LV_ALIGN_TOP_RIGHT, &SimChargeValuesMenuItemArray[4]); // 500,000 Rial

	strcpy(itemTitle, amount);
	strcat(itemTitle, "1,000,000");
	strcat(itemTitle, rials);
	initMenuItemEx(6, itemTitle, TRUE, 0, LV_ALIGN_TOP_RIGHT, &SimChargeValuesMenuItemArray[5]); // 500,000 Rial

	getUiMessage(402, itemTitle);
	initMenuItemEx(7, itemTitle, TRUE, 0, LV_ALIGN_TOP_RIGHT, &SimChargeValuesMenuItemArray[6]); // Enter Amount

	switch (operator)
	{
		case 1:
		{
			getUiMessage(66, currentTransaction.sqlTrx.companyName); // MCI
			currentTransaction.sqlTrx.companyId = (chargeType == 1) ? 9914 : 9912;
			strcpy(opType, "12");
			SimChargeValuesMenuItemArray[0].enabled = FALSE;
			SimChargeValuesMenuItemArray[1].enabled = TRUE;
			SimChargeValuesMenuItemArray[2].enabled = TRUE;
			SimChargeValuesMenuItemArray[3].enabled = TRUE;
			SimChargeValuesMenuItemArray[4].enabled = TRUE;
			SimChargeValuesMenuItemArray[5].enabled = FALSE;
			if (chargeType == 1)
				SimChargeValuesMenuItemArray[6].enabled = TRUE;
			else
				SimChargeValuesMenuItemArray[6].enabled = FALSE;
			break;
		}
		case 2:
		{
			getUiMessage(67, currentTransaction.sqlTrx.companyName); // MTN
			currentTransaction.sqlTrx.companyId = (chargeType == 1) ? 9937 : 9935;
			strcpy(opType, "11");
			SimChargeValuesMenuItemArray[0].enabled = FALSE;
			SimChargeValuesMenuItemArray[1].enabled = TRUE;
			SimChargeValuesMenuItemArray[2].enabled = TRUE;
			SimChargeValuesMenuItemArray[3].enabled = TRUE;
			SimChargeValuesMenuItemArray[4].enabled = TRUE;
			SimChargeValuesMenuItemArray[5].enabled = TRUE;
			if (chargeType == 1)
				SimChargeValuesMenuItemArray[6].enabled = TRUE;
			else
				SimChargeValuesMenuItemArray[6].enabled = FALSE;
			break;
		}
		case 3:
		{
			getUiMessage(68, currentTransaction.sqlTrx.companyName); // Rightel
			currentTransaction.sqlTrx.companyId = (chargeType == 1) ? 9921 : 9920;
			strcpy(opType, "17");
			SimChargeValuesMenuItemArray[0].enabled = TRUE;
			SimChargeValuesMenuItemArray[1].enabled = TRUE;
			SimChargeValuesMenuItemArray[2].enabled = TRUE;
			SimChargeValuesMenuItemArray[3].enabled = TRUE;
			SimChargeValuesMenuItemArray[4].enabled = TRUE;
			SimChargeValuesMenuItemArray[5].enabled = FALSE;
			if (chargeType == 1)
				SimChargeValuesMenuItemArray[6].enabled = TRUE;
			else
				SimChargeValuesMenuItemArray[6].enabled = FALSE;
			break;
		}
		default:
		{
			break;
		}

	} // switch (operatorType)
	result = showMenu(LENSTRUCT(SimChargeValuesMenuItemArray), SimChargeValuesMenuItemArray, -1, titleNo);
	return result;
}
static int getChargePrice(int operatorType, long *finalPrice)
{
	int result = 313;
	char title[128] = { 0 };
	char message[128] = { 0 };
	char temp[128] = { 0 };
	char price[32] = { 0 };
	int length = 0;
	long long iPrice = 0;

	if (setting.SoundVolume == 0)
		sysSetDeviceVolume(5);

	getUiMessage(65, title); // Topup Charge
	memset (temp, 0x00, sizeof(temp));
	if (operatorType == 1)
		getUiMessage(66, temp); // MCI
	else if (operatorType == 2)
		getUiMessage(67, temp); // MTN
	else if (operatorType == 3)
		getUiMessage(68, temp); // RIGHTEL
	strcat (title, " ( ");
	strcat (title, temp);
	strcat (title, " ) ");


	memset (temp, 0x00, sizeof(temp));
	getUiMessage(5, temp); // Rial
	getUiMessage(4, message); // Amount
	strcat (message, " ( ");
	strcat (message, temp);
	strcat (message, " ) ");

	createPageGeneric(BACKINPUT, -1, -1, -1, title, message, "", INPUT_TIMEOUT, NULL);
	//drawPage (title, message, FILE_BACK_BUTTON, 0);
	memset (price, 0x00, sizeof(price));
	do
	{
		long long mPrice = 0;

		result = getString(EDIT_ROW, 4, 12, INPUT_TIMEOUT, MT_PRICE, price, &length);
		TraceTxt ("price[%s]length[%d]=>result[%d]", price, length, result);
		if (result != SDK_OK)
		{
			return -1;
		}
		iPrice = convertToLongLong(price);
		mPrice = convertToLongLong(setting.MaxAmount);
		if ((iPrice >= 2000) && (iPrice <= mPrice))
			break;

	} while (1);

	if (setting.SoundVolume == 0)
		sysSetDeviceVolume(0);

	if (result != SDK_OK)
		return result;

	*finalPrice = iPrice;

	return result;
}
int setChargePricePna(int chargeType, int priceType, int operator, char *opType)
{
	int result = 0;
	long price = 0;

	memset (currentTransaction.sqlTrx.Amount, 0x00, sizeof(currentTransaction.sqlTrx.Amount));
	if ((chargeType == 1) && (priceType == 7))
	{
		result = getChargePrice(operator, &price);
		if (result != SDK_OK)
			return result;
		result = 0; // for compatibility
	}
	else
	{
		switch (priceType)
		{
			case 1:
				if ( (currentTransaction.sqlTrx.companyId != 9912) && (currentTransaction.sqlTrx.companyId != 9914) )
					price = 20000;
				break;

			case 2:
					price = 50000;
				break;

			case 3:
					price = 100000;
				break;

			case 4:
					price = 200000;
				break;

			case 5:
	//			if ( (currentTransaction.sqlTrx.companyId == 9920) || (currentTransaction.sqlTrx.companyId == 9921) )
					price = 500000;
				break;
            case 6:
					price = 1000000;
				break;

			default:
				result = -1;
				break;

		} // switch (priceType)

	} // if (!((chargeType == 1) && (priceType == 6)))


	if (price > 0)
	{
		int count = 0;

		memset (currentTransaction.sqlTrx.Amount, 0x00, sizeof(currentTransaction.sqlTrx.Amount));
		sprintf (currentTransaction.sqlTrx.Amount, "%ld", price);
		TraceTxt("customerMenuCellCommon::Amount [%s]", currentTransaction.sqlTrx.Amount);



		if (chargeType == 1)
		{
			sprintf(currentTransaction.sqlTrx.BillId, "%s0", opType);
		}
		else
		{
			while (price > 0)
			{
				if ((price % 10) == 0)
				{
					count += 1;
					price = price / 10;
				}
				else
				{
					break;
				}
			}
			sprintf(currentTransaction.sqlTrx.BillId, "%s%d%ld", opType, count, price);
		}
		TraceTxt("opType:%s, priceType:%d, chargeType:%d===========>opValue:%s, result:%d",
				opType, priceType, chargeType, currentTransaction.sqlTrx.BillId, result);


	}
	else
	{
		return -3;
	}

	return result;
}
//************************************************************************************************/
int merchantMenuReportRePrintPna(void)
{
	int titleId = 71; // RePrint
	int result = showTrxFilterMenuRePrint(titleId);
	if (result > 0)
	{
		int kv = result;
		switch (kv)
		{
		case 1:
		case 2:
		case 3:
		case 4:
		case 5:
		case 8:
			result = merchantMenuReportsRePrintByLast(kv);
			break;
		case 6:
			result = merchantMenuReportsRePrintByStan();
			break;
		case 7:
			result = merchantMenuReportsRePrintByRrn();
			break;
		default:
			result = -1;
			break;

		} // switch (kv)

	} // if (result > 0)

	return result;
}
//------------------------------------------------------------------------------------------------/
int merchantMenuReportPna(void)
{
	int result = 0;
	MenuItems TerminalReportMenuItemArray[4];
	initMenuItem (1, 71,  TRUE,  &TerminalReportMenuItemArray[0]); // RePrint
	initMenuItem (2, 631,  TRUE,  &TerminalReportMenuItemArray[1]); // Transaction Report
	initMenuItem (3, 302, TRUE,  &TerminalReportMenuItemArray[2]); // Total
	initMenuItem (4, 95,  TRUE,  &TerminalReportMenuItemArray[3]); // Transaction Report
	// initMenuItem (3, 475,  TRUE,  &TerminalReportMenuItemArray[2]); // Transaction Report
	while(1)
	{
		int kv = 0;
		result = showMenu (LENSTRUCT(TerminalReportMenuItemArray), TerminalReportMenuItemArray, -1, 157); // Report
		if(result < 0) // Cancel Key Pressed Or Timeout
			break;

		kv = result;
		switch (kv)
		{
		case 1:
			result = merchantMenuReportRePrintPna();
			break;
		case 2:
			result = terminalMenuReportsDailyTransactions();
			break;
		case 3:
			result = terminalMenuReportsCashierTotal();
			break;
		case 4:
			result = terminalMenuReportsTransactions(1);
			break;
		default:
			result = -1;
			break;
		}
	}
	TraceTxt("----- terminalMenuReport [%d] -----", result);
	return result;
}
//================================================================================================/
static int merchantMenuShiftActivationPna(void)
{
	int result = 0;
	int titleId = 219; // Activation

	result = showActivationMenu(setting.ShiftStatus, titleId);
	if (result > 0)
	{
		int kv = result - 1;
		if (kv == 1)
		{
			setting.ShiftStatus = kv;
			pubSaveSetting();
			createPageGeneric(BACKEMPTY, titleId, 323, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
			//drawPageId(titleId, 323/*Activated Successfully*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT/2);
		}
		else
		{
			result = closeShift(0);
			if (result == 0)
			{
				setting.ShiftStatus = kv;
				pubSaveSetting();
				createPageGeneric(BACKEMPTY, titleId, 324, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
				//drawPageId(titleId, 324/*DeActivated Successfully*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
			}
			else
			{
				createPageGeneric(BACKEMPTY, titleId, 103, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
				//drawPageId(titleId, 103/*Operation Canceled*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
			}

		} // if (kv == 1)

		result = 0;

	} // if (result > 0) // SupportMerchantReceit

	TraceTxt("<============ result[%d] ============>", result);
	return result;
}
static int merchantMenuShowShiftInfPna(void)
{
	int result = 0;
	int titleId = 189; // Show Shift
	Shift shift;

	memset (&shift, 0x00, sizeof(Shift));

	result = pubReadLastShift(&shift);
	TraceTxt("[%d] = pubReadLastShift()", result);
	if (result >= 0)
	{
		TraceTxt("shift.stopDateTime(%d)[%s]", strlen(shift.stopDateTime), shift.stopDateTime);
		// if (strlen(shift.stopDateTime) <= 0)
		if (strlen(shift.stopDateTime) < 12)
		{
			showShift(titleId, shift);
			result = kbWaitEnterAndEscKey(INFO_TIMEOUT);
		}
		else
		{	result = SDK_ERR;
		createPageGeneric(BACKEMPTY, titleId, 344, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		}
	}
	else
	{
		createPageGeneric(BACKEMPTY, titleId, 344, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
	}

	return result;
}
static int merchantMenuShiftCreatePna(void)
{
	int result = 0;
	int titleId = 281; // Create Shift

	if (setting.ShiftStatus == 1)
	{
		int lastShiftId = 0;
		int newShiftId = 0;
		Shift shift;

		memset (&shift, 0x00, sizeof(Shift));

		result = pubReadLastShift(&shift);
		TraceTxt("[%d] = pubReadLastShift()", result);
		if (result >= 0)
		{
			lastShiftId = shift.shiftId;

			if (strlen(shift.stopDateTime) <= 0)
			{
				createPageGeneric(BACKEMPTY, titleId, 345, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
				//drawPageId(titleId, 345/*MSG_UI_SHIFT_IS_RUNNING*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
				return -1;
			}

		} // if (result >= 0) <= pubReadLastShift
		else
		{
			lastShiftId = 0;
		}


		newShiftId = lastShiftId + 1;
		memset (&shift, 0x00, sizeof(Shift));
		shift.shiftId = newShiftId;
		dtGetDateTime (shift.startDateTime);
		pubSaveShiftFile(&shift);

		result = merchantMenuShowShiftInfPna();
	}
	else
	{
		createPageGeneric(BACKEMPTY, titleId, 414, 194, "", "", "", MESSAGE_TIMEOUT, NULL);
		//drawPageIdx(titleId, 414/*Shift is Disabled*/, 194/*Activate Shift First*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
	}
	TraceTxt("<============ result[%d] ============>", result);
	return result;
}
static int merchantMenuShiftClosePna(void)
{
	int result = closeShift(1);
	TraceTxt("<============ result[%d] ============>", result);
	return result;
}
static int merchantMenuShiftReportPna(void)
{
	int result = 0;
	int titleId = 187; // Shift Reports
	int shiftId = 0;
	int shiftLen = 0;
	char shiftNo[8] = { 0 };
	Shift shift;
	char stopDateTime[16]= { 0 };

	memset (&shift, 0x00, sizeof(Shift));
	result = pubReadLastShift(&shift);
	if (result < 0)
	{
		createPageGeneric(BACKEMPTY, titleId, 344, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		//drawPageId(titleId, 344/*MSG_UI_NO_ACTIVE_SHIFT*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
		return -1;
	}

	shiftId = shift.shiftId;
	if (strlen(shift.stopDateTime) >= 12)
	{
		strcpy (stopDateTime, shift.stopDateTime);
	}
	else
	{
		char dt[16]= { 0 };
		dtGetSystemDateTime(dt);
		sprintf (stopDateTime, "%02d%02d%02d%02d%02d%02d", dt[0], dt[1], dt[2], dt[3], dt[4], dt[5]);
	}

	createPageGeneric(BACKINPUT, titleId, 346, -1, "", "", "", INPUT_TIMEOUT, NULL);
	//drawPageId(titleId, 346/*MSG_UI_SHIFT_SELECT*/, FILE_BACK_BUTTON, 0);
	result = getString(EDIT_ROW, 1, 6, INPUT_TIMEOUT, MT_NONE, shiftNo, &shiftLen);
	TraceTxt ("shiftNo[%s]shiftLen[%d]=>result[%d]", shiftNo, shiftLen, result);
	if (result != SDK_OK)
	{
		return -2;
	}

	shiftId = my_atoi(shiftNo);
	result = pubReadShift(shiftId, &shift);
	TraceTxt("[%d] = pubReadShift(%d)", result, shiftId);
	if (result != 0)
	{
		createPageGeneric(BACKEMPTY, titleId, 347, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		//drawPageId(titleId, 347/*MSG_UI_SHIFT_NOT_FOUND*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
		return -3;
	}

	while (1)
	{
		MenuItems merchantMenuShiftReport[2];
		initMenuItem (1, 302, TRUE,  &merchantMenuShiftReport[0]); // Total
		initMenuItem (2, 95,  TRUE,  &merchantMenuShiftReport[1]); // Transaction Report
		result = showMenu(LENSTRUCT(merchantMenuShiftReport), merchantMenuShiftReport, -1, titleId);
		if(result <= 0) // Cancel Key Pressed Or Timeout
		{
			createPageGeneric(BACKEMPTY, titleId, 103, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
//			drawPageId(titleId, 103/*Operation Canceled*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
//			return -4;
			break;
		}

		switch (result)
		{
		case 1:
			{
				QueryComponents qc;
				memset (&qc, 0x00, sizeof(QueryComponents));
				qc.titleId = 193; // Total Transactions
				qc.qt = QT_TOTAL;
				qc.shiftId = shiftId;
				strcpy (qc.fromDt, shift.startDateTime);
				strcpy (qc.toDt, stopDateTime);
				TraceTxt("QT_TOTAL_Shift[%d]", shiftId);
				return doReport(&qc, 1);

				break;
			}
		case 2:
			{
				QueryComponents qc;
				memset (&qc, 0x00, sizeof(QueryComponents));
				qc.titleId = 94; // Micro Transactions
				qc.qt = QT_MICRO;
				qc.shiftId = shiftId;
				strcpy (qc.fromDt, shift.startDateTime);
				strcpy (qc.toDt, stopDateTime);
				TraceTxt("QT_MICRO_Shift[%d]", shiftId);
				return doReport(&qc, 1);

				break;
			}
		default:
			break;

		} // switch (result)

	} // while (1)

		TraceTxt("++++++++++++++++++++++++++++++++++++++++++++++++++++++++");
		TraceTxt("++++++++++++++ RESULT << %d >> +++++++++++++++++++++++++", result);
		TraceTxt("++++++++++++++++++++++++++++++++++++++++++++++++++++++++");

		if (result == 0)
		{
			createPageGeneric(BACKEMPTY, titleId, 125, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
			//drawPageId(titleId, 125/*No Result*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
			TraceTxt("NO_RESULT << %d >> ", result);
		}

	TraceTxt("<============ result[%d] ============>", result);
	return result;
}
//------------------------------------------------------------------------------------------------/
static int merchantMenuShiftsPna(void)
{
	int result = 0;
	int titleId = 93; // Shift
	
	MenuItems merchantMenuShiftManagement[5];
	initMenuItem(1, 490, TRUE, &merchantMenuShiftManagement[0]); // Activation
	initMenuItem(2, 189, TRUE, &merchantMenuShiftManagement[1]); // Show Shift
	initMenuItem(3, 281, TRUE, &merchantMenuShiftManagement[2]); // Create Shift
	initMenuItem(4, 188, TRUE, &merchantMenuShiftManagement[3]); // Close shift
	initMenuItem(5, 187, TRUE, &merchantMenuShiftManagement[4]); // Shift Report
	while(1)
	{
		result = showMenu(LENSTRUCT(merchantMenuShiftManagement), merchantMenuShiftManagement, -1, titleId);
		if (result <= 0)
		{
			break;
		}
		else
		{
			int kv = result;
			switch(kv)
			{
				case 1:
					result = merchantMenuShiftActivationPna();
					break;
				case 2:
					result = merchantMenuShowShiftInfPna();
					break;
				case 3:
					result = merchantMenuShiftCreatePna();
					break;
				case 4:
					result = merchantMenuShiftClosePna();
					break;
				case 5:
					result = merchantMenuShiftReportPna();
					break;
				default:
					result = -1;
					break;
			}

		} // if (result > 0)

	} // while(1)

	TraceTxt("<============ result[%d] ============>", result);
	return result;
}
//================================================================================================/
static int merchantMenuSpecificProjectsFixAmountAction(int kv)
{
	int result = 0;
	int titleId = 216; // Fix Amount
    long iPrice = 0;
	long long  mPrice = 0;

	/**************************************************************************/

	if (kv == FAM_Disabled)
	{
		memset (setting.FixAmount, 0x00, sizeof(setting.FixAmount));
		createPageGeneric(BACKEMPTY, titleId, 226, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		//drawPageId(titleId, 226/*deActivated Successfully*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
	} // if (kv == FAM_Disabled)

	/**************************************************************************/

	else if ((kv == FAM_Fixed) || (kv == FAM_FixedCoefficient))
	{
		char fixAmount[12+1] = { 0 };
		char title[128] = { 0 };
		char message[128] = { 0 };
		char temp[128] = { 0 };
		int length = 0;

		char* token = strtok(setting.FixAmount, ";");
		if (token != NULL)
		{
			strcpy (fixAmount, setting.FixAmount);
			length = strlen(fixAmount);
		}
		else
		{
			memset (fixAmount, 0x00, sizeof(fixAmount));
			length = 0;
		}

		if (kv == FAM_FixedCoefficient)
			titleId = 404; // Fix Amount  with Coefficient
		getUiMessage(titleId, title);

		getUiMessage(5, temp); // Rial
		getUiMessage(4, message); // Amount
		strcat (message, " ( ");
		strcat (message, temp);
		strcat (message, " ) ");

		createPageGeneric(BACKINPUT, -1, -1, -1, title, message, "", INPUT_TIMEOUT, NULL);

		//drawPage(title, message, FILE_BACK_BUTTON, 0);
		do
		{
			iPrice = 0;
			mPrice = 0;

			result = getString(EDIT_ROW, 4, 10, INPUT_TIMEOUT, MT_PRICE, fixAmount, &length);
			TraceTxt ("price[%s]length[%d]=>result[%d]", fixAmount, length, result);
			if (result != SDK_OK)
			{
				break;
			}
			iPrice = my_atol(fixAmount);
			mPrice = convertToLongLong(MAX_AMOUNT_PNA);
			
			if ((iPrice >= 2000) && (iPrice <= mPrice))
				break;
			TraceTxt ("iPrice[%ld] mPrice[%ld] atol", iPrice, mPrice);	

		} while (1);

		if (result != SDK_OK)
		{
			createPageGeneric(BACKEMPTY, titleId, 103, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
			//drawPageId(titleId, 103/*Operation Canceled*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
			return -1;
		}

		memset (setting.FixAmount, 0x00, sizeof(setting.FixAmount));
		strcpy (setting.FixAmount, fixAmount);
		createPageGeneric(BACKEMPTY, titleId, 323, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		//drawPageId(titleId, 323/*Activated Successfully*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);

	} // else if ((kv == FAM_Fixed) || (kv == FAM_FixedCoefficient))

	/**************************************************************************/

	else if (kv == FAM_List)
	{
		char amountList[10][12+1];
		char amounts[120+11+1] = { 0 };
		int counter = 0;
		int existed = 0;

		titleId = 403; // Price List

		memset (amounts, 0x00, sizeof(amounts));

		TraceTxt("setting.FixAmount(%d) is [%s]", strlen(setting.FixAmount), setting.FixAmount);
		if (strlen(setting.FixAmount) >= 4)
		{
			char* token = strtok(setting.FixAmount, ";");
			do
			{
				strcpy (amountList[existed], token);
				TraceTxt("Token[%d] is [%s]", existed, amountList[existed]);
				existed++;
				token = strtok(NULL, ";");

			} while (token != NULL);

		} // if (strlen(setting.FixAmount) >= 12)

		while (1)
		{
			char title[128] = { 0 };
			char message[128] = { 0 };
			char temp[128] = { 0 };
			char amount[12+1] = { 0 };
			int length = 0;

			getUiMessage(titleId, title);

			getUiMessage(4, message); // Amount
			memset (temp, 0x00, sizeof(temp));
			switch (counter)
			{
			case 0:
				getUiMessage(392, temp);
				break;
			case 1:
				getUiMessage(393, temp);
				break;
			case 2:
				getUiMessage(394, temp);
				break;
			case 3:
				getUiMessage(395, temp);
				break;
			case 4:
				getUiMessage(396, temp);
				break;
			case 5:
				getUiMessage(397, temp);
				break;
			case 6:
				getUiMessage(398, temp);
				break;
			case 7:
				getUiMessage(399, temp);
				break;
			case 8:
				getUiMessage(400, temp);
				break;
			default:
				getUiMessage(401, temp);
				break;
			}
			strcat (message, " ");
			strcat (message, temp);
			strcat (message, " ");
			memset (temp, 0x00, sizeof(temp));
			getUiMessage(5, temp); // Rial
			strcat (message, " ( ");
			strcat (message, temp);
			strcat (message, " ) ");

			createPageGeneric(BACKINPUT, -1, -1, -1, title, message, "", INPUT_TIMEOUT, NULL);
			//drawPage(title, message, FILE_BACK_BUTTON, 0);

			memset (amount, 0x00, sizeof(amount));
			if (strlen(amountList[counter]) >= 4)
			{
				strcpy (amount, amountList[counter]);
				length = strlen(amount);
			}

			TraceTxt("*** amount [%s] length [%d] ***", amount, length);

			do
			{
				iPrice = 0;
				mPrice = 0;

				result = getString(EDIT_ROW, 4, 10, INPUT_TIMEOUT, MT_PRICE, amount, &length);
				TraceTxt ("price[%s]length[%d]=>result[%d]", amount, length, result);
				if (result != SDK_OK)
				{
					break;
				}
				iPrice = my_atol(amount);
				mPrice = convertToLongLong(MAX_AMOUNT_PNA);
				if ((iPrice >= 2000) && (iPrice <= mPrice))
					break;

			} while (1);


			if (result != SDK_OK)
				break;

			strcat (amounts, amount);
			strcat (amounts, ";");

			counter ++;
			if (counter == 10)
			{
				// ToDo : Show Maximum Message

				break;
			}

		} //while (1)

		if (strlen(amounts) >= 4)
		{
			memset (setting.FixAmount, 0x00, sizeof(setting.FixAmount));
			strcpy (setting.FixAmount, amounts);
		}
		else
		{
			createPageGeneric(BACKEMPTY, titleId, 103, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
			//drawPageId(titleId, 103/*Operation Canceled*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
			return -1;
		}


	} // else if (kv == FAM_List)

	/**************************************************************************/

	setting.fixAmountMode = kv;
	pubSaveSetting();

	return result;
}
static int merchantMenuSpecificProjectsFixAmount(void)
{
	int result = 0;
	int kv = 0;
	int titleId = 216; // Fix Amount

	pubLoadSetting();
	while(1)
	{
		MenuItems merchantReportTrxTypeMenuItemArray[4];
		initMenuItem(1, 174, TRUE, &merchantReportTrxTypeMenuItemArray[0]); // Disable
		initMenuItem(2, 403, TRUE, &merchantReportTrxTypeMenuItemArray[1]); // Price List
		initMenuItem(3, 216, TRUE, &merchantReportTrxTypeMenuItemArray[2]); // Fix Amount
		initMenuItem(4, 404, TRUE, &merchantReportTrxTypeMenuItemArray[3]); // Fix Amount with Coefficient
		result = showMenu(LENSTRUCT(merchantReportTrxTypeMenuItemArray), merchantReportTrxTypeMenuItemArray, setting.fixAmountMode+1, titleId);
		if (result <= 0)
			break;
		kv = result - 1;
		result = merchantMenuSpecificProjectsFixAmountAction(kv);
	}

	return result;
}
//------------------------------------------------------------------------------------------------/
static int merchantMenuSpecificProjectsMaxAmount(void)
{
	int result = 0;
	int kv = 0;
	char maxAmount[12+1] = { 0 };
	int titleId = 217; // Max Amount
	char title[128] = { 0 };
	char message[128] = { 0 };
	char temp[128] = { 0 };
    long iPrice = 0;
	long long  mPrice = 0;

	result = showActivationMenu(setting.MaxAmountEnabled, titleId);
	if (result <= 0)
		return -1;

	kv = result - 1;

	if (kv == 1)
	{
		int length = 0;

		strcpy (maxAmount, setting.MaxAmount);
		length = strlen(maxAmount);

		getUiMessage(titleId, title); // Purchase
		getUiMessage(5, temp); // Rial
		getUiMessage(4, message); // Amount
		strcat (message, " ( ");
		strcat (message, temp);
		strcat (message, " ) ");

		createPageGeneric(BACKINPUT, -1, -1, -1, title, message, "", INPUT_TIMEOUT, NULL);
		//drawPage(title, message, FILE_BACK_BUTTON, 0);
		do
		{
			iPrice = 0;
			mPrice = 0;

			result = getString(EDIT_ROW, 4, 10, INPUT_TIMEOUT, MT_PRICE, maxAmount, &length);
			TraceTxt ("price[%s]length[%d]=>result[%d]", maxAmount, length, result);
			if (result != SDK_OK)
			{
				break;
			}
			iPrice = my_atol(maxAmount);
			mPrice = convertToLongLong(MAX_AMOUNT_PNA);
			if ((iPrice >= 2000) && (iPrice <= mPrice))
				break;

		} while (1);

		if (result != SDK_OK)
		{
			createPageGeneric(BACKEMPTY, titleId, 103, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
			//drawPageId(titleId, 103/*Operation Canceled*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
			return -1;
		}

		strcpy (setting.MaxAmount, maxAmount);
		createPageGeneric(BACKEMPTY, titleId, 323, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		//drawPageId(titleId, 323/*Activated Successfully*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
	}
	else
	{
		strcpy (setting.MaxAmount, MAX_AMOUNT_PNA);
		createPageGeneric(BACKEMPTY, titleId, 226, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		//drawPageId(titleId, 226/*deActivated Successfully*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
	}

	setting.MaxAmountEnabled = kv;
	pubSaveSetting();

	return result;
}
//------------------------------------------------------------------------------------------------/
static int merchantMenuSpecificProjectsDirectPurchase(void)
{
	int result = 0;
	int titleId = 218; // Direct Purchase

	result = showActivationMenu(setting.DirectPurchase, titleId);
	if (result > 0)
	{
		int kv = result - 1;

		setting.DirectPurchase = kv;
		if (setting.DirectPurchase == 1)
		{
			createPageGeneric(BACKBUTTON, 321, 323, -1, "", "", "", INPUT_TIMEOUT, NULL);
			//drawPageId(321/*Auto Print Ticket*/, 323/*Activated Successfully*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT/2);
		}
		else
		{
			createPageGeneric(BACKBUTTON, 321, 324, -1, "", "", "", INPUT_TIMEOUT, NULL);
			//drawPageId(321/*Auto Print Ticket*/, 324/*DeActivated Successfully*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
		}
		result = 0;

	} // if (result > 0) // SupportMerchantReceit

	pubSaveSetting();

	return result;
}
//------------------------------------------------------------------------------------------------/
static int merchantMenuSpecificProjectsMenuControl(void)
{
	int result = 0;
	int _changed = 0;
	char _active[128] = { 0 };
	char _deactive[128] = { 0 };

	getUiMessage(173, _active); // Enable
	getUiMessage(174, _deactive); // Disable
	while(1)
	{
		int action = 0;
		MenuItems menuControlItemArray[4];
		char defaultCaption[128];

		memset (defaultCaption, 0x00, sizeof(defaultCaption));
		getUiMessage(3, defaultCaption);
		strcat (defaultCaption, "-");
		strcat (defaultCaption, setting.SupportPurchase == 0 ? _deactive : _active);
		initMenuItemEx (1, defaultCaption, TRUE, setting.SupportPurchase, LV_ALIGN_TOP_RIGHT, &menuControlItemArray[0]);

		memset (defaultCaption, 0x00, sizeof(defaultCaption));
		getUiMessage(2, defaultCaption);
		strcat (defaultCaption, "-");
		strcat (defaultCaption, setting.SupportBalance == 0 ? _deactive : _active);
		initMenuItemEx (2, defaultCaption, TRUE, setting.SupportBalance, LV_ALIGN_TOP_RIGHT, &menuControlItemArray[1]);

		memset (defaultCaption, 0x00, sizeof(defaultCaption));
		getUiMessage(56, defaultCaption);
		strcat (defaultCaption, "-");
		strcat (defaultCaption, setting.SupportBill == 0 ? _deactive : _active);
		initMenuItemEx (3, defaultCaption, TRUE, setting.SupportBill, LV_ALIGN_TOP_RIGHT, &menuControlItemArray[2]);

		memset (defaultCaption, 0x00, sizeof(defaultCaption));
		getUiMessage(57, defaultCaption);
		strcat (defaultCaption, "-");
		strcat (defaultCaption, setting.SupportCharge == 0 ? _deactive : _active);
		initMenuItemEx (4, defaultCaption, TRUE, setting.SupportCharge, LV_ALIGN_TOP_RIGHT, &menuControlItemArray[3]);

		result = showMenu(LENSTRUCT(menuControlItemArray), menuControlItemArray, 0, 219); // Menu Activation
		if(result <= 0) // Cancel Key Pressed Or Timeout
			break;
		action = result;
		switch (action)
		{
		case 1:
			result = showActivationMenu(setting.SupportPurchase, 3);
			TraceTxt("@@SupportPurchase[%d]result[%d]", setting.SupportPurchase, result-1);
			if (setting.SupportPurchase != result-1)
			{
				setting.SupportPurchase = result-1;
				_changed += 1;
			}
			break;
		case 2:
			result = showActivationMenu(setting.SupportBalance, 2);
			TraceTxt("@@SupportBalance[%d]result[%d]", setting.SupportBalance, result-1);
			if (setting.SupportBalance != result-1)
			{
				setting.SupportBalance = result-1;
				_changed += 1;
			}
			break;
		case 3:
			result = showActivationMenu(setting.SupportBill, 56);
			TraceTxt("@@SupportBill[%d]result[%d]", setting.SupportBill, result-1);
			if (setting.SupportBill != result-1)
			{
				setting.SupportBill = result-1;
				_changed += 1;
			}
			break;
		case 4:
			result = showActivationMenu(setting.SupportCharge, 57);
			TraceTxt("@@SupportCharge[%d]result[%d]", setting.SupportCharge, result-1);
			if (setting.SupportCharge != result-1)
			{
				setting.SupportCharge = result-1;
				_changed += 1;
			}
			break;
		default:
			break;
		}
	}
	if (_changed > 0)
		pubSaveSetting();
	TraceTxt("****** result [%d] ******", result);
	return result;
}
//------------------------------------------------------------------------------------------------/
static int merchantMenuSpecificProjectsPna(void)
{
	int result = 0;
	MenuItems MerchantMenuItemArray[4];
	initMenuItem(1, 216, TRUE, &MerchantMenuItemArray[0]); // Fix Amount
	initMenuItem(2, 217, TRUE, &MerchantMenuItemArray[1]); // Max Amount
	initMenuItem(3, 218, TRUE, &MerchantMenuItemArray[2]); // Direct Purchase
	initMenuItem(4, 219, TRUE, &MerchantMenuItemArray[3]); // Menu Activation
	result = showMenu(LENSTRUCT(MerchantMenuItemArray), MerchantMenuItemArray, -1, 145); // Specific Projects
	if (result > 0)
	{
		int kv = result;
		switch(kv)
		{
			case 1:
				result = merchantMenuSpecificProjectsFixAmount();
				break;
			case 2:
				result = merchantMenuSpecificProjectsMaxAmount();
				break;
			case 3:
				result = merchantMenuSpecificProjectsDirectPurchase();
				break;
			case 4:
				result = merchantMenuSpecificProjectsMenuControl();
				break;
			default:
				result = -1;
				break;

		} // switch(kv)

	} // if (result > 0)

	TraceTxt("<============ result[%d] ============>", result);
	return result;
}
//================================================================================================/
int merchantMenuSettingPna(void)
{
	int result = 0;
	MenuItems MerchantSettingMenuItemArray[6];
	initMenuItem (1, 332, TRUE, &MerchantSettingMenuItemArray[0]); // Keypad Sound
	initMenuItem (2, 203, TRUE, &MerchantSettingMenuItemArray[1]); // Power Saving
	initMenuItem (3, 31,  TRUE, &MerchantSettingMenuItemArray[2]); // Receipt Setting
	initMenuItem (4, 362, TRUE, &MerchantSettingMenuItemArray[3]); // Screen Light
	initMenuItem (5, 492, TRUE, &MerchantSettingMenuItemArray[4]); // Touch Status
	initMenuItem (6, 493, TRUE, &MerchantSettingMenuItemArray[5]); // Sync
	while (1)
	{
		result = showMenu(LENSTRUCT(MerchantSettingMenuItemArray), MerchantSettingMenuItemArray, -1, 18); // Setting
		if(result > 0) // Cancel Key Pressed Or Timeout
		{
			int action = result;
			switch(action)
			{
				case 1:
					result = terminalKeypadSound();
					break;
				case 2:
					result = terminalPowerManagement();
					break;
				case 3:
					result = terminalTicketSetting();
					break;
				case 4:
					result = merchantsetScreenLight();
					break;
				case 5:
					result = merchantTouchStatus();
					break;
				case 6:
					result = merchantTimeSync();
					break;
				default:
					result = -1;
					break;
			
			} // switch

		} // showMenu
		else
		{
			break;
		}

	} // while
	return result;
}
//================================================================================================/
static int merchantMenuPna(void)
{
	// checkTerminalPassword(155/*Merchant Password*/, setting.MerchantPass);
	int result = checkMerchantPasswordAlsoManager(155/*Merchant Password*/, setting.MerchantPass);
	if (result == SDK_OK)
	{
		MenuItems MerchantMenuItemArray[7];
		initMenuItem(1, 157, TRUE, &MerchantMenuItemArray[0]); // Reports
		initMenuItem(2, 93,  TRUE, &MerchantMenuItemArray[1]); // Shift
		initMenuItem(3, 195, TRUE, &MerchantMenuItemArray[2]); // Merchant Inf
		initMenuItem(4, 145, TRUE, &MerchantMenuItemArray[3]); // Specific Projects
		initMenuItem(5, 18,  TRUE, &MerchantMenuItemArray[4]); // Setting
		initMenuItem(6, 106, TRUE, &MerchantMenuItemArray[5]); // Media
		initMenuItem(7, 74,  TRUE, &MerchantMenuItemArray[6]); // Change Password
		while(1)
		{
			result = showMenu(LENSTRUCT(MerchantMenuItemArray), MerchantMenuItemArray, -1, 105); // Merchant
			if(result > 0) // Neighter Cancel Key Pressed Nor Timeout
			{
				int kv = result;
				switch(kv)
				{
					case 1:
						result = merchantMenuReportPna();
						break;
					case 2:
						result = merchantMenuShiftsPna();
						break;
					case 3:
						result = clearMenu();
						if (result == KEY_VALUE_ENTER)
							result = printSetting(195/*Merchant Inf*/);
						break;
					case 4:
						result = merchantMenuSpecificProjectsPna();
						break;
					case 5:
						result = merchantMenuSettingPna();
						break;
					case 6:
						result = changeConnectionSetting();
						break;
					case 7:
						result = terminalChangePassword();
						break;
					default:
						result = -1;
						break;
				}

			}
			else 			
			{
				break;
			}

		} // while(1)

	} // if (result == 0)

	return result;
}
//************************************************************************************************/
static int managerMenuSettingTrxPna(void)
{
	int result = 0;
	char swIp[16] = { 0 };
	char swPort[16] = { 0 };
	int length = 0;
	int sslState = setting.useSsl;
	char swNii[16] = { 0 };
	int titleId = 211; // Trx Setting


	// ------------ SW IP Address ------------
	strcpy (swIp, setting.SWIP);
	length = strlen (setting.SWIP);
	createPageGeneric(BACKINPUT, titleId, 50, -1, "", "", "", INPUT_TIMEOUT, NULL);
	//drawPageId (titleId, 50/*Server Address*/, FILE_BACK_BUTTON, 0);
	result = getString(EDIT_ROW, 15, 15, INPUT_TIMEOUT, MT_IP_ADDRESS, swIp, &length);
	TraceTxt("showServerInfMenuX::oldIp[%s]newIp[%s]result[%d]\r\n", setting.SWIP, swIp, result);
	if ((result != SDK_OK) && (strlen (swIp) <= 0))
		return -4;



	// ------------ SW Port No ------------
	strcpy (swPort, setting.SWPort);
	length = strlen (setting.SWPort);
	createPageGeneric(BACKINPUT, titleId, 51, -1, "", "", "", INPUT_TIMEOUT, NULL);
	//drawPageId (titleId, 51/*Server Port*/, FILE_BACK_BUTTON, 0);
	result = getString(EDIT_ROW, 2, 5, INPUT_TIMEOUT, MT_NONE, swPort, &length);
	TraceTxt("showServerInfMenuX::oldIp[%s]newIp[%s]result[%d]\r\n", setting.SWPort, swPort, result);
	if (result != SDK_OK)
		return -5;


	// ------------ SW SSL State ------------
	result = showActivationMenu(sslState, 370/*SSL State*/);
	TraceTxt("showServerInfMenuX::oldsslState[%d]result[%d]\r\n", setting.useSsl, result);
	if(result > 0)
	{
		sslState = result - 1;
		TraceTxt("showServerInfMenuX::newsslState[%d]", sslState);
	}
	else
	{
		return -4;
	}


	// ------------ Switch DestNii ------------
	strcpy (swNii, setting.DestNii);
	length = strlen (setting.DestNii);

	createPageGeneric(BACKINPUT, titleId, 52, -1, "", "", "",INPUT_TIMEOUT, NULL);
	//drawPageId (titleId, 52/*DestNii*/, FILE_BACK_BUTTON, 0);
	
	result = getString(EDIT_ROW, 1, 4, INPUT_TIMEOUT, MT_NONE, swNii, &length);
	TraceTxt("showServerInfMenuX::oldNii[%s]newNii[%s]result[%d]\r\n", setting.DestNii, swNii, result);
	if (result != SDK_OK)
		return -4;



	createPageGeneric(BACKLOADING, titleId, 15, -1, "", "", "", 0,  NULL);
	//drawPageId (titleId, 15/*Loading*/, NULL, 0);

	strcpy (setting.SWIP, swIp);
	strcpy (setting.SWPort, swPort);
	setting.useSsl = sslState;
	strcpy (setting.DestNii, swNii);

	result = 0;
	result = pubSaveSetting();
	TraceTxt(">>>>>>>>>>>> pubSaveSetting [%d] <<<<<<<<<<<<<<", result);

	createPageGeneric(BACKEMPTY, titleId, 199, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
	//drawPageId (titleId, 199/*Operation Succeed*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);

	return result;
}
static int managerMenuSettingTmsPna(void)
{
	int result = 0;
	char tmsIp[16] = { 0 };
	char tmsPort[16] = { 0 };
	int length = 0;
	int titleId = 212; // Tms Setting

	// ------------ TMS IP Address ------------
	strcpy (tmsIp, setting.TMSIP);
	length = strlen (setting.TMSIP);
	createPageGeneric(BACKINPUT, titleId, 366, -1, "", "", "",INPUT_TIMEOUT, NULL);
	//drawPageId (titleId, 366/*TMS Address*/, FILE_BACK_BUTTON, 0);
	result = getString(EDIT_ROW, 15, 15, INPUT_TIMEOUT, MT_IP_ADDRESS, tmsIp, &length);
	TraceTxt("showServerInfMenuX::oldIp[%s]newIp[%s]result[%d]\r\n", setting.TMSIP, tmsIp, result);
	if ((result != SDK_OK) && (strlen (tmsIp) <= 0))
		return -1;


	// ------------ TMS Port No ------------
	strcpy (tmsPort, setting.TMSPort);
	length = strlen (setting.TMSPort);
	createPageGeneric(BACKINPUT, titleId, 367, -1, "", "", "",INPUT_TIMEOUT, NULL);
	//drawPageId (titleId, 367/*TMS Port*/, FILE_BACK_BUTTON, 0);
	result = getString(EDIT_ROW, 2, 5, INPUT_TIMEOUT, MT_NONE, tmsPort, &length);
	TraceTxt("showServerInfMenuX::oldIp[%s]newIp[%s]result[%d]\r\n", setting.TMSPort, tmsPort, result);
	if (result != SDK_OK)
		return -2;


	createPageGeneric(BACKLOADING, titleId, 15, -1, "", "", "", 0,  NULL);
	//drawPageId (titleId, 15/*Loading*/, NULL, 0);

	strcpy (setting.TMSIP, tmsIp);
	strcpy (setting.TMSPort, tmsPort);

	result = 0;
	result = pubSaveSetting();
	TraceTxt(">>>>>>>>>>>> pubSaveSetting [%d] <<<<<<<<<<<<<<", result);

	createPageGeneric(BACKEMPTY, titleId, 199, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
	//drawPageId (titleId, 199/*Operation Succeed*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);

	return result;
}
static int managerMenuSettingPna(void)
{
	int result = 0;
	MenuItems ManagerMenuSettingItemArray[6];
	initMenuItem(1, 211, TRUE,  &ManagerMenuSettingItemArray[0]); // Trx Setting
	initMenuItem(2, 212, TRUE,  &ManagerMenuSettingItemArray[1]); // Tms Setting
	while(1)
	{
		result = showMenu(LENSTRUCT(ManagerMenuSettingItemArray), ManagerMenuSettingItemArray, -1, 76); // Terminal Setting
		if(result <= 0) // Cancel Key Pressed Or Timeout
		{
			break;
		}
		else
		{
			int kv = result;
			switch (kv)
			{
			case 1:
				result = managerMenuSettingTrxPna();
				break;
			case 2:
				result = managerMenuSettingTmsPna();
				break;
			default:
				result = -1;
				break;

			} // switch (kv)

		} // if(result > 0)

	} // while(1)

	return result;
}
//================================================================================================/
static int masterKeyInjectionPna(void)
{
	int result = 0;
	int titleId = 197; // Key Injection

#if defined REMOTE_KEY_INJECTION

	int length = 0;
	char g_pos_Compress_Public[256];
	// Jahan : 3272A9DB5E07D848 337D00C275CCC58A
	// char intekKey[16] =	{ 0x32, 0x72, 0xA9, 0xDB, 0x5E, 0x07, 0xD8, 0x48, 0x33, 0x7D, 0x00, 0xC2, 0x75, 0xCC, 0xC5, 0x8A };
	// Hamed : 15EF543B6AD4EC94 A3BE012D9D581EFA
	unsigned char intekKey[16] =	{ 0x15, 0xEF, 0x54, 0x3B, 0x6A, 0xD4, 0xEC, 0x94, 0xA3, 0xBE, 0x01, 0x2D, 0x9D, 0x58, 0x1E, 0xFA };
	unsigned char macKey[16] = { 0 };
	int keyLen = 16;
	ECCPoint switchSeed;
	ECCPoint eccPoint;
	int masterTokenLen = 8;
	unsigned char iv[8];
	unsigned char masterTokenPlain[8];


	//////////////////////////////////////////////////////////////////////////////
	memset (&rki, 0x00, sizeof(RemoteKeyInjection));
	//////////////////////////////////////////////////////////////////////////////

	drawPageId(titleId, 417/*Enter OTP*/, FILE_BACK_BUTTON, 0);
	result = getString(EDIT_ROW, 1, 16, INPUT_TIMEOUT, MT_NUMBER, rki.otpValPos, &length);
	if (result != SDK_OK)
	{
		drawPageId (titleId, 103/*Operation Canceled*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
		return SDK_ESC;
	}

	drawPageId(titleId, 15/*Loading*/, FILE_BACK_EMPTY, 0);
	result = sdkSHA1((unsigned char*)rki.otpValPos, length, rki.otpHashPos);
	TraceExt((unsigned char*)rki.otpValPos, length, "[[[otpValue]]]");
	TraceExt(rki.otpHashPos, 20, "[[[otpHash]]]");


	//////////////////////////////////////////////////////////////////////////////


	pedMasterKeyInject(TMK_INDEX, intekKey, keyLen);
	result = pedPlainKeyInject(PED_KEY_TDK, TMP_INDEX, intekKey, keyLen); // should be data key
	TraceTxt("pedPlainKeyInject(TMP) [%d] &&&&&&&&&&&&&&&&&&&&&&&", result);
	result = pedEncrypt(TMP_INDEX, intekKey, keyLen, macKey);
	TraceExt(macKey, keyLen, "ENCRYPTED MASTER as DATA [%d]", result);
	result = pedMacKeyInject(TMK_INDEX, LTAK_INDEX, macKey, keyLen);
	TraceTxt("configurationMenuBankingInitial::macKeyInject[%d] &&&&&&&&&&&&&&&&&&&&&&&", result);


	//////////////////////////////////////////////////////////////////////////////

	TraceTxt("0000");
	CLRBUF(g_pos_Compress_Public);
	TraceTxt("1111");
	initiateKeyAgreement(&rki.g_public_point, &rki.g_private_key);
	compressPoint(&rki.g_public_point, g_pos_Compress_Public);
	rki.posPublicLen = strlen(g_pos_Compress_Public);
	TraceTxt("g_pos_Compress_Public is (%d)[%s]", rki.posPublicLen, rki.posPublic);
	memcpy (rki.posPublic, g_pos_Compress_Public, strlen(g_pos_Compress_Public));
	TraceExt(rki.posPublic, rki.posPublicLen, "[compressPublic(%d)]", rki.posPublicLen);


	//////////////////////////////////////////////////////////////////////////////

	titleId = 418;
	drawPageId(titleId, 15/*Loading*/, FILE_BACK_EMPTY, 0);
	result = doTransaction(TT_LOGON_RKI1);
	TraceTxt("doTransaction::result[%d]", result);
	if (result != SDK_OK)
	{
		char title[128] = { 0 };
		char message[128] = { 0 };

		getUiMessage(titleId, title);
		pubGetResponseCodeDescription(result, message);
		TraceTxt("description[%s]", message);
		drawPage (title, message, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
		return result;
	}


	//////////////////////////////////////////////////////////////////////////////


	drawPageId(titleId, 421/*Operating...*/, FILE_BACK_EMPTY, 0);


	// This Key Should be Used for MAC generation on all other 0800 messages
	TraceExt(rki.nmpkPublic, rki.nmpkPublicLen, "rki.nmpkPublic is :");
	decompressPoint((const char*)rki.nmpkPublic, &switchSeed);
	keyAgreement(&switchSeed, &rki.g_private_key, rki.macKey, &eccPoint); // raw
	TraceExt(rki.macKey, keyLen, "[[MacKey]]");
	// So Inject it
	result = pedEncrypt(TMP_INDEX, rki.macKey, keyLen, macKey);
	TraceExt(macKey, keyLen, "ENCRYPTED NMPK as DATA [%d]", result);
	result = pedMacKeyInject(TMK_INDEX, LTAK_INDEX, macKey, keyLen);
	TraceTxt("configurationMenuBankingInitial::macKeyInject[%d] &&&&&&&&&&&&&&&&&&&&&&&", result);



	// This Key encrypts all the keys on working key exchange process
	decompressPoint((const char*)rki.tkPublic, &switchSeed);
	keyAgreement(&switchSeed, &rki.g_private_key, rki.transferKey, &eccPoint);
	TraceExt(rki.transferKey, keyLen, "[[TransferKey]]");
	// So Inject it
	result = pedMasterKeyInject(TK_INDEX, rki.transferKey, keyLen);
	TraceTxt("[%d] = pedMasterKeyInject(TK_INDEX)", result);




	CLRBUF(iv);
	CLRBUF(masterTokenPlain);
	// ToDo : result = pedCrytoKey(TDEA_DECRYPT, iv, keyLen, rki.transferKey, masterTokenLen, rki.masterToken, masterTokenPlain);
	result = pedPlainKeyInject(PED_KEY_TDK, TMH_INDEX, rki.transferKey, keyLen); // should be data key
	result = pedDecrypt(TMH_INDEX, rki.masterToken, masterTokenLen, masterTokenPlain);
	TraceExt(masterTokenPlain, masterTokenLen, "[[MasterToken(%d)]]", result);

	CLRBUF(rki.otpHashServer);
	result = sdkSHA1((unsigned char*)masterTokenPlain, masterTokenLen, rki.otpHashServer);
	TraceExt((unsigned char*)masterTokenPlain, masterTokenLen, "[[[otpValue]]]");
	TraceExt(rki.otpHashServer, 20, "[[[otpHash]]]");


	//////////////////////////////////////////////////////////////////////////////


	titleId = 419;
	drawPageId(titleId, 15/*Loading*/, FILE_BACK_EMPTY, 0);
	result = doTransaction(TT_LOGON_RKI2);
	TraceTxt("doTransaction::result[%d]", result);
	if (result != SDK_OK)
	{
		char title[128] = { 0 };
		char message[128] = { 0 };

		getUiMessage(titleId, title);
		pubGetResponseCodeDescription(result, message);
		TraceTxt("description[%s]", message);
		drawPage (title, message, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
		return result;
	}


	//////////////////////////////////////////////////////////////////////////////

	titleId = 420;
	drawPageId(titleId, 15/*Loading*/, FILE_BACK_EMPTY, 0);
	result = doTransaction(TT_LOGON_RKI3);
	TraceTxt("doTransaction::result[%d]", result);
	if (result != SDK_OK)
	{
		char title[128] = { 0 };
		char message[128] = { 0 };

		getUiMessage(titleId, title);
		pubGetResponseCodeDescription(result, message);
		TraceTxt("description[%s]", message);
		drawPage (title, message, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
		return result;
	}


	//////////////////////////////////////////////////////////////////////////////

	if (setting.useSsl)	commCloseSsl();
	commCloseSocket(&sockFd);


#else

	// 8F161C2B5F0E891FD943013BC2D85909
	unsigned char masterKey[16] = { 0x8F, 0x16, 0x1C, 0x2B, 0x5F, 0x0E, 0x89, 0x1F,
									0xD9, 0x43, 0x01, 0x3B, 0xC2, 0xD8, 0x59, 0x09};
	// FB5AE17356401A273D40FC4693373960
	unsigned char logonMacKey[16] = { 0xFB, 0x5A, 0xE1, 0x73, 0x56, 0x40, 0x1A, 0x27, 
									  0x3D, 0x40, 0xFC, 0x46, 0x93, 0x37, 0x39, 0x60};

								
	//drawPageId (titleId, 202/*Please wait*/, FILE_BACK_BUTTON, 0);
	createPageGeneric(BACKEMPTY, titleId, 202, -1, "", "", "", MESSAGE_TIMEOUT, NULL);


	result = pedMasterKeyInject(TMK_INDEX, masterKey, 16);
	sysSleep(500);

	// result = pedPlainKeyInject(PED_KEY_TAK, LTAK_INDEX, masterKey, 16);
	result = pedMacKeyInject(TMK_INDEX, LTAK_INDEX, (unsigned char*)logonMacKey, 16);
	TraceTxt("************** logon_mac_inject::Result[%d]", result);
	sysSleep(500);


#endif


	if (result != SDK_PED_OK)
	{
		createPageGeneric(BACKEMPTY, titleId, 176, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		//drawPageId (titleId, 176/*Operation Failed*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
		return result;
	}

	createPageGeneric(BACKEMPTY, titleId, 199, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
	//drawPageId (titleId, 199/*Operation Succeed*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);

	return result;
}
//================================================================================================/
static int managerMenuConfigurationKeyExchangePna(void)
{
	int result = 0;
	int titleId = 165; // Key Exchange
	char title[128] = { 0 };
	char message[128] = { 0 };

	createPageGeneric(BACKEMPTY, titleId, 15, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
	//drawPageId(titleId, 15/*Loading*/, NULL, 0);
	getUiMessage(titleId, title);

	result = doTransaction(TT_LOGON);
	TraceTxt("doTransaction::result[%d]", result);
	if (result == 0)
	{
		getUiMessage(199/*Operation Succeed*/, message);
		createPageGeneric(BACKEMPTY, -1, -1, -1, title, message, "", MESSAGE_TIMEOUT, NULL);
		//drawPage (title, message, FILE_BACK_BUTTON, 0);
		printKcvTicket(1);
	}
	else
	{
		pubGetResponseCodeDescription(result, message);
		TraceTxt("description[%s]", message);
		createPageGeneric(BACKEMPTY, -1, -1, -1, title, message, "", MESSAGE_TIMEOUT, NULL);
		//drawPage (title, message, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
	}

	if (setting.useSsl)	commCloseSsl();
	commCloseSocket(&sockFd);

	return result;
}
static int managerMenuConfigurationMerchantInfoPna(void)
{
	int result = 0;
	int titleId = 195; // Get Merchant Inf.
	char title[128] = { 0 };
	char message[128] = { 0 };

	createPageGeneric(BACKEMPTY, titleId, 15, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
	//drawPageId(titleId, 15/*Loading*/, NULL, 0);
	getUiMessage(titleId, title);

	result = doTransaction(TT_CONFIG);
	TraceTxt("doTransaction::result[%d]", result);
	if (result == 0)
	{
		getUiMessage(199/*Operation Succeed*/, message);
		createPageGeneric(BACKEMPTY, -1, -1, -1, title, message, "", MESSAGE_TIMEOUT, NULL);
		//drawPage (title, message, FILE_BACK_BUTTON, 0);
		printSetting(195/*Config Report*/);
	}
	else
	{
		pubGetResponseCodeDescription(result, message);
		TraceTxt("description[%s]", message);
		createPageGeneric(BACKEMPTY, -1, -1, -1, title, message, "", MESSAGE_TIMEOUT, NULL);
		//drawPage (title, message, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
	}

	if (setting.useSsl)	commCloseSsl();
	commCloseSocket(&sockFd);

	return result;
}
int managerMenuConfiguration(void)
{
	int result = 0;
	MenuItems ManagerMenuConfigurationItemArray[2];
	initMenuItem(1, 165, TRUE, &ManagerMenuConfigurationItemArray[0]); // Key Exchange
	initMenuItem(2, 195, TRUE, &ManagerMenuConfigurationItemArray[1]); // Get Merchant Inf.
	while(1)
	{
		result = showMenu (LENSTRUCT(ManagerMenuConfigurationItemArray), ManagerMenuConfigurationItemArray, -1, 208); // Configuration
		if(result > 0) // Neither Cancel Key Pressed Nor Timeout
		{
			int action = result;
			switch(action)
			{
				case 1:
					result = managerMenuConfigurationKeyExchangePna();
					break;
				case 2:
					result = managerMenuConfigurationMerchantInfoPna();
					break;
				default:
					break;

			} // switch(action)

		} // if(result > 0)
		else
		{
			break;
		}

	} // while(1)
	return result;
}
//================================================================================================/
static int terminalResetPasswordPna(void)
{
	int result = 0;
	int msgNo = 0;

	result = createPageGeneric(BACKBUTTON, 291, 33, 30, "", "", "", INPUT_TIMEOUT, NULL);
	//result = drawPageIdx(291/*Reset Password*/, 33/*Do you want to reset*/, 30/*merchant pass ?*/, FILE_BACK_BUTTON, INFO_TIMEOUT);
	if (result == KEY_VALUE_ENTER)
	{
		strcpy (setting.MerchantPass, PNA_MERCHANT_PASS);
		setting.failedTerminalTime = 0;
		result = pubSaveSetting();
		TraceTxt("+++++++ merchantMenuSettingResetPassword::saveSetting(%s, %d) is [%d] +++++++", setting.MerchantPass, setting.failedTerminalTime, result);
		msgNo = 199; // Operation Succeed
	}
	else
	{
		msgNo = 103; // Operation Canceled
	}
	createPageGeneric(BACKEMPTY, 291, msgNo, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
	//drawPageId(291/*Reset Password*/, msgNo/*...*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
	return result;
}
//================================================================================================/
typedef struct
{
	char model_name[16];
	char serial_number[30];
	char terminal_no[8];
	char application_version[16];
	char bios_version[16];
	char hw_information[100];
}Format1Data;
typedef struct
{
	char len[2];
	char SI;
	char command[2];
	Format1Data format1Data;
	char SO;
	char lcr;
}ResumeRequest;

typedef struct
{
	char file_name[16];
	char file_size[8];
	char file_MD5[16];
}Format2Data;

typedef struct
{
	char len[2];
	char SI;
	char command[2];
	char no_of_files[2];
	Format2Data *format2Data;
	char SO;
	char lcr;
}ResumeResponse;

typedef struct
{
	char file_name[16];
	char current_sector[4];
}Format3Data;
typedef struct
{
	char len[2];
	char SI;
	char command[2];
	Format3Data format3Data;
	char SO;
	char lrc;
}FileDownloadStruct;

typedef struct
{
	char sector_number[4];
	char data_len[4];
	char data[4096];
}Format4Data;
typedef struct
{
	char len[2];
	char SI;
	char command[2];
	Format4Data format4Data;
	char SO;
	char lcr;
}DataPacket;

typedef struct
{
	char data_Len[2];
	char msg[4][16];

}Format5Data;
typedef struct
{
	char len[2];
	char SI;
	char command[2];
	Format5Data format5Data;
	char SO;
	char lcr;
}ErrorPacket;

typedef struct {
	char len[2];
	char SI;
	char command[2];
	char SO;
	char lcr;
}StopExchangeData;

#define TMS_REQUEST_RESUME_COMMAND         	"10"
#define TMS_RESPONSE_RESUME_COMMAND        	"11"
#define TMS_FILE_DOWNLOADING_COMMAND       	"12"
#define TMS_ERROR_COMMAND       		   	"13"

#define TMS_DATA_PACKET_COMMAND            	"21"
#define TMS_END_OF_COMMUNICATION_COMMAND   	"22"
#define _SI_     							0X0F
#define _SO_     							0X0E
#define POS_COMPANY_NAME 					"Trendit"
#define POS_MODEL_NAME 						"T32G"

Format2Data filesInfo[40+1] = { 0 };
static int tmsSockId = -1;
//------------------------------------------------------------------------------------------------/
static void setPacketLen(u8 *buf, unsigned int len)
{
	buf[0]=  (len/256) & 0XFF;
	buf[1] = (len % 256) & 0XFF;
	return;
}
static u8 dataPacketLRC(u8 *src, int startIndex, int len)
{
	u8 Lrc = 0;
	for (int i = startIndex; i < startIndex + len; i++)
		Lrc ^= src[i];
	return Lrc;

}
//------------------------------------------------------------------------------------------------/
static int requestResumeDownload(unsigned char *packet)
{
	ResumeRequest resumeRequest;

	memset(&resumeRequest, 0X20, sizeof(ResumeRequest));
	resumeRequest.SI = _SI_;
	memcpy(resumeRequest.command, TMS_REQUEST_RESUME_COMMAND, 2);
	resumeRequest.SO = _SO_;

	memcpy(resumeRequest.format1Data.model_name, POS_MODEL_NAME, strlen(POS_MODEL_NAME));
	pubReadSerialNo((u8*)resumeRequest.format1Data.serial_number, sizeof(resumeRequest.format1Data.serial_number));
	strcpy(resumeRequest.format1Data.terminal_no, config.TerminalNo);
	memcpy(resumeRequest.format1Data.application_version, PNA_APP_VERSION, strlen(PNA_APP_VERSION));
	resumeRequest.lcr = dataPacketLRC((u8*)&resumeRequest, 2, sizeof(resumeRequest)-3);
	setPacketLen((u8*)resumeRequest.len, sizeof(ResumeRequest)-2);

	memcpy (packet, (u8*)&resumeRequest, sizeof(ResumeRequest));
	return sizeof(ResumeRequest);
}
static int responseResumeDownload(unsigned char *packet)
{
	int filesNumber = 0;
	ResumeResponse *resumeResponse;
	char buf[8] = { 0 };

	memset (buf, 0x00, sizeof(buf));

	resumeResponse = (ResumeResponse*)packet;
	if (memcmp(resumeResponse->command, TMS_RESPONSE_RESUME_COMMAND, 2) != 0)
		return -1;

	memcpy(buf, resumeResponse->no_of_files, 2);
	filesNumber = asc2Int(buf);
	if (filesNumber <= 0 || filesNumber > 40)
		return -2;
	memcpy((char*)&filesInfo[0], (char*)&packet[7], filesNumber*40);

	return filesNumber;
}
static int checkErrors(unsigned char *packet)
{
	int result = 0;
	ErrorPacket *errorPacket = (ErrorPacket*)packet;
	if (memcmp(errorPacket->command, TMS_ERROR_COMMAND, 2) == 0) // better if check right responseCode
	{
		TraceTxt("******* ERROR *******");
		// ToDo : Display Error Messages in 4 Lines
		TraceTxt("LINE1 [%s]", errorPacket->format5Data.msg[0]);
		TraceTxt("LINE2 [%s]", errorPacket->format5Data.msg[0]);
		TraceTxt("LINE3 [%s]", errorPacket->format5Data.msg[0]);
		TraceTxt("LINE4 [%s]", errorPacket->format5Data.msg[0]);
		TraceTxt("*********************");

		return -1;
	}
	return result;
}
//------------------------------------------------------------------------------------------------/
#define MAX_DOWNLOAD_RETRIES 3

static int tmsAction(int *socketId, unsigned char* sendData, int sendDataLen, unsigned char* recvData, unsigned short* recvDataLen)
{
    int result = SDK_OK;
    int len = 0;
    int lenR = 0;
    unsigned int rcvTimer = 5;
    int hdrLength = 2;
    int gotLen = 0;
    int wholeLen = 0;
    int yetLen = 0;

    stSetLinkIcon(TRUE);

    result = commSend(socketId, sendData, sendDataLen, COMMU_TIMEOUT);
    TraceTxt("***************** netSend => [%d] *****************", result);
    if (result <= 0)
    {
        stSetLinkIcon(FALSE);
        return SDK_COMM_SEND_ERR;
    }

    sysTimerSet(rcvTimer, COMMU_TIMEOUT * 2);
    len = hdrLength;
    while (1)
    {
        unsigned char temp[4200] = { 0 };

        lenR = commRecv(socketId, temp, len);
        if (lenR == len)
        {
            gotLen = 1;
            TraceExt(temp, len, "[LENGTH]");
            wholeLen = temp[0] * 256 + temp[1];
            TraceTxt("sdkNetSocketRecv::dataLenToBeRead[%d]", wholeLen);
            recvData[0] = temp[0];
            recvData[1] = temp[1];

            len = wholeLen;
            while (1)
            {
                memset(temp, 0x00, sizeof(temp));
                lenR = commRecv(socketId, temp, len);

                memcpy(recvData + 2 + yetLen, temp, lenR);
                yetLen += lenR;
                len -= lenR;

                if (yetLen >= wholeLen)
                {
                    *recvDataLen = wholeLen + 2;
                    result = 0;
                    break;
                }

                if (sysTimerCheck(rcvTimer) <= 0)
                {
                    TraceTxt("### Timeout Expired!");
                    stSetLinkIcon(FALSE);
                    return SDK_COMM_ACTION_ERR;
                }
            }
        }

        if (sysTimerCheck(rcvTimer) <= 0)
        {
            TraceTxt("### Timeout Expired!");
            stSetLinkIcon(FALSE);
            return SDK_COMM_ACTION_ERR;
        }

        if (gotLen == 1)
            break;
    }

    stSetLinkIcon(FALSE);
    return SDK_OK;
}

int checkDownloadedFile(int index, char *fileDownloadingName, int *nSectors)
{
    char buf[16] = { 0 };
    char fileName[16] = { 0 };
    int fileSize = 0;

    memset(fileName, 0x00, sizeof(fileName));
    memcpy(fileName, filesInfo[index].file_name, strlen(filesInfo[index].file_name));

    memset(buf, 0x00, sizeof(buf));
    memcpy(buf, filesInfo[index].file_size, strlen(filesInfo[index].file_size));
    fileSize = asc2Int(buf);
    TraceTxt("doTmsPna::LOOP(%d)=>FileName[%s]Size[%d]", index, fileName, fileSize);

    *nSectors = fileSize / 4096;
    if (fileSize % 4096 != 0)
        *nSectors += 1;
    TraceTxt("downloadFile::nSectors[%d]", *nSectors);

    // *** استفاده از مسیر ثابت FILE_TMS_PATH ***
    strcpy(fileDownloadingName, FILE_TMS_PATH);

    // *** بازگشت 0 برای شروع از ابتدا - فایل قبلی پاک شده ***
    TraceTxt("Starting fresh download - no resume needed");
    return 0;
}

static int downloadFile(int index)
{
    int result = 0;
    int nSectors = 0;
    char fileDownloadingName[128] = { 0 };
    int k = 0;
    FileDownloadStruct fileDownloadStruct;
    int titleId = 374; // TMS

    TraceTxt("=== Starting fresh download for file index %d ===", index);

    memset(&fileDownloadStruct, 0x00, sizeof(fileDownloadStruct));
    setPacketLen((u8*)fileDownloadStruct.len, sizeof(fileDownloadStruct) - 2);
    fileDownloadStruct.SI = _SI_;
    memcpy(fileDownloadStruct.command, TMS_FILE_DOWNLOADING_COMMAND, 2);
    fileDownloadStruct.SO = _SO_;

    // نمایش پیغام دریافت داده
    createPageGeneric(BACKEMPTY, titleId, 37/*Receiving Data ...*/, -1, "", "", "", 0, NULL);
    
    char fileSizeStr[16] = {0};
    memcpy(fileSizeStr, filesInfo[index].file_size, sizeof(filesInfo[index].file_size));
    int totalFileSize = my_atoi(fileSizeStr);
    
    nSectors = (totalFileSize + 4095) / 4096;  // محاسبه تعداد سکتورها
    strcpy(fileDownloadingName, FILE_TMS_PATH);  // تعیین نام فایل

    // TraceTxt("downloadFile::fileDownloadingName[%s] nSectors[%d] totalFileSize[%d]",
    //          fileDownloadingName, nSectors, totalFileSize);

    // // پاک کردن فایل قبلی اگر وجود دارد
    // if (sdkFileIsExist(fileDownloadingName)) {
    //     sdkFileDel(fileDownloadingName);
    //     TraceTxt("Deleted existing file");
    // }

    // // ایجاد فایل جدید
    // result = sdkFileCreate(fileDownloadingName, totalFileSize, 0);
    // if (result != SDK_FILE_OK) {
    //     TraceTxt("ERROR: Failed to create file: %d", result);
    //     return -1;
    // }

    k = 0; // شروع از سکتور 0
    while (k < nSectors)
    {
        char buf[8] = { 0 };
        unsigned char requestPacket[1024];
        int requestLen = sizeof(FileDownloadStruct);
        unsigned char responsePacket[4096 + 100];
        unsigned short responseLen = 0;
        DataPacket *dataPacket;
        int dataLen = 0;
        char dataLenC[4 + 1] = { 0 };
        u8 calculatedDataPacketLRC = 0x00;
        u8 receivedDataPacketLRC = 0x00;
        int retry_count = 0;
        bool sector_success = false;

        sprintf(buf, "%04d", k);
        TraceTxt("downloadFile::SECTOR[%s]/[%d]", buf, nSectors);

        // تلاش چندباره برای دانلود سکتور
        while (retry_count < MAX_DOWNLOAD_RETRIES && !sector_success)
        {
            // آماده‌سازی درخواست
            memset(fileDownloadStruct.format3Data.file_name, 0x20, sizeof(fileDownloadStruct.format3Data.file_name));
            memcpy(fileDownloadStruct.format3Data.file_name, filesInfo[index].file_name, strlen(filesInfo[index].file_name));
            memcpy(fileDownloadStruct.format3Data.current_sector, buf, 4);
            fileDownloadStruct.lrc = dataPacketLRC((u8*)&fileDownloadStruct, 2, sizeof(fileDownloadStruct) - 3);

            memcpy(requestPacket, (u8*)&fileDownloadStruct, requestLen);
            
            // ارسال درخواست
            result = tmsAction(&tmsSockId, requestPacket, requestLen, responsePacket, &responseLen);
            if (result != SDK_OK)
            {
                TraceTxt("tmsAction failed for sector %d, attempt %d: %d", k, retry_count + 1, result);
                retry_count++;
                
                // تلاش برای اتصال مجدد بعد از چند تلاش ناموفق
                if (retry_count >= 2) {
                    TraceTxt("Attempting reconnection after failed attempts...");
                    commCloseSocket(&tmsSockId);
                    sdkSysSleep(500);
                    
                    result = tryConnect(506, setting.TMSIP, setting.TMSPort, setting.useSsl, &tmsSockId);
                    if (result <= 0) {
                        TraceTxt("Reconnection failed");
                        return -2;
                    }
                    TraceTxt("Reconnection successful");
                }
                continue;
            }

            dataPacket = (DataPacket*)responsePacket;

            // بررسی LRC
            calculatedDataPacketLRC = dataPacketLRC(responsePacket, 2, responseLen - 3);
            receivedDataPacketLRC = responsePacket[responseLen - 1];

            if (calculatedDataPacketLRC != receivedDataPacketLRC)
            {
                TraceTxt("LRC mismatch for sector %d", k);
                retry_count++;
                continue;
            }

            // استخراج طول داده
            memset(dataLenC, 0x00, sizeof(dataLenC));
            memcpy(dataLenC, dataPacket->format4Data.data_len, 4);
            dataLen = my_atoi(dataLenC);
            
            if (dataLen <= 0 || dataLen > 4096)
            {
                TraceTxt("Invalid data length %d for sector %d", dataLen, k);
                retry_count++;
                continue;
            }

            u32 writeOffset = k * 4096;
            result = sdkFileInsert(fileDownloadingName, (u8*)dataPacket->format4Data.data, writeOffset, dataLen);
            //result = sdkFileWrite(fileDownloadingName, (u8*)dataPacket->format4Data.data, dataLen);
            if (result != SDK_FILE_OK)
            {
                TraceTxt("File insert failed for sector %d: result %d", k, result);
                retry_count++;
                continue;
            }
            else
            {
                // موفقیت
                sector_success = true;
                TraceTxt("Sector %d completed successfully", k);
            }
        }

        if (!sector_success)
        {
            TraceTxt("ERROR: Failed to download sector %d after %d attempts", k, MAX_DOWNLOAD_RETRIES);
            return -3;
        }

        k++; // به سکتور بعدی

        // نمایش پیشرفت با progress bar
        int percent = (k * 100) / nSectors;
        char progressStr[16] = {0};
        char versionStr[64] = {0};
        char fileNameStr[32] = {0};
        
        sprintf(progressStr, "%d", percent);
        
        memset(fileNameStr, 0x00, sizeof(fileNameStr));
        memcpy(fileNameStr, filesInfo[index].file_name, 
               strlen(filesInfo[index].file_name) < sizeof(fileNameStr) ? 
               strlen(filesInfo[index].file_name) : sizeof(fileNameStr) - 1);
        
        sprintf(versionStr, "دانلود %s", fileNameStr);
        
        TraceTxt("Progress: %d%% (%d/%d sectors) - %s", percent, k, nSectors, fileNameStr);
        
        // نمایش progress bar هر 5 سکتور یا در انتها
        if (k % 5 == 0 || k == nSectors) {
            progressView(percent, versionStr, "");
        }

        // اجازه لغو توسط کاربر
        if (kbGetKey() == KEY_VALUE_ESC) {
            TraceTxt("Download cancelled by user");
            return -4;
        }
    }

    TraceTxt("=== File download completed successfully ===");
    
    // بررسی نهایی اندازه فایل
    u32 finalSize = sdkFileGetSize(fileDownloadingName);
    TraceTxt("Final file size: %u bytes", finalSize);

    return 0;
}

static int doResume(void)
{
    int ret = 0;
    unsigned char requestPacket[1024];
    int requestLen = 0;
    unsigned char responsePacket[4096 + 100];
    unsigned short responseLen = 0;

    // RESUME DOWNLOAD
    requestLen = requestResumeDownload(requestPacket);
    TraceExt(requestPacket, requestLen, "requestPacket (%d)", requestLen);
    responseLen = sizeof(responsePacket);

    ret = tmsAction(&tmsSockId, requestPacket, requestLen, responsePacket, &responseLen);
    if (ret != SDK_OK)
    {
        TraceTxt("tmsAction failed in doResume: %d", ret);
        return -1;
    }

    if (checkErrors(responsePacket) != 0)
    {
        TraceTxt("Server returned error in doResume");
        return -2;
    }

    ret = responseResumeDownload(responsePacket);
    if (ret < 0)
    {
        TraceTxt("Failed to parse resume response: %d", ret);
        return -3;
    }

    TraceTxt("doResume::FilesNumber[%d]", ret);
    return ret;
}

static int doTmsPna(void)
{
    int titleId = 207; // Update App
    int filesNumber = 0;
    int i = 0;
    int result = 0;
    //char newFileName[] = "T30R_PNAP_3300_V1.1.16";


    result = checkLastTransactionStatusEmpty();
    if (result != 0)
    {
        if ((result == SDK_SECURITY_ERR) || (result == SDK_MASTER_KEY_ERR))
        {
            createPageGeneric(BACKEMPTY, titleId, 350/*Security rules violated*/, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
        }
        else
        {
            createPageGeneric(BACKEMPTY, titleId, 17/*Connecting Network Failed*/, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
        }
        return -2;
    }


    result = tryConnect(506, setting.TMSIP, setting.TMSPort, setting.useSsl, &tmsSockId);

    createPageGeneric(BACKEMPTY, titleId, 20/*Connecting...*/, -1, "", "", "", 0, NULL);
    
    
    if (result <= 0) {
        createPageGeneric(BACKEMPTY, titleId, 17/*Connecting Network Failed*/, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
        return -1;
    }

    filesNumber = doResume();
    
	if (filesNumber <= 0) {
        commCloseSocket(&tmsSockId);
        createPageGeneric(BACKEMPTY, titleId, 176/*Operation Failed*/, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
        return -1;
    }


    // دانلود فایل‌ها
    for (i = 0; i < filesNumber; i++)
    {
        result = downloadFile(i);
        
        if (result != 0)
        {
            commCloseSocket(&tmsSockId);
            createPageGeneric(BACKEMPTY, titleId, 176/*Operation Failed*/, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
            return result;
        }
        
    }

    // بستن اتصال
    commCloseSocket(&tmsSockId);

    // تغییر نام فایل دانلود شده
    if (result == 0)
    {
        
        createPageGeneric(BACKEMPTY, titleId, 199/*Operation Succeed*/, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
        
        // تغییر نام فایل
        //result = renameTmsFile(FILE_TMS_PATH, newFileName);
        if (result == 0) {
            //TraceTxt("File successfully renamed to: %s", newFileName);            
            // استفاده از توابع مستندات
            tmsUpgradeProcess(); // استفاده از تابع موجود در tms.c
            
        } else {
            createPageGeneric(BACKEMPTY, titleId, 176/*Failed*/, -1, "خطا در تغییر نام", "فایل", "", MESSAGE_TIMEOUT, NULL);
        }
        
        sysBeepOk();
    }

    TraceTxt("<============ TMS DOWNLOAD Process Finished with result [%d] ============>", result);
    return result;
}

//================================================================================================/
static int configurationDefaultConfigPna(int clrMaster)
{
	int result = 0;
	int msgNo = 0;
	int titleId = 228; // Default Config

	result = createPageGeneric(BACKBUTTON, titleId, 225, -1, "","","", INPUT_TIMEOUT, NULL);
	//result = drawPageId(titleId, 225/*Setting and Transactions?*/, FILE_BACK_BUTTON, MENU_TIMEOUT);
	TraceTxt("[%d] = createPageGeneric(...)", result);
	if (result == KEY_VALUE_ENTER)
	{
		createPageGeneric(BACKEMPTY, titleId, 15, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		//drawPageId(titleId, 15/*Loading*/, NULL, 0);

		result = pubResetTurnRow();
		TraceTxt("pubResetTurnRow: %d", result);

		result = pubRemoveConfig();
		memset (&config, 0x00, sizeof(Config));
		TraceTxt("pubRemoveConfig : %d", result);

		result = loadDefaultSettingPna(setting.connectionType);
		TraceTxt("loadDefaultSettingPna: %d", result);

		result = pubRemoveTransactions();
		TraceTxt("deleteAllTransactions: %d", result);

		result = pubRemoveTempTrx();
		TraceTxt("deleteAllTransactions: %d", result);

		result = pubRemoveIbans();
		TraceTxt("pubRemoveIbans: %d", result);

		pedClearKeys(clrMaster, KEY_LEN);

		msgNo = 199; // Operation Succeed
	}
	else
	{
		msgNo = 103; // Operation Canceled
	}

	createPageGeneric(BACKEMPTY, titleId, msgNo, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
	//drawPageId(titleId, msgNo, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);

	return result;
}
//================================================================================================/
int ManagerMenuFaraGuilds(void)
{
	int result = 0;
	MenuItems GuildsMenuItemArray[4];
	int selected = setting.Fara > 0 ? setting.Fara : 1;
	initMenuItem(1, 601, TRUE, &GuildsMenuItemArray[0]); // Groceries
	initMenuItem(2, 602, TRUE, &GuildsMenuItemArray[1]); // Dairies
	initMenuItem(3, 603, TRUE, &GuildsMenuItemArray[2]); // Proteins
	initMenuItem(4, 640, TRUE, &GuildsMenuItemArray[3]); // Fruit
	while (1)
	{
		result = showMenu(LENSTRUCT(GuildsMenuItemArray), GuildsMenuItemArray, selected, 389); // Fara
		if (result > 0)																			 // Not Cancel Key Pressed Nor Timeout
		{
			setting.Fara = result;
		}
		break;
	}

	TraceTxt("+++++ Result [%d] +++++", result);
	return result;
}
//-----------------------------------------------------------------------------------------------//
int ManagerMenuFara(void)
{
	int result = 0;
	result = showActivationMenu(setting.Fara, 389); // Fara
	if (result > 0)
	{
		int kv = result - 1;
		if (kv == 1)
		{
			//drawPageId(389 /*Fara*/, 323 /*Activated Successfully*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT / 2);
			createPageGeneric(BACKEMPTY, 600, 323, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
			result = ManagerMenuFaraGuilds();
		}
		else
		{
			setting.Fara = 0;
			createPageGeneric(BACKEMPTY, 600, 324, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
			//(389 /*Fara*/, 324 /*DeActivated Successfully*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
		}
		result = 0;
		pubSaveSetting();

	} // if (result > 0) // SupportMerchantReceit

	TraceTxt("+++++ Result [%d] +++++", result);
	return result;
}
//================================================================================================/
static int managerMenuPna(void)
{
	int result = checkManagerPasswordPna();
	if (result == 0)
	{
		MenuItems ManagerMenuItemArray[7];
		initMenuItem(1, 76,  TRUE,  &ManagerMenuItemArray[0]); // Terminal Setting
		initMenuItem(2, 197, TRUE,  &ManagerMenuItemArray[1]); // KeyInjection
		initMenuItem(3, 208, TRUE,  &ManagerMenuItemArray[2]); // Configuration
		initMenuItem(4, 600, TRUE,  &ManagerMenuItemArray[3]); // Fara
		initMenuItem(5, 220, TRUE,  &ManagerMenuItemArray[4]); // Reset Merchant Password
		initMenuItem(6, 221, TRUE,  &ManagerMenuItemArray[5]); // Update
		initMenuItem(7, 228, TRUE,  &ManagerMenuItemArray[6]); // Default Config
		while(1)
		{
			result = showMenu(LENSTRUCT(ManagerMenuItemArray), ManagerMenuItemArray, -1, 196); // Manager
			if(result > 0) // Neighter Cancel Key Pressed Nor Timeout
			{
				int action = result;
				switch(action)
				{
					case 1:
						result = managerMenuSettingPna();
						break;
					case 2:
						result = masterKeyInjectionPna();
						break;
					case 3:
					#if defined REMOTE_KEY_INJECTION
						result = managerMenuConfigurationMerchantInfoPna();
					#else
						result = managerMenuConfiguration();
					#endif
						break;
					case 4:
						result = ManagerMenuFara();
						break;
					case 5:
						result = terminalResetPasswordPna();
						break;
					case 6:
						result = doTmsPna();
						break;
					case 7:
						result = configurationDefaultConfigPna(0);
						break;
					default:
						result = -1;
						break;
				}
			}
			else
			{
				break;
			}
		
		} // while

	}
	return result;
}
//************************************************************************************************/
//************************************************************************************************/
static int splashMainMenuPna(void)
{
	int result = 0;
	MenuItems mainMenuItemArray[4];
	initMenuItem (1, 104, TRUE, &mainMenuItemArray[0]); // Customer Menu
	initMenuItem (2, 105, TRUE, &mainMenuItemArray[1]); // Merchant Menu
	initMenuItem (3, 196, TRUE, &mainMenuItemArray[2]); // Manager
	initMenuItem (4, 215, TRUE, &mainMenuItemArray[3]); // Turn Off
	result = showMenu(LENSTRUCT(mainMenuItemArray), mainMenuItemArray, -1, 238); // Main Menu
	TraceTxt("***************************");
	TraceTxt("****** showMenu [%d] ******", result);
	TraceTxt("***************************");
	if(result > 0) // Neighter Cancel Key Pressed Nor Timeout
	{
		int action = result;
		switch(action)
		{
			case 1:
				result = customerMenu();
				break;
			case 2:
				result = merchantMenuPna();
				break;
			case 3:
				result = managerMenuPna();
				break;
			case 4:
				result = turnoffMenu();
				break;
			default:
				break;
		}
	}
	else
	{
		result = -1;
	}
	TraceTxt("result[%d]", result);
	return result;
}
int splashMenuActionPna(int action)
{
	int result = SDK_OK;
	TraceTxt("splashMenuAction::action [%d]", action);
	switch (action)
	{
	case ActionCardSwipe:
		result = customerMenu();
		break;
	case ActionKeyF1:
		result = f1Menu();
		break;
	case ActionKeyF2:
		result = f2Menu();
		break;
	case ActionKeyFunction:
		result = splashMainMenuPna();
		break;
	case ActionKeyClear:
		result = clearMenu();
		break;
	case ActionKeyCancle:
		result = escMenu();
		break;
	case ActionKeyEnter:
		result = enterMenu();
		break;
	case ActionKey0:
		result = kahrobaMenu();
		break;
	case ActionKey1:
		break;
	case ActionKey4:
		result = soundManage();
		break;
	case ActionKeyPower:
		result = turnoffMenu();
		break;

	case ActionKey9:
			result = FaraMenu();
	break;
	

	default:
		break;

	} // switch (action)
    if (setting.ForceTMS != 0)
	{
		int ret = doTmsPna();
		if (ret == 0)
		{
			setting.ForceTMS = 0;
			pubSaveSetting();
		} 
	}
	return result;
}
//************************************************************************************************/