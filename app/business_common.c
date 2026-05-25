/*
 ============================================================================
  business_common.c
  Created on: Sep 08, 2024
  Author: Mo
 ============================================================================
 */
/**************************************************************************************/
#include "business_common.h"
#include "business_pna.h"
#include "crossCutting.h"
#include "display.h"
#include "messages.h"
#include "menu.h"
#include "print.h"
#include "statusBar.h"
#include "tmsApi.h"
#include "libUi.h"
#include "socket_manager.h"
/**************************************************************************************/
#define TIME_OUT (30 * 1000)
#define SDK_GPRS_CHANGE_SIM_CARD_ID 46
#define SDK_GPRS_CHECK_SIM_CARD_ID 47
#define LOGIN_TIMEOUT 8000

FaraBasket faraBasket;

/**************************************************************************************/
int moduleInit(void)
{
	int result = 0;
	int incompleteExists = 0;
	int simId = 0;
	BaseStationInfo stInfo;
	wireless_net_info_t netInfo;

	sysBeep();
	sockFd = -1;

	scrClearScreen();
	sysGetTerminalInfo();

	//strcpy(releaseDate, "1404-07-22"); // "1403-11-09");
	strcpy(releaseDate, PNA_RELEASE_DATE);

	result = pubLoadSetting();
	TraceTxt(">>>>>>>>>>>> pubLoadSetting [%d] <<<<<<<<<<<<<<", result);
	if (result != SDK_FILE_OK)
	{
		result = loadDefaultSettingPna(setting.connectionType);
		TraceTxt(">>>>>>>>>>>> [%d] = loadDefaultSettingPna(%d) ... ", result, setting.connectionType);
	}
    lv_port_touchpad_set_enable(setting.touchStatus);
	if (setting.PowerSavingTimeout <= 0)
	{
		setting.PowerSavingTimeout = 1;
	}
	if (setting.PowerOffTimeout <= 0)
	{
		setting.PowerOffTimeout = 60;
	}
	if ((setting.PrintStyle < 0) || (setting.PrintStyle > 1))
		setting.PrintStyle = 0;
	TraceTxt("\r\n\r\n>>>>>>>>>>>> moduleInit::SoundVolume [%d] <<<<<<<<<<<<<<\r\n\r\n", setting.SoundVolume);
	if ((setting.SoundVolume < 0) || (setting.SoundVolume > 6))
	{
		setting.SoundVolume = 0;
	}
	result = sysSetDeviceVolume(setting.SoundVolume);
	TraceTxt("[%d] = sysSetDeviceVolume(%d);", result, setting.SoundVolume);
	TraceTxt("####################################################");
	if ((setting.screenLight <= 0) || (setting.screenLight > 6))
	{
		setting.screenLight = 4;
	}
	result = scrSetScreenLight(setting.screenLight);
	TraceTxt("[%d] = scrSetScreenLight(%d);", result, setting.screenLight);
	TraceTxt("####################################################");

	result = pubLoadConfig();
	TraceTxt(">>>>>>>>>>>> pubLoadConfig [%d] <<<<<<<<<<<<<<", result);
	// memset (config.MerchantName, 0x00, sizeof(config.MerchantName));
	// pubSaveConfig();

	uiStBarInit();

	createPageGeneric(BACKEMPTY, 15, 16, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
	// drawPageLoading(15 /*Loading*/, 16 /*Connecting Network*/, FILE_BACK_LOADING, 1000);
#if defined APP_RESET
	int titleId = 228; // Default Config
	createPageGeneric(BACKBUTTON, titleId, 225, 666, "", "", "", INPUT_TIMEOUT, NULL) if (result == KEY_VALUE_ENTER)
	{
		pubRemoveTransactions();
		pubRemoveSetting();
		pubRemoveConfig();
		pubResetTurnRow();
		pubRemoveIbans();
		pubRemoveAccountInfo();
		pubRemoveShiftFile();

		createPageGeneric(BACKEMPTY, titleId, 199, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		createPageGeneric(BACKEMPTY, 315, 313, -1, "", "", "", MESSAGE_TIMEOUT, NULL);

		pubPowerOff();
		return -1;
	}
	else
	{
		createPageGeneric(BACKEMPTY, 215, 313, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		pubPowerOff();
		return -1;
	}
#endif

	if ((setting.connectionType <= 0) || (setting.connectionType > 2))
		setting.connectionType = SOCKET_ROUTE_CELLULAR;
	TraceTxt(">>>>>>>>>>>> setting.connectionType [%d] <<<<<<<<<<<<<<", setting.connectionType);

	// ToDo : gprsReadImei();
	if (setting.connectionType == SOCKET_ROUTE_CELLULAR)
	{
		result = changeConnectionTypeGprs(0);
	}
	else
	{

		result = commSetMode(SOCKET_ROUTE_WIFI, 0);
		TraceTxt("[%d] = commSetMode(SOCKET_ROUTE_WIFI)", result);
		if (result == SDK_WIFI_OK)
		{
			result = sdkWifiConnectAP(&setting.wifiApInfo, &setting.wifiAPPasswordInfo);
			TraceTxt("[%d] = sdkWifiConnectAP()", result);
			if (result == SDK_WIFI_OK)
			{
				result = commPollWifiConnectStatus();
				TraceTxt("[%d] = commPollWifiConnectStatus()", result);
			}
		}
	}

	if (result < 0)
	{
		result = changeConnectionSetting();
	}

	// pubRemoveShiftFile();
	// setting.sqlTrxId = 0;

	commGetModuleInfo(setting.Imei);
	TraceTxt("setting.Imei is [%s]", setting.Imei);

	pubSaveSetting();

	TraceTxt("*****@(00)@ SetupConnection Result [%d] @(00)@*****", result);

	// lv_timer_handler();	// Update UI for example StatusBar

	if (result == SDK_OK)
	{
		TraceTxt("*****@(00)@ checkLastTransactionStatus... [%d] @(00)@*****", result);
		result = checkLastTransactionStatus(&incompleteExists);
		TraceTxt("*****@(00)@ [%d] = checkLastTransactionStatus(%d)) @(00)@*****", result, incompleteExists);
	}

	return result;
}
/********************************************************************/
int isConfigDone(int keyLen)
{
	int result = SDK_OK;
	TraceTxt("isConfigDone::strlen(config.TerminalNo):[%d]strlen(config.MerchantNo):[%d]",
			 strlen(config.TerminalNo), strlen(config.MerchantNo));
	if ((strlen(config.TerminalNo) == 0) ||
		(strlen(config.MerchantNo) == 0))
		return -110;
	return result;
}
static int getPosStateFirst(void)
{
	int result = 0;
	int incompleteExists = 0;
	BatteryStatus batSt = {0};
	int blv = 0;

	createPageGeneric(BACKEMPTY, 28, 202, -1, "", "", "", 0, NULL);

	// drawPageId(28 /*Check Device Status*/, 202 /*Please Wait*/, FILE_BACK_EMPTY, 0);

	result = sdkSysGetBatteryStatus(&batSt);
	blv = batSt.mBatteryLevel;
	TraceTxt("::::::::::::::::::::::::::::::::::::::sdkSysGetBatteryStatus [level(%d)] [charging(%d)]", blv, batSt.mIsCharging);
	if ((!batSt.mIsCharging) && (blv == SYS_BATTERY_LEVEL_NULL || blv == SYS_BATTERY_LEVEL_0))
	{
		createPageGeneric(BACKBUTTON, 261, 262, 263, "", "", "", INPUT_TIMEOUT, NULL);
		// drawPageId2(261 /*Battery Charge*/, 262 /*Battery Low*/, 263 /*connect to*/, FILE_BACK_BUTTON, 0);
		// lcdPrintId(THIRD_MSG_ROW, 0, 382 /*connect to power*/, LV_ALIGN_TOP_MID, FONT_M, FORE_COLOR);
		kbWaitEnterAndEscKey(INFO_TIMEOUT);
		return -1;
	}
	else
		result = SDK_OK;

	////////////////////////////////////////

	result = isConfigDone(16);
	TraceTxt("::::::::::::::::::::::::::::::::::::::isConfigDone[%d]", result);
	if (result != SDK_OK)
	{
		if (result == -110)
		{

			createPageGeneric(BACKEMPTY, 208, 305, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
			// drawPageId(208 /*Configuration*/, 305 /*Check the configuration*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
		}
		if (result == -111)
		{

			createPageGeneric(BACKEMPTY, 208, 306, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
			// drawPageId(208 /*Configuration*/, 306 /*Do initial configuration*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
		}
		return -2;
	}

	////////////////////////////////////////
	// ToDo : Time Consuming ...
	// result = checkPrinter(1, 1);
	// TraceTxt( ":::::::::::::::::::::::::::::::::::::checkPrinter[%d]", result);
	// if (result != SDK_OK)
	// {
	// 	return -3;
	// }

	////////////////////////////////////////

	result = checkLastTransactionStatus(&incompleteExists);
	result = (result == 0) ? SDK_OK : result;
	TraceTxt("::::::::::::::::::::::::::::::::::::::checkLastTransactionStatus[%d]", result);
	if (result != SDK_OK)
	{
		if ((result == SDK_SECURITY_ERR) || (result == SDK_MASTER_KEY_ERR))
		{
			createPageGeneric(BACKEMPTY, 29, 350, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
			// drawPageId(29 /*Error*/, 350 /*Security rules violated*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
		}
		else
		{
			createPageGeneric(BACKEMPTY, 29, 368, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
			// drawPageId(29 /*Error*/, 368 /*Incomplete transaction*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
		}
		return -4;
	}

	// TraceTxt( "::::::::::::::::::::::::::::::::::::::setting.ForceTMS[%d]", setting.ForceTMS);
	// if (setting.ForceTMS == 2)
	// {
	// 	if (traceEnabled)
	// 		return SDK_OK;
	// 	drawPageId2(418/*Access Denied*/, 419/*For Access*/, 420/*Do Tms*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
	// 	return -5;
	// }

	// // ToDo : Set Max Count
	// checkTransactionCount();

	return result;
}
static int getCard(int headerId)
{
	int result = SDK_OK;

	if (currentTransaction.Track2[0] == '\0')
	{
		u32 timerId = 1;

		createPageGeneric(BACKSWIPE, -1, -1, -1, "", "", "", 0, NULL);

		result = magnetOpen();
		TraceTxt("\r\n*********************************** magnetOpen[%d] ***********************************\r\n", result);
		sysTimerSet(timerId, INPUT_TIMEOUT);
		while (1)
		{
			int key;
			unsigned char track2Data[40] = {0};
			int track2Len = 0;

			if (magnetRead(track2Data, &track2Len) == SDK_OK)
			{
				TraceTxt("=======>>>> magnetRead <=> TrackII (%d) [%s]", track2Len, track2Data);
				if (track2Len >= 19)
				{
					char pan[16 + 1] = {0};

					memcpy(pan, track2Data, 16);
					TraceTxt("=======>>>> getCard::PAN[%s]", pan);
					if (pubCheckLuhnAlgorithm(pan) == 1)
					{
						pubExtractTrack((char *)track2Data, strlen((const char *)track2Data));
						TraceTxt("****************************************");
						TraceTxt("Track2[%s]", currentTransaction.Track2);
						TraceTxt("PAN[%s]", pan);
						TraceTxt("maskedPAN[%s]", currentTransaction.sqlTrx.MaskedPan);
						TraceTxt("****************************************");

						result = SDK_OK; // ActionCardSwipe;
						break;

					} // if (pubCheckLuhnAlgorithm(pan) == 1)

				} // if (track2Len > 19)

			} // if (mag == 0x00)

			key = kbGetKey();
			if (key == KEY_VALUE_ESC)
			{
				return SDK_ESC;
			}

			if (sysTimerCheck(timerId) <= 0)
			{
				return SDK_TIME_OUT;
			}

		} // while (1)

		magnetClose();
		TraceTxt("\r\n\r\n\r\n*********************************** sdkIccCloseMag ***********************************\r\n\r\n\r\n");

	} // if (trxData.Track2[0] == '\0')

	return result;
}
static int getPosStateSecond(int action)
{
	int result = 0;
	int headerId = 0;

	switch (action)
	{
	case 1:
		headerId = 3; // purchase
		break;
	case 2:
		headerId = 2; // balance inquiry
		break;
	case 3:
		headerId = 56; // bill payment
		break;
	case 4:
		headerId = 57; // purchase charge
		break;
	case 5:
		headerId = 339; // purchase internet package
		break;
	case 6:
		headerId = 296; // brokerage transaction
		break;
	default:
		return -5;
	}
	result = getCard(headerId);
	TraceTxt(":::::::::::::::::::::::::::::::::::::getCard[%d]", result);
	if (result != SDK_OK)
	{
		return -6;
	}

	////////////////////////////////////////

	if ((setting.ShiftStatus == 1) && (action == 1))
	{
		Shift shift;

		memset(&shift, 0x00, sizeof(Shift));

		result = pubReadLastShift(&shift);
		TraceTxt("result [%d]", result);
		if (result >= 0)
		{
			TraceTxt("shift.stopDateTime(%d)[%s]", strlen(shift.stopDateTime), shift.stopDateTime);
			if (strlen(shift.stopDateTime) <= 0)
			{
				result = SDK_OK;
			}
			else
			{
				createPageGeneric(BACKEMPTY, headerId, 344, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
				// drawPageId(headerId, 344 /*MSG_UI_NO_ACTIVE_SHIFT*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
				return -7;
			}
		}
		else
		{
			createPageGeneric(BACKEMPTY, headerId, 344, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
			// drawPageId(headerId, 344 /*MSG_UI_NO_ACTIVE_SHIFT*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
			return -7;
		}

	} // if (setting.ShiftStatus == 1)

	return result;
}
/**************************************************************************************/
int checkTerminalPassword(int titleId, char *sPass)
{
	int result = SDK_OK;
	char pass[4 + 1] = {0};
	int length = 0;

	pubLoadSetting();
	if (setting.failedTerminalTime >= 3)
	{

		createPageGeneric(BACKEMPTY, titleId, 292, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		// drawPageId(titleId, 292 /*Terminal Password is Blocked.*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
		result = -1;
	}
	else
	{
		// if (strcmp(setting.MerchantPass, "0000") == 0)
		// {
		// 	result = 0;
		// }
		// else
		{
			// drawPageId(titleId, 40 /*Enter Password*/, FILE_BACK_BUTTON, 0);
			char title[128] = {0};

			createPageGeneric(BACKINPUT, -1, titleId, -1, "", "", "", INPUT_TIMEOUT, NULL);

			result = getString(EDIT_ROW, 4, 4, INPUT_TIMEOUT, MT_PASSWORD, pass, &length);
			TraceTxt("<<<<<<<<<<< checkPassword::pass[%s]sPass[%s]result[%d] >>>>>>>>>>>>", pass, sPass, result);
			if (result == SDK_OK)
			{
				result = strcmp(pass, sPass);
				TraceTxt("<<<<<<<<<<< checkPassword::pass[%s]sPass[%s]result[%d] >>>>>>>>>>>>", pass, sPass, result);
				if (result == 0)
				{
					// everything is OK
					result = 0;
					TraceTxt("checkTerminalPassword::failedTerminalTime[%d]****", setting.failedTerminalTime);
				}
				else
				{
					setting.failedTerminalTime += 1;
					TraceTxt("checkTerminalPassword::failedTerminalTime[%d]----", setting.failedTerminalTime);
					pubSaveSetting();
					createPageGeneric(BACKEMPTY, titleId, 102, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
					// drawPageId(titleId, 102 /*Authentication Failed*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
				}
			}
			else
			{

				createPageGeneric(BACKEMPTY, titleId, 103, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
				// drawPageId(titleId, 103 /*Operation Canceled*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
			}

		} // if (strcmp(config.MerchantPass, "0000") == 0)

	} // if (setting.failedTerminalTime >= 3)
	return result;
}
int checkManagerPassword(int titleId, char *sPass)
{
	int result = SDK_OK;
	char pass[4 + 1] = {0};
	int length = 0;
	char title[128] = {0};
	char message[128] = {0};

	pubLoadSetting();
	// drawPageId(titleId, 40 /*Enter Password*/, FILE_BACK_BUTTON, 0);
	createPageGeneric(BACKBUTTON, titleId, 40, -1, "", "", "", INPUT_TIMEOUT, NULL);

	result = getString(EDIT_ROW, 4, 4, INPUT_TIMEOUT, MT_PASSWORD, pass, &length);
	TraceTxt("<<<<<<<<<<< checkPassword::pass[%s]sPass[%s]result[%d] >>>>>>>>>>>>", pass, sPass, result);
	if (result == SDK_OK)
	{
		result = strcmp(pass, sPass);
		TraceTxt("<<<<<<<<<<< checkPassword::pass[%s]sPass[%s]result[%d] >>>>>>>>>>>>", pass, sPass, result);
		if (result == 0)
		{
			// everything is OK
			result = 0;
			TraceTxt("checkTerminalPassword::failedTerminalTime[%d]****", setting.failedTerminalTime);
		}
		else
		{
			createPageGeneric(BACKEMPTY, titleId, 102, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
			// drawPageId(titleId, 102 /*Authentication Failed*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
		}
	}
	else
	{

		createPageGeneric(BACKEMPTY, titleId, 103, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		// drawPageId(titleId, 103 /*Operation Canceled*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
	}
	return result;
}
int terminalChangePassword(void)
{
	int result = 0;
	char newPass[16] = {0};
	char newPassRe[16] = {0};
	char currentPass[16] = {0};
	int length = 0;
	int titleId = 109; // Change Password
	int rspCode = 199; // Operation Succeed
	char title[128];

	createPageGeneric(BACKINPUT, titleId, 98, -1, "", "", "", INPUT_TIMEOUT, NULL);
	// drawPageId(titleId, 98 /*Current Password*/, FILE_BACK_BUTTON, 0);
	result = getString(EDIT_ROW, 4, 4, INPUT_TIMEOUT, MT_PASSWORD, currentPass, &length);
	TraceTxt("[%d] = getString()", result);
	if (result != SDK_OK)
	{
		// drawPageId(titleId, 103 /*Operation Canceled*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
		createPageGeneric(BACKEMPTY, titleId, 103, -1, "", "", "", MESSAGE_TIMEOUT, NULL);

		return -3;
	}

	if (strcmp(currentPass, setting.MerchantPass) != 0)
	{
		createPageGeneric(BACKEMPTY, titleId, 102, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		// drawPageId(titleId, 102 /*Authentication Failed*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
		return -10;
	}

	createPageGeneric(BACKINPUT, titleId, 99, -1, "", "", "", INPUT_TIMEOUT, NULL);
	// drawPageId(titleId, 99 /*New Password*/, FILE_BACK_BUTTON, 0);
	length = 0;
	result = getString(EDIT_ROW, 4, 4, INPUT_TIMEOUT, MT_PASSWORD, newPass, &length);
	if (result != SDK_OK)
	{
		// drawPageId(titleId, 103 /*Operation Canceled*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
		createPageGeneric(BACKEMPTY, titleId, 103, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		return -3;
	}

	if (strcmp(newPass, "0000") == SDK_EQU)
	{
		createPageGeneric(BACKEMPTY, titleId, 449, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		// drawPageId(titleId, 449 /*Password is not Authorized*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
		return -4;
	}

	createPageGeneric(BACKINPUT, titleId, 100, -1, "", "", "", INPUT_TIMEOUT, NULL);
	// drawPageId(titleId, 100 /*New Password Again*/, FILE_BACK_BUTTON, 0);
	length = 0;
	result = getString(EDIT_ROW, 4, 4, INPUT_TIMEOUT, MT_PASSWORD, newPassRe, &length);
	if (result != SDK_OK)
	{
		createPageGeneric(BACKEMPTY, titleId, 103, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		// drawPageId(titleId, 103 /*Operation Canceled*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
		return -4;
	}

	TraceTxt("newPass[%s] ============ newPassRe[%s]", newPass, newPassRe);
	if (strcmp(newPass, newPassRe) != SDK_EQU)
	{
		createPageGeneric(BACKEMPTY, titleId, 101, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		// drawPageId(titleId, 101 /*UnEqual Passwords*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
		return -5;
	}

	createPageGeneric(BACKEMPTY, titleId, 199, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
	// drawPageId(titleId, rspCode, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);

	TraceTxt("Update Merchant Password ...\r\n");
	strcpy(setting.MerchantPass, newPass);
	pubSaveSetting();

	TraceTxt("+++++ merchantSettingChangePassword[%d] +++++", result);
	return result;
}
int checkSupervisorPassword(void)
{
	int result = 0;
	int titleId = 79; // Supervisor Password
	int passLen = 6;
	char pass[16] = {0};
	int dt[8] = {0};
	long mdt[4] = {0};
	long sdt[4] = {0};
	char persianDate[16] = {0};
	char persianTime[16] = {0};
	char message[128] = {0};
	char serialNo[32] = {0};
	int length = 0;

	getUiMessage(181, message); // Serial Number
	pubReadSerialNo(serialNo, sizeof(serialNo));
	//	TraceTxt("checkSupervisorPassword::config.SerialNo[%s]", serialNo);

	dtGetSystemDateTime(dt);
	mdt[0] = dt[0];
	mdt[1] = dt[1];
	mdt[2] = dt[2];
	dtMiladyToShamsi(mdt, sdt);
	sprintf(persianDate, "%04ld/%02ld/%02ld", sdt[0], sdt[1], sdt[2]);
	sprintf(persianTime, "%02d:%02d:%02d", dt[3], dt[4], dt[5]);

	// drawHeaderIdEx(titleId, FILE_BACK_BUTTON);
	createPageGeneric(BACKBUTTON, titleId, -1, -1, "", "", "", INPUT_TIMEOUT, NULL);

	scrPrintCombined(SEC_MSG_ROW, message, serialNo, FONT_M, BACK_COLOR, FORE_COLOR);
	scrPrintCombined(THIRD_MSG_ROW, persianTime, persianDate, FONT_M, BACK_COLOR, FORE_COLOR);
	result = getString(EDIT_ROW, 6, 6, INPUT_TIMEOUT, MT_PASSWORD, pass, &length);
	if (result == SDK_OK)
	{
		char supervisorPass[7] = {0};

		memcpy(supervisorPass, serialNo + strlen(serialNo) - 2, 2);

		sprintf(supervisorPass + 2, "%02ld%02d", sdt[2], dt[3]);
		supervisorPass[6] = '\0';

		result = memcmp(pass, supervisorPass, passLen);
		//		TraceTxt("==>> checkSupervisorPassword::pass[%s]supervisorPass[%s]memcmp[%d]", pass, supervisorPass, result);
		if (result == 0)
		{
			// everything is OK
			result = 0;
		}
		else
		{
			result = 1000;
			createPageGeneric(BACKEMPTY, titleId, 102, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
			// drawPageId(titleId, 102 /*Authentication Failed*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
		}
	}
	else
	{
		createPageGeneric(BACKEMPTY, titleId, 103, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		// drawPageId(titleId, 103 /*Operation Canceled*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
	}

	return result;
}
int checkSupportPassword(void)
{
	int result = 0;
	int titleId = 214; // SUPPORT_PASS
	int passLen = 4;
	char pass[16] = {0};
	int dt[8] = {0};
	long mdt[4] = {0};
	long sdt[4] = {0};
	char persianDate[16] = {0};
	char persianTime[16] = {0};
	char message[128] = {0};
	char serialNo[32] = {0};
	int length = 0;

	getUiMessage(181, message); // Serial Number
	pubReadSerialNo(serialNo, sizeof(serialNo));
	//	TraceTxt("checkSupervisorPassword::config.SerialNo[%s]", serialNo);

	dtGetSystemDateTime(dt);
	mdt[0] = dt[0];
	mdt[1] = dt[1];
	mdt[2] = dt[2];
	dtMiladyToShamsi(mdt, sdt);
	sprintf(persianDate, "%04ld/%02ld/%02ld", sdt[0], sdt[1], sdt[2]);
	sprintf(persianTime, "%02d:%02d:%02d", dt[3], dt[4], dt[5]);

	createPageGeneric(BACKBUTTON, titleId, -1, -1, "", "", "", 0, NULL);
	// drawHeaderIdEx(titleId, FILE_BACK_BUTTON);

	scrPrintCombinedTransparent(FIRST_MSG_ROW, message, serialNo, FONT_M, FORE_COLOR, 0);
	scrPrintCombinedTransparent(SEC_MSG_ROW, persianTime, persianDate, FONT_M, FORE_COLOR, 0);
	result = getString(EDIT_ROW, passLen, passLen, INPUT_TIMEOUT, MT_PASSWORD, pass, &length);
	if (result == SDK_OK)
	{
		char timeStr[5] = {0};
		CLRBUF(timeStr);
		sprintf(timeStr, "%02d%02d", dt[3], dt[4]);
		pubReverseStr1(timeStr);
		result = memcmp(pass, timeStr, length);
		TraceTxt("==>> pass[%s]timeStr[%s]memcmp[%d]", pass, timeStr, result);
		if (result == 0)
		{
			// everything is OK
			result = 0;
		}
		else
		{
			result = 1000;

			createPageGeneric(BACKEMPTY, titleId, 102, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
			// drawPageId(titleId, 102 /*Authentication Failed*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
		}
	}
	else
	{
		createPageGeneric(BACKEMPTY, titleId, 103, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		// drawPageId(titleId, 103 /*Operation Canceled*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
	}

	return result;
}
/**************************************************************************************/
void managePrintReceit(Transaction *trx, TransactionType tt)
{
	int msgResult = 0;
	int responseCode = convertToInt(trx->sqlTrx.ResponseCode, -1);
	long long trxPrice = convertToLongLong(trx->sqlTrx.Amount);

	TraceTxt("managePrintReceit::ProcessCode[%s]Price[%s][%lld]ResponseCode[%s][%d]MerchantReceit[%d]MinAutoPrintAmount[%ld]",
			 trx->sqlTrx.ProcessCode, trx->sqlTrx.Amount, trxPrice, trx->sqlTrx.ResponseCode, responseCode, setting.merchantReceit, setting.MinAutoPrintAmount);

	displayTransactionResult(*trx, 0);

	if (responseCode != 0)
	{
		printTransactionTicket(trx, tt, 1);
		SetTrxStatus(trx->sqlTrx.Status, 1, responseCode);
		return;
	}

	if ((tt == TT_VOUCHER) && (responseCode == 0))
	{
		printTransactionTicket(trx, tt, 1);
		SetTrxStatus(trx->sqlTrx.Status, 1, responseCode);
	}
	else if (
		(setting.autoPrintReceit == 0) ||
		((setting.autoPrintReceit == 1) && (trxPrice < setting.MinAutoPrintAmount)) ||
		(tt == TT_BALANCE))
	{
		msgResult = waitForDisplayResults(setting.merchantReceitTimeout * 1000);
		TraceTxt("msgResult[%d]", msgResult);
		
		
        if (((msgResult == SDK_OK) && (setting.autoPrintReceit == 0)) || (setting.autoPrintReceit == 1))
		{
			if ((tt == TT_VOUCHER_INQUIRY) && (responseCode != 0))
			    return;
		    printTransactionTicket(trx, tt, 1);
        }
		SetTrxStatus(trx->sqlTrx.Status, 1, responseCode);
	}
	else
	{
		if ((tt == TT_VOUCHER_INQUIRY) && (responseCode != 0))
			return;
		printTransactionTicket(trx, tt, 1);
		SetTrxStatus(trx->sqlTrx.Status, 1, responseCode);
	}

	/* setting.MerchantReceit :: 2:Disable ; 1;Enable*/
	if ((setting.merchantReceit == 1) && (responseCode == 0) && (tt == TT_PURCHASE)) // && (purchaseTrx == 1))
	{
		msgResult = -1;
		int merchantReceitTimeout = setting.merchantReceitTimeout * 1000;
		int titleId = 0;

		if (tt == TT_BALANCE)
			titleId = 2;
		else if (tt == TT_PURCHASE)
			titleId = 3;
		else if (tt == TT_BILL_PAYMENT)
			titleId = 56;
		else if (tt == TT_VOUCHER)
			titleId = 64;
		else if (tt == TT_TOPUP)
			titleId = 65;
		else if (tt == TT_KAHROBA_PURCHASE)
			titleId = 503;
		else if (tt == TT_KAHROBA_BALANCE)
			titleId = 503;
		else if (tt == TT_REFAHI_PURCHASE)
			titleId = 626;
		tpOpen();

		msgResult = createPageGeneric(BACKBUTTON, titleId, 39, -1, "", "", "", merchantReceitTimeout, NULL);

		// msgResult = drawPageId(titleId, 39, FILE_BACK_BUTTON, merchantReceitTimeout);
		TraceTxt("@@ 3 @@ merchantReceitTimeout[%d] msgResult[%d]", merchantReceitTimeout, msgResult);
		// setting.MerchantReceit = 1 : Enable ; 2 : Disable
		if (msgResult == 1)
		{
			printTransactionTicket(trx, tt, 2);
		}
	}
}
//*************************************************************************************/
static int customerMenuPurchase(void)
{
	int result = 0;
	int resultUi = 0;
	int headerId = 3;
	char title[128] = {0};
	char message[128] = {0};
	char temp[128] = {0};
	char price[32] = {0};
	unsigned char pin[8] = {0};
	int length = 0;
	u8 bcdPan[8] = {0};
	char pan[16 + 1] = {0};

	memset(pan, 0x00, sizeof(pan));
	memcpy(pan, currentTransaction.Track2, 16);

	getUiMessage(3, title); // Purchase

	/********************************************/

	if (setting.fixAmountMode == FAM_Fixed)
	{
		strcpy(price, setting.FixAmount);
	}

	/********************************************/

	else if (setting.fixAmountMode == FAM_FixedCoefficient)
	{
		int iCount = 1;
		char sCount[8] = {0};
		int titleId = 404; // Fix Amount with Coefficient
		long lAmount = my_atol(setting.FixAmount);

		memset(sCount, 0x00, sizeof(sCount));
		strcpy(sCount, "1");
		length = strlen(sCount);

		createPageGeneric(BACKINPUT, titleId, 405, -1, "", "", "", INPUT_TIMEOUT, NULL);
		// drawPageId(titleId, 405 /*Enter Count*/, FILE_BACK_BUTTON, 0);
		/********************************************************/
		memset(message, 0x00, sizeof(message));
		memset(temp, 0x00, sizeof(temp));
		pubNumberToString(lAmount, temp);
		getUiMessage(4, message); // Amount
		strcat(message, " ");
		strcat(message, temp);
		memset(temp, 0x00, sizeof(temp));
		getUiMessage(5, temp); // Rial
		strcat(message, " ");
		strcat(message, temp);
		scrPrintTransparent(FIRST_MSG_ROW, 0, message, LV_ALIGN_TOP_MID, FONT_M, FORE_COLOR);
		/********************************************************/
		result = getString(EDIT_ROW, 1, 4, INPUT_TIMEOUT, MT_PRICE, sCount, &length);
		if ((setting.DirectPurchase == 1) && (result == SDK_ESC))
		{
			return SDK_TRX_REPEAT;
		}
		if (result != SDK_OK)
		{
			createPageGeneric(BACKEMPTY, headerId, 103, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
			// drawPageId(headerId, 103 /*Operation Canceled*/, FILE_BACK_EMPTY, MESSAGE_TIMEOUT);
			return result;
		}

		iCount = my_atoi(sCount);

		sprintf(price, "%ld", lAmount * iCount);
	}

	/********************************************/

	else if (setting.fixAmountMode == FAM_List)
	{
		int idx = 0;

		if (strlen(setting.FixAmount) >= 4)
		{
			char fixAmount[120 + 11 + 1] = {0};
			char itemTitle[128] = {0};
			char rials[128] = {0};
			char amount[128] = {0};
			long iValue = 0;
			int kv = 0;
			MenuItems fixedValuesMenuItemArray[10];
			char *token;

			strcpy(fixAmount, setting.FixAmount);
			token = strtok(fixAmount, ";");

			getUiMessage(4, amount);
			getUiMessage(5, rials);

			do
			{
				iValue = my_atol(token);
				strcpy(itemTitle, amount);
				strcat(itemTitle, token);
				strcat(itemTitle, rials);
				initMenuItemEx(idx + 1, itemTitle, TRUE, iValue, LV_ALIGN_TOP_RIGHT, &fixedValuesMenuItemArray[idx]);
				idx++;
				token = strtok(NULL, ";");

			} while (token != NULL);

			result = showMenu(LENSTRUCT(fixedValuesMenuItemArray), fixedValuesMenuItemArray, -1, 403); // Price List
			if ((setting.DirectPurchase == 1) && (result == SDK_ESC))
			{
				return SDK_TRX_REPEAT;
			}
			if (result <= 0)
			{
				createPageGeneric(BACKEMPTY, headerId, 103, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
				// drawPageId(headerId, 103 /*Operation Canceled*/, FILE_BACK_EMPTY, MESSAGE_TIMEOUT);
				return result;
			}
			kv = result - 1;
			sprintf(price, "%ld", fixedValuesMenuItemArray[kv].code);

		} // if (strlen(setting.FixAmount) >= 4)

		else
		{
			memset(setting.FixAmount, 0x00, sizeof(setting.FixAmount));
			setting.fixAmountMode = FAM_Disabled;
			pubSaveSetting();
		}
	}

	/********************************************/

	if (setting.fixAmountMode <= FAM_Disabled)
	{

		getUiMessage(5, temp);	  // Rial
		getUiMessage(4, message); // Amount
		strcat(message, " - ");
		strcat(message, temp);

		if (setting.SoundVolume == 0)
			sysSetDeviceVolume(5);

		do
		{
			long long iPrice = 0;
			long long mPrice = 0;
			createPageGeneric(BACKINPUT, -1, -1, -1, title, message, "", INPUT_TIMEOUT, NULL);
			// drawPage(title, message, FILE_BACK_BUTTON, 0);
			result = getString(EDIT_ROW, 4, 12, INPUT_TIMEOUT, MT_PRICE, price, &length);
			TraceTxt("price[%s]length[%d]=>result[%d]", price, length, result);
			if ((setting.DirectPurchase == 1) && (result == SDK_ESC))
			{
				return SDK_TRX_REPEAT;
			}
			if (result != SDK_OK)
			{
				return -1;
			}
			iPrice = convertToLongLong(price);
			mPrice = convertToLongLong(setting.MaxAmount);
			TraceTxt("iPrice[%lld]=>mPrice[%lld]", iPrice, mPrice);
			if ((iPrice >= 2000) && (iPrice <= mPrice))
			{
				break;
			}
			else
			{
				char msg[128] = {0};
				if (iPrice < 2000)
				{
					getUiMessage(488, msg);
					scrPrintTransparent(THIRD_MSG_ROW, 0, msg, LV_ALIGN_TOP_MID, FONT_M, RED_COLOR);
				}
				if (iPrice > mPrice)
				{
					getUiMessage(489, msg);
					scrPrintTransparent(THIRD_MSG_ROW, 0, msg, LV_ALIGN_TOP_MID, FONT_M, RED_COLOR);
				}
				kbWaitAnyKey(MESSAGE_TIMEOUT);
			}

		} while (1);

		if (setting.SoundVolume == 0)
			sysSetDeviceVolume(0);

		if (result != SDK_OK)
			return result;

	} // if (strlen(setting.FixAmount) < 4)

	/********************************************/
	if ((setting.DirectPurchase == 1) && (result == SDK_ESC))
	{
		return SDK_TRX_REPEAT;
	}
	/********************************************/

	pubPadLeft(price, strlen(price), 12, currentTransaction.sqlTrx.Amount, '0');

	/********************************************/
	resultUi = createPageGeneric(BACKINPUT, -1, -1, -1, title, "", "", INPUT_TIMEOUT, NULL);
	// drawHeaderEx(title, FILE_BACK_BUTTON);
	memset(message, 0x00, sizeof(message));
	memset(temp, 0x00, sizeof(temp));
	pubCommaSeparatedValue(price, temp);
	getUiMessage(4, message);
	strcat(message, " ");
	strcat(message, temp);
	memset(temp, 0x00, sizeof(temp));
	getUiMessage(5, temp); // Rial
	strcat(message, " ");
	strcat(message, temp);
	scrPrintTransparent(SEC_MSG_ROW, 0, message, LV_ALIGN_TOP_MID, FONT_M, FORE_COLOR);

	pubAscToBcd(bcdPan + 2, (char *)(pan + strlen(pan) - 13), 12);
	result = getPinBlock(bcdPan, sizeof(bcdPan), 30, pin);
	if (result == SDK_PED_OK)
	{
		memset(currentTransaction.PinBlock, 0x00, sizeof(currentTransaction.PinBlock));
		memcpy(currentTransaction.PinBlock, pin, 8);
		result = doTransaction(TT_PURCHASE);
		TraceTxt("doPurchaseTransaction : %d", result);
		if (result == SDK_COMM_CON_ERR)
		{
			pubRemoveTempTrx();
			createPageGeneric(BACKEMPTY, headerId, 17, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
			// drawPageId(headerId, 17 /*Connecting Network Failed*/, FILE_BACK_EMPTY, MESSAGE_TIMEOUT);
		}
		else if (result < SDK_COMM_CON_ERR)
		{
			int incompleteExists = 0;
			checkLastTransactionStatus(&incompleteExists);
		}
		else
		{
			managePrintReceit(&currentTransaction, TT_PURCHASE);

			TraceTxt("managePrintReceit done ...");
			if (result == 0)
			{
				result = doTransaction(TT_APPROVE);
				TraceTxt("customerPurchase::doApproveTransaction : %d", result);

				if (result == 0)
				{
					setting.IncompleteTransaction = 0;
				}
			}
			else
			{
				setting.IncompleteTransaction = 0;
				pubAddTransaction(currentTransaction.sqlTrx);
				pubRemoveTempTrx();
			}
		}

		// if (setting.ForceTMS != 0)
		// {
		// 	doTms();
		// }

	} // PIN Entry
	else
	{
		createPageGeneric(BACKEMPTY, headerId, 103, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		// drawPageId(headerId, 103 /*Operation Canceled*/, FILE_BACK_EMPTY, MESSAGE_TIMEOUT);
	}

	if (setting.useSsl)
		commCloseSsl();
	commCloseSocket(&sockFd);

	TraceTxt("CustomerMenuPurchase[%d]", result);
	return result;
}
//=====================================================================================/
static int customerMenuBalance(void)
{
	int result = 0;
	char title[128] = {0};
	char message[128] = {0};
	char temp[128] = {0};
	u8 pin[8] = {0};
	u8 bcdPan[8] = {0};
	char pan[16 + 1] = {0};

	memset(pan, 0x00, sizeof(pan));
	memcpy(pan, currentTransaction.Track2, 16);

	getUiMessage(2, title);	   // Balance Inquiry
	getUiMessage(44, message); // Wage
	strcat(message, " 1,800 ");
	getUiMessage(5, temp); // Rial
	strcat(message, temp);

	createPageGeneric(BACKINPUT, -1, -1, -1, title, message, "", INPUT_TIMEOUT, NULL);
	// drawPage(title, message, FILE_BACK_BUTTON, 0);

	pubAscToBcd(bcdPan + 2, (char *)(pan + strlen(pan) - 13), 12);
	result = getPinBlock(bcdPan, sizeof(bcdPan), 30, pin);
	if (result == SDK_PED_OK)
	{
		memset(currentTransaction.PinBlock, 0x00, sizeof(currentTransaction.PinBlock));
		memcpy(currentTransaction.PinBlock, pin, 8);
		result = doTransaction(TT_BALANCE);
		TraceTxt("doBalanceTransaction : %d", result);
		if (result <= SDK_COMM_CON_ERR)
		{
			pubRemoveTempTrx();
			createPageGeneric(BACKEMPTY, 2, 17, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
			// drawPageId(2 /*Balance Inquiry*/, 17 /*Connecting Network Failed*/, FILE_BACK_EMPTY, MESSAGE_TIMEOUT);
		}
		else
		{
			int msgResult = displayTransactionResult(currentTransaction, TICKET_TIMEOUT);
			if (msgResult == SDK_OK)
				printTransactionTicket(&currentTransaction, TT_BALANCE, 0);
		}

		// if (setting.ForceTMS != 0)
		// {
		// 	merchantMenuUpdateSoftware();
		// }

	} // PIN Entry
	else
	{
		createPageGeneric(BACKEMPTY, 2, 103, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		// drawPageId(2 /*Balance Inquiry*/, 103, FILE_BACK_BUTTON, MESSAGE_TIMEOUT); // Operation Canceled
	}

	if (setting.useSsl)
		commCloseSsl();
	commCloseSocket(&sockFd); // , ((setting.useSsl)&&(socketId>0)));

	TraceTxt("+++++----- customerBalance[%d] -----+++++", result);
	return result;
}
//=====================================================================================/
static int customerMenuBillPayment(void)
{
	int result = 0;
	int headerId = 56;
	char title[128] = {0};
	char prc[128] = {0};
	char tmp[128] = {0};
	int length = 0;
	char billID[128] = {0};
	char paymentID[128] = {0};
	char organName[128] = {0};
	char bAmount[12 + 1] = {0};
	int hedaerId = 56; // Bill Payment
	char message[128] = {0};
	u8 pin[8] = {0};
	u8 bcdPan[8] = {0};
	char pan[16 + 1] = {0};

	memset(pan, 0x00, sizeof(pan));
	memcpy(pan, currentTransaction.Track2, 16);

	/*********************************/

	createPageGeneric(BACKINPUT, headerId, 41, -1, "", "", "", INPUT_TIMEOUT, NULL);
	// drawPageId(headerId, 41 /*Bill Id*/, FILE_BACK_BUTTON, 0);
	result = getString(EDIT_ROW, 5, 13, INPUT_TIMEOUT, MT_NONE, billID, &length);
	TraceTxt("billId[%s]length[%d]result[%d]", billID, length, result);
	if (result != SDK_OK)
		return -1;

	result = pubCheckBillId(billID, organName);
	if (result < 0)
	{
		createPageGeneric(BACKEMPTY, headerId, 118, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		// drawPageId(headerId, 118, FILE_BACK_BUTTON, MESSAGE_TIMEOUT); // Invalid Bill
		return result;
	}
	currentTransaction.sqlTrx.companyId = result;
	strcpy(currentTransaction.sqlTrx.companyName, organName);
	pubRemoveLeadingZero(billID, currentTransaction.sqlTrx.BillId);

	createPageGeneric(BACKINPUT, headerId, 90, -1, "", "", "", INPUT_TIMEOUT, NULL);
	// drawPageId(headerId, 90 /*Payment Id*/, FILE_BACK_BUTTON, 0);

	length = 0;
	result = getString(EDIT_ROW, 5, 13, INPUT_TIMEOUT, MT_NONE, paymentID, &length);
	TraceTxt("paymentID[%s]length[%d]result[%d]", paymentID, length, result);
	if (result != SDK_OK)
		return -2;

	result = pubCheckPaymentId(paymentID, billID, bAmount);
	if (result < 0)
	{
		createPageGeneric(BACKEMPTY, headerId, 118, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		// drawPageId(headerId, 118, FILE_BACK_BUTTON, MESSAGE_TIMEOUT); // Invalid Bill
		return result;
	}
	pubPadLeft(bAmount, strlen(bAmount), 12, currentTransaction.sqlTrx.Amount, '0');
	pubRemoveLeadingZero(paymentID, currentTransaction.sqlTrx.PaymentId);

	getUiMessage(144, title); // Bill
	strcat(title, " ");
	strcat(title, organName);

	memset(tmp, 0x00, sizeof(tmp));
	pubCommaSeparatedValue(bAmount, tmp);
	getUiMessage(4, prc);
	strcat(prc, " ");
	strcat(prc, tmp);
	memset(tmp, 0x00, sizeof(tmp));
	getUiMessage(5, tmp); // Rial
	strcat(prc, " ");
	strcat(prc, tmp);
	createPageGeneric(BACKINPUT, -1, -1, -1, title, prc, "", INPUT_TIMEOUT, NULL);
	// drawPage(title, prc, FILE_BACK_BUTTON, 0);

	getUiMessage(41, message); // Bill Id
	scrPrintCombinedTransparent(FIRST_MSG_ROW, message, currentTransaction.sqlTrx.BillId, FONT_M, FORE_COLOR, 0);

	// memset(tmp, 0x00, sizeof(tmp));
	// getUiMessage(108, tmp); // Password Necessarily by Customer
	// scrPrintTransparent(THIRD_MSG_ROW, 0, tmp, LV_ALIGN_TOP_MID, FONT_M, FORE_COLOR);

	pubAscToBcd(bcdPan + 2, (char *)(pan + strlen(pan) - 13), 12);
	result = getPinBlock(bcdPan, sizeof(bcdPan), 30, pin);
	if (result == SDK_PED_OK)
	{
		memset(currentTransaction.PinBlock, 0x00, sizeof(currentTransaction.PinBlock));
		memcpy(currentTransaction.PinBlock, pin, 8);
		result = doTransaction(TT_BILL_PAYMENT);
		TraceTxt("doTopupTransaction : %d", result);
		if (result == SDK_COMM_CON_ERR)
		{
			pubRemoveTempTrx();
			createPageGeneric(BACKEMPTY, headerId, 17, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
			// drawPageId(headerId, 17 /*Connecting Network Failed*/, FILE_BACK_EMPTY, MESSAGE_TIMEOUT);
		}
		else if (result < SDK_COMM_CON_ERR)
		{
			int incompleteExists = 0;
			checkLastTransactionStatus(&incompleteExists);
		}
		else
		{
			managePrintReceit(&currentTransaction, TT_BILL_PAYMENT);

			if (result == 0)
			{
				result = doTransaction(TT_APPROVE);
				TraceTxt("customerPurchase::doApproveTransaction : %d", result);

				if (result == 0)
				{
					setting.IncompleteTransaction = 0;
				}
			}
			else
			{
				setting.IncompleteTransaction = 0;
				pubRemoveTempTrx();
			}
		}

		// 	if (setting.ForceTMS != 0)
		// 	{
		// 		merchantMenuUpdateSoftware();
		// 	}

	} // PIN Entry
	else
	{
		createPageGeneric(BACKEMPTY, headerId, 103, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		// drawPageId(headerId, 103, FILE_BACK_BUTTON, MESSAGE_TIMEOUT); // Operation Canceled
	}

	if (setting.useSsl)
		commCloseSsl();
	commCloseSocket(&sockFd);

	TraceTxt("+++++ customerBillPayment [%d] +++++", result);
	return result;
}
//=====================================================================================/
int customerMobileChargeTopup(void)
{
	int result = 0;
	char message[128] = {0};
	int headerId = 65; // Topup Charge
	char title[128] = {0};
	char prc[32] = {0};
	char tmp[32] = {0};
	char cellphone[16] = {0};
	long long price = 0;
	unsigned char pin[8] = {0};
	int length = 2;
	char pan[16 + 1] = {0};
	u8 bcdPan[8] = {0};

	memset(pan, 0x00, sizeof(pan));
	memcpy(pan, currentTransaction.Track2, 16);

	getUiMessage(headerId, title);

	strcpy(cellphone, "09");

	createPageGeneric(BACKINPUT, headerId, 43, -1, "", "", "", INPUT_TIMEOUT, NULL);
	// drawPageId(headerId, 43 /*Phone Number*/, FILE_BACK_BUTTON, 0);

	result = getString(EDIT_ROW, 11, 11, INPUT_TIMEOUT, MT_CELLPHON, cellphone, &length);
	if (result != SDK_OK)
		return -1;

	memset(currentTransaction.sqlTrx.CellphonNumber, 0x00, sizeof(currentTransaction.sqlTrx.CellphonNumber));
	strcpy(currentTransaction.sqlTrx.CellphonNumber, cellphone);

	price = convertToLongLong(currentTransaction.sqlTrx.Amount);
	pubNumberToString(price, prc);

	createPageGeneric(BACKINPUT, -1, -1, -1, title, cellphone, "", INPUT_TIMEOUT, NULL);
	// drawPage(title, cellphone, FILE_BACK_BUTTON, 0);

	getUiMessage(5, tmp); // Rial
	strcpy(message, currentTransaction.sqlTrx.companyName);
	strcat(message, " ");
	strcat(message, prc);
	strcat(message, " ");
	strcat(message, tmp);
	scrPrintTransparent(FIRST_MSG_ROW, 0, message, LV_ALIGN_TOP_MID, FONT_M, FORE_COLOR);

	// memset(tmp, 0x00, sizeof(tmp));
	// getUiMessage(108, tmp); // Password Necessarily by Customer
	// scrPrintTransparent(THIRD_MSG_ROW, 0, tmp, LV_ALIGN_TOP_MID, FONT_M, FORE_COLOR);

	pubAscToBcd(bcdPan + 2, (char *)(pan + strlen(pan) - 13), 12);
	result = getPinBlock(bcdPan, sizeof(bcdPan), 30, pin);
	if (result == SDK_PED_OK)
	{
		memset(currentTransaction.PinBlock, 0x00, sizeof(currentTransaction.PinBlock));
		memcpy(currentTransaction.PinBlock, pin, 8);
		result = doTransaction(TT_TOPUP);
		TraceTxt("doTopupTransaction : %d", result);
		if (result == SDK_COMM_CON_ERR)
		{
			pubRemoveTempTrx();
			createPageGeneric(BACKEMPTY, headerId, 17, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
			// drawPageId(headerId, 17 /*Connecting Network Failed*/, FILE_BACK_EMPTY, MESSAGE_TIMEOUT);
		}
		else if (result < SDK_COMM_CON_ERR)
		{
			int incompleteExists = 0;
			checkLastTransactionStatus(&incompleteExists);
		}
		else
		{
			managePrintReceit(&currentTransaction, TT_TOPUP);

			if (result == 0)
			{
				result = doTransaction(TT_APPROVE);
				TraceTxt("customerPurchase::doApproveTransaction : %d", result);

				if (result == 0)
				{
					setting.IncompleteTransaction = 0;
				}
			}
			else
			{
				setting.IncompleteTransaction = 0;
				pubRemoveTempTrx();
			}
		}

		// 	if (setting.ForceTMS != 0)
		// 	{
		// 		merchantMenuUpdateSoftware();
		// 	}

	} // PIN Entry
	else
	{
		createPageGeneric(BACKEMPTY, headerId, 103, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		// drawPageId(headerId, 103, FILE_BACK_BUTTON, MESSAGE_TIMEOUT); // Operation Canceled
	}

	if (setting.useSsl)
		commCloseSsl();
	commCloseSocket(&sockFd);

	TraceTxt("+++++ customerTopup [%d] +++++", result);
	return result;
}
//-------------------------------------------------------------------------------------/
int customerMobileChargeVoucher(void)
{
	int result = 0;
	char message[128] = {0};
	int headerId = 64; // Voucher Charge
	char title[128] = {0};
	char prc[32] = {0};
	char tmp[32] = {0};
	long long price = 0;
	unsigned char pin[8] = {0};
	char pan[16 + 1] = {0};
	u8 bcdPan[8] = {0};

	memset(pan, 0x00, sizeof(pan));
	memcpy(pan, currentTransaction.Track2, 16);

	getUiMessage(headerId, title);

	memset(currentTransaction.sqlTrx.CellphonNumber, 0x00, sizeof(currentTransaction.sqlTrx.CellphonNumber));

	price = convertToLongLong(currentTransaction.sqlTrx.Amount);
	pubNumberToString(price, prc);
	getUiMessage(5, tmp); // Rial
	strcpy(message, currentTransaction.sqlTrx.companyName);
	strcat(message, " ");
	strcat(message, prc);
	strcat(message, " ");
	strcat(message, tmp);
	createPageGeneric(BACKINPUT, -1, -1, -1, title, message, "", INPUT_TIMEOUT, NULL);
	// drawPage(title, message, FILE_BACK_BUTTON, 0);

	// memset(tmp, 0x00, sizeof(tmp));
	// getUiMessage(108, tmp); // Password Necessarily by Customer
	// scrPrintTransparent(THIRD_MSG_ROW, 0, tmp, LV_ALIGN_TOP_MID, FONT_M, FORE_COLOR);

	pubAscToBcd(bcdPan + 2, (char *)(pan + strlen(pan) - 13), 12);
	result = getPinBlock(bcdPan, sizeof(bcdPan), 30, pin);
	if (result == SDK_PED_OK)
	{
		memset(currentTransaction.PinBlock, 0x00, sizeof(currentTransaction.PinBlock));
		memcpy(currentTransaction.PinBlock, pin, 8);
		result = doTransaction(TT_VOUCHER);
		TraceTxt("doTopupTransaction : %d", result);
		if (result == SDK_COMM_CON_ERR)
		{
			pubRemoveTempTrx();
			createPageGeneric(BACKEMPTY, headerId, 17, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
			// drawPageId(headerId, 17 /*Connecting Network Failed*/, FILE_BACK_EMPTY, MESSAGE_TIMEOUT);
		}
		else if (result < SDK_COMM_CON_ERR)
		{
			int incompleteExists = 0;
			checkLastTransactionStatus(&incompleteExists);
		}
		else
		{
			managePrintReceit(&currentTransaction, TT_VOUCHER);

			if (result == 0)
			{
				result = doTransaction(TT_APPROVE);
				TraceTxt("customerPurchase::doApproveTransaction : %d", result);

				if (result == 0)
				{
					setting.IncompleteTransaction = 0;
				}
			}
			else
			{
				setting.IncompleteTransaction = 0;
				pubRemoveTempTrx();
			}
		}

		// 	if (setting.ForceTMS != 0)
		// 	{
		// 		merchantMenuUpdateSoftware();
		// 	}

	} // PIN Entry
	else
	{
		createPageGeneric(BACKEMPTY, headerId, 103, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		// drawPageId(headerId, 103, FILE_BACK_BUTTON, MESSAGE_TIMEOUT); // Operation Canceled
	}

	if (setting.useSsl)
		commCloseSsl();
	commCloseSocket(&sockFd);

	TraceTxt("+++++ customerVoucher [%d] +++++", result);
	return result;
}
//-------------------------------------------------------------------------------------/
int customerMenuMobileChargeCommon(int chargeType /*1:TopupCharge;2:PinCharge*/)
{
	int result = 0;
	int operator = 0;
	int priceType = 0;
	ChargeLevel chargeLevel = CL_NORMAL;
	int titleNo = (chargeType == 1) ? 65 /*Topup Charge*/ : 64 /*Voucher Charge*/;
	MenuItems OperatorMenuItemArray[3];
	initMenuItem(1, 66, TRUE, &OperatorMenuItemArray[0]); // MCI
	initMenuItem(2, 67, TRUE, &OperatorMenuItemArray[1]); // MTN
	initMenuItem(3, 68, TRUE, &OperatorMenuItemArray[2]); // RIGHTEL
	result = showMenu(LENSTRUCT(OperatorMenuItemArray), OperatorMenuItemArray, -1, titleNo);
	if (result <= 0) // Cancel Key Pressed Or Timeout
		return -1;
	operator = result; // 1:MCI; 2:MTN; 3:IRANCELL;

	char opType[8] = {0};

	result = loadChargeValuesMenuPna(titleNo, chargeType, operator, opType);
	if (result <= 0) // Cancel Key Pressed Or Timeout
		return -2;
	priceType = result;
	TraceTxt("priceType [%d]", priceType);

	result = setChargePricePna(chargeType, priceType, operator, opType);
	TraceTxt("[%d]] = setChargePricePna");
	if (result != 0)
		return result;

	switch (chargeType)
	{
	case 1:
		result = customerMobileChargeTopup();
		break;
	case 2:
		result = customerMobileChargeVoucher();
		break;
	default:
		result = -1;
		break;
	}

	return result;
}
//-------------------------------------------------------------------------------------/
static int customerMenuMobileCharge(void)
{
	int result = 0;
	int titleNo = 57; // Purchase Charge
	MenuItems CustomerCellMenuItemArray[2];
	initMenuItem(1, 65, TRUE, &CustomerCellMenuItemArray[0]); // Topup
	initMenuItem(2, 64, TRUE, &CustomerCellMenuItemArray[1]); // Voucher
	result = showMenu(LENSTRUCT(CustomerCellMenuItemArray), CustomerCellMenuItemArray, -1, titleNo);
	if (result > 0) // Not Cancel Key Pressed Nor Timeout
	{
		if (result == 1)
			result = customerMenuMobileChargeCommon(1); // 1:TopupCharge
		else if (result == 2)
			result = customerMenuMobileChargeCommon(2); // 2:VoucherCharge
	}
	TraceTxt("customerMenuCell[%d]", result);
	return result;
}
//=====================================================================================/
static int customerMenuAction(int action)
{

	int result = getPosStateSecond(action);

	if (result != SDK_OK)
	{
		return result;
	}

	switch (action)
	{
	case 1:
		result = customerMenuPurchase();
		break;

	case 2:
		result = customerMenuBalance();
		break;

	case 3:
		result = customerMenuBillPayment();
		break;

	case 4:
		result = customerMenuMobileCharge();
		break;
		break;

	default:
		result = -100;
		break;
	}
	
	TraceTxt("customerMenuAction[%d]", result);
	return result;
}
int customerMenu(void)
{
	int result = 0;
	int titleNo = 238; // Select Service

	result = getPosStateFirst();

	TraceTxt("============== getPosStateFirst [%d] ==============", result);
	if (result != SDK_OK)
		return result;

	TraceTxt("SupportPurchase[%d] SupportBalance[%d] SupportBill[%d] SupportCharge[%d]",
			 setting.SupportPurchase, setting.SupportBalance, setting.SupportBill, setting.SupportCharge);
	if ((setting.DirectPurchase == 1) && (setting.SupportPurchase == 1))
	{
		result = customerMenuAction(1);
	}
	else
	{
		MenuItems customerMenuItemArray[4];
		initMenuItem(1, 3, setting.SupportPurchase == 0 ? FALSE : TRUE, &customerMenuItemArray[0]); // Purchase

		initMenuItem(2, 2, setting.SupportBalance == 0 ? FALSE : TRUE, &customerMenuItemArray[1]); // Balance
		initMenuItem(3, 56, setting.SupportBill == 0 ? FALSE : TRUE, &customerMenuItemArray[2]);   // Bill Payment
		initMenuItem(4, 57, setting.SupportCharge == 0 ? FALSE : TRUE, &customerMenuItemArray[3]); // Purchase Charge

		result = showMenu(LENSTRUCT(customerMenuItemArray), customerMenuItemArray, -1, titleNo); // 238

		TraceTxt("customerMenu::showMenu[%d]", result);
		if (result > 0) // No Cancel Key Pressed Nor Timeout
		{

			result = customerMenuAction(result);
		}
	}

	if (result == SDK_TRX_REPEAT)
	{
		result = customerMenuRet();
	}

	TraceTxt("customerMenu[%d]", result);
	return result;
}
int customerMenuRet(void)
{
	int result = 0;
	int titleNo = 238; // Select Service
	MenuItems customerMenuItemArray[4];
	initMenuItem(1, 3, setting.SupportPurchase == 0 ? FALSE : TRUE, &customerMenuItemArray[0]); // Purchase
	initMenuItem(2, 2, setting.SupportBalance == 0 ? FALSE : TRUE, &customerMenuItemArray[1]);	// Balance
	initMenuItem(3, 56, setting.SupportBill == 0 ? FALSE : TRUE, &customerMenuItemArray[2]);	// Bill Payment
	initMenuItem(4, 57, setting.SupportCharge == 0 ? FALSE : TRUE, &customerMenuItemArray[3]);	// Purchase Charge
	result = showMenu(LENSTRUCT(customerMenuItemArray), customerMenuItemArray, -1, titleNo);	// 238
	TraceTxt("customerMenu::showMenu[%d]", result);
	if (result > 0) // No Cancel Key Pressed Nor Timeout
	{
		result = customerMenuAction(result);
	}
	TraceTxt("customerMenu[%d]", result);
	return result;
}
/**************************************************************************************/
int merchantMenuReportsRePrintByRrn(void)
{
	int result = 0;
	int minLen = 1;
	int maxLen = 12;
	char number[32] = {0};
	int length = 0;
	int titleId = 71; // Print Again

	createPageGeneric(BACKINPUT, titleId, 12, -1, "", "", "", INPUT_TIMEOUT, NULL);
	// drawPageId(titleId, 12 /*RRN*/, FILE_BACK_BUTTON, 0);

	result = getString(EDIT_ROW, minLen, maxLen, INPUT_TIMEOUT, MT_NONE, number, &length);
	if (result == SDK_OK)
	{
		QueryComponents qc;

		memset(&qc, 0x00, sizeof(QueryComponents));
		qc.titleId = titleId;
		qc.qt = QT_RRN;
		// pubPadLeft(number, strlen(number), maxLen, qc.whereClause, '0');
		strcpy(qc.whereClause, number);

		result = pubGetLastTransaction(&qc);
		TraceTxt("getLastTransaction(%s) : [%d]", qc.whereClause, result);
		if (result == SDK_FILE_OK)
		{
			TransactionType tt = TT_UNDEFINED;
			char prc[6 + 1] = {0};
			memset(prc, 0x00, sizeof(prc));
			if (strcmp(qc.sqlTrx.ProcessCode, PRC_PURCHASE_PNA) == 0)
				tt = TT_PURCHASE;
			else if (strcmp(qc.sqlTrx.ProcessCode, PRC_BILL_PAYMENT_PNA) == 0)
				tt = TT_BILL_PAYMENT;
			else if (strcmp(qc.sqlTrx.ProcessCode, PRC_VOUCHER_PNA) == 0)
				tt = TT_VOUCHER;
			else if (strcmp(qc.sqlTrx.ProcessCode, PRC_TOPUP_PNA) == 0)
				tt = TT_TOPUP;

			if (tt > 0)
			{
				Transaction trx;
				trx.sqlTrx = qc.sqlTrx;
				result = displayTransactionResult(trx, setting.merchantReceitTimeout * 1000);
				if (result == SDK_OK)
				{
					if (qc.sqlTrx.Status == 110)
						printReverseTicket(&trx, tt, 3);
					else
						printTransactionTicket(&trx, tt, 3);
				}
			}
			else
			{
				createPageGeneric(BACKEMPTY, titleId, 224, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
				// drawPageId(titleId, 224, FILE_BACK_BUTTON, MESSAGE_TIMEOUT); // No Transaction Found
			}
		}
		else
		{
			createPageGeneric(BACKEMPTY, titleId, 224, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
			// drawPageId(titleId, 224, FILE_BACK_BUTTON, MESSAGE_TIMEOUT); // No Transaction Found
		}
	}
	else
	{
		createPageGeneric(BACKEMPTY, titleId, 103, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		// drawPageId(titleId, 103, FILE_BACK_BUTTON, MESSAGE_TIMEOUT); // Operation Canceled
	}
	return result;
}
//------------------------------------------------------------------------------------------------/
int merchantMenuReportsRePrintByStan(void)
{
	int result = 0;
	int minLen = 1;
	int maxLen = 6;
	char number[32] = {0};
	int length = 0;

	createPageGeneric(BACKINPUT, 71, 179, -1, "", "", "", INPUT_TIMEOUT, NULL);
	// drawPageId(71 /*Print Again*/, 179 /*STAN*/, FILE_BACK_BUTTON, 0);

	result = getString(EDIT_ROW, minLen, maxLen, INPUT_TIMEOUT, MT_NONE, number, &length);
	if (result == SDK_OK)
	{
		QueryComponents qc;

		memset(&qc, 0x00, sizeof(QueryComponents));

		qc.qt = QT_TRACE;
		pubPadLeft(number, strlen(number), 6, qc.whereClause, '0');

		result = pubGetLastTransaction(&qc);
		TraceTxt("getLastTransaction(%s) : [%d]", qc.whereClause, result);
		if (result == SDK_FILE_OK)
		{
			TransactionType tt = TT_UNDEFINED;
			char prc[6 + 1] = {0};
			memset(prc, 0x00, sizeof(prc));
			if (strcmp(qc.sqlTrx.ProcessCode, PRC_PURCHASE_PNA) == 0)
				tt = TT_PURCHASE;
			else if (strcmp(qc.sqlTrx.ProcessCode, PRC_BILL_PAYMENT_PNA) == 0)
				tt = TT_BILL_PAYMENT;
			else if (strcmp(qc.sqlTrx.ProcessCode, PRC_VOUCHER_PNA) == 0)
				tt = TT_VOUCHER;
			else if (strcmp(qc.sqlTrx.ProcessCode, PRC_TOPUP_PNA) == 0)
				tt = TT_TOPUP;

			if (tt > 0)
			{
				Transaction trx;
				trx.sqlTrx = qc.sqlTrx;
				result = displayTransactionResult(trx, setting.merchantReceitTimeout * 1000);
				if (result == SDK_OK)
				{
					if (qc.sqlTrx.Status == 110)
						printReverseTicket(&trx, tt, 3);
					else
						printTransactionTicket(&trx, tt, 3);
				}
			}
			else
			{
				createPageGeneric(BACKEMPTY, 71, 224, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
				// drawPageId(71 /*Print Again*/, 224, FILE_BACK_BUTTON, MESSAGE_TIMEOUT); // No Transaction Found
			}
		}
		else
		{
			createPageGeneric(BACKEMPTY, 71, 224, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
			// drawPageId(71 /*Print Again*/, 224, FILE_BACK_BUTTON, MESSAGE_TIMEOUT); // No Transaction Found
		}
	}
	else
	{
		createPageGeneric(BACKEMPTY, 71, 103, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		// drawPageId(71 /*Print Again*/, 103, FILE_BACK_BUTTON, MESSAGE_TIMEOUT); // Operation Canceled
	}
	return result;
}
//------------------------------------------------------------------------------------------------/
int terminalMenuReportsDailyTransactions(void)
{
	QueryComponents qc;
	memset(&qc, 0x00, sizeof(QueryComponents));
	qc.titleId = 69; // Daily Transactions
	qc.qt = QT_DAILY;
	TraceTxt("QT_DAILY");
	return doReport(&qc, TF_ALL);
}
//------------------------------------------------------------------------------------------------/
int merchantMenuReportsRePrintByLast(int kv)
{
	int result = 0;
	int titleId = 71; // Print Again
	QueryComponents qc;

	memset(&qc, 0x00, sizeof(QueryComponents));

	qc.trxFilter = kv;
	qc.qt = QT_LAST_ID;
	result = pubGetLastTransaction(&qc);
	//TraceTxt("getLastTransaction(FT_VERY_LAST) : [%d]", result);
	if (result == SDK_FILE_OK)
	{
		TransactionType tt = TT_UNDEFINED;
		char prc[6 + 1] = {0};
		memset(prc, 0x00, sizeof(prc));
		if (strcmp(qc.sqlTrx.ProcessCode, PRC_PURCHASE_PNA) == 0)
			tt = TT_PURCHASE;
		else if (strcmp(qc.sqlTrx.ProcessCode, PRC_BILL_PAYMENT_PNA) == 0)
			tt = TT_BILL_PAYMENT;
		else if (strcmp(qc.sqlTrx.ProcessCode, PRC_VOUCHER_PNA) == 0)
			tt = TT_VOUCHER;
		else if (strcmp(qc.sqlTrx.ProcessCode, PRC_TOPUP_PNA) == 0)
			tt = TT_TOPUP;
		else if (strcmp(qc.sqlTrx.ProcessCode, PRC_REFAHI_PURCHASE_PNA) == 0)
			tt = TT_REFAHI_PURCHASE;

		if (tt > 0)
		{
			Transaction trx;
			trx.sqlTrx = qc.sqlTrx;
			result = displayTransactionResult(trx, setting.merchantReceitTimeout * 1000);
			if (result == SDK_OK)
			{
				if (qc.sqlTrx.Status == 110)
					printReverseTicket(&trx, tt, 3);
				else
					printTransactionTicket(&trx, tt, 3);
			}
		}
	}
	else
	{
		createPageGeneric(BACKEMPTY, titleId, 224, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		// drawPageId(titleId, 224, FILE_BACK_BUTTON, MESSAGE_TIMEOUT); // No Transaction Found
	}
	return result;
}
//=====================================================================================/
static int getDateTimeFromUser(int f0t1, int titleIndex, int msgIndex1, int msgIndex2, char *dateTime)
{
	int result = 0;
	int dt[8] = {0};
	long mdt[4] = {0};
	long sdt[4] = {0};
	char shamsiDate[64];
	int length = 0;

	TraceTxt("++++++++++++++++++++++++++++++++++++++++++++++++++++++");
	TraceTxt("+++++++++++++++getDateTimeFromUser++++++++++++++++++++");
	TraceTxt("++++++++++++++++++++++++++++++++++++++++++++++++++++++");

	createPageGeneric(BACKINPUT, titleIndex, msgIndex1, -1, "", "", "", INPUT_TIMEOUT, NULL);
	// drawPageId(titleIndex, msgIndex1, FILE_BACK_BUTTON, 0);

	dtGetSystemDateTime(dt);
	mdt[0] = dt[0];
	mdt[1] = dt[1];
	mdt[2] = dt[2];
	dtMiladyToShamsi(mdt, sdt);
	memset(shamsiDate, 0x00, sizeof(shamsiDate));
	sprintf(shamsiDate, "%04ld%02ld%02ld", sdt[0], sdt[1], sdt[2]);
	length = strlen(shamsiDate);
	result = getString(EDIT_ROW, 8, 8, INPUT_TIMEOUT, MT_DATE, shamsiDate, &length);
	if (result == SDK_OK)
	{
		strcpy(dateTime, shamsiDate);

		createPageGeneric(BACKINPUT, titleIndex, msgIndex2, -1, "", "", "", INPUT_TIMEOUT, NULL);
		// drawPageId(titleIndex, msgIndex2, FILE_BACK_BUTTON, 0);

		memset(shamsiDate, 0x00, sizeof(shamsiDate));
		if (f0t1 == 0)
			sprintf(shamsiDate, "000000");
		else if (f0t1 == 1)
			sprintf(shamsiDate, "235959");
		else
			sprintf(shamsiDate, "%02d%02d%02d", dt[3], dt[4], dt[5]);
		length = strlen(shamsiDate);

		result = getString(EDIT_ROW, 6, 6, INPUT_TIMEOUT, MT_TIME, shamsiDate, &length);
		if (result == SDK_OK)
		{
			strcat(dateTime, "-");
			strcat(dateTime, shamsiDate);
		}
		else
		{
		}
	}
	else
	{
	}
	TraceTxt(":::::::::getDateTimeFromUser::dateTime[%s]:::::::::", dateTime);
	return result;
}
//-------------------------------------------------------------------------------------/
//-------------------------------------------------------------------------------------/
int doReport(QueryComponents *qc, int trxFilter)
{
	int result = 0;
	int compare = 0;

	if(qc->qt != QT_DAILY)
	{
		if (trxFilter == 1)
		{
			result = showTrxFilterMenu(qc->titleId);
			if (result <= 0) // Cancel Key Pressed Or Timeout
				return result;
		}
		else
		{
			result = TF_ALL;
		}
		qc->trxFilter = result;
	}

	if (qc->shiftId > 0)
	{
	}
	else if (qc->qt == QT_DAILY)
	{
		int dt[8] = {0};
		dtGetSystemDateTime(dt);
		sprintf(qc->fromDt, "20%02d%02d%02d000000", dt[0], dt[1], dt[2]);
		sprintf(qc->toDt, "20%02d%02d%02d235959", dt[0], dt[1], dt[2]);
		qc->titleId = 631;
		qc->trxFilter = TF_ALL;
		TraceTxt("FROM: %s", qc->fromDt);
		TraceTxt("TO: %s",  qc->toDt);

	}
	else
	{

		result = getDateTimeFromUser(0, qc->titleId, 84 /*From Date*/, 184 /*From Time*/, qc->fromDt);
		TraceTxt("fromDt[%s] ==> result[%d]", qc->fromDt, result);
		if (result != SDK_OK)
			return result;

		result = getDateTimeFromUser(1, qc->titleId, 85 /*To Date*/, 185 /*To Time*/, qc->toDt);
		TraceTxt("toDt[%s] ==> result[%d]", qc->toDt, result);
		if (result != SDK_OK)
			return result;

		compare = strcmp(qc->fromDt, qc->toDt);
		TraceTxt("*************************************");
		TraceTxt("==> %d = strcmp (%s, %s)", compare, qc->fromDt, qc->toDt);
		TraceTxt("*************************************");
		if (compare > 0)
		{
			createPageGeneric(BACKEMPTY, qc->titleId, 289, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
			// drawPageId(qc->titleId, 289 /*Invalid Report DateTime*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
			return -313;
		}

		dtExtractMiladiFromShamsi(qc->fromDt, sizeof(qc->fromDt));
		dtExtractMiladiFromShamsi(qc->toDt, sizeof(qc->toDt));

		TraceTxt("***** fromDt[%s] *****", qc->fromDt);
		TraceTxt("***** toDt[%s] *****", qc->toDt);
	}

	strcpy(qc->whereClause, "00");
	// drawPageId(qc->titleId, 202 /*Please Wait*/, FILE_BACK_EMPTY, 0);
	createPageGeneric(BACKEMPTY, qc->titleId, 202, -1, "", "", "", MESSAGE_TIMEOUT, NULL);

	TraceTxt("qc->qt [%d]", qc->qt);
	TraceTxt("qc->trxTotal [%d]",qc->trxTotal);
	switch (qc->qt)
	{
	case QT_SUMMARY:
		result = pubGetTransactions(qc);
		break;
	case QT_DAILY:
		result = pubGetTransactions(qc);
		break;	
	case QT_MICRO:
		result = pubGetTotalTransactionsMicro(qc);
		break;
	case QT_TOTAL:
		result = pubGetTotalTransactions(qc);
		break;

	default:
		result = SDK_ERR;
		break;
	}
	TraceTxt("@(00)@ result [%d]", result);

	if ((result == -110) || (result == -666))
	{
		createPageGeneric(BACKEMPTY, qc->titleId, 103, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		// drawPageId(qc->titleId, 103 /*Operation Canceled*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
	}
	else if (result <= 0)
	{
		createPageGeneric(BACKEMPTY, qc->titleId, 125, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		// drawPageId(qc->titleId, 125 /*No Result*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
	}

	return result;
}
//=====================================================================================/
int terminalMenuReportsSummary(int trxFiletr)
{
	QueryComponents qc;
	memset(&qc, 0x00, sizeof(QueryComponents));
	qc.titleId = 69; // Summary Transactions
	qc.qt = QT_SUMMARY;
	strcpy(qc.whereClause, "00");
	TraceTxt("QT_SUMMARY");
	return doReport(&qc, trxFiletr);
}
int terminalMenuReportsTransactions(int trxFiletr)
{
	QueryComponents qc;
	memset(&qc, 0x00, sizeof(QueryComponents));
	qc.titleId = 94; // Micro Transactions
	qc.qt = QT_MICRO;
	strcpy(qc.whereClause, "00");
	TraceTxt("QT_MICRO");
	trxFiletr = 1;
	return doReport(&qc, trxFiletr);
}
int terminalMenuReportsCashierTotal(void)
{
	QueryComponents qc;
	memset(&qc, 0x00, sizeof(QueryComponents));
	qc.titleId = 193; // Total Transactions
	qc.qt = QT_TOTAL;
	strcpy(qc.whereClause, "00");
	TraceTxt("QT_TOTAL");
	return doReport(&qc, 0);
}
/**************************************************************************************/
void showShift(int titleId, Shift shift)
{
	char ttl[128] = {0};
	char msg[128] = {0};
	char jdt[32] = {0};
	TraceTxt("START");
	createPageGeneric(BACKINPUT, -1, -1, -1, "", "", "", INPUT_TIMEOUT, NULL);
	// drawPageIdR(titleId, 408 /*Current Shift*/, FIRST_MSG_ROW, FILE_BACK_BUTTON, 0);
	TraceTxt("shift.shiftId [%d]", shift.shiftId);
	pubNumberToString(shift.shiftId, msg);
	memset(ttl, 0x00, sizeof(ttl));
	getUiMessage(409, ttl); // Shift Number
	scrPrintCombined(SEC_MSG_ROW, ttl, msg, FONT_S, getMenuColor(), FORE_COLOR);
	memset(jdt, 0x00, sizeof(jdt));
	dtExtractTransactionDateTime(shift.startDateTime, jdt, 1);
	memset(ttl, 0x00, sizeof(ttl));
	getUiMessage(410, ttl); // Shift Start
	scrPrintCombined(THIRD_MSG_ROW, ttl, jdt, FONT_S, BACK_COLOR, FORE_COLOR);
	memset(jdt, 0x00, sizeof(jdt));
	if (strlen(shift.stopDateTime) >= 12)
		dtExtractTransactionDateTime(shift.stopDateTime, jdt, 1);
	else
		strcpy(jdt, "...");
	memset(ttl, 0x00, sizeof(ttl));
	getUiMessage(411, ttl); // Shift Stop
	scrPrintCombined(EDIT_ROW, ttl, jdt, FONT_S, getMenuColor(), FORE_COLOR);
}
int closeShift(int ui)
{
	int result = 0;
	int titleId = 394; // Close shift
	Shift shift;

	memset(&shift, 0x00, sizeof(Shift));
	result = pubReadLastShift(&shift);
	if (result >= 0)
	{
		if (strlen(shift.stopDateTime) <= 0)
		{
			char ttl[128] = {0};
			char msg[128] = {0};
			char jdt[32] = {0};

			createPageGeneric(BACKINPUT, -1, -1, -1, "", "", "", INPUT_TIMEOUT, NULL);
			// drawPageIdR(titleId, 408 /*Current Shift*/, FIRST_MSG_ROW, FILE_BACK_BUTTON, 0);
			//TraceTxt("shift.shiftId [%d]", shift.shiftId);
			pubNumberToString(shift.shiftId, msg);
			memset(ttl, 0x00, sizeof(ttl));
			getUiMessage(409, ttl); // Shift Number
			scrPrintCombined(SEC_MSG_ROW, ttl, msg, FONT_S, getMenuColor(), FORE_COLOR);
			memset(jdt, 0x00, sizeof(jdt));
			dtExtractTransactionDateTime(shift.startDateTime, jdt, 1);
			memset(ttl, 0x00, sizeof(ttl));
			getUiMessage(410, ttl); // Shift Start
			scrPrintCombined(THIRD_MSG_ROW, ttl, jdt, FONT_S, BACK_COLOR, FORE_COLOR);

			lcdPrintId(EDIT_ROW, 0, 412 /*MSG_UI_CLOSE_SHIFT_Q*/, LV_ALIGN_TOP_MID, FONT_M, RED_COLOR);
			result = kbWaitEnterAndEscKey(INFO_TIMEOUT);
			if (result == KEY_VALUE_ENTER)
			{
				dtGetDateTime(shift.stopDateTime);
				pubUpdateLastShift(shift); // Close Last Shift
				if (ui)
				{
					createPageGeneric(BACKEMPTY, titleId, 413, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
					// drawPageId(titleId, 413 /*Shift Closed Successfully*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
				}
				result = 0;
			}
			else
			{
				//TraceTxt("Close shift Canceled!");
				if (ui)
				{
					createPageGeneric(BACKEMPTY, titleId, 103, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
					// drawPageId(titleId, 103 /*Operation Canceled*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
				}
				result = -1;
			}
		}
		else
		{
			TraceTxt("Current shift already closed!");
			if (ui)
			{
				createPageGeneric(BACKEMPTY, titleId, 344, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
				// drawPageId(titleId, 344 /*MSG_UI_NO_ACTIVE_SHIFT*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
			}
			result = 0;
		}
	}
	else
	{
		TraceTxt("No shift is defined yet!");
		if (ui)
		{
			createPageGeneric(BACKEMPTY, titleId, 344, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
			// drawPageId(titleId, 344 /*MSG_UI_NO_ACTIVE_SHIFT*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
		}
		result = 0;
	}
	TraceTxt("<============ result[%d] ============>", result);
	return result;
}
/**************************************************************************************/
int changeConnectionTypeGprs(int askIndex)
{
	int result = 0;
	// BaseStationInfo stInfo;
	// wireless_net_info_t netInfo;
	int titleId = 106; // Media
	int selectedSimIndex = -1;

	if (askIndex)
	{
		selectedSimIndex = showSimIndexMenu(setting.currentSimId, 75); // Select SimCard
		TraceTxt("selectedSimIndex [%d] ; setting.currentSimId [%d]", selectedSimIndex, setting.currentSimId);
		// setting.currentSimId = selectedSimIndex;
		// pubSaveSetting();
	}
	else
	{
		// int simStatus = checkSimCardStatus();
		// TraceTxt("[%d] = checkSimCardStatus();", simStatus);
		// if (setting.currentSimId != simStatus)
		// {
		// 	setting.currentSimId = simStatus;
		// 	pubSaveSetting();
		// }
	}

	createPageGeneric(BACKEMPTY, titleId, 16, 202, "", "", "", MESSAGE_TIMEOUT, NULL);
	// drawPageId2(titleId, 16 /*Connecting Network*/, 202 /*Please Wait*/, FILE_BACK_EMPTY, 0);

	result = commSetMode(SOCKET_ROUTE_CELLULAR, selectedSimIndex);
	TraceTxt("*****************************************");
	TraceTxt("***** [%d] = commSetMode(SOCKET_ROUTE_CELLULAR, %d); *****", result, selectedSimIndex);
	TraceTxt("*****************************************");
	// if (result != SDK_CELLULAR_OK)
	// {
	// 	result = sdkCellularClose();
	//     TraceTxt("-------------- sdkCellularClose [%d]", result);
	// 	return result;
	// }

	result = commCellularConnect();
	TraceTxt("*****************************************");
	TraceTxt("***** [%d] = commCellularConnect(); *****", result);
	TraceTxt("*****************************************");

	if (result >= 0)
	{
		setting.currentSimId = selectedSimIndex;
		setting.connectionType = SOCKET_ROUTE_CELLULAR;
		commGetSimInfo(setting.Imsi);
		setStatusBarOpType(setting.Imsi);
		TraceTxt("setting.Imsi is [%s]", setting.Imsi);
		commGetModuleInfo(setting.Imei);
		TraceTxt("setting.Imei is [%s]", setting.Imei);
		pubSaveSetting();
	}

	return result;
}
//-------------------------------------------------------------------------------------/
int changeConnectionTypeWiFiGetPassword(char *title, char *pass)
{
	int result = 0;
	char msg[128] = {0};
	unsigned char wifiPass[64] = {0};
	int length = 0;

	getUiMessage(139, msg); // WiFi Pass

	createPageGeneric(BACKINPUT, -1, -1, -1, title, msg, "", INPUT_TIMEOUT, NULL);
	// drawPage(title, msg, FILE_BACK_BUTTON, 0);

	if (strcmp(title, setting.wifiApInfo.mSsid) == 0)
	{
		memcpy(wifiPass + 1, setting.wifiAPPasswordInfo.mWpaPassword, strlen(setting.wifiAPPasswordInfo.mWpaPassword));
		length = strlen(setting.wifiAPPasswordInfo.mWpaPassword);
		wifiPass[0] = length;
	}
	else
	{
		CLRBUF(wifiPass);
	}

	// result = sdkKbGetScanf(WIFI_TIMEOUT, wifiPass, 6, 30, SDK_MMI_NUMBER|SDK_MMI_LETTER|SDK_MMI_SYMBOL|SDK_MMI_WIFIPASS, EDIT_ROW);
	result = pubGetWiFiPassword(EDIT_ROW, 6, 30, WIFI_TIMEOUT, wifiPass);
	TraceExt(wifiPass, 1, "[%d] = pubGetWiFiPassword(%s)", result, wifiPass + 1);
	if (result == SDK_OK) // Neither Cancel Key Pressed Nor Timeout
	{
		length = wifiPass[0];
		memcpy(pass, wifiPass + 1, length);
	}

	return result;
}
int changeConnectionTypeWiFi(void)
{
	s32 ret = 0;
	WifiAPInfo *scanApInfos = NULL;
	u32 scanApNum = MAX_ITEMS;
	int t = sdkSysGetTicks();
	int titleId = 106; // Media

	createPageGeneric(BACKEMPTY, 424, 424, 202, "", "", "", MESSAGE_TIMEOUT, NULL);

	ret = commSetMode(SOCKET_ROUTE_WIFI, 0);
	if (ret != SDK_WIFI_OK)
	{
		TraceTxt("Open WiFi Error");
		return ret;
	}

	scanApInfos = sdkSysGetMem(sizeof(WifiAPInfo) * MAX_ITEMS);
	if (scanApInfos == NULL)
	{
		TraceTxt("Malloc Error");
		return ret;
	}
	TraceTxt("Search WiFi ...");
	for (size_t i = 0; i < 1; i++)
	{
		memset(scanApInfos, 0x00, sizeof(WifiAPInfo) * MAX_ITEMS);
		scanApNum = MAX_ITEMS;

		ret = commScanWifiAp(scanApInfos, &scanApNum);
		if (ret == SDK_OK && scanApNum > 0)
		{
			TraceTxt("scanApNum [%d]", scanApNum);
			TraceTxt("scan time [%dms]", sdkSysGetTicks() - t);
			ret = showWifiApMenu(scanApInfos, scanApNum, 0, 380);
			if (ret > 0)
			{
				int index = ret - 1;
				char inputPwd[64] = {0};
				WifiAPPasswordInfo passwordInfo = {0};
				WifiAPInfo apinfo = scanApInfos[index];

				ret = changeConnectionTypeWiFiGetPassword(apinfo.mSsid, inputPwd);
				TraceTxt("[%d] = changeConnectionTypeWiFiGetPassword()", ret);
				if (ret != SDK_OK)
				{
					createPageGeneric(BACKEMPTY, titleId, 380, 103, "", "", "", MESSAGE_TIMEOUT, NULL);
					sdkSysFreeMem(scanApInfos);
					return ret;
				}

				createPageGeneric(BACKEMPTY, titleId, 380, 20, "", "", "", MESSAGE_TIMEOUT, NULL);

				sdkWifiDisConnectAP();
				while (1)
				{
					int res = sdkWifiGetConnectAPStatus();
					if (WIFI_CONNECT_AP_SUCCESS != res)
					{
						sdkSysSleep(50);
						break;
					}

					if (KEY_VALUE_ESC == sdkKeyGet())
					{
						return;
					}
					sdkSysSleep(50);
				}
				snprintf(passwordInfo.mWpaPassword, sizeof(passwordInfo.mWpaPassword), "%s", inputPwd);
				ret = sdkWifiConnectAP(&apinfo, &passwordInfo);
				TraceTxt("[%d] = sdkWifiConnectAP()", ret);
				if (ret == SDK_WIFI_OK)
				{
					ret = commPollWifiConnectStatus();
					TraceTxt("[%d] = commPollWifiConnectStatus()", ret);
				}

				if (ret == WIFI_CONNECT_AP_SUCCESS)
				{
					memcpy(&setting.wifiApInfo, &apinfo, sizeof(WifiAPInfo));
					memcpy(&setting.wifiAPPasswordInfo, &passwordInfo, sizeof(WifiAPPasswordInfo));
					break;
				}
			}
			break;
		}

		if (ret == KEY_VALUE_ESC || ret == SDK_ERR)
		{
			break;
		}

		if (i > 0 && ret == SDK_TIME_OUT)
		{
			TraceTxt("Operation timeout");
			break;
		}
		sdkWifiOpen();
	}

	sdkSysFreeMem(scanApInfos);
	return ret;
}
//-------------------------------------------------------------------------------------/
int changeConnectionSetting(void)
{
	int result = 0;
	int titleId = 106; // Media
	int action = 0;

	createPageGeneric(BACKEMPTY, titleId, 202, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
	// drawPageId(titleId, 202 /*Please Wait*/, FILE_BACK_EMPTY, 0);
	result = showConnectionMenu(setting.connectionType, 106 /*Media*/);
	if (result <= 0)
		return result;

	action = result;
	switch (action)
	{
	case 1: // GPRS
		result = changeConnectionTypeGprs(1);
		TraceTxt("$$$$$$$$$$$$$$$$$$$$$$$$$$$$");
		TraceTxt("[%d] = changeConnectionTypeGprs(1);", result);
		TraceTxt("$$$$$$$$$$$$$$$$$$$$$$$$$$$$");
		if (result >= 0)
		{
			createPageGeneric(BACKEMPTY, titleId, 199, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
			// drawPageId(titleId, 199 /*Connecting Succeed*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
		}
		else
		{
			createPageGeneric(BACKEMPTY, titleId, 17, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
			// drawPageId(titleId, 17 /*Connecting Failed*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT * 2);
		}
		// stBarGprsRefreshEnable(true);
		break;

	case 2: // WiFi
		result = changeConnectionTypeWiFi();
		TraceTxt("$$$$$$$$$$$$$$$$$$$$$$$$$$$$");
		TraceTxt("[%d] = changeConnectionTypeWiFi();", result);
		TraceTxt("$$$$$$$$$$$$$$$$$$$$$$$$$$$$");
		if (result == WIFI_CONNECT_AP_SUCCESS)
		{
			createPageGeneric(BACKEMPTY, titleId, 199, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
			// drawPageId(titleId, 199 /*Connecting Succeed*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
		}
		else
		{
			createPageGeneric(BACKEMPTY, titleId, 17, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
			// drawPageId(titleId, 17 /*Connecting Failed*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT * 2);
		}
		// stBarWifiRefreshEnable(true);
		break;

	default:
		result = -1;
		break;
	} // switch (action)

	stBarWifiRefreshEnable(true);
	stBarGprsRefreshEnable(true);

	lv_timer_handler(); // Update UI for example StatusBar

	return result;
}
/**************************************************************************************/
int terminalKeypadSound(void)
{
	int result = 0;
	int titleId = 213; // Keypad Sound

	result = showActivationMenu(setting.SoundVolume, titleId);

	if (result > 0)
	{
		int kv = result - 1;

		setting.SoundVolume = kv;
		if (setting.SoundVolume == 1)
		{
			sysSetDeviceVolume(5);
			createPageGeneric(BACKEMPTY, titleId, 323, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
			// drawPageId(titleId, 323 /*Activated Successfully*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
		}
		else
		{
			sysSetDeviceVolume(0);
			createPageGeneric(BACKEMPTY, titleId, 324, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
			// drawPageId(titleId, 324 /*DeActivated Successfully*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
		}
		result = 0;
	}

	pubSaveSetting();
	TraceTxt("+++++ setting.SoundVolume[%d] +++++", setting.SoundVolume);
	return result;
}
/**************************************************************************************/
static int terminalPowerSavingTimeout(void)
{
	int result = 0;
	char powerSavingTimeout[4] = {0};
	int titleId = 375; // Standby Timeout
	int length = 0;

	sprintf(powerSavingTimeout, "%d", setting.PowerSavingTimeout);
	length = strlen(powerSavingTimeout);

	createPageGeneric(BACKINPUT, titleId, 383, -1, "", "", "", INPUT_TIMEOUT, NULL);
	// drawPageId(titleId, 383 /*Enter Standby Timeout*/, FILE_BACK_BUTTON, 0);
	do
	{
		long iVal = 0;
		result = getString(EDIT_ROW, 1, 2, INPUT_TIMEOUT, MT_NONE, powerSavingTimeout, &length);
		TraceTxt("powerSavingTimeout[%s]length[%d]=>result[%d]", powerSavingTimeout, length, result);
		if (result != SDK_OK)
		{
			createPageGeneric(BACKEMPTY, titleId, 103, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
			// drawPageId(titleId, 103 /*Operation Canceled*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
			return -1;
		}
		iVal = my_atol(powerSavingTimeout);
		if (iVal > 0)
			break;

	} while (1);

	setting.PowerSavingTimeout = my_atoi(powerSavingTimeout);
	pubSaveSetting();

	createPageGeneric(BACKEMPTY, titleId, 199, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
	// drawPageId(titleId, 199 /*Operation Succeed*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);

	return result;
}
//------------------------------------------------------------------------------------------------/
static int terminalPowerOffTimeout(void)
{
	int result = 0;
	char powerOffTimeout[4] = {0};
	int titleId = 376; // PowerOff Timeout
	int length = 0;

	sprintf(powerOffTimeout, "%d", setting.PowerOffTimeout);
	length = strlen(powerOffTimeout);

	createPageGeneric(BACKINPUT, titleId, 377, -1, "", "", "", INPUT_TIMEOUT, NULL);
	// drawPageId(titleId, 377 /*Enter Power Off Timeout*/, FILE_BACK_BUTTON, 0);

	do
	{
		long iVal = 0;
		result = getString(EDIT_ROW, 1, 3, INPUT_TIMEOUT, MT_NONE, powerOffTimeout, &length);
		TraceTxt("powerOffTimeout[%s]length[%d]=>result[%d]", powerOffTimeout, length, result);
		if (result != SDK_OK)
		{
			createPageGeneric(BACKEMPTY, titleId, 103, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
			// drawPageId(titleId, 103 /*Operation Canceled*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
			return -1;
		}
		iVal = my_atol(powerOffTimeout);
		if (iVal > 0)
			break;

	} while (1);

	setting.PowerOffTimeout = my_atoi(powerOffTimeout);
	pubSaveSetting();

	createPageGeneric(BACKEMPTY, titleId, 199, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
	// drawPageId(titleId, 199 /*Operation Succeed*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);

	return result;
}
//------------------------------------------------------------------------------------------------/
int terminalPowerManagement(void)
{
	int result = 0;
	MenuItems StoreTerminalPowerSavingMenuItemArray[2];
	initMenuItem(1, 375, TRUE, &StoreTerminalPowerSavingMenuItemArray[0]); // Standby Timeout
	initMenuItem(2, 376, TRUE, &StoreTerminalPowerSavingMenuItemArray[1]); // PowerOff Timeout
	while (1)
	{
		result = showMenu(LENSTRUCT(StoreTerminalPowerSavingMenuItemArray), StoreTerminalPowerSavingMenuItemArray, -1, 203); // Power Saving
		if (result < 0)																										 // Cancel Key Pressed Or Timeout
		{
			break;
		}
		else
		{
			int action = result;
			switch (action)
			{
			case 1:
				result = terminalPowerSavingTimeout();
				break;
			case 2:
				result = terminalPowerOffTimeout();
				break;
			default:
				break;
			}
		}
	}
	return result;
}
/**************************************************************************************/
static int terminalAutoPrintAmount(void)
{
	int result = 0;
	char title[128] = {0};
	char message[128] = {0};
	char temp[128] = {0};
	char price[128] = {0};
	int length = 0;

	getUiMessage(321, title);	// Auto Print Ticket
	getUiMessage(338, message); // Minimum AutoPrint Amount
	getUiMessage(5, temp);		// Rial
	strcat(message, " - ");
	strcat(message, temp);

	sprintf(price, "%ld", setting.MinAutoPrintAmount);
	length = strlen(price);

	createPageGeneric(BACKINPUT, -1, -1, -1, title, message, "", INPUT_TIMEOUT, NULL);
	// drawPage(title, message, FILE_BACK_BUTTON, 0);

	result = getString(EDIT_ROW, 3, 10, INPUT_TIMEOUT, MT_PRICE, price, &length);
	if (result != SDK_OK)
	{
		createPageGeneric(BACKEMPTY, 338, 176, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		// drawPageId(338 /*Minimum AutoPrint Amount*/, 176 /*Operation Failed*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
		return result;
	}

	setting.MinAutoPrintAmount = my_atol(price);

	createPageGeneric(BACKEMPTY, 338, 46, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
	// drawPageId(338 /*Minimum AutoPrint Amount*/, 46 /*Saved Successfully*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);

	return result;
}
static int terminalAutoPrintTicket(void)
{
	int result = 0;
	result = showActivationMenu(setting.autoPrintReceit, 321); // Auto Print Ticket

	if (result > 0)
	{
		int kv = result - 1;

		setting.autoPrintReceit = kv;
		if (setting.autoPrintReceit == 1)
		{
			createPageGeneric(BACKEMPTY, 321, 323, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
			// drawPageId(321 /*Auto Print Ticket*/, 323 /*Activated Successfully*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT / 2);

			result = terminalAutoPrintAmount();
		}
		else
		{
			createPageGeneric(BACKEMPTY, 321, 324, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
			// drawPageId(321 /*Auto Print Ticket*/, 324 /*DeActivated Successfully*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
		}
		result = 0;

	} // if (result > 0) // SupportMerchantReceit

	pubSaveSetting();

	TraceTxt("+++++ storeMenuActionTerminalAutoPrintTicket[%d] +++++", result);
	return result;
}
//-------------------------------------------------------------------------------------/
static int terminalTicketSettingTimeout(void)
{
	int result = 0;
	char merchantReceitTimeout[4] = {0};
	int titleId = 327; // Receipt Setting
	int length = 0;

	sprintf(merchantReceitTimeout, "%d", setting.merchantReceitTimeout);
	length = strlen(merchantReceitTimeout);

	createPageGeneric(BACKINPUT, titleId, 260, -1, "", "", "", INPUT_TIMEOUT, NULL);
	// drawPageId(titleId, 260 /*Second Receipt Timeout*/, FILE_BACK_BUTTON, 0);
	result = getString(EDIT_ROW, 1, 2, INPUT_TIMEOUT, MT_NONE, merchantReceitTimeout, &length);
	if (result != SDK_OK)
	{
		createPageGeneric(BACKEMPTY, titleId, 103, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		// drawPageId(titleId, 103 /*Operation Canceled*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
		return -1;
	}

	setting.merchantReceitTimeout = my_atoi(merchantReceitTimeout);
	pubSaveSetting();
	createPageGeneric(BACKEMPTY, titleId, 199, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
	// drawPageId(titleId, 199 /*Operation Succeed*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);

	return result;
}
//-------------------------------------------------------------------------------------/
static int terminalPrintMerchantTicket(void)
{
	int result = 0;
	int titleId = 61; // Second Receipt

	result = showActivationMenu(setting.merchantReceit, titleId);

	if (result > 0)
	{
		int kv = result - 1;

		setting.merchantReceit = kv;
		if (setting.merchantReceit == 1)
		{
			createPageGeneric(BACKEMPTY, titleId, 323, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
			// drawPageId(titleId, 323 /*Activated Successfully*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
		}
		else
		{
			createPageGeneric(BACKEMPTY, titleId, 324, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
			// drawPageId(titleId, 324 /*DeActivated Successfully*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
		}

		result = 0;

	} // if (result > 0) // SupportMerchantReceit

	pubSaveSetting();
	TraceTxt("+++++ storeMenuActionTerminalReceiptSetting[%d] +++++", result);
	return result;
}
//-------------------------------------------------------------------------------------/
static int terminalPrintStyle(void)
{
	int result = 0;
	int selected = 1;
	MenuItems printStyleMenuItemArray[2];
	char msgText[64];
	char defaultCaption[128];

	getUiMessage(326, msgText); // "White Style"
	if (setting.PrintStyle == 0)
	{
		snprintf(defaultCaption, sizeof(defaultCaption), "[*] %s", msgText);
		selected = 1;
	}
	else
	{
		snprintf(defaultCaption, sizeof(defaultCaption), "%s", msgText);
	}
	initMenuItemEx(1, defaultCaption, TRUE, 0, getDefaultAlignment(), &printStyleMenuItemArray[0]);

	getUiMessage(325, msgText); // "Black Style"
	if (setting.PrintStyle != 0)
	{
		snprintf(defaultCaption, sizeof(defaultCaption), "[*] %s", msgText);
		selected = 2;
	}
	else
	{
		snprintf(defaultCaption, sizeof(defaultCaption), "%s", msgText);
	}
	initMenuItemEx(2, defaultCaption, TRUE, 0, getDefaultAlignment(), &printStyleMenuItemArray[1]);

	result = showMenu(LENSTRUCT(printStyleMenuItemArray), printStyleMenuItemArray, selected, 322); // عنوان: Print Style
	TraceTxt("storeMenuActionTerminalPrintStyle::PrintStyle[%d]result[%d]", setting.PrintStyle, result);

	if (result <= 0) // لغو یا تایم‌اوت
	{
		createPageGeneric(BACKEMPTY, 322, 103, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
	}
	else
	{
		int kv = result - 1;
		setting.PrintStyle = kv;
		pubSaveSetting();
		createPageGeneric(BACKEMPTY, 322, 199, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		result = 0;
	}

	TraceTxt("+++++ storeMenuActionTerminalPrintStyle[%d] +++++", result);
	return result;
}
//=====================================================================================/
int terminalTicketSetting(void)
{
	int result = 0;
	MenuItems TerminalSecondRecietMenuItemArray[4];
	initMenuItem(1, 321, TRUE, &TerminalSecondRecietMenuItemArray[0]); // Auto Print Ticket
	initMenuItem(2, 260, TRUE, &TerminalSecondRecietMenuItemArray[1]); // Second Receipt Timeout
	initMenuItem(3, 301, TRUE, &TerminalSecondRecietMenuItemArray[2]); // Print Second Ticket
	initMenuItem(4, 322, TRUE, &TerminalSecondRecietMenuItemArray[3]); // Print Style
	while (1)
	{
		result = showMenu(LENSTRUCT(TerminalSecondRecietMenuItemArray), TerminalSecondRecietMenuItemArray, -1, 168); // Receipt Setting
		if (result < 0)																								 // Cancel Key Pressed Or Timeout
			break;

		switch (result)
		{
		case 1:
			result = terminalAutoPrintTicket();
			break;
		case 2:
			result = terminalTicketSettingTimeout();
			break;
		case 3:
			result = terminalPrintMerchantTicket();
			break;
		case 4:
			result = terminalPrintStyle();
			break;
		default:
			break;
		}
	}

	return result;
}
/**************************************************************************************/
int merchantsetScreenLight(void)
{
	int titleId = 362; // Screen Light
	int result = showScreenLightMenu(setting.screenLight, titleId);
	if (result > 0)
	{
		int kv = result;

		result = scrSetScreenLight(kv);
		TraceTxt("[%d] = scrSetScreenLight(%d);", result, kv);

		setting.screenLight = kv;
		pubSaveSetting();
		createPageGeneric(BACKEMPTY, titleId, 46, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		// drawPageId(titleId, 46 /*Saved Successfully*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
		result = 0;

	} // if (result > 0)
	return result;
}
/**************************************************************************************/
int merchantTouchStatus(void)
{
	int result = 0;
	int titleId = 492; // Touch Status

	result = showActivationMenu(setting.touchStatus, titleId);

	if (result > 0)
	{
		int kv = result - 1;

		setting.touchStatus = kv;
		if (setting.touchStatus == 1)
		{
			createPageGeneric(BACKEMPTY, titleId, 323, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		}
		else
		{
			createPageGeneric(BACKEMPTY, titleId, 324, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		}
		result = 0;
	}
	pubSaveSetting();
	lv_port_touchpad_set_enable(setting.touchStatus);
	TraceTxt("+++++ setting.touchStatus[%d] +++++", setting.touchStatus);
	return result;
}
/**************************************************************************************/
void prepareDateTimeForRtc(const char *dateTimeStr, uint8_t *rtcTime)
{
	int year, month, day, hour, minute, second;

	// جدا کردن اجزای تاریخ و زمان
	sscanf(dateTimeStr, "%d-%d-%d %d:%d:%d", &year, &month, &day, &hour, &minute, &second);

	// تبدیل به فرمت BCD (هر بایت شامل دو رقم دسیمال)
	// سال فقط دو رقم آخر مورد نیاز است
	rtcTime[0] = ((year % 100) / 10 << 4) | (year % 10);
	rtcTime[1] = (month / 10 << 4) | (month % 10);
	rtcTime[2] = (day / 10 << 4) | (day % 10);
	rtcTime[3] = (hour / 10 << 4) | (hour % 10);
	rtcTime[4] = (minute / 10 << 4) | (minute % 10);
	rtcTime[5] = (second / 10 << 4) | (second % 10);
}
int merchantTimeSync(void)
{
	char dateTime[128] = {0};
	uint8_t rtcTime[6] = {0};
	int res = -1;

	createPageGeneric(BACKEMPTY, 493, 202, -1, "", "", "", MESSAGE_TIMEOUT, NULL);

	checkTimeSync(dateTime);

	if (strlen(dateTime) != 0)
	{

		TraceTxt("DateTime is: %s", dateTime);

		prepareDateTimeForRtc(dateTime, rtcTime);

		sysSetDateTime(rtcTime);
		dtSetSystemDateTime(rtcTime);
		res = sdkSysSetRtcTime(rtcTime);
		if (res == SDK_SYS_OK)
		{
			createPageGeneric(BACKEMPTY, 493, 494, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		}
		else
		{
			createPageGeneric(BACKEMPTY, 493, 495, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		}
	}
	else
	{
		createPageGeneric(BACKEMPTY, 493, 495, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
	}
}
/**************************************************************************************/
static int splashMenuActionShowInfo(void)
{
	int result = 0;
	char rightMsg[128] = {0};
	char leftMsg[128] = {0};
	int line = 1;

	scrSetRowHeight(20);

	createPageGeneric(BACKRESULT, -1, -1, -1, config.MerchantName, "", "", 0, NULL);
	// drawHeaderEx(config.MerchantName, FILE_BACK_BUTTON);

	memset(rightMsg, 0x00, sizeof(rightMsg));
	memset(leftMsg, 0x00, sizeof(leftMsg));
	getUiMessage(181, rightMsg); // Serial Number
	pubReadSerialNo(leftMsg, sizeof(leftMsg));
	scrPrintCombinedTransparent(line++, rightMsg, leftMsg, FONT_S, getColor(line, getMenuColor()), 0);

	if (strlen(config.MerchantUniqueId) > 0)
	{
		memset(rightMsg, 0x00, sizeof(rightMsg));
		memset(leftMsg, 0x00, sizeof(leftMsg));
		getUiMessage(369, rightMsg); // Merchant Unique Id
		strcpy(leftMsg, config.MerchantUniqueId);
		scrPrintCombinedTransparent(line++, rightMsg, leftMsg, FONT_S, getColor(line, getMenuColor()), 0);
	}

	memset(rightMsg, 0x00, sizeof(rightMsg));
	memset(leftMsg, 0x00, sizeof(leftMsg));
	getUiMessage(10, rightMsg); // Terminal No
	strcpy(leftMsg, config.TerminalNo);
	scrPrintCombinedTransparent(line++, rightMsg, leftMsg, FONT_S, getColor(line, getMenuColor()), 0);

	memset(rightMsg, 0x00, sizeof(rightMsg));
	memset(leftMsg, 0x00, sizeof(leftMsg));
	getUiMessage(105, rightMsg); // Merchant
	strcpy(leftMsg, config.MerchantNo);
	scrPrintCombinedTransparent(line++, rightMsg, leftMsg, FONT_S, getColor(line, getMenuColor()), 1);

	memset(rightMsg, 0x00, sizeof(rightMsg));
	memset(leftMsg, 0x00, sizeof(leftMsg));
	// getUiMessage(14, rightMsg); // IMEI
	strcpy(rightMsg, "IMEI");
	commGetModuleInfo(setting.Imei);
	TraceTxt("*** setting.Imei is [%s] ***", setting.Imei);
	strcpy(leftMsg, (char *)setting.Imei);
	scrPrintCombinedTransparent(line++, rightMsg, leftMsg, FONT_S, getColor(line, getMenuColor()), 1);

	memset(rightMsg, 0x00, sizeof(rightMsg));
	memset(leftMsg, 0x00, sizeof(leftMsg));
	if (setting.connectionType == SOCKET_ROUTE_CELLULAR)
	{
		char opType[2 + 1] = {0};
		int iopType = 0;
		commGetSimInfo(setting.Imsi);
		memcpy(opType, setting.Imsi + 3, 2);
		iopType = my_atoi(opType);
		TraceTxt("*** setting.Imsi is [%s] opType is [%s] iopType is [%d] ***", setting.Imsi, opType);
		getUiMessage(385, rightMsg); // Sim Operator
		switch (iopType)
		{
		case 11:
			getUiMessage(66, leftMsg); // MCI
			break;
		case 35:
			getUiMessage(67, leftMsg); // MTN
			break;
		case 20:
			getUiMessage(68, leftMsg); // RTL
			break;
		case 8:
			getUiMessage(386, leftMsg); // STL
			break;
		default:
			break;
		}
		scrPrintCombinedTransparent(line++, rightMsg, leftMsg, FONT_S, getColor(line, getMenuColor()), 0);
	}
	else
	{
		wifi_net_info_t info;
		s32 rssi = 0;

		commGetWifiInfo(&info, &rssi);
		getUiMessage(423, rightMsg);
		TraceTxt(">>>>>>>>>>> info.m_localip is [%s]", info.m_localip);
		sprintf(leftMsg, "%s", info.m_localip);
		scrPrintCombinedTransparent(line++, rightMsg, leftMsg, FONT_S, getColor(line, getMenuColor()), 0);
	}

	memset(leftMsg, 0x00, sizeof(leftMsg));
	pubGetAppVersion(leftMsg);
	strcat(leftMsg, "@");
	strcat(leftMsg, releaseDate);
	
	scrPrintTransparent(line++, 0, leftMsg, LV_ALIGN_TOP_MID, FONT_S, getColor(line, RED_COLOR));

	scrSetRowHeight(ROW_HEIGHT);

	result = kbWaitEnterAndEscKey(INFO_TIMEOUT);
	if (result == KEY_VALUE_ENTER)
	{
		int titleId = 195;
		result = printSetting(titleId);
	}
	return result;
}
/**************************************************************************************/
int f1Menu(void)
{

	// result = checkTerminalPassword(105/*Merchant*/, setting.MerchantPass);
	// TraceTxt("checkTerminalPassword [%d]", result);
	// if (result == SDK_OK)
	// 	result = terminalMenuReport();
	// createPageGeneric(BACKINPUT, -1, -1, -1, "", "", "", INPUT_TIMEOUT, NULL);
	// create_blue_loading_spinner(lv_scr_act());
	// kbWaitAnyKey(60);

	int result = checkMerchantPasswordAlsoManager(155 /*Merchant Password*/, setting.MerchantPass);
	if (result == SDK_OK)
	{
		result = merchantMenuReportsRePrintByLast(1);

	} // if (result > 0)

	return result;

	TraceTxt("+++++ f1Menu::terminalMenuReport[%d] +++++", result);
	return result;
}
int f2Menu(void)
{
	int result = checkMerchantPasswordAlsoManager(155 /*Merchant Password*/, setting.MerchantPass);
	if (result == SDK_OK)
	{
		result = merchantMenuSettingPna();
	}
	/*
	int result = SDK_OK;
	if (setting.SoundVolume == 0)
	{
		setting.SoundVolume = 5;
		sysSetDeviceVolume(5);
	}
	else
	{
		setting.SoundVolume = 0;
		sysSetDeviceVolume(0);
	}
	pubSaveSetting();
	TraceTxt("+++++ f2Menu::setting.SoundVolume[%d] +++++", setting.SoundVolume);
	return result;
	*/
}

void exit_button_pressed_callback(int result)
{

	TraceTxt("exit_button_pressed_callback");
	lv_obj_clean(lv_scr_act());
	if (result == 1)
	{

		// drawPageIdC(215/*Turn Off*/, 313/*Exiting...*/, RED_COLOR, FILE_BACK_EMPTY, 0);
		createPageGeneric(BACKEMPTY, 215, 313, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		pubPowerOff();
	}
	else
	{

		return;
	}
}

int turnoffMenu(void)
{

	tpOpen();

	int result = createPageGeneric(BACKBUTTON, 215, 53, -1, "", "", "", INPUT_TIMEOUT, NULL);

	TraceTxt("Result is: %d", result);

	if (result == 1)
	{
		exit_button_pressed_callback(1);
	}

	return result;
}
int zeroMenu(void)
{
	int result = SDK_ERR;

	return result;
}

int soundManage(void)
{
	int result = SDK_OK;
	if (setting.SoundVolume == 0)
	{
		setting.SoundVolume = 5;
		sysSetDeviceVolume(5);
	}
	else
	{
		setting.SoundVolume = 0;
		sysSetDeviceVolume(0);
	}
	pubSaveSetting();
	TraceTxt("+++++ f2Menu::setting.SoundVolume[%d] +++++", setting.SoundVolume);
	return result;
}

int escMenu(void)
{
	int result = SDK_OK;
#if defined DEBUG_MODE

	// result = testTrx();
	//  int keyLen = 16;
	//  char key[32+1] = { 0 };
	//  unsigned char keyBytes[16] = { 0 };

	// strcpy (key, "8F161C2B5F0E891FD943013BC2D85909");
	// pubHexStringToBytes(key, keyLen, keyBytes);
	// result = pedMasterKeyInject(TMK_INDEX, keyBytes, keyLen);

	// strcpy (key, "4ac308f6929eb547355419eb2c9c86b4");
	// pubHexStringToBytes(key, keyLen, keyBytes);
	// result = pedPinKeyInject(TMK_INDEX, TPK_INDEX, keyBytes, keyLen);

	// strcpy (key, "7a70714d5a9627e006512feb7aee3e01");
	// pubHexStringToBytes(key, keyLen, keyBytes);
	// result = pedMacKeyInject(TMK_INDEX, TAK_INDEX, keyBytes, keyLen);

	// strcpy (key, "6604d458679a5e4773e2b27ef793ee5e");
	// pubHexStringToBytes(key, keyLen, keyBytes);
	// result = pedDataKeyInject(TMK_INDEX, TDK_INDEX, keyBytes, keyLen);

	// printKcvTicket(1);

	// int ret = createPageGeneric(BACKBUTTON, -1, -1, -1, "SSL Test", "Are You Sure?", "", INPUT_TIMEOUT, NULL);
	// //int ret = drawPage("ssl test", "are you sure?", FILE_BACK_BUTTON, INFO_TIMEOUT);
	// if (ret == KEY_VALUE_ENTER)
	// {
	// 	char _ip[32] = "185.79.63.100";
	// 	u16 _port = 17777;
	// 	int socketId = 0;
	// 	int i = 0;

	// 	// TraceTxt("********************************************************");
	// 	// TraceTxt("************Dest [%s:%d]************", _ip, _port);
	// 	// TraceTxt("********************************************************");

	// 	// TraceTxt("++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++");
	// 	// for (;i<20; i++)
	// 	// {
	// 	// 	drawPageId(15, 20/*Connecting ... */, FILE_BACK_EMPTY, 0);
	// 	// 	result = commOpenSocket(_ip, _port, 1, 0, &socketId);
	// 	// 	TraceTxt ("+++++++++++[%d] = commOpenSocket(%s, %d, %d) ==> [%d]", result, _ip, _port, 1, socketId);
	// 	// 	result = commOpenSsl(socketId, _ip);
	// 	// 	TraceTxt ("+++++++++++[%d] = commOpenSsl(%d, %s)", result, socketId, _ip);
	// 	// 	result = commCloseSsl();
	// 	// 	TraceTxt ("+++++++++++[%d] = commCloseSsl()", result);
	// 	// 	result = commCloseSocket(&socketId);
	// 	// 	TraceTxt ("+++++++++++[%d] = commCloseSocket(%d)", result, socketId);
	// 	// 	TraceTxt("++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++");

	// 	// 	if (kbWaitEnterAndEscKey(500) == KEY_VALUE_ESC)
	// 	// 		break;
	// 	// }
	// 	// TraceTxt("********************************************************");
	// 	// strcpy (_ip, "nournews.ir"); // "www.howsmyssl.com");
	// 	// _port = 443;
	// 	strcpy(_ip, "87.107.134.136");
	// 	_port = 4080;
	// 	TraceTxt("************Change Dest to [%s:%d]************", _ip, _port);
	// 	TraceTxt("********************************************************");
	// 	for (i = 0; i < 20; i++)
	// 	{
	// 		long t0 = sysGetTicks();

	// 		createPageGeneric(BACKEMPTY, 15, 20, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
	// 		//drawPageId(15, 20 /*Connecting ... */, FILE_BACK_EMPTY, 0);
	// 		result = commOpenSocket(_ip, _port, 1, 0, &socketId);
	// 		TraceTxt("+++++++++++[%d] = commOpenSocket(%s, %d, %d) ==> [%d]", result, _ip, _port, 1, socketId);
	// 		// result = commOpenSsl(socketId, _ip);
	// 		// TraceTxt ("+++++++++++[%d] = commOpenSsl(%d, %s)", result, socketId, _ip);
	// 		// result = commCloseSsl();
	// 		// TraceTxt ("+++++++++++[%d] = commCloseSsl()", result);
	// 		result = commCloseSocket(&socketId);
	// 		TraceTxt("+++++++++++[%d] = commCloseSocket(%d)", result, socketId);
	// 		TraceTxt("################################################################ lasts [%d]ms", sysGetTicks() - t0);

	// 		if (kbWaitEnterAndEscKey(500) == KEY_VALUE_ESC)
	// 			break;
	// 	}
	// }

	// testTrx();

#endif
	return result;
}
int enterMenu(void)
{
}
int clearMenu(void)
{
	int result = SDK_ERR;
	result = splashMenuActionShowInfo();
	return result;
}
//*************************************************************************************/
void bulkInsertTransactions(void)
{
	int result = 0;
	int i = 0;
	QueryComponents qc;
	long long rawTime;
	SqlTrx sqlTrx;

	memset(&qc, 0x00, sizeof(QueryComponents));

	qc.trxFilter = TF_ALL;
	qc.qt = QT_LAST_ID;
	result = pubGetLastTransaction(&qc);
	TraceTxt("merchantMenuReportsRePrintByLast::getLastTransaction(FT_VERY_LAST) : [%d]", result);
	if (result != SDK_FILE_OK)
		return;

	memset(&sqlTrx, 0x00, sizeof(SqlTrx));
	memcpy(&sqlTrx, &qc.sqlTrx, sizeof(SqlTrx));
	rawTime = qc.sqlTrx.RawTime;
	struct tm *localTime = localtime(&rawTime);

	createPageGeneric(BACKBUTTON, 443, 202, -1, "", "", "", INPUT_TIMEOUT, NULL);
	// drawPageId(443 /*File Management*/, 202 /*Please Wait*/, FILE_BACK_BUTTON, 0);
	TraceTxt("********************************************");
	for (i = 1; i <= 1999; i++)
	{
		char index[8] = {0};
		sprintf(index, "%d", i + 1);

		scrPrintTransparentEx(EDIT_ROW, index, FONT_L, DGREEN_COLOR);

		localTime->tm_min += 1;
		time_t newTime = mktime(localTime);
		sprintf(sqlTrx.DateTime, "%04d%02d%02d%02d%02d%02d",
				localTime->tm_year + 1900,
				localTime->tm_mon + 1,
				localTime->tm_mday,
				localTime->tm_hour,
				localTime->tm_min,
				localTime->tm_sec);

		setStanNumberPna();
		sprintf(sqlTrx.STAN, "%s", turnRow.StanNo);

		if (setting.sqlTrxId <= 0)
		{
			sqlTrx.id = 1;
		}
		else
		{
			sqlTrx.id = setting.sqlTrxId + 1;
		}

		sprintf(sqlTrx.RRN, "%lld", sqlTrx.RawTime);
		pubAddTransaction(sqlTrx);

		TraceTxt("********************************************");
		TraceTrx(sqlTrx);
		TraceTxt("********************************************");

		if (kbGetKey() == KEY_VALUE_ESC)
			break;
	}
	TraceTxt("********************************************");
}
//************************************************************************************************/
int splashMenuAction(int action)
{
	int result = SDK_ERR;

	result = splashMenuActionPna(action);

	return result;
}
void splash_callback(int result)
{
	TraceTxt("splash_callback called with result: %d", result);

	lv_obj_clean(lv_scr_act());

	// تنها اگر نتیجه برابر با ActionKeyFunction باشد، تابع splashMenuAction را فراخوانی می‌کنیم
	/*
	if (result == ActionKeyFunction) {
		splashMenuAction(ActionKeyFunction);
	} else {
		// در مورد سایر نتایج، به سادگی بازمی‌گردیم
		TraceTxt("Other result detected: %d, returning without action", result);
		return;
	}
		*/

	int res = splashMenuAction(result);
	TraceTxt("splashMenuAction res is : %d", res);
}
int splashMenu(void)
{
	int result = SDK_OK;
	// unsigned char preKey1 = 0;
	// unsigned char preKey2 = 0;
	// unsigned char preKey3 = 0;
	// unsigned char preKey4 = 0;
	// unsigned char preKey5 = 0;
	int key = 0x00;
	unsigned int refreshTimer = 0;
	int intervalStep = 60 * 1000;
	int minutes = 0;
	unsigned char track2Data[40] = {0};
	uint32_t track2Len;
	int tpx = 0;
	int tpy = 0;
	int tpRes = tpOpen();
	int ret = magnetOpen();
	kbFlush();
	tpFlush();
	TraceTxt("Init tpRes[%d] ret[%d]", tpRes, ret);

	// drawSplash();

	TraceTxt("Before createPageGeneric splash");
	int resSplash = createPageGeneric(SPLASH, -1, -1, -1, "", "", "", 0, NULL);
	TraceTxt("After createPageGeneric splash");

	// بررسی نتیجه برگشتی
	if (resSplash != -1)
	{
		// اگر نتیجه معتبر باشد، آن را بازمی‌گردانیم
		ret = magnetClose();
		kbFlush();
		tpRes = tpClose();
		TraceTxt("deInit tpRes[%d] ret[%d]", tpRes, ret);
		return resSplash;
	}
	else
	{
		// در صورت خطا یا تایم‌اوت، مقدار پیش‌فرض را بازمی‌گردانیم
		ret = magnetClose();
		kbFlush();
		tpRes = tpClose();
		TraceTxt("deInit tpRes[%d] ret[%d]", tpRes, ret);
		return SDK_ERR;
	}

	// memset(&currentTransaction, 0x00, sizeof(Transaction));

	// sysTimerSet(refreshTimer, intervalStep);
	// while (1)
	// {
	// 	TraceTxt("In get Key");
	// 	key = pubKeyGet(FALSE);
	// 	/*
	// 	tpRes = tpRead(&tpx, &tpy);
	// 	if (tpx > 270 && tpx < 320 &&
	// 		tpy > 200 && tpy < 240)
	// 	{
	// 		TraceTxt("splashMenu::sdkTPRead::KEY_VALUE_FUNCTION");
	// 		key = KEY_VALUE_FUNCTION;
	// 		// sysSleep(100);
	// 	}
	// 		*/
	// 	if (key > 0) // if ((key != 0x00) && (key != SDK_KEY_ERR_TIMEOUT))
	// 	{
	// 		// int bExit = 0;
	// 		// int bBulk = 0;

	// 		// bExit = (key == KEY_VALUE_ESC) &&  (preKey1 == KEY_VALUE_5/*#*/)
	// 		// 	&& (preKey2 == KEY_VALUE_6) &&  (preKey3 == KEY_VALUE_9/***/)
	// 		// 	&& (preKey4 == KEY_VALUE_8) && (preKey5 == KEY_VALUE_7/***/);
	// 		// bBulk = (key == KEY_VALUE_ENTER) &&  (preKey1 == KEY_VALUE_5/*#*/)
	// 		// 	&& (preKey2 == KEY_VALUE_6) &&  (preKey3 == KEY_VALUE_9/***/)
	// 		// 	&& (preKey4 == KEY_VALUE_8) && (preKey5 == KEY_VALUE_7/***/);

	// 		// TraceTxt("splashMenu::key[%02X] bExit[%d] bBulk[%d]", key, bExit, bBulk);
	// 		// if (bBulk)
	// 		// {
	// 		// 	bulkInsertTransactions();
	// 		// }
	// 		// if (bExit)
	// 		// {
	// 		// 	preKey1 = 0;
	// 		// 	preKey2 = 0;
	// 		// 	preKey3 = 0;
	// 		// 	preKey4 = 0;
	// 		// 	preKey5 = 0;

	// 		// 	if (bExit)
	// 		// 		result = ActionReset;
	// 		// 	break;
	// 		// }

	// 		// preKey5 = preKey4;
	// 		// preKey4 = preKey3;
	// 		// preKey3 = preKey2;
	// 		// preKey2 = preKey1;
	// 		// preKey1 = key;

	// 		switch (key)
	// 		{

	// 		case KEY_VALUE_FUNCTION:
	// 		{
	// 			result = ActionKeyFunction;
	// 			break;
	// 		}
	// 		case KEY_VALUE_UP:
	// 		{
	// 			result = ActionKeyF1;
	// 			break;
	// 		}
	// 		case KEY_VALUE_DOWN:
	// 		{
	// 			result = ActionKeyF2;
	// 			break;
	// 		}
	// 		case KEY_VALUE_CLEAR:
	// 		{
	// 			TraceTxt("@@@@@@@@@@@@@@ KEY_BACKSPACE @@@@@@@@@@@@@@");
	// 			result = ActionKeyClear;
	// 			break;
	// 		}
	// 		case KEY_VALUE_ESC:
	// 		{
	// 			result = ActionKeyCancle;
	// 			break;
	// 		}
	// 		case KEY_VALUE_ENTER:
	// 		{
	// 			result = ActionKeyEnter;
	// 			break;
	// 		}
	// 		case KEY_VALUE_0:
	// 		{
	// 			result = ActionKey0;
	// 			break;
	// 		}
	// 		case KEY_VALUE_1:
	// 		{
	// 			result = ActionKey1;
	// 			break;
	// 		}
	// 		case KEY_VALUE_POWER:
	// 		{
	// 			result = ActionKeyPower;
	// 			break;
	// 		}
	// 		default:
	// 		{
	// 			result = -1;
	// 		}

	// 		} // switch (key)

	// 		if (result != -1)
	// 		{
	// 			break;
	// 		}

	// 	} // if (key != 0x00)

	// 	if (magnetRead(track2Data, &track2Len) == SDK_OK)
	// 	{
	// 		TraceTxt("=======>>>> magnetRead <=> TrackII (%d) [%s]", track2Len, track2Data);
	// 		if (track2Len >= 19)
	// 		{
	// 			char pan[16 + 1] = {0};

	// 			memcpy(pan, track2Data, 16);
	// 			TraceTxt("=======>>>> getCard::PAN[%s]", pan);
	// 			if (pubCheckLuhnAlgorithm(pan) == 1)
	// 			{
	// 				pubExtractTrack((char *)track2Data, strlen((const char *)track2Data));
	// 				TraceTxt("****************************************");
	// 				TraceTxt("Track2[%s]", currentTransaction.Track2);
	// 				TraceTxt("PAN[%s]", pan);
	// 				TraceTxt("maskedPAN[%s]", currentTransaction.sqlTrx.MaskedPan);
	// 				TraceTxt("****************************************");

	// 				result = ActionCardSwipe;
	// 				break;

	// 			} // if (pubCheckLuhnAlgorithm(pan) == 1)

	// 		} // if (track2Len > 19)

	// 	} // if (mag == 0x00)

	// 	if (sysTimerCheck(refreshTimer) <= 0) // every [60] second
	// 	{
	// 		minutes += 1;
	// 		TraceTxt("============>>>>> minutes[%d]", minutes);

	// 		if ((minutes % 3) == 0)
	// 		{
	// 			checkLastTransactionStatusEmpty();
	// 		}

	// 		if (minutes >= setting.PowerOffTimeout)
	// 		{
	// 			checkLastTransactionStatusEmpty();
	// 			TraceTxt("#### =======>>>> PowerOffTimeout is [%d]", setting.PowerOffTimeout);
	// 			sysPowerOff();
	// 		}

	// 		if (minutes >= setting.PowerSavingTimeout)
	// 		{
	// 			checkLastTransactionStatusEmpty();
	// 			TraceTxt("#### =======>>>> PowerSavingTimeout is [%d]", setting.PowerSavingTimeout);
	// 			sdkMagClear();
	// 			kbFlush();
	// 			scrClearScreen();
	// 			scrBrushScreen();
	// 			TraceTxt("doSplash::sdkSysEnterIdle----------------- START");
	// 			sysSleep(100);
	// 			result = sysStandby();
	// 			TraceTxt("doSplash::sdkSysEnterIdle-----------------[%d]", result);
	// 			sysSleep(100);
	// 			drawPageId(16 /*Connecting Network*/, 202 /*Please Wait*/, FILE_BACK_EMPTY, 0);
	// 			result = -1;
	// 			break;

	// 		} // if (minutes >= setting.PowerSavingTimeout)

	// 		// Reset Timer Again
	// 		sysTimerSet(refreshTimer, intervalStep);

	// 	} // if (sysTimerCheck(refreshTimer, intervalStep))

	// 	lv_timer_handler(); // Update UI for example StatusBar
	// 	sysSleep(10);

	// } // while (1)

	// ret = magnetClose();
	// kbFlush();
	// tpRes = tpClose();
	// TraceTxt("deInit tpRes[%d] ret[%d]", tpRes, ret);

	// return result;
}


void TraceHex(const uint8_t *data, int len)
{
	char hex_str[512] = {0};
	char temp[4];

	for (int i = 0; i < len; i++)
	{
		sprintf(temp, "%02X", data[i]);
		strcat(hex_str, temp);
	}
	TraceTxt(hex_str);
}

static int hex_to_ascii(const uint8_t *hex_data, int hex_len, char *ascii_out, int max_len)
{
	int ascii_pos = 0;

	for (int i = 0; i < hex_len && ascii_pos < max_len - 1; i++)
	{
		uint8_t high_nibble = (hex_data[i] >> 4) & 0x0F;
		uint8_t low_nibble = hex_data[i] & 0x0F;

		// High nibble
		if (high_nibble == 0x0D)
		{
			ascii_out[ascii_pos++] = '=';
		}
		else if (high_nibble == 0x0F)
		{
			ascii_out[ascii_pos++] = 'F';
			break;
		}
		else if (high_nibble <= 0x09)
		{
			ascii_out[ascii_pos++] = '0' + high_nibble;
		}

		if (ascii_pos >= max_len - 1)
			break;

		// Low nibble
		if (low_nibble == 0x0D)
		{
			ascii_out[ascii_pos++] = '=';
		}
		else if (low_nibble == 0x0F)
		{
			ascii_out[ascii_pos++] = 'F';
			break;
		}
		else if (low_nibble <= 0x09)
		{
			ascii_out[ascii_pos++] = '0' + low_nibble;
		}
	}

	ascii_out[ascii_pos] = '\0';
	return ascii_pos;
}

static void extract_pan_from_track2(const char *track2, char *pan_out, char *last4_out)
{
	char *separator = strchr(track2, 'D');
	if (!separator)
	{
		separator = strchr(track2, '=');
	}

	if (separator)
	{
		int pan_len = separator - track2;
		if (pan_len > 0 && pan_len < 20)
		{
			strncpy(pan_out, track2, pan_len);
			pan_out[pan_len] = '\0';

			if (pan_len >= 4)
			{
				strcpy(last4_out, &pan_out[pan_len - 4]);
			}
		}
	}
}

// =============== APDU Functions ===============

static int send_select_ppse(ApduSend *apdu_s, ApduResp *apdu_r)
{
	TraceTxt("=== SELECT PPSE ===\r\n");

	memset(apdu_s, 0, sizeof(ApduSend));
	memset(apdu_r, 0, sizeof(ApduResp));

	uint8_t select_ppse[] = {
		0x00, 0xA4, 0x04, 0x00, 0x0E,
		0x32, 0x50, 0x41, 0x59, 0x2E, 0x53, 0x59, 0x53,
		0x2E, 0x44, 0x44, 0x46, 0x30, 0x31};

	memcpy(apdu_s->mCommand, select_ppse, 4);
	apdu_s->mLc = select_ppse[4];
	memcpy(apdu_s->mDataIn, select_ppse + 5, apdu_s->mLc);
	apdu_s->mLe = 0x00;

	TraceTxt("Request: ");
	TraceHex(select_ppse, sizeof(select_ppse));
	TraceTxt("\r\n");

	int res = sdkPiccExchangeApdu(apdu_s, apdu_r);

	TraceTxt("Response: ");
	TraceHex(apdu_r->mDataOut, apdu_r->mLenOut);
	TraceTxt("\r\nSW: %02X%02X\r\n", apdu_r->mSWA, apdu_r->mSWB);

	if (res != SDK_PICC_OK || apdu_r->mSWA != 0x90 || apdu_r->mSWB != 0x00)
	{
		TraceTxt("SELECT PPSE failed\r\n");
		return !SDK_PICC_OK;
	}

	TraceTxt("SELECT PPSE SUCCESS\r\n");
	return SDK_PICC_OK;
}

// =============== Main Functions ===============

// تابع کمکی اصلاح شده برای ساخت فیلد 55
void add_emv_tag(uint8_t *buffer, int *offset, uint8_t tag1, uint8_t tag2, const uint8_t *data, int length)
{
	if (!buffer || !offset || !data || length <= 0)
	{
		return; // بررسی اولیه
	}

	// اضافه کردن تگ
	if (tag2 == 0)
	{
		// تگ یک بایتی
		buffer[*offset] = tag1;
		(*offset)++;
	}
	else
	{
		// تگ دو بایتی
		buffer[*offset] = tag1;
		buffer[*offset + 1] = tag2;
		*offset += 2;
	}

	// اضافه کردن طول
	buffer[*offset] = (uint8_t)length;
	(*offset)++;

	// اضافه کردن داده
	memcpy(&buffer[*offset], data, length);
	*offset += length;
}

int getNFCBalanceInquiry(int headerId)
{
	int result = SDK_PICC_ERR_BASE;
	int res;
	unsigned int rcvTimer = 5;
	uint8_t arqcData[10] = {0};
	uint8_t unpredictableNumber[4] = {0xF0, 0x54, 0xBB, 0x66};

	// تعریف AID برای تراکنش استعلام موجودی کهربا
	const uint8_t KAHROBA_DEBIT_AID[7] = {0xA0, 0x00, 0x00, 0x08, 0x03, 0x00, 0x01};

	// متغیرهای ذخیره‌سازی تگ‌های EMV
	uint8_t stored_aip[2] = {0x08, 0x00}; // 82 - Application Interchange Profile
	uint8_t stored_track2[19] = {0};	  // 57 - Track 2 Equivalent Data
	int stored_track2_len = 0;
	uint8_t stored_pan[10] = {0}; // 5A - Primary Account Number
	int stored_pan_len = 0;
	uint8_t stored_iad[32] = {0}; // 9F10 - Issuer Application Data
	int stored_iad_len = 0;
	uint8_t stored_arqc[8] = {0};		  // 9F26 - Application Cryptogram
	uint8_t stored_cid = 0x80;			  // 9F27 - Cryptogram Information Data
	uint8_t stored_atc[2] = {0x00, 0xA1}; // 9F36 - Application Transaction Counter
	uint8_t stored_app_label[16] = {0};	  // 50 - Application Label
	int stored_app_label_len = 0;
	int dt[6];

	u8 pin[8] = {0}; // تعریف متغیر pin
	int pin_result = 0;

	unsigned char pinBlock[8] = {0};
	unsigned char bcdPan[8] = {0};
	char pan[20] = {0};
	char pan12[13] = {0};

	createPageGeneric(BACKNFC, headerId, -1, -1, "", "", "", NULL, NULL);

	// مقداردهی اولیه تراکنش برای استعلام موجودی
	strcpy(currentTransaction.kahroba.amount, "000000000000"); // مبلغ صفر

	res = sdkPiccOpen();
	if (res != SDK_PICC_OK)
		return res;

	res = sdkPiccPowerOn(PICC_TYPE_A | PICC_TYPE_B);
	if (res != SDK_PICC_OK)
	{
		sdkPiccClose();
		return res;
	}

	sysTimerSet(rcvTimer, 100000);
	while (1)
	{
		int key = kbGetKey();
		if (key == KEY_VALUE_ESC)
			break;

		res = sdkPiccDetect();
		if (PICC_NO_CARD < res && res < PICC_CARD_TYPE_MORE)
		{
			res = SDK_PICC_OK;
			ddi_rf_activate();
			sysBeep();
			TraceTxt("sdkPiccDetect Success: %d\r\n", res);

			ApduSend apdu_s;
			ApduResp apdu_r;

			// APDU 1: SELECT PPSE
			if (send_select_ppse(&apdu_s, &apdu_r) != SDK_PICC_OK)
			{
				result = !SDK_PICC_OK;
				break;
			}

			// APDU 2: SELECT AID
			TraceTxt("APDU 2: SELECT AID\r\n");
			memset(&apdu_s, 0, sizeof(apdu_s));
			memset(&apdu_r, 0, sizeof(apdu_r));

			apdu_s.mCommand[0] = 0x00;
			apdu_s.mCommand[1] = 0xA4;
			apdu_s.mCommand[2] = 0x04;
			apdu_s.mCommand[3] = 0x00;
			apdu_s.mLc = sizeof(KAHROBA_DEBIT_AID);
			memcpy(apdu_s.mDataIn, KAHROBA_DEBIT_AID, apdu_s.mLc);
			apdu_s.mLe = 0x00;

			TraceTxt("Request: ");
			TraceHex(KAHROBA_DEBIT_AID, sizeof(KAHROBA_DEBIT_AID));
			TraceTxt("\r\n");

			res = sdkPiccExchangeApdu(&apdu_s, &apdu_r);

			if (res != SDK_PICC_OK || apdu_r.mSWA != 0x90 || apdu_r.mSWB != 0x00)
			{
				TraceTxt("SELECT AID failed. Aborting.\r\n");
				result = !SDK_PICC_OK;
				break;
			}

			TraceTxt("Response: ");
			TraceHex(apdu_r.mDataOut, apdu_r.mLenOut);
			TraceTxt("\r\nSW: %02X%02X\r\n", apdu_r.mSWA, apdu_r.mSWB);
			TraceTxt("APDU 2 SUCCESS\r\n");

			// استخراج Application Label (تگ 50) از SELECT AID
			for (int i = 0; i < apdu_r.mLenOut - 1; i++)
			{
				if (apdu_r.mDataOut[i] == 0x50)
				{
					stored_app_label_len = apdu_r.mDataOut[i + 1];
					if (stored_app_label_len <= sizeof(stored_app_label) &&
						i + 2 + stored_app_label_len <= apdu_r.mLenOut)
					{
						memcpy(stored_app_label, &apdu_r.mDataOut[i + 2], stored_app_label_len);
						TraceTxt("Stored Application Label (%d bytes): ", stored_app_label_len);
						TraceHex(stored_app_label, stored_app_label_len);
						TraceTxt("\r\n");
					}
					break;
				}
			}

			memset(dt, 0x00, sizeof(dt));
			dtGetSystemDateTime(dt);

			// تبدیل از decimal به BCD برای تاریخ (YYMMDD)
			uint8_t current_date[3];
			current_date[0] = ((dt[0] / 10) << 4) | (dt[0] % 10); // سال (YY)
			current_date[1] = ((dt[1] / 10) << 4) | (dt[1] % 10); // ماه (MM)
			current_date[2] = ((dt[2] / 10) << 4) | (dt[2] % 10); // روز (DD)

			// تبدیل از decimal به BCD برای زمان (HHMMSS)
			uint8_t current_time[3];
			current_time[0] = ((dt[3] / 10) << 4) | (dt[3] % 10); // ساعت (HH)
			current_time[1] = ((dt[4] / 10) << 4) | (dt[4] % 10); // دقیقه (MM)
			current_time[2] = ((dt[5] / 10) << 4) | (dt[5] % 10); // ثانیه (SS)

			// APDU 3: GPO (Get Processing Options)
			TraceTxt("APDU 3: GPO for Balance Inquiry\r\n");
			memset(&apdu_s, 0, sizeof(apdu_s));
			memset(&apdu_r, 0, sizeof(apdu_r));

			// تنظیم TTPI برای استعلام موجودی - مثل getNFC اما با مبلغ صفر
			uint8_t ttpi_data[19] = {
				0x83, 0x11,							// تگ و طول
				0x34,								// بایت 1: پشتیبانی از ارتباط غیرتماسی و برخط
				0x00,								// بایت 2: رزرو
				0x40,								// بایت 3: پشتیبانی از احراز هویت توسط ابزار مشتری
				0x02,								// بایت 4: قطع تراکنش اگر CCID نشان‌دهنده رد باشد
				0x88,								// بایت 5: پشتیبانی از CDA و قابل اعتماد بودن TIP
				0x00, 0x00, 0x00, 0x00, 0x00, 0x00, // مبلغ صفر برای استعلام موجودی (6 بایت)
				0x09, 0x78,							// کد ارز - تومان (تصحیح شده از 0364 به 0978)
				0x03, 0x64,							// کد کشور - ایران
				0x21,								// نوع پایانه - Only online & Attended (تصحیح شده از 22 به 21)
				0x31								// نوع تراکنش - استعلام موجودی (31 به جای 00)
			};

			apdu_s.mCommand[0] = 0x80; // CLA
			apdu_s.mCommand[1] = 0xA8; // INS - GET PROCESSING OPTIONS
			apdu_s.mCommand[2] = 0x00; // P1
			apdu_s.mCommand[3] = 0x00; // P2
			apdu_s.mLc = sizeof(ttpi_data);
			memcpy(apdu_s.mDataIn, ttpi_data, apdu_s.mLc);
			apdu_s.mLe = 0x00;

			TraceTxt("Request: ");
			TraceHex(ttpi_data, sizeof(ttpi_data));
			TraceTxt("\r\n");

			res = sdkPiccExchangeApdu(&apdu_s, &apdu_r);

			if (res != SDK_PICC_OK || apdu_r.mSWA != 0x90 || apdu_r.mSWB != 0x00)
			{
				TraceTxt("GPO failed. Aborting.\r\n");
				result = !SDK_PICC_OK;
				break;
			}

			TraceTxt("Response: ");
			TraceHex(apdu_r.mDataOut, apdu_r.mLenOut);
			TraceTxt("\r\nSW: %02X%02X\r\n", apdu_r.mSWA, apdu_r.mSWB);
			TraceTxt("GPO SUCCESS\r\n");

			// استخراج AIP (تگ 82) از پاسخ GPO
			for (int i = 0; i < apdu_r.mLenOut - 2; i++)
			{
				if (apdu_r.mDataOut[i] == 0x82)
				{
					int aip_len = apdu_r.mDataOut[i + 1];
					if (aip_len == 2 && i + 2 + aip_len <= apdu_r.mLenOut)
					{
						memcpy(stored_aip, &apdu_r.mDataOut[i + 2], 2);
						TraceTxt("Stored AIP: ");
						TraceHex(stored_aip, 2);
						TraceTxt("\r\n");
					}
					break;
				}
			}

			// استخراج AFL از پاسخ GPO
			uint8_t *resp_data = apdu_r.mDataOut;
			int resp_len = apdu_r.mLenOut;
			uint8_t *afl_ptr = NULL;
			int afl_len = 0;

			// جستجوی AFL در پاسخ
			for (int j = 0; j < resp_len; j++)
			{
				if (resp_data[j] == 0x94)
				{
					afl_len = resp_data[j + 1];
					afl_ptr = &resp_data[j + 2];
					TraceTxt("Found AFL: len=%d\r\n", afl_len);
					TraceHex(afl_ptr, afl_len);
					TraceTxt("\r\n");
					break;
				}
			}

			if (afl_ptr == NULL || afl_len == 0)
			{
				TraceTxt("AFL not found in GPO response. Aborting.\r\n");
				result = !SDK_PICC_OK;
				break;
			}

			// CDOL1 tags storage
			uint8_t cdol1_tags[30][2];
			uint8_t cdol1_lengths[30];
			int num_cdol1_tags = 0;
			int cdol1_found = 0;

			// READ RECORD - خواندن رکوردهای مشخص شده در AFL
			int afl_offset = 0;
			while (afl_offset < afl_len)
			{
				uint8_t sfi = (afl_ptr[afl_offset] >> 3) & 0x1F; // SFI در 5 بیت بالا
				uint8_t first_record = afl_ptr[afl_offset + 1];
				uint8_t last_record = afl_ptr[afl_offset + 2];

				TraceTxt("Processing SFI: %d, Records: %d-%d\r\n", sfi, first_record, last_record);

				for (int record = first_record; record <= last_record; record++)
				{
					memset(&apdu_s, 0, sizeof(apdu_s));
					memset(&apdu_r, 0, sizeof(apdu_r));

					// READ RECORD
					apdu_s.mCommand[0] = 0x00;
					apdu_s.mCommand[1] = 0xB2;
					apdu_s.mCommand[2] = record;
					apdu_s.mCommand[3] = (sfi << 3) | 0x04;
					apdu_s.mLc = 0;
					apdu_s.mLe = 0x00;

					TraceTxt("READ RECORD %d: ", record);
					TraceHex(apdu_s.mCommand, 4);
					TraceTxt("\r\n");

					res = sdkPiccExchangeApdu(&apdu_s, &apdu_r);

					if (res == SDK_PICC_OK && apdu_r.mSWA == 0x90 && apdu_r.mSWB == 0x00)
					{
						TraceTxt("Response: ");
						TraceHex(apdu_r.mDataOut, apdu_r.mLenOut);
						TraceTxt("\r\nSW: %02X%02X\r\n", apdu_r.mSWA, apdu_r.mSWB);

						// استخراج Track2 (تگ 57)
						for (int k = 0; k < apdu_r.mLenOut - 1; k++)
						{
							if (apdu_r.mDataOut[k] == 0x57)
							{
								stored_track2_len = apdu_r.mDataOut[k + 1];
								if (stored_track2_len <= sizeof(stored_track2) &&
									k + 2 + stored_track2_len <= apdu_r.mLenOut)
								{
									memcpy(stored_track2, &apdu_r.mDataOut[k + 2], stored_track2_len);
									TraceTxt("Stored Track2 (%d bytes): ", stored_track2_len);
									TraceHex(stored_track2, stored_track2_len);
									TraceTxt("\r\n");
								}
								break;
							}
						}

						// استخراج PAN (تگ 5A)
						for (int k = 0; k < apdu_r.mLenOut - 1; k++)
						{
							if (apdu_r.mDataOut[k] == 0x5A)
							{
								stored_pan_len = apdu_r.mDataOut[k + 1];
								if (stored_pan_len <= sizeof(stored_pan) &&
									k + 2 + stored_pan_len <= apdu_r.mLenOut)
								{
									memcpy(stored_pan, &apdu_r.mDataOut[k + 2], stored_pan_len);
									TraceTxt("Stored PAN (%d bytes): ", stored_pan_len);
									TraceHex(stored_pan, stored_pan_len);
									TraceTxt("\r\n");
								}
								break;
							}
						}

						// استخراج CDOL1 (تگ 8C) - این مهم است!
						for (int k = 0; k < apdu_r.mLenOut - 2; k++)
						{
							if (apdu_r.mDataOut[k] == 0x8C)
							{
								int cdol1_len = apdu_r.mDataOut[k + 1];
								uint8_t *cdol1_ptr = &apdu_r.mDataOut[k + 2];

								if (k + 2 + cdol1_len <= apdu_r.mLenOut)
								{
									TraceTxt("CDOL1 found: len=%d\r\n", cdol1_len);
									TraceHex(cdol1_ptr, cdol1_len);
									TraceTxt("\r\n");

									int data_offset = 0;
									while (data_offset < cdol1_len && num_cdol1_tags < 30)
									{
										if (data_offset + 1 >= cdol1_len)
											break;

										if (cdol1_ptr[data_offset] == 0x9F || cdol1_ptr[data_offset] == 0x5F)
										{
											// تگ دو بایتی
											if (data_offset + 2 >= cdol1_len)
												break;

											cdol1_tags[num_cdol1_tags][0] = cdol1_ptr[data_offset];
											cdol1_tags[num_cdol1_tags][1] = cdol1_ptr[data_offset + 1];
											cdol1_lengths[num_cdol1_tags] = cdol1_ptr[data_offset + 2];
											data_offset += 3;
										}
										else
										{
											// تگ یک بایتی
											cdol1_tags[num_cdol1_tags][0] = cdol1_ptr[data_offset];
											cdol1_tags[num_cdol1_tags][1] = 0;
											cdol1_lengths[num_cdol1_tags] = cdol1_ptr[data_offset + 1];
											data_offset += 2;
										}

										TraceTxt("CDOL1 Tag: %02X%02X, Length: %d\r\n",
												 cdol1_tags[num_cdol1_tags][0],
												 cdol1_tags[num_cdol1_tags][1],
												 cdol1_lengths[num_cdol1_tags]);

										num_cdol1_tags++;
									}

									cdol1_found = 1;
								}
								break;
							}
						}
					}
				}

				afl_offset += 4; // هر بلوک AFL 4 بایت است
			}

			// اگر CDOL1 پیدا نشد، خارج شو
			if (!cdol1_found || num_cdol1_tags == 0)
			{
				TraceTxt("CDOL1 not found in records. Aborting.\r\n");
				result = !SDK_PICC_OK;
				break;
			}

			// تبدیل Track2 به ASCII
			char track2_ascii[40] = {0};
			char pan_ascii[20] = {0};
			char last4_digits[5] = {0};

			if (stored_track2_len > 0)
			{
				// تبدیل Track2 از hex به ASCII
				hex_to_ascii(stored_track2, stored_track2_len, track2_ascii, sizeof(track2_ascii));
				TraceTxt("Track2 ASCII: %s\r\n", track2_ascii);

				// استخراج PAN از Track2
				extract_pan_from_track2(track2_ascii, pan_ascii, last4_digits);
				TraceTxt("PAN from Track2: %s\r\n", pan_ascii);
				TraceTxt("Last 4 digits: %s\r\n", last4_digits);

				// ذخیره در currentTransaction
				strcpy(currentTransaction.kahroba.track2, track2_ascii);
				strcpy(currentTransaction.kahroba.pan, pan_ascii);
				strcpy(currentTransaction.kahroba.last4DigitsPAN, last4_digits);
			}

			// GENERATE AC برای استعلام موجودی - دقیقاً مثل getNFC اما با مقادیر متفاوت
			TraceTxt("APDU GENERATE AC for Balance Inquiry\r\n");

			memset(&apdu_s, 0, sizeof(apdu_s));
			memset(&apdu_r, 0, sizeof(apdu_r));

			// مبلغ صفر برای استعلام موجودی
			uint8_t amount_bcd[6] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

			// TVR با مقادیر صحیح - همان مقادیر getNFC
			uint8_t tvr[5] = {0x80, 0x00, 0x00, 0x00, 0x00};

			// CVM Result - همان مقادیر getNFC
			uint8_t cvm_result[3] = {0x24, 0x00, 0x02};

			// آماده‌سازی داده‌های CDOL1 بر اساس تگ‌های خوانده شده
			uint8_t cdol1_data[256];
			memset(cdol1_data, 0, sizeof(cdol1_data));

			int offset = 0;
			// پر کردن داده‌ها بر اساس ترتیب تگ‌ها در CDOL1
			for (int i = 0; i < num_cdol1_tags && offset < sizeof(cdol1_data); i++)
			{
				int remain_space = sizeof(cdol1_data) - offset;
				int data_len = cdol1_lengths[i] < remain_space ? cdol1_lengths[i] : remain_space;

				if (data_len <= 0)
					break;

				// 9F02: مبلغ تراکنش (6 بایت) - صفر برای استعلام موجودی
				if (cdol1_tags[i][0] == 0x9F && cdol1_tags[i][1] == 0x02 && data_len >= 6)
				{
					memcpy(&cdol1_data[offset], amount_bcd, 6);
					TraceTxt("Added Amount (Balance): ");
					TraceHex(amount_bcd, 6);
					TraceTxt("\r\n");
				}
				// 9F03: مبلغ دیگر (6 بایت) - صفر
				else if (cdol1_tags[i][0] == 0x9F && cdol1_tags[i][1] == 0x03)
				{
					// صفر کردن - قبلاً انجام شده با memset
					TraceTxt("Added Other Amount: 000000000000\r\n");
				}
				// 9F1A: کد کشور (2 بایت) - ایران (0364)
				else if (cdol1_tags[i][0] == 0x9F && cdol1_tags[i][1] == 0x1A && data_len >= 2)
				{
					cdol1_data[offset + 0] = 0x03;
					cdol1_data[offset + 1] = 0x64;
					TraceTxt("Added Country Code: 0364\r\n");
				}
				// 95: نتایج بررسی پایانه (5 بایت) - TVR
				else if (cdol1_tags[i][0] == 0x95 && cdol1_tags[i][1] == 0x00 && data_len >= 5)
				{
					memcpy(&cdol1_data[offset], tvr, 5);
					TraceTxt("Added TVR: ");
					TraceHex(tvr, 5);
					TraceTxt("\r\n");
				}
				// 5F2A: کد ارز (2 بایت) - تومان (0978) - تصحیح شده
				else if (cdol1_tags[i][0] == 0x5F && cdol1_tags[i][1] == 0x2A && data_len >= 2)
				{
					cdol1_data[offset + 0] = 0x09;
					cdol1_data[offset + 1] = 0x78;
					TraceTxt("Added Currency Code: 0978\r\n");
				}
				// 9A: تاریخ تراکنش (3 بایت) - YYMMDD
				else if (cdol1_tags[i][0] == 0x9A && cdol1_tags[i][1] == 0x00 && data_len >= 3)
				{
					memcpy(&cdol1_data[offset], current_date, 3);
					TraceTxt("Added Date: ");
					TraceHex(current_date, 3);
					TraceTxt("\r\n");
				}
				// 9C: نوع تراکنش (1 بایت) - 31 برای استعلام موجودی
				else if (cdol1_tags[i][0] == 0x9C && cdol1_tags[i][1] == 0x00 && data_len >= 1)
				{
					cdol1_data[offset] = 0x31; // استعلام موجودی (31 به جای 00)
					TraceTxt("Added Transaction Type: 31 (Balance Inquiry)\r\n");
				}
				// 9F37: عدد تصادفی (4 بایت)
				else if (cdol1_tags[i][0] == 0x9F && cdol1_tags[i][1] == 0x37 && data_len >= 4)
				{
					memcpy(&cdol1_data[offset], unpredictableNumber, 4);
					TraceTxt("Added Unpredictable Number: ");
					TraceHex(unpredictableNumber, 4);
					TraceTxt("\r\n");
				}
				// 9F35: نوع پایانه (1 بایت) - تصحیح شده
				else if (cdol1_tags[i][0] == 0x9F && cdol1_tags[i][1] == 0x35 && data_len >= 1)
				{
					cdol1_data[offset] = 0x21; // Only online & Attended - تصحیح شده از 22 به 21
					TraceTxt("Added Terminal Type: 21\r\n");
				}
				// 9F34: نتیجه CVM (3 بایت) - تصحیح شده
				else if (cdol1_tags[i][0] == 0x9F && cdol1_tags[i][1] == 0x34 && data_len >= 3)
				{
					memcpy(&cdol1_data[offset], cvm_result, 3);
					TraceTxt("Added CVM Result: ");
					TraceHex(cvm_result, 3);
					TraceTxt("\r\n");
				}
				// 9F21: زمان تراکنش (3 بایت) - HHMMSS
				else if (cdol1_tags[i][0] == 0x9F && cdol1_tags[i][1] == 0x21 && data_len >= 3)
				{
					memcpy(&cdol1_data[offset], current_time, 3);
					TraceTxt("Added Time: ");
					TraceHex(current_time, 3);
					TraceTxt("\r\n");
				}
				// 9F4E: نام پذیرنده (مقدار پیش‌فرض: فضای خالی)
				else if (cdol1_tags[i][0] == 0x9F && cdol1_tags[i][1] == 0x4E)
				{
					// استفاده از config.MerchantName به جای فضای خالی
					if (strlen(config.MerchantName) > 0)
					{
						// اگر نام پذیرنده تنظیم شده، از آن استفاده کن
						int name_len = strlen(config.MerchantName);
						if (name_len > data_len)
						{
							name_len = data_len; // محدود کردن به طول مجاز
						}
						memcpy(&cdol1_data[offset], config.MerchantName, name_len);
						// اگر طول نام کمتر از data_len است، باقی را با فضای خالی پر کن
						if (name_len < data_len)
						{
							memset(&cdol1_data[offset + name_len], 0x20, data_len - name_len);
						}
						TraceTxt("Added Merchant Name: %s\r\n", config.MerchantName);
					}
					else
					{
						// اگر نام پذیرنده تنظیم نشده، از فضای خالی استفاده کن
						memset(&cdol1_data[offset], 0x20, data_len);
						TraceTxt("Added Merchant Name: spaces (config empty)\r\n");
					}
				}
				else
				{
					TraceTxt("Unknown CDOL1 tag: %02X%02X\r\n", cdol1_tags[i][0], cdol1_tags[i][1]);
				}

				offset += data_len;
			}

			TraceTxt("Final CDOL1 data for Balance Inquiry (%d bytes): ", offset);
			TraceHex(cdol1_data, offset);
			TraceTxt("\r\n");

			apdu_s.mCommand[0] = 0x80; // CLA
			apdu_s.mCommand[1] = 0xAE; // INS - GENERATE AC
			apdu_s.mCommand[2] = 0x80; // P1 - ARQC
			apdu_s.mCommand[3] = 0x00; // P2
			apdu_s.mLc = offset;
			memcpy(apdu_s.mDataIn, cdol1_data, offset);
			apdu_s.mLe = 0x00;

			res = sdkPiccExchangeApdu(&apdu_s, &apdu_r);

			if (res == SDK_PICC_OK)
			{
				TraceTxt("GENERATE AC Response: ");
				TraceHex(apdu_r.mDataOut, apdu_r.mLenOut);
				TraceTxt("\r\nSW: %02X%02X\r\n", apdu_r.mSWA, apdu_r.mSWB);

				if (apdu_r.mSWA == 0x90 && apdu_r.mSWB == 0x00)
				{
					// استخراج ARQC (تگ 9F26)
					for (int i = 0; i < apdu_r.mLenOut - 2; i++)
					{
						if (apdu_r.mDataOut[i] == 0x9F && apdu_r.mDataOut[i + 1] == 0x26)
						{
							int arqc_len = apdu_r.mDataOut[i + 2];
							if (arqc_len == 8 && i + 3 + arqc_len <= apdu_r.mLenOut)
							{
								memcpy(stored_arqc, &apdu_r.mDataOut[i + 3], 8);
								TraceTxt("Stored ARQC: ");
								TraceHex(stored_arqc, 8);
								TraceTxt("\r\n");
							}
							break;
						}
					}

					// استخراج CID (تگ 9F27)
					for (int i = 0; i < apdu_r.mLenOut - 2; i++)
					{
						if (apdu_r.mDataOut[i] == 0x9F && apdu_r.mDataOut[i + 1] == 0x27)
						{
							if (i + 3 <= apdu_r.mLenOut)
							{
								stored_cid = apdu_r.mDataOut[i + 3];
								TraceTxt("Stored CID: %02X\r\n", stored_cid);
							}
							break;
						}
					}

					// استخراج ATC (تگ 9F36)
					for (int i = 0; i < apdu_r.mLenOut - 3; i++)
					{
						if (apdu_r.mDataOut[i] == 0x9F && apdu_r.mDataOut[i + 1] == 0x36)
						{
							int atc_len = apdu_r.mDataOut[i + 2];
							if (atc_len == 2 && i + 3 + atc_len <= apdu_r.mLenOut)
							{
								memcpy(stored_atc, &apdu_r.mDataOut[i + 3], 2);
								TraceTxt("Stored ATC: ");
								TraceHex(stored_atc, 2);
								TraceTxt("\r\n");
							}
							break;
						}
					}

					// استخراج IAD (تگ 9F10)
					for (int i = 0; i < apdu_r.mLenOut - 2; i++)
					{
						if (apdu_r.mDataOut[i] == 0x9F && apdu_r.mDataOut[i + 1] == 0x10)
						{
							stored_iad_len = apdu_r.mDataOut[i + 2];
							if (stored_iad_len <= sizeof(stored_iad) &&
								i + 3 + stored_iad_len <= apdu_r.mLenOut)
							{
								memcpy(stored_iad, &apdu_r.mDataOut[i + 3], stored_iad_len);
								TraceTxt("Stored IAD (%d bytes): ", stored_iad_len);
								TraceHex(stored_iad, stored_iad_len);
								TraceTxt("\r\n");
							}
							break;
						}
					}

					// بررسی صحت ARQC
					int arqc_valid = 0;
					for (int j = 0; j < 8; j++)
					{
						if (stored_arqc[j] != 0x00)
						{
							arqc_valid = 1;
							break;
						}
					}

					if (arqc_valid)
					{
						TraceTxt("✅ BALANCE INQUIRY TRANSACTION SUCCESSFUL - Valid ARQC received!\r\n");

						// **کلیدی: تعیین formFactorIndicator برای POS Entry Mode**
						if (stored_track2_len > 0)
						{
							strcpy(currentTransaction.kahroba.formFactorIndicator, "1"); // NFC
						}
						else
						{
							strcpy(currentTransaction.kahroba.formFactorIndicator, "0"); // Manual
						}

						char message[128] = {0};
						char temp[128] = {0};
						getUiMessage(44, message); // Wage
						strcat(message, " 1,800 ");
						getUiMessage(5, temp); // Rial
						strcat(message, temp);
						createPageGeneric(BACKINPUT, 504, -1, -1, "", message, "", INPUT_TIMEOUT, NULL);

						memset(bcdPan, 0x00, sizeof(bcdPan));
						memset(pin, 0x00, sizeof(pin));

						pubAscToBcd(bcdPan + 2, (char *)(currentTransaction.kahroba.pan + strlen(currentTransaction.kahroba.pan) - 13), 12);
						result = getPinBlock(bcdPan, sizeof(bcdPan), 30, pin);
						if (result == SDK_PED_OK)
						{
							memset(currentTransaction.kahroba.pinBlock, 0x00, sizeof(currentTransaction.kahroba.pinBlock));
							memcpy(currentTransaction.kahroba.pinBlock, pin, 8);
							currentTransaction.kahroba.hasPinBlock = 1;
							currentTransaction.kahroba.pinVerified = 1;
						}

						// **ساخت EMV Field 55 برای استعلام موجودی - مثل getNFC با تفاوت‌های مشخص شده**
						uint8_t emv_data[512];
						int emv_offset = 0;
						memset(emv_data, 0, sizeof(emv_data));

						TraceTxt("=== Building EMV Field 55 for Balance Inquiry ===\r\n");

						// 1. TXN_CURRENCY_CODE [5F2A] = 0978 (تومان)
						uint8_t currency_code[] = {0x09, 0x78};
						add_emv_tag(emv_data, &emv_offset, 0x5F, 0x2A, currency_code, 2);

						// 2. APP_INT_PROFILE [82]
						add_emv_tag(emv_data, &emv_offset, 0x82, 0x00, stored_aip, 2);

						// 3. TVR [95] - همان مقادیر getNFC
						uint8_t tvr_final[] = {0x80, 0x00, 0x00, 0x00, 0x00};
						add_emv_tag(emv_data, &emv_offset, 0x95, 0x00, tvr_final, 5);

						// 4. TXN_DATE [9A]
						add_emv_tag(emv_data, &emv_offset, 0x9A, 0x00, current_date, 3);

						// 5. TXN_TYPE [9C] = 31 (استعلام موجودی) - تفاوت کلیدی
						uint8_t txn_type = 0x31;
						add_emv_tag(emv_data, &emv_offset, 0x9C, 0x00, &txn_type, 1);

						// 6. AMOUNT [9F02] - صفر برای استعلام موجودی - تفاوت کلیدی
						add_emv_tag(emv_data, &emv_offset, 0x9F, 0x02, amount_bcd, 6);

						// 7. OTHER_AMOUNT [9F03] = 000000000000 - همیشه صفر
						uint8_t other_amount[] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
						add_emv_tag(emv_data, &emv_offset, 0x9F, 0x03, other_amount, 6);

						// 8. IAD [9F10]
						if (stored_iad_len > 0)
						{
							add_emv_tag(emv_data, &emv_offset, 0x9F, 0x10, stored_iad, stored_iad_len);
						}

						// 9. TERMINAL_COUNTRY_CODE [9F1A] = 0364
						uint8_t country_code[] = {0x03, 0x64};
						add_emv_tag(emv_data, &emv_offset, 0x9F, 0x1A, country_code, 2);

						// 10. APP_CRYPTOGRAM [9F26] - ARQC
						add_emv_tag(emv_data, &emv_offset, 0x9F, 0x26, stored_arqc, 8);

						// 11. CRYPTOGRAM_INFO_DATA [9F27]
						add_emv_tag(emv_data, &emv_offset, 0x9F, 0x27, &stored_cid, 1);

						// 12. ATC [9F36]
						add_emv_tag(emv_data, &emv_offset, 0x9F, 0x36, stored_atc, 2);

						// 13. RANDOM_NUMBER [9F37]
						add_emv_tag(emv_data, &emv_offset, 0x9F, 0x37, unpredictableNumber, 4);

						// 14. Issuer_Proprietary_Information [DF70] = 00
						uint8_t df70_data = 0x00;
						add_emv_tag(emv_data, &emv_offset, 0xDF, 0x70, &df70_data, 1);

						// 15. AID [84]
						add_emv_tag(emv_data, &emv_offset, 0x84, 0x00, KAHROBA_DEBIT_AID, sizeof(KAHROBA_DEBIT_AID));

						// 16. CVM_RESULT [9F34] = 240002 - همان مقادیر getNFC
						uint8_t cvm_result_final[] = {0x24, 0x00, 0x02};
						add_emv_tag(emv_data, &emv_offset, 0x9F, 0x34, cvm_result_final, 3);

						// 17. TXN_POS [9F6E] = 10300000
						uint8_t pos_entry[] = {0x10, 0x30, 0x00, 0x00};
						add_emv_tag(emv_data, &emv_offset, 0x9F, 0x6E, pos_entry, 4);

						// 18. TRACK2_EQ [57]
						if (stored_track2_len > 0)
						{
							add_emv_tag(emv_data, &emv_offset, 0x57, 0x00, stored_track2, stored_track2_len);
						}

						// 19. PAN [5A]
						if (stored_pan_len > 0)
						{
							add_emv_tag(emv_data, &emv_offset, 0x5A, 0x00, stored_pan, stored_pan_len);
						}

						// کپی EMV data به ساختار تراکنش
						memcpy(currentTransaction.kahroba.emvData, emv_data, emv_offset);
						currentTransaction.kahroba.emvDataLength = emv_offset;

						// پر کردن رشته‌های کمکی
						sprintf(currentTransaction.kahroba.arqc, "%02X%02X%02X%02X%02X%02X%02X%02X",
								stored_arqc[0], stored_arqc[1], stored_arqc[2], stored_arqc[3],
								stored_arqc[4], stored_arqc[5], stored_arqc[6], stored_arqc[7]);

						sprintf(currentTransaction.kahroba.aid, "%02X%02X%02X%02X%02X%02X%02X",
								KAHROBA_DEBIT_AID[0], KAHROBA_DEBIT_AID[1], KAHROBA_DEBIT_AID[2],
								KAHROBA_DEBIT_AID[3], KAHROBA_DEBIT_AID[4], KAHROBA_DEBIT_AID[5],
								KAHROBA_DEBIT_AID[6]);

						sprintf(currentTransaction.kahroba.unpredictableNumber, "%02X%02X%02X%02X",
								unpredictableNumber[0], unpredictableNumber[1],
								unpredictableNumber[2], unpredictableNumber[3]);

						sprintf(currentTransaction.kahroba.cid, "%02X", stored_cid);
						sprintf(currentTransaction.kahroba.atc, "%02X%02X", stored_atc[0], stored_atc[1]);
						sprintf(currentTransaction.kahroba.aip, "%02X%02X", stored_aip[0], stored_aip[1]);

						// **تنظیم اطلاعات تراکنش استعلام موجودی - تفاوت‌های کلیدی**
						strcpy(currentTransaction.kahroba.transactionType, "31");  // Balance inquiry
						strcpy(currentTransaction.kahroba.amount, "000000000000"); // مبلغ صفر
						if (currentTransaction.kahroba.pinVerified)
						{
							strcpy(currentTransaction.kahroba.cvmMethod, "02");
						}
						else
						{
							strcpy(currentTransaction.kahroba.cvmMethod, "00");
						}

						TraceTxt("✅ NFC Balance Inquiry completed successfully!\r\n");
						TraceTxt("✅ EMV Field 55 length: %d bytes\r\n", emv_offset);
						TraceTxt("✅ Transaction Type: %s (Balance Inquiry)\r\n", currentTransaction.kahroba.transactionType);
						TraceTxt("✅ Amount: %s (Zero for Balance Inquiry)\r\n", currentTransaction.kahroba.amount);

						result = SDK_PICC_OK;
					}
					else
					{
						TraceTxt("❌ BALANCE INQUIRY TRANSACTION DECLINED - ARQC is zero\r\n");
						result = !SDK_PICC_OK;
					}
				}
				else
				{
					TraceTxt("❌ GENERATE AC failed for Balance Inquiry\r\n");
					result = !SDK_PICC_OK;
				}
			}
			else
			{
				TraceTxt("❌ GENERATE AC exchange failed for Balance Inquiry\r\n");
				result = !SDK_PICC_OK;
			}

			break;
		}
	}

	sdkPiccClose();
	return result;
}

int getNFC(int headerId, char *price)
{
	int result = SDK_PICC_ERR_BASE;
	int res;
	unsigned int rcvTimer = 5;
	uint8_t arqcData[10] = {0};
	uint8_t unpredictableNumber[4] = {0xF0, 0x54, 0xBB, 0x66};

	// تعریف AID برای تراکنش نقدی کهربا
	const uint8_t KAHROBA_DEBIT_AID[7] = {0xA0, 0x00, 0x00, 0x08, 0x03, 0x00, 0x01};

	// متغیرهای ذخیره‌سازی تگ‌های EMV
	uint8_t stored_aip[2] = {0x08, 0x00}; // 82 - Application Interchange Profile
	uint8_t stored_track2[19] = {0};	  // 57 - Track 2 Equivalent Data
	int stored_track2_len = 0;
	uint8_t stored_pan[10] = {0}; // 5A - Primary Account Number
	int stored_pan_len = 0;
	uint8_t stored_iad[32] = {0}; // 9F10 - Issuer Application Data
	int stored_iad_len = 0;
	uint8_t stored_arqc[8] = {0};		  // 9F26 - Application Cryptogram
	uint8_t stored_cid = 0x80;			  // 9F27 - Cryptogram Information Data
	uint8_t stored_atc[2] = {0x00, 0xA1}; // 9F36 - Application Transaction Counter
	uint8_t stored_app_label[16] = {0};	  // 50 - Application Label
	int stored_app_label_len = 0;
	int dt[6];

	createPageGeneric(BACKNFC, headerId, -1, -1, "", "", "", NULL, NULL);

	pubPadLeft(price, strlen(price), 12, currentTransaction.kahroba.amount, '0');

	res = sdkPiccOpen();
	if (res != SDK_PICC_OK)
		return res;

	res = sdkPiccPowerOn(PICC_TYPE_A | PICC_TYPE_B);
	if (res != SDK_PICC_OK)
	{
		sdkPiccClose();
		return res;
	}

	sysTimerSet(rcvTimer, 100000);
	while (1)
	{
		int key = kbGetKey();
		if (key == KEY_VALUE_ESC)
			break;

		res = sdkPiccDetect();
		if (PICC_NO_CARD < res && res < PICC_CARD_TYPE_MORE)
		{
			res = SDK_PICC_OK;
			ddi_rf_activate();
			sysBeep();

			ApduSend apdu_s;
			ApduResp apdu_r;

			// APDU 1: SELECT PPSE
			if (send_select_ppse(&apdu_s, &apdu_r) != SDK_PICC_OK)
			{
				result = !SDK_PICC_OK;
				break;
			}

			// APDU 2: SELECT AID - استفاده از تابع ماژولار
			memset(&apdu_s, 0, sizeof(apdu_s));
			memset(&apdu_r, 0, sizeof(apdu_r));

			apdu_s.mCommand[0] = 0x00;
			apdu_s.mCommand[1] = 0xA4;
			apdu_s.mCommand[2] = 0x04;
			apdu_s.mCommand[3] = 0x00;
			apdu_s.mLc = sizeof(KAHROBA_DEBIT_AID);
			memcpy(apdu_s.mDataIn, KAHROBA_DEBIT_AID, apdu_s.mLc);
			apdu_s.mLe = 0x00;


			res = sdkPiccExchangeApdu(&apdu_s, &apdu_r);

			if (res != SDK_PICC_OK || apdu_r.mSWA != 0x90 || apdu_r.mSWB != 0x00)
			{
				TraceTxt("SELECT AID failed. Aborting.\r\n");
				result = !SDK_PICC_OK;
				break;
			}



			// استخراج Application Label (تگ 50) از SELECT AID
			for (int i = 0; i < apdu_r.mLenOut - 1; i++)
			{
				if (apdu_r.mDataOut[i] == 0x50)
				{
					stored_app_label_len = apdu_r.mDataOut[i + 1];
					if (stored_app_label_len <= sizeof(stored_app_label) &&
						i + 2 + stored_app_label_len <= apdu_r.mLenOut)
					{
						memcpy(stored_app_label, &apdu_r.mDataOut[i + 2], stored_app_label_len);
						TraceTxt("Stored Application Label (%d bytes): ", stored_app_label_len);
						TraceHex(stored_app_label, stored_app_label_len);
						TraceTxt("\r\n");
					}
					break;
				}
			}

			memset(dt, 0x00, sizeof(dt));
			dtGetSystemDateTime(dt);

			// تبدیل از decimal به BCD برای تاریخ (YYMMDD)
			uint8_t current_date[3];
			current_date[0] = ((dt[0] / 10) << 4) | (dt[0] % 10); // سال (YY)
			current_date[1] = ((dt[1] / 10) << 4) | (dt[1] % 10); // ماه (MM)
			current_date[2] = ((dt[2] / 10) << 4) | (dt[2] % 10); // روز (DD)

			// تبدیل از decimal به BCD برای زمان (HHMMSS)
			uint8_t current_time[3];
			current_time[0] = ((dt[3] / 10) << 4) | (dt[3] % 10); // ساعت (HH)
			current_time[1] = ((dt[4] / 10) << 4) | (dt[4] % 10); // دقیقه (MM)
			current_time[2] = ((dt[5] / 10) << 4) | (dt[5] % 10); // ثانیه (SS)

			// APDU 3: GPO (Get Processing Options)
			memset(&apdu_s, 0, sizeof(apdu_s));
			memset(&apdu_r, 0, sizeof(apdu_r));

			// محاسبه مبلغ تراکنش - تبدیل از رشته به فرمت BCD
			uint8_t amount_bcd[6] = {0};
			long amount_value = my_atol(currentTransaction.kahroba.amount);

			// تبدیل به فرمت BCD مورد نیاز EMV (12 رقم)
			for (int i = 5; i >= 0; i--)
			{
				amount_bcd[i] = (amount_value % 10);
				amount_value /= 10;
				if (i > 0)
				{
					amount_bcd[i] |= ((amount_value % 10) << 4);
					amount_value /= 10;
				}
			}

			// تنظیم TTPI برای تراکنش کهربا
			uint8_t ttpi_data[19] = {
				0x83, 0x11,									 // تگ و طول
				0x34,										 // بایت 1: پشتیبانی از ارتباط غیرتماسی و برخط
				0x00,										 // بایت 2: رزرو
				0x40,										 // بایت 3: پشتیبانی از احراز هویت توسط ابزار مشتری
				0x02,										 // بایت 4: قطع تراکنش اگر CCID نشان‌دهنده رد باشد
				0x88,										 // بایت 5: پشتیبانی از CDA و قابل اعتماد بودن TIP
				amount_bcd[0], amount_bcd[1], amount_bcd[2], // مبلغ (6 بایت)
				amount_bcd[3], amount_bcd[4], amount_bcd[5],
				0x09, 0x78, // کد ارز - تومان (تصحیح شده از 0364 به 0978)
				0x03, 0x64, // کد کشور - ایران
				0x21,		// نوع پایانه - Only online & Attended (تصحیح شده از 22 به 21)
				0x00		// نوع تراکنش - خرید
			};

			apdu_s.mCommand[0] = 0x80; // CLA
			apdu_s.mCommand[1] = 0xA8; // INS - GET PROCESSING OPTIONS
			apdu_s.mCommand[2] = 0x00; // P1
			apdu_s.mCommand[3] = 0x00; // P2
			apdu_s.mLc = sizeof(ttpi_data);
			memcpy(apdu_s.mDataIn, ttpi_data, apdu_s.mLc);
			apdu_s.mLe = 0x00;



			res = sdkPiccExchangeApdu(&apdu_s, &apdu_r);

			if (res != SDK_PICC_OK || apdu_r.mSWA != 0x90 || apdu_r.mSWB != 0x00)
			{
				TraceTxt("GPO failed. Aborting.\r\n");
				result = !SDK_PICC_OK;
				break;
			}



			// استخراج AIP (تگ 82) از پاسخ GPO
			for (int i = 0; i < apdu_r.mLenOut - 2; i++)
			{
				if (apdu_r.mDataOut[i] == 0x82)
				{
					int aip_len = apdu_r.mDataOut[i + 1];
					if (aip_len == 2 && i + 2 + aip_len <= apdu_r.mLenOut)
					{
						memcpy(stored_aip, &apdu_r.mDataOut[i + 2], 2);
						TraceTxt("Stored AIP: ");
						TraceHex(stored_aip, 2);
						TraceTxt("\r\n");
					}
					break;
				}
			}

			// استخراج AFL از پاسخ GPO
			uint8_t *resp_data = apdu_r.mDataOut;
			int resp_len = apdu_r.mLenOut;
			uint8_t *afl_ptr = NULL;
			int afl_len = 0;

			// جستجوی AFL در پاسخ
			for (int j = 0; j < resp_len; j++)
			{
				if (resp_data[j] == 0x94)
				{
					afl_len = resp_data[j + 1];
					afl_ptr = &resp_data[j + 2];
					TraceTxt("Found AFL: len=%d\r\n", afl_len);
					TraceHex(afl_ptr, afl_len);
					TraceTxt("\r\n");
					break;
				}
			}

			if (afl_ptr == NULL || afl_len == 0)
			{
				TraceTxt("AFL not found in GPO response. Aborting.\r\n");
				result = !SDK_PICC_OK;
				break;
			}

			// CDOL1 tags storage
			uint8_t cdol1_tags[30][2];
			uint8_t cdol1_lengths[30];
			int num_cdol1_tags = 0;
			int cdol1_found = 0;

			// READ RECORD - خواندن رکوردهای مشخص شده در AFL
			int afl_offset = 0;
			while (afl_offset < afl_len)
			{
				uint8_t sfi = (afl_ptr[afl_offset] >> 3) & 0x1F; // SFI در 5 بیت بالا
				uint8_t first_record = afl_ptr[afl_offset + 1];
				uint8_t last_record = afl_ptr[afl_offset + 2];

				TraceTxt("Processing SFI: %d, Records: %d-%d\r\n", sfi, first_record, last_record);

				for (int record = first_record; record <= last_record; record++)
				{
					memset(&apdu_s, 0, sizeof(apdu_s));
					memset(&apdu_r, 0, sizeof(apdu_r));

					// READ RECORD
					apdu_s.mCommand[0] = 0x00;
					apdu_s.mCommand[1] = 0xB2;
					apdu_s.mCommand[2] = record;
					apdu_s.mCommand[3] = (sfi << 3) | 0x04;
					apdu_s.mLc = 0;
					apdu_s.mLe = 0x00;

					TraceTxt("READ RECORD %d: ", record);
					TraceHex(apdu_s.mCommand, 4);
					TraceTxt("\r\n");

					res = sdkPiccExchangeApdu(&apdu_s, &apdu_r);

					if (res == SDK_PICC_OK && apdu_r.mSWA == 0x90 && apdu_r.mSWB == 0x00)
					{
						TraceTxt("Response: ");
						TraceHex(apdu_r.mDataOut, apdu_r.mLenOut);
						TraceTxt("\r\nSW: %02X%02X\r\n", apdu_r.mSWA, apdu_r.mSWB);

						// استخراج Track2 (تگ 57)
						for (int k = 0; k < apdu_r.mLenOut - 1; k++)
						{
							if (apdu_r.mDataOut[k] == 0x57)
							{
								stored_track2_len = apdu_r.mDataOut[k + 1];
								if (stored_track2_len <= sizeof(stored_track2) &&
									k + 2 + stored_track2_len <= apdu_r.mLenOut)
								{
									memcpy(stored_track2, &apdu_r.mDataOut[k + 2], stored_track2_len);
									TraceTxt("Stored Track2 (%d bytes): ", stored_track2_len);
									TraceHex(stored_track2, stored_track2_len);
									TraceTxt("\r\n");
								}
								break;
							}
						}

						// استخراج PAN (تگ 5A)
						for (int k = 0; k < apdu_r.mLenOut - 1; k++)
						{
							if (apdu_r.mDataOut[k] == 0x5A)
							{
								stored_pan_len = apdu_r.mDataOut[k + 1];
								if (stored_pan_len <= sizeof(stored_pan) &&
									k + 2 + stored_pan_len <= apdu_r.mLenOut)
								{
									memcpy(stored_pan, &apdu_r.mDataOut[k + 2], stored_pan_len);
									TraceTxt("Stored PAN (%d bytes): ", stored_pan_len);
									TraceHex(stored_pan, stored_pan_len);
									TraceTxt("\r\n");
								}
								break;
							}
						}

						// استخراج CDOL1 (تگ 8C) - این مهم است!
						for (int k = 0; k < apdu_r.mLenOut - 2; k++)
						{
							if (apdu_r.mDataOut[k] == 0x8C)
							{
								int cdol1_len = apdu_r.mDataOut[k + 1];
								uint8_t *cdol1_ptr = &apdu_r.mDataOut[k + 2];

								if (k + 2 + cdol1_len <= apdu_r.mLenOut)
								{
									TraceTxt("CDOL1 found: len=%d\r\n", cdol1_len);
									TraceHex(cdol1_ptr, cdol1_len);
									TraceTxt("\r\n");

									int data_offset = 0;
									while (data_offset < cdol1_len && num_cdol1_tags < 30)
									{
										if (data_offset + 1 >= cdol1_len)
											break;

										if (cdol1_ptr[data_offset] == 0x9F || cdol1_ptr[data_offset] == 0x5F)
										{
											// تگ دو بایتی
											if (data_offset + 2 >= cdol1_len)
												break;

											cdol1_tags[num_cdol1_tags][0] = cdol1_ptr[data_offset];
											cdol1_tags[num_cdol1_tags][1] = cdol1_ptr[data_offset + 1];
											cdol1_lengths[num_cdol1_tags] = cdol1_ptr[data_offset + 2];
											data_offset += 3;
										}
										else
										{
											// تگ یک بایتی
											cdol1_tags[num_cdol1_tags][0] = cdol1_ptr[data_offset];
											cdol1_tags[num_cdol1_tags][1] = 0;
											cdol1_lengths[num_cdol1_tags] = cdol1_ptr[data_offset + 1];
											data_offset += 2;
										}

										TraceTxt("CDOL1 Tag: %02X%02X, Length: %d\r\n",
												 cdol1_tags[num_cdol1_tags][0],
												 cdol1_tags[num_cdol1_tags][1],
												 cdol1_lengths[num_cdol1_tags]);

										num_cdol1_tags++;
									}

									cdol1_found = 1;
								}
								break;
							}
						}
					}
				}

				afl_offset += 4; // هر بلوک AFL 4 بایت است
			}

			// اگر CDOL1 پیدا نشد، خارج شو
			if (!cdol1_found || num_cdol1_tags == 0)
			{
				TraceTxt("CDOL1 not found in records. Aborting.\r\n");
				result = !SDK_PICC_OK;
				break;
			}

			// GENERATE AC با پارامترهای صحیح بر اساس CDOL1

			memset(&apdu_s, 0, sizeof(apdu_s));
			memset(&apdu_r, 0, sizeof(apdu_r));

			// TVR با مقادیر صحیح - تصحیح شده: بیت اول 80
			uint8_t tvr[5] = {0x80, 0x00, 0x00, 0x00, 0x00};

			// CVM Result - تصحیح شده
			uint8_t cvm_result[3] = {0x24, 0x00, 0x02};

			// آماده‌سازی داده‌های CDOL1 بر اساس تگ‌های خوانده شده
			uint8_t cdol1_data[256];
			memset(cdol1_data, 0, sizeof(cdol1_data));

			int offset = 0;
			// پر کردن داده‌ها بر اساس ترتیب تگ‌ها در CDOL1
			for (int i = 0; i < num_cdol1_tags && offset < sizeof(cdol1_data); i++)
			{
				int remain_space = sizeof(cdol1_data) - offset;
				int data_len = cdol1_lengths[i] < remain_space ? cdol1_lengths[i] : remain_space;

				if (data_len <= 0)
					break;

				// 9F02: مبلغ تراکنش (6 بایت)
				if (cdol1_tags[i][0] == 0x9F && cdol1_tags[i][1] == 0x02 && data_len >= 6)
				{
					memcpy(&cdol1_data[offset], amount_bcd, 6);
					TraceTxt("Added Amount: ");
					TraceHex(amount_bcd, 6);
					TraceTxt("\r\n");
				}
				// 9F03: مبلغ دیگر (6 بایت) - صفر
				else if (cdol1_tags[i][0] == 0x9F && cdol1_tags[i][1] == 0x03)
				{
					// صفر کردن - قبلاً انجام شده با memset
					TraceTxt("Added Other Amount: 000000000000\r\n");
				}
				// 9F1A: کد کشور (2 بایت) - ایران (0364)
				else if (cdol1_tags[i][0] == 0x9F && cdol1_tags[i][1] == 0x1A && data_len >= 2)
				{
					cdol1_data[offset + 0] = 0x03;
					cdol1_data[offset + 1] = 0x64;
					TraceTxt("Added Country Code: 0364\r\n");
				}
				// 95: نتایج بررسی پایانه (5 بایت) - TVR
				else if (cdol1_tags[i][0] == 0x95 && cdol1_tags[i][1] == 0x00 && data_len >= 5)
				{
					memcpy(&cdol1_data[offset], tvr, 5);
					TraceTxt("Added TVR: ");
					TraceHex(tvr, 5);
					TraceTxt("\r\n");
				}
				// 5F2A: کد ارز (2 بایت) - تومان (0978) - تصحیح شده
				else if (cdol1_tags[i][0] == 0x5F && cdol1_tags[i][1] == 0x2A && data_len >= 2)
				{
					cdol1_data[offset + 0] = 0x09;
					cdol1_data[offset + 1] = 0x78;
					TraceTxt("Added Currency Code: 0978\r\n");
				}
				// 9A: تاریخ تراکنش (3 بایت) - YYMMDD
				else if (cdol1_tags[i][0] == 0x9A && cdol1_tags[i][1] == 0x00 && data_len >= 3)
				{
					memcpy(&cdol1_data[offset], current_date, 3);
					TraceTxt("Added Date: ");
					TraceHex(current_date, 3);
					TraceTxt("\r\n");
				}
				// 9C: نوع تراکنش (1 بایت)
				else if (cdol1_tags[i][0] == 0x9C && cdol1_tags[i][1] == 0x00 && data_len >= 1)
				{
					cdol1_data[offset] = 0x00; // کد خرید
					TraceTxt("Added Transaction Type: 00\r\n");
				}
				// 9F37: عدد تصادفی (4 بایت)
				else if (cdol1_tags[i][0] == 0x9F && cdol1_tags[i][1] == 0x37 && data_len >= 4)
				{
					memcpy(&cdol1_data[offset], unpredictableNumber, 4);
					TraceTxt("Added Unpredictable Number: ");
					TraceHex(unpredictableNumber, 4);
					TraceTxt("\r\n");
				}
				// 9F35: نوع پایانه (1 بایت) - تصحیح شده
				else if (cdol1_tags[i][0] == 0x9F && cdol1_tags[i][1] == 0x35 && data_len >= 1)
				{
					cdol1_data[offset] = 0x21; // Only online & Attended - تصحیح شده از 22 به 21
					TraceTxt("Added Terminal Type: 21\r\n");
				}
				// 9F34: نتیجه CVM (3 بایت) - تصحیح شده
				else if (cdol1_tags[i][0] == 0x9F && cdol1_tags[i][1] == 0x34 && data_len >= 3)
				{
					memcpy(&cdol1_data[offset], cvm_result, 3);
					TraceTxt("Added CVM Result: ");
					TraceHex(cvm_result, 3);
					TraceTxt("\r\n");
				}
				// 9F21: زمان تراکنش (3 بایت) - HHMMSS
				else if (cdol1_tags[i][0] == 0x9F && cdol1_tags[i][1] == 0x21 && data_len >= 3)
				{
					memcpy(&cdol1_data[offset], current_time, 3);
					TraceTxt("Added Time: ");
					TraceHex(current_time, 3);
					TraceTxt("\r\n");
				}
				// 9F4E: نام پذیرنده (مقدار پیش‌فرض: فضای خالی)
				else if (cdol1_tags[i][0] == 0x9F && cdol1_tags[i][1] == 0x4E)
				{
					// استفاده از config.MerchantName به جای فضای خالی
					if (strlen(config.MerchantName) > 0)
					{
						// اگر نام پذیرنده تنظیم شده، از آن استفاده کن
						int name_len = strlen(config.MerchantName);
						if (name_len > data_len)
						{
							name_len = data_len; // محدود کردن به طول مجاز
						}
						memcpy(&cdol1_data[offset], config.MerchantName, name_len);
						// اگر طول نام کمتر از data_len است، باقی را با فضای خالی پر کن
						if (name_len < data_len)
						{
							memset(&cdol1_data[offset + name_len], 0x20, data_len - name_len);
						}
						TraceTxt("Added Merchant Name: %s\r\n", config.MerchantName);
					}
					else
					{
						// اگر نام پذیرنده تنظیم نشده، از فضای خالی استفاده کن
						memset(&cdol1_data[offset], 0x20, data_len);
						TraceTxt("Added Merchant Name: spaces (config empty)\r\n");
					}
				}
				else
				{
					TraceTxt("Unknown CDOL1 tag: %02X%02X\r\n", cdol1_tags[i][0], cdol1_tags[i][1]);
				}

				offset += data_len;
			}



			apdu_s.mCommand[0] = 0x80; // CLA
			apdu_s.mCommand[1] = 0xAE; // INS - GENERATE AC
			apdu_s.mCommand[2] = 0x80; // P1 - ARQC
			apdu_s.mCommand[3] = 0x00; // P2
			apdu_s.mLc = offset;
			memcpy(apdu_s.mDataIn, cdol1_data, offset);
			apdu_s.mLe = 0x00;

			res = sdkPiccExchangeApdu(&apdu_s, &apdu_r);

			if (res == SDK_PICC_OK)
			{

				if (apdu_r.mSWA == 0x90 && apdu_r.mSWB == 0x00)
				{
					// استخراج ARQC (تگ 9F26)
					for (int i = 0; i < apdu_r.mLenOut - 2; i++)
					{
						if (apdu_r.mDataOut[i] == 0x9F && apdu_r.mDataOut[i + 1] == 0x26)
						{
							int arqc_len = apdu_r.mDataOut[i + 2];
							if (arqc_len == 8 && i + 3 + arqc_len <= apdu_r.mLenOut)
							{
								memcpy(stored_arqc, &apdu_r.mDataOut[i + 3], 8);

							}
							break;
						}
					}

					// استخراج CID (تگ 9F27)
					for (int i = 0; i < apdu_r.mLenOut - 2; i++)
					{
						if (apdu_r.mDataOut[i] == 0x9F && apdu_r.mDataOut[i + 1] == 0x27)
						{
							if (i + 3 <= apdu_r.mLenOut)
							{
								stored_cid = apdu_r.mDataOut[i + 3];
							}
							break;
						}
					}

					// استخراج ATC (تگ 9F36)
					for (int i = 0; i < apdu_r.mLenOut - 3; i++)
					{
						if (apdu_r.mDataOut[i] == 0x9F && apdu_r.mDataOut[i + 1] == 0x36)
						{
							int atc_len = apdu_r.mDataOut[i + 2];
							if (atc_len == 2 && i + 3 + atc_len <= apdu_r.mLenOut)
							{
								memcpy(stored_atc, &apdu_r.mDataOut[i + 3], 2);

							}
							break;
						}
					}

					// استخراج IAD (تگ 9F10)
					for (int i = 0; i < apdu_r.mLenOut - 2; i++)
					{
						if (apdu_r.mDataOut[i] == 0x9F && apdu_r.mDataOut[i + 1] == 0x10)
						{
							stored_iad_len = apdu_r.mDataOut[i + 2];
							if (stored_iad_len <= sizeof(stored_iad) &&
								i + 3 + stored_iad_len <= apdu_r.mLenOut)
							{
								memcpy(stored_iad, &apdu_r.mDataOut[i + 3], stored_iad_len);

							}
							break;
						}
					}

					// بررسی صحت ARQC
					int arqc_valid = 0;
					for (int j = 0; j < 8; j++)
					{
						if (stored_arqc[j] != 0x00)
						{
							arqc_valid = 1;
							break;
						}
					}

					if (arqc_valid)
					{
						TraceTxt("TRANSACTION SUCCESSFUL - Valid ARQC received!\r\n");

						// **کلیدی: تبدیل صحیح Track2 و PAN از hex به ASCII**
						char track2_ascii[40] = {0};
						char pan_ascii[20] = {0};

						// تبدیل Track2 از BCD به ASCII string - نسخه اصلاح شده
						if (stored_track2_len > 0)
						{
							hex_to_ascii(stored_track2, stored_track2_len, track2_ascii, sizeof(track2_ascii));
							strcpy(currentTransaction.kahroba.track2, track2_ascii);
						}

						// استخراج PAN از Track2 (قبل از D یا =)
						if (strlen(track2_ascii) > 0)
						{
							extract_pan_from_track2(track2_ascii, pan_ascii, currentTransaction.kahroba.last4DigitsPAN);
							strcpy(currentTransaction.kahroba.pan, pan_ascii);

						}

						// اگر PAN از Track2 استخراج نشد، از تگ 5A استفاده کن
						if (strlen(pan_ascii) == 0 && stored_pan_len > 0)
						{
							hex_to_ascii(stored_pan, stored_pan_len, pan_ascii, sizeof(pan_ascii));
							strcpy(currentTransaction.kahroba.pan, pan_ascii);

							// آخرین 4 رقم PAN
							if (strlen(pan_ascii) >= 4)
							{
								strcpy(currentTransaction.kahroba.last4DigitsPAN, &pan_ascii[strlen(pan_ascii) - 4]);
							}
						}

						// تعیین formFactorIndicator برای POS Entry Mode
						if (stored_track2_len > 0)
						{
							strcpy(currentTransaction.kahroba.formFactorIndicator, "1"); // NFC
						}
						else
						{
							strcpy(currentTransaction.kahroba.formFactorIndicator, "0"); // Manual
						}

						// ساخت فیلد 55 EMV Data - استفاده از تابع ماژولار
						uint8_t emv_data[512];
						int emv_offset = 0;
						memset(emv_data, 0, sizeof(emv_data));

						TraceTxt("=== Building EMV Field 55 ===\r\n");

						// 1. TXN_CURRENCY_CODE [5F2A] = 0978 (تومان)
						uint8_t currency_code[] = {0x09, 0x78};
						add_emv_tag(emv_data, &emv_offset, 0x5F, 0x2A, currency_code, 2);

						// 2. APP_INT_PROFILE [82]
						add_emv_tag(emv_data, &emv_offset, 0x82, 0x00, stored_aip, 2);

						// 3. TVR [95]
						uint8_t tvr_final[] = {0x80, 0x00, 0x00, 0x00, 0x00};
						add_emv_tag(emv_data, &emv_offset, 0x95, 0x00, tvr_final, 5);

						// 4. TXN_DATE [9A]
						add_emv_tag(emv_data, &emv_offset, 0x9A, 0x00, current_date, 3);

						// 5. TXN_TYPE [9C] = 00
						uint8_t txn_type = 0x00;
						add_emv_tag(emv_data, &emv_offset, 0x9C, 0x00, &txn_type, 1);

						// 6. AMOUNT [9F02]
						add_emv_tag(emv_data, &emv_offset, 0x9F, 0x02, amount_bcd, 6);

						// 7. OTHER_AMOUNT [9F03] = 000000000000
						uint8_t other_amount[] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
						add_emv_tag(emv_data, &emv_offset, 0x9F, 0x03, other_amount, 6);

						// 8. IAD [9F10]
						if (stored_iad_len > 0)
						{
							add_emv_tag(emv_data, &emv_offset, 0x9F, 0x10, stored_iad, stored_iad_len);
						}

						// 9. TERMINAL_COUNTRY_CODE [9F1A] = 0364
						uint8_t country_code[] = {0x03, 0x64};
						add_emv_tag(emv_data, &emv_offset, 0x9F, 0x1A, country_code, 2);

						// 10. APP_CRYPTOGRAM [9F26] - ARQC
						add_emv_tag(emv_data, &emv_offset, 0x9F, 0x26, stored_arqc, 8);

						// 11. CRYPTOGRAM_INFO_DATA [9F27]
						add_emv_tag(emv_data, &emv_offset, 0x9F, 0x27, &stored_cid, 1);

						// 12. ATC [9F36]
						add_emv_tag(emv_data, &emv_offset, 0x9F, 0x36, stored_atc, 2);

						// 13. RANDOM_NUMBER [9F37]
						add_emv_tag(emv_data, &emv_offset, 0x9F, 0x37, unpredictableNumber, 4);

						// 14. Issuer_Proprietary_Information [DF70] = 00
						uint8_t df70_data = 0x00;
						add_emv_tag(emv_data, &emv_offset, 0xDF, 0x70, &df70_data, 1);

						// 15. AID [84]
						add_emv_tag(emv_data, &emv_offset, 0x84, 0x00, KAHROBA_DEBIT_AID, sizeof(KAHROBA_DEBIT_AID));

						// 16. CVM_RESULT [9F34] = 240002
						uint8_t cvm_result_final[] = {0x24, 0x00, 0x02};
						add_emv_tag(emv_data, &emv_offset, 0x9F, 0x34, cvm_result_final, 3);

						// 17. TXN_POS [9F6E] = 10300000
						uint8_t pos_entry[] = {0x10, 0x30, 0x00, 0x00};
						add_emv_tag(emv_data, &emv_offset, 0x9F, 0x6E, pos_entry, 4);

						// 18. TRACK2_EQ [57]
						if (stored_track2_len > 0)
						{
							add_emv_tag(emv_data, &emv_offset, 0x57, 0x00, stored_track2, stored_track2_len);
						}

						// 19. PAN [5A]
						if (stored_pan_len > 0)
						{
							add_emv_tag(emv_data, &emv_offset, 0x5A, 0x00, stored_pan, stored_pan_len);
						}

						// کپی EMV data به ساختار تراکنش
						memcpy(currentTransaction.kahroba.emvData, emv_data, emv_offset);
						currentTransaction.kahroba.emvDataLength = emv_offset;

						// پر کردن رشته‌های کمکی
						sprintf(currentTransaction.kahroba.arqc, "%02X%02X%02X%02X%02X%02X%02X%02X",
								stored_arqc[0], stored_arqc[1], stored_arqc[2], stored_arqc[3],
								stored_arqc[4], stored_arqc[5], stored_arqc[6], stored_arqc[7]);

						sprintf(currentTransaction.kahroba.aid, "%02X%02X%02X%02X%02X%02X%02X",
								KAHROBA_DEBIT_AID[0], KAHROBA_DEBIT_AID[1], KAHROBA_DEBIT_AID[2],
								KAHROBA_DEBIT_AID[3], KAHROBA_DEBIT_AID[4], KAHROBA_DEBIT_AID[5],
								KAHROBA_DEBIT_AID[6]);

						sprintf(currentTransaction.kahroba.unpredictableNumber, "%02X%02X%02X%02X",
								unpredictableNumber[0], unpredictableNumber[1],
								unpredictableNumber[2], unpredictableNumber[3]);

						sprintf(currentTransaction.kahroba.cid, "%02X", stored_cid);
						sprintf(currentTransaction.kahroba.atc, "%02X%02X", stored_atc[0], stored_atc[1]);
						sprintf(currentTransaction.kahroba.aip, "%02X%02X", stored_aip[0], stored_aip[1]);

						strcpy(currentTransaction.sqlTrx.companyName, currentTransaction.kahroba.pan);

						result = SDK_PICC_OK;
					}
					else
					{
						TraceTxt("TRANSACTION DECLINED - ARQC is zero\r\n");
						result = !SDK_PICC_OK;
					}
				}
				else
				{
					TraceTxt("GENERATE AC failed\r\n");
					result = !SDK_PICC_OK;
				}
			}
			else
			{
				TraceTxt("GENERATE AC exchange failed\r\n");
				result = !SDK_PICC_OK;
			}

			break;
		}
	}

	sdkPiccClose();
	return result;
}

static int kahrobaCustomerMenuBalance(void)
{

	int result = -1;
	char serialNo[32];
	pubReadSerialNo(serialNo, sizeof(serialNo));
	// checkDeviceUpgrade(serialNo, "T3", "10000", 1);
	result = getNFCBalanceInquiry(2);
	if (result == SDK_PICC_OK)
	{
		result = doTransaction(TT_KAHROBA_BALANCE);
	if (result <= SDK_COMM_CON_ERR)
		{
			pubRemoveTempTrx();
			createPageGeneric(BACKEMPTY, 2, 17, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
			// drawPageId(2 /*Balance Inquiry*/, 17 /*Connecting Network Failed*/, FILE_BACK_EMPTY, MESSAGE_TIMEOUT);
		}
		else
		{
			int msgResult = displayTransactionResult(currentTransaction, TICKET_TIMEOUT);
			if (msgResult == SDK_OK)
				printTransactionTicket(&currentTransaction, TT_KAHROBA_BALANCE, 0);
		}
	}

		if (setting.useSsl)
		commCloseSsl();
	commCloseSocket(&sockFd);
}

static int getAmount(char *price)
{
	int result = 0;
	int headerId = 3;
	char title[128] = {0};
	char message[128] = {0};
	char temp[128] = {0};
	int length = 0;


		getUiMessage(5, temp);	  // Rial
		getUiMessage(4, message); // Amount
		strcat(message, " - ");
		strcat(message, temp);

		if (setting.SoundVolume == 0)
			sysSetDeviceVolume(5);

		do
		{
			long long iPrice = 0;
			long long mPrice = 0;
			createPageGeneric(BACKINPUT, 402, -1, -1, title, message, "", INPUT_TIMEOUT, NULL);
			// drawPage(title, message, FILE_BACK_BUTTON, 0);
			result = getString(EDIT_ROW, 4, 12, INPUT_TIMEOUT, MT_PRICE, price, &length);
			TraceTxt("price[%s]length[%d]=>result[%d]", price, length, result);
			if ((setting.DirectPurchase == 1) && (result == SDK_ESC))
			{
				return SDK_TRX_REPEAT;
			}
			if (result != SDK_OK)
			{
				return -1;
			}
			iPrice = convertToLongLong(price);
			mPrice = convertToLongLong(setting.MaxAmount);
			TraceTxt("iPrice[%lld]=>mPrice[%lld]", iPrice, mPrice);
			if ((iPrice >= 2000) && (iPrice <= mPrice))
			{
				result = SDK_OK;
				break;
			}
			else
			{
				char msg[128] = {0};
				if (iPrice < 2000)
				{
					getUiMessage(488, msg);
					scrPrintTransparent(THIRD_MSG_ROW, 0, msg, LV_ALIGN_TOP_MID, FONT_M, RED_COLOR);
				}
				if (iPrice > mPrice)
				{
					getUiMessage(489, msg);
					scrPrintTransparent(THIRD_MSG_ROW, 0, msg, LV_ALIGN_TOP_MID, FONT_M, RED_COLOR);
				}
				kbWaitAnyKey(MESSAGE_TIMEOUT);
			}

		} while (1);

		if (setting.SoundVolume == 0)
			sysSetDeviceVolume(0);

		if (result != SDK_OK)
			return result;

}

static int kahrobaCustomerMenuPurchase(void)
{

	int result = -1;
	char serialNo[32];
	char price[32] = { 0 };
	int titleId = 3;
	pubReadSerialNo(serialNo, sizeof(serialNo));
	// checkDeviceUpgrade(serialNo, "T3", "10000", 1);

	result = getAmount(price);

	if(result != SDK_OK)
		return;

	result = getNFC(titleId, price);
	if (result == SDK_PICC_OK)
	{
		strcpy(currentTransaction.sqlTrx.Amount, currentTransaction.kahroba.amount);
		result = doTransaction(TT_KAHROBA_PURCHASE);
		if (result == SDK_COMM_CON_ERR)
		{
			pubRemoveTempTrx();
			createPageGeneric(BACKEMPTY, 10, 17, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		}
		else if (result < SDK_COMM_CON_ERR)
		{
			int incompleteExists = 0;
			checkLastTransactionStatus(&incompleteExists);
		}
		else if (result == 76)
		{
			u8 pin[8] = {0};
			int pin_result = 0;
			unsigned char pinBlock[8] = {0};
			unsigned char bcdPan[8] = {0};
			char pan[20] = {0};
			char pan12[13] = {0};
			TraceTxt("Transaction declined - PIN REQUIRED");
			char message[128] = {0};
			char temp[128] = {0};
			char title[128] = {0};
			char tempAmount[20] = {0};
			getUiMessage(3, message); // Wage
			pubRemoveLeadingZero(currentTransaction.kahroba.amount, tempAmount);
			pubGetSeparatedValue(tempAmount);
			//pubReverseStr1(tempAmount);
			strcat(message, tempAmount);
			getUiMessage(5, temp); // Rial
			strcat(message, " ");
			strcat(message, temp);


			createPageGeneric(BACKINPUT, 504, -1, -1, "", message, "", INPUT_TIMEOUT, NULL);

			getUiMessage(438, title);
			// drawPage(title, message, FILE_BACK_INPUT, 0);

			memset(bcdPan, 0x00, sizeof(bcdPan));
			memset(pin, 0x00, sizeof(pin));

			pubAscToBcd(bcdPan + 2, (char *)(currentTransaction.kahroba.pan + strlen(currentTransaction.kahroba.pan) - 13), 12);

			result = getPinBlock(bcdPan, sizeof(bcdPan), 30, pin);

			if (result == SDK_PED_OK)
			{
				memset(currentTransaction.kahroba.pinBlock, 0x00, sizeof(currentTransaction.kahroba.pinBlock));
				memcpy(currentTransaction.kahroba.pinBlock, pin, 8);
				currentTransaction.kahroba.hasPinBlock = 1;
				currentTransaction.kahroba.pinVerified = 1;

				result = doTransaction(TT_KAHROBA_PURCHASE);
				TraceTxt("BEFORE TT_KAHROBA_PURCHASE");
				TraceTxt("result TT_KAHROBA_PURCHASE: [%d]", result);

				if (result == SDK_COMM_CON_ERR)
				{
					pubRemoveTempTrx();
					createPageGeneric(BACKEMPTY, 10, 17, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
				}
				else if (result < SDK_COMM_CON_ERR)
				{
					int incompleteExists = 0;
					checkLastTransactionStatus(&incompleteExists);
				}
				else
				{
					// Check which is correct
					strcpy(currentTransaction.sqlTrx.MaskedPan, currentTransaction.kahroba.field116);
					strcpy(currentTransaction.sqlTrx.companyName, currentTransaction.kahroba.field116);

					strcpy(currentTransaction.sqlTrx.Amount, currentTransaction.kahroba.amount);
					managePrintReceit(&currentTransaction, TT_KAHROBA_PURCHASE);

					if (result == 0)
					{
						result = doTransaction(TT_KAHROBA_APPROVE);

						if (result == 0)
						{
							setting.IncompleteTransaction = 0;
						}
					}
					else
					{
						setting.IncompleteTransaction = 0;
						pubAddTransaction(currentTransaction.sqlTrx);
						pubRemoveTempTrx();
					}
				}
			}
			else
			{
				drawPageId(438 /*Voucher Charge*/, 103, FILE_BACK_BUTTON, MESSAGE_TIMEOUT); // Operation Canceled
			}
		}
		else
		{
			// Check which is correct
			strcpy(currentTransaction.sqlTrx.MaskedPan, currentTransaction.kahroba.field116);
			strcpy(currentTransaction.sqlTrx.companyName, currentTransaction.kahroba.field116);

			strcpy(currentTransaction.sqlTrx.Amount, currentTransaction.kahroba.amount);
			managePrintReceit(&currentTransaction, TT_KAHROBA_PURCHASE);

			if (result == 0)
			{
				result = doTransaction(TT_KAHROBA_APPROVE);

				if (result == 0)
				{
					setting.IncompleteTransaction = 0;
				}
			}
			else
			{
				setting.IncompleteTransaction = 0;
				pubAddTransaction(currentTransaction.sqlTrx);
				pubRemoveTempTrx();
			}
		}
	}

	if (setting.useSsl)
		commCloseSsl();
	commCloseSocket(&sockFd);
}

static int kahrobaMenuAction(int action)
{
	 int result = getPosStateFirst( );
	if (result != SDK_OK)
	{
		return result;
	
	}


	switch (action)
	{
	case 1:
		result = kahrobaCustomerMenuPurchase();
		break;

	case 2:
		result = kahrobaCustomerMenuBalance();
		break;

	default:
		result = -100;
		break;
	}
	// TraceTxt("kahrobaMenuAction[%d]", result);
	return result;
}

int kahrobaMenu(void)
{

	int result = 0;
	int titleNo = 238; // Select Service
	MenuItems kahrobaMenuItemArray[4];
	initMenuItem(1, 3, TRUE, &kahrobaMenuItemArray[0]);									   // Purchase
	initMenuItem(2, 2, TRUE, &kahrobaMenuItemArray[1]);									   // Balance
	result = showMenu(LENSTRUCT(kahrobaMenuItemArray), kahrobaMenuItemArray, -1, titleNo); // 238
	// TraceTxt("kahrobaMenu::showMenu[%d]", result);
	if (result > 0) // No Cancel Key Pressed Nor Timeout
	{
		result = kahrobaMenuAction(result);
	}
	// TraceTxt("kahrobaMenu[%d]", result);
	return result;
}

//************************************************************************************************/
int faraTransaction(char *price)
{
	int result = 0;
	char pan[16 + 1] = {0};
	u8 bcdPan[8] = {0};
	u8 pin[8] = {0};
	char title[128] = {0};
	char msg1[128] = {0};
	char msg2[128] = {0};
	char msg3[128] = {0};
	char rials[128] = {0};
	char temp[128] = {0};
	char temp2[12] = {0};
	long priceNumber = 0;
	long faraPriceNumber = 0;
	int key = KEY_VALUE_ESC;

	result = getPosStateSecond(1);

	TraceTxt(" [%d]", result);
	if (result != SDK_OK)
	{
		return result;
	}

	memset(currentTransaction.sqlTrx.Amount, 0x00, sizeof(currentTransaction.sqlTrx.Amount));
	pubPadLeft(price, strlen(price), 12, currentTransaction.sqlTrx.Amount, '0');

	// ToDo : Inquiry
	result = doTransaction(TT_REFAHI_INQUIRY);
	TraceTxt("doRefahiInquiryTransaction : %d", result);
	if (result <= SDK_COMM_CON_ERR)
	{
		//strcpy(serverSocketPAN, pan);
		//setPaymentStatus(201);
		pubRemoveTempTrx();
		//drawPageId(3 /*Purchase*/, ((result == SECURITY_ERROR) || (result == MASTER_KEY_ERROR)) ? 350 /*Security rules violated*/ : 17 /*Connecting Network Failed*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
		createPageGeneric(BACKEMPTY, 3, 17, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		return result;
	}
	else
	{
		//strcpy(serverSocketPAN, pan);
		//setPaymentStatus(result);

		if (result != 0)
		{
			setting.IncompleteTransaction = 0;
			pubGetResponseCodeDescription(result, msg1);
			createPageGeneric(BACKEMPTY, 3, -1, -1, "", msg1, "", INPUT_TIMEOUT, NULL);
			pubRemoveTempTrx();
			if (setting.useSsl)
				commCloseSsl();
			commCloseSocket(&sockFd);
			return result;
		}
	}

	// ToDo : Check if Field 5 is 0 ==> Warn the user
	// ToDo : Show Result & Reverse Reserved Inquiry if Cancelled
	TraceTxt("Farabasket CPRICE is: %s", faraBasket.cPrice);

	CLRBUF(rials);
	getUiMessage(5, rials); // Rial

	CLRBUF(temp);
	getUiMessage(615, msg1); // Whole Amount
	strcpy(temp2, price);
	TraceTxt("price: %s", price);
	TraceTxt("temp2: %s", temp2);
	pubGetSeparatedValue(temp2);
	TraceTxt("temp2: %s", temp2);
	pubReverseStr1(temp2);

	pubReverseStr2(temp2, strlen(temp2) , msg1 + strlen(msg1));
	strcat(msg1, " ");
	//strcat(msg1, temp);
	strcat(msg1, rials);

	CLRBUF(temp);

	TraceTxt("Farabasket CPRICE is: %s", faraBasket.cPrice);


	getUiMessage(620, msg2); // Credit Amount
	TraceTxt("Final Price1: %s", faraBasket.cPrice);

	CLRBUF(temp);
	memset(temp2, 0x00, sizeof(temp2));
	memcpy(temp2, faraBasket.cPrice, sizeof(faraBasket.cPrice));
	TraceTxt("Final Price3: %s", temp2);

	pubGetSeparatedValue(temp2);
	TraceTxt("Final Price4: %s", temp2);
	//pubReverseStr2(faraBasket.cPrice, strlen(faraBasket.cPrice), msg2 + strlen(msg2));
	strcat(msg2, " ");
	strcat(msg2, temp2);
	strcat(msg2, rials);

	strcat(msg1, "~");
	strcat(msg1, msg2);

	getUiMessage(628, msg3);

	key = createPageGeneric(BACKBUTTON, -1, -1, -1, "" ,msg1, msg3, INPUT_TIMEOUT, NULL);

	//key = drawPage3(title, msg1, msg2, msg3, FILE_BACK_BUTTON, INPUT_TIMEOUT);
	TraceTxt("key [%02X] [%d]", key, key);

	// ToDo : Reverse Credit if User Cancelled
	if (key == 0)
	{
		TraceTxt("Cancel and reverse");
		result = doTransaction(TT_REFAHI_INQUIRY_REVERSE);
		if (setting.useSsl)
			commCloseSsl();
		commCloseSocket(&sockFd);
		return result;
	}

	memset(pan, 0x00, sizeof(pan));
	memcpy(pan, currentTransaction.Track2, 16);
	pubAscToBcd(bcdPan + 2, (char *)(pan + strlen(pan) - 13), 12);

	CLRBUF(temp);
	CLRBUF(msg3);
	getUiMessage(629, msg3); // Amount
	TraceTxt("price: %s", price);
	TraceTxt("priceNumber: %ld", priceNumber);
	TraceTxt("faraPriceNumber: %ld", faraPriceNumber);

	priceNumber = my_atol(price);
	faraPriceNumber = my_atol(faraBasket.cPrice);
	priceNumber -= faraPriceNumber;
	TraceTxt("Final Price long is: %ld", priceNumber);
	pubNumberToString(priceNumber, temp);
	TraceTxt("Final Price is: %s", temp);
	//pubReverseStr2(temp, strlen(temp) ,msg3 + strlen(msg3));
	strcat(msg3, " ");
	strcat(msg3, temp);
	strcat(msg3, " ");
	strcat(msg3, rials);
	key = createPageGeneric(BACKINPUT, -1, -1, -1, "" , msg1, msg3, INPUT_TIMEOUT, NULL);
	//key = drawPage3X(title, msg1, msg2, msg3, FILE_BACK_INPUT, 0);
	TraceTxt("key [%02X] [%d]", key, key);

	// ToDo : Get PinBlock
	result = getPinBlock(bcdPan, sizeof(bcdPan), 30, pin);
	if (result != SDK_PED_OK)
	{
		result = doTransaction(TT_REFAHI_INQUIRY_REVERSE);
		if (setting.useSsl)
			commCloseSsl();
		commCloseSocket(&sockFd);
		return SDK_ESC;
	}
	memset(currentTransaction.PinBlock, 0x00, sizeof(currentTransaction.PinBlock));
	memcpy(currentTransaction.PinBlock, pin, 8);

	pubPadLeft(faraBasket.cPrice, strlen(faraBasket.cPrice), 12, currentTransaction.sqlTrx.PaymentId, '0');
	TraceTxt("Fara Credit Purchase: %s", currentTransaction.sqlTrx.PaymentId);
	memcpy(currentTransaction.sqlTrx.CellphonNumber, faraBasket.cPrice, 12);

	// ToDo : Purchase
	result = doTransaction(TT_REFAHI_PURCHASE);

	TraceTxt("doRefahiInquiryTransaction : %d", result);
	if (result <= SDK_COMM_CON_ERR) // ToDo : Reverse
	{
		//strcpy(serverSocketPAN, pan);
		//setPaymentStatus(201);
		//displayTransactionResult(currentTransaction, TICKET_TIMEOUT);

		pubRemoveTempTrx();
		createPageGeneric(BACKEMPTY, 3, 350, -1, "", "", "", INPUT_TIMEOUT, NULL);  
		//drawPageId(3 /*Purchase*/, ((result == SECURITY_ERROR) || (result == MASTER_KEY_ERROR)) ? 350 /*Security rules violated*/ : 17 /*Connecting Network Failed*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
		return result;
	}
	else
	{
		//strcpy(serverSocketPAN, pan);
		//setPaymentStatus(result);
		//int msgResult = displayTransactionResult(currentTransaction, TICKET_TIMEOUT);

		pubPadLeft(faraBasket.cPrice, strlen(faraBasket.cPrice), 12, currentTransaction.sqlTrx.PaymentId, '0');
		TraceTxt("Fara Credit Purchase: %s", currentTransaction.sqlTrx.PaymentId);
		memcpy(currentTransaction.sqlTrx.CellphonNumber, faraBasket.cPrice, 12);

		managePrintReceit(&currentTransaction, TT_REFAHI_PURCHASE);

		//displayTransactionResult(currentTransaction, TICKET_TIMEOUT);

		if (result != 0)
		{
			setting.IncompleteTransaction = 0;
			pubGetResponseCodeDescription(result, msg1);
		
			result = doTransaction(TT_REFAHI_REVERSE);

			pubRemoveTempTrx();
			return result;
		}
		else
		{
			//			padLeft(faraBasket.cPrice, strlen(faraBasket.cPrice), 12, currentTransaction.PaymentId, '0');
			result = doTransaction(TT_APPROVE);
			TraceTxt("customerPurchase::doApproveTransaction : %d", result);
		}
	}

	// ToDo : Print

		if (setting.useSsl)
		commCloseSsl();
	commCloseSocket(&sockFd);

	TraceTxt("<=========== result [%d] ===========>", result);
	return result;
}

int faraGetDataReady(int titleNo, int itemCount)
{
	int result = 0;
	char title[128] = {0};
	char msg[128] = {0};
	char tmp[128] = {0};
	MenuItems GroceriesMenuItemArray[MAX_FARA_GOODS_COUNT];
	int i = 0;
	long long wPrice = 0;
	char swPrice[32] = {0};
	char price[32] = {0};
	int length = 0;

	do
	{
		int selected = -1;
		char count[128] = {0};
		int key = KEY_VALUE_ESC;

		for (i = 0; i < MAX_FARA_GOODS_COUNT; i++)
		{
			char cnt[128] = {0};
			char cntR[128] = {0};
			strcpy(title, faraBasket.faraGoods[i].gName);
			strcat(title, " - ");
			TraceTxt("faraBasket.faraGoods[i].count [%d]", faraBasket.faraGoods[i].count);
			sprintf(cnt, "%d", faraBasket.faraGoods[i].count);
			strcat(title, cnt);
			//pubReverseStr2(cnt, strlen(cnt) ,cntR);
			strcat(title, cntR);

			initMenuItemEx(i + 1, title, TRUE, atoll(faraBasket.faraGoods[i].barCode), LV_ALIGN_TOP_RIGHT, &GroceriesMenuItemArray[i]);
		}

		result = showMenu(itemCount, GroceriesMenuItemArray, 1 ,titleNo);
		if (result <= 0) // Cancel Key Pressed or Timeout
		{
			break;
		}

		selected = result - 1;


		// ToDo : Get the count
		getUiMessage(618, msg);
		createPageGeneric(BACKINPUT, -1, -1, -1, faraBasket.faraGoods[selected].gName, msg, "", INPUT_TIMEOUT * 2, NULL);
		//drawPage(faraBasket.faraGoods[selected].gName, msg, FILE_BACK_INPUT, 0);

		sprintf(count, "%d", faraBasket.faraGoods[selected].count);
		TraceTxt("Count is: %s", count);
		length = strlen(count);
		result = getString(EDIT_ROW, 1, 6, INPUT_TIMEOUT, MT_NUMBER , count, &length);
		if (result != SDK_OK)
		{
			key = createPageGeneric(BACKBUTTON, titleNo, 626, -1, "","", "", INPUT_TIMEOUT, NULL);

			//key = drawPageId(titleNo, 415 /*continue select goods*/, FILE_BACK_BUTTON, INFO_TIMEOUT * 2);
			if (key == KEY_VALUE_ENTER)
				continue;
			else
				break;
		}

		TraceTxt("1)index[%d] code[%s] count[%d] price[%s]", selected, faraBasket.faraGoods[selected].barCode, faraBasket.faraGoods[selected].count, faraBasket.faraGoods[selected].gPrice);

		// ToDo : Get the Price
		getUiMessage(42, msg);
		
		createPageGeneric(BACKINPUT, -1, -1, -1, faraBasket.faraGoods[selected].gName, msg, "", INPUT_TIMEOUT, NULL);

		//drawPage(faraBasket.faraGoods[selected].gName, msg, FILE_BACK_INPUT, 0);
		memset(price, 0x00, sizeof(price));
		if(strlen(faraBasket.faraGoods[selected].gPrice) != 0)
		{
			strcpy(price, faraBasket.faraGoods[selected].gPrice);
			length = strlen(price);
		}
		else
			length = 0;
		do
		{
			long iPrice = 0;
			result = getString(EDIT_ROW, 4, 12, INPUT_TIMEOUT, MT_PRICE, price, &length);
			TraceTxt("price[%s]=>result[%d]", price, result);
			if (result != 0)
			{
				break;
			}
			iPrice = my_atol(price);
			if ((iPrice >= 2000) && (iPrice <= 6000000000))
				break;

		} while (1);
		if (result != SDK_OK)
		{
		    key = createPageGeneric(BACKBUTTON, titleNo, 626, -1, "","", "", INPUT_TIMEOUT * 2, NULL);
			TraceTxt("Key after prompt is: [%d]", key);
			if (key == KEY_VALUE_ENTER)
				continue;
			else
				break;
		}

		faraBasket.faraGoods[selected].count = my_atoi(count);
		strcpy(faraBasket.faraGoods[selected].gPrice, price);

		TraceTxt("2)index[%d] code[%s] count[%d] price[%s]", selected, faraBasket.faraGoods[selected].barCode, faraBasket.faraGoods[selected].count, faraBasket.faraGoods[selected].gPrice);

		key = createPageGeneric(BACKBUTTON, titleNo, 626, -1, "","", "", INPUT_TIMEOUT * 2, NULL);

		//key = drawPageId(titleNo, 415 /*continue select goods*/, FILE_BACK_BUTTON, INFO_TIMEOUT * 2);
		if (key == KEY_VALUE_ENTER)
			continue;
		else
			break;

	} while (1);

	// ToDo : Get & Set Whole Price

	wPrice = 0;
	for (i = 0; i < MAX_FARA_GOODS_COUNT; i++)
	{
		if (faraBasket.faraGoods[i].count > 0)
		{
			TraceTxt("faraBasket.faraGoods[i].gPrice [%s]", faraBasket.faraGoods[i].gPrice);
			long long pprice = convertToLongLong(faraBasket.faraGoods[i].gPrice);
			wPrice += pprice;
		}
	}

	if (wPrice <= 0)
	{
		result = SDK_ESC;
		TraceTxt("Result[%d] [%lld]", result, wPrice);
		return result;
	}

	getUiMessage(titleNo, title);
	pubNumberToString(wPrice, swPrice);
	pubReverseStr2(swPrice, strlen(swPrice), msg);
	getUiMessage(5, tmp); // Rial
	strcat(swPrice, " ");
	strcat(swPrice, tmp);

	createPageGeneric(BACKINPUT, -1, -1, -1, title, swPrice, "", INPUT_TIMEOUT, NULL);

	//drawPage(title, msg, FILE_BACK_INPUT, 0);

	memset(price, 0x00, sizeof(price));
	sprintf(price, "%lld", wPrice);
	length = strlen(price);
	do
	{
		long iPrice = 0;
		result = getString(EDIT_ROW, 4, 12, INPUT_TIMEOUT, MT_PRICE, price, &length);
		TraceTxt("price[%s]=>result[%d]", price, result);
		if (result != 0)
		{
			break;
		}
		iPrice = my_atol(price);
		if ((iPrice >= 2000) && (iPrice <= 6000000000))
			break;

	} while (1);
	if (result != SDK_OK)
		return SDK_ESC;

	// ToDo : Send To Fara

	result = faraTransaction(price);

	return result;
}
int customerMenuFaraGroceries(void)
{
	int result = 0;
	int titleNo = 601; // Groceries

	memset (&faraBasket, 0x00, sizeof(FaraBasket));

	faraBasket.faraGoods[0].guild = FG_GROCERIES;
	getUiMessage(604, faraBasket.faraGoods[0].gName); // Legumes
	strcpy (faraBasket.faraGoods[0].barCode, "6619988178317");
	faraBasket.faraGoods[0].count = 0;

	faraBasket.faraGoods[1].guild = FG_GROCERIES;
	getUiMessage(605, faraBasket.faraGoods[1].gName); // Cheese
	strcpy (faraBasket.faraGoods[1].barCode, "6655463344853");
	faraBasket.faraGoods[1].count = 0;

	faraBasket.faraGoods[2].guild = FG_GROCERIES;
	getUiMessage(606, faraBasket.faraGoods[2].gName); // Egg
	strcpy (faraBasket.faraGoods[2].barCode, "6612349898213");
	faraBasket.faraGoods[2].count = 0;

	faraBasket.faraGoods[3].guild = FG_GROCERIES;
	getUiMessage(607, faraBasket.faraGoods[3].gName); // Milk
	strcpy (faraBasket.faraGoods[3].barCode, "6637631316367");
	faraBasket.faraGoods[3].count = 0;

	faraBasket.faraGoods[4].guild = FG_GROCERIES;
	getUiMessage(608, faraBasket.faraGoods[4].gName); // Oil
	strcpy (faraBasket.faraGoods[4].barCode, "6654687893017");
	faraBasket.faraGoods[4].count = 0;

	faraBasket.faraGoods[5].guild = FG_GROCERIES;
	getUiMessage(609, faraBasket.faraGoods[5].gName); // Rice
	strcpy (faraBasket.faraGoods[5].barCode, "6612569878453");
	faraBasket.faraGoods[5].count = 0;

	faraBasket.faraGoods[6].guild = FG_GROCERIES;
	getUiMessage(610, faraBasket.faraGoods[6].gName); // Sugar
	strcpy (faraBasket.faraGoods[6].barCode, "6615601078316");
	faraBasket.faraGoods[6].count = 0;

	faraBasket.faraGoods[7].guild = FG_GROCERIES;
	getUiMessage(611, faraBasket.faraGoods[7].gName); // Yogurt
	strcpy (faraBasket.faraGoods[7].barCode, "6612569878415");
	faraBasket.faraGoods[7].count = 0;

	faraBasket.faraGoods[8].guild = FG_GROCERIES;
	getUiMessage(612, faraBasket.faraGoods[8].gName); // Pasta
	strcpy (faraBasket.faraGoods[8].barCode, "6688969898889");
	faraBasket.faraGoods[8].count = 0;

	faraBasket.faraGoods[9].guild = FG_GROCERIES;
	getUiMessage(627, faraBasket.faraGoods[9].gName); // Other
	strcpy (faraBasket.faraGoods[9].barCode, "000000");
	faraBasket.faraGoods[9].count = 0;

	result = faraGetDataReady(titleNo, 10);

	TraceTxt("Result[%d]", result);
	return result;
}
int customerMenuFaraDairies(void)
{
	int result = 0;
	int titleNo = 602; // Dairies

	memset (&faraBasket, 0x00, sizeof(FaraBasket));

	faraBasket.faraGoods[0].guild = FG_DAIRIES;
	getUiMessage(607, faraBasket.faraGoods[0].gName); // Milk
	strcpy (faraBasket.faraGoods[0].barCode, "6637631316367");
	faraBasket.faraGoods[0].count = 0;

	faraBasket.faraGoods[1].guild = FG_DAIRIES;
	getUiMessage(605, faraBasket.faraGoods[1].gName); // Cheese
	strcpy (faraBasket.faraGoods[1].barCode, "6655463344853");
	faraBasket.faraGoods[1].count = 0;

	faraBasket.faraGoods[2].guild = FG_DAIRIES;
	getUiMessage(611, faraBasket.faraGoods[2].gName); // Yogurt
	strcpy (faraBasket.faraGoods[2].barCode, "6612569878415");
	faraBasket.faraGoods[2].count = 0;

	faraBasket.faraGoods[3].guild = FG_DAIRIES;
	getUiMessage(606, faraBasket.faraGoods[3].gName); // Egg
	strcpy (faraBasket.faraGoods[3].barCode, "6612349898213");
	faraBasket.faraGoods[3].count = 0;

	faraBasket.faraGoods[4].guild = FG_GROCERIES;
	getUiMessage(627, faraBasket.faraGoods[4].gName); // Other
	strcpy (faraBasket.faraGoods[4].barCode, "000000");
	faraBasket.faraGoods[4].count = 0;

	result = faraGetDataReady(titleNo, 5);

	return result;
}
int customerMenuFaraProtein(void)
{
	int result = 0;
	int titleNo = 603; // Protein

	memset (&faraBasket, 0x00, sizeof(FaraBasket));

	faraBasket.faraGoods[0].guild = FG_PROTEINS;
	getUiMessage(613, faraBasket.faraGoods[0].gName); // Red Meat
	strcpy (faraBasket.faraGoods[0].barCode, "6612588878311");
	faraBasket.faraGoods[0].count = 0;

	faraBasket.faraGoods[1].guild = FG_PROTEINS;
	getUiMessage(614, faraBasket.faraGoods[1].gName); // White Meat
	strcpy (faraBasket.faraGoods[1].barCode, "6654689898768");
	faraBasket.faraGoods[1].count = 0;

	faraBasket.faraGoods[2].guild = FG_PROTEINS;
	getUiMessage(606, faraBasket.faraGoods[2].gName); // Egg
	strcpy (faraBasket.faraGoods[2].barCode, "6612349898213");
	faraBasket.faraGoods[2].count = 0;

	faraBasket.faraGoods[3].guild = FG_GROCERIES;
	getUiMessage(627, faraBasket.faraGoods[3].gName); // Other
	strcpy (faraBasket.faraGoods[3].barCode, "000000");
	faraBasket.faraGoods[3].count = 0;

	result = faraGetDataReady(titleNo, 4);

	return result;
}

int customerMenuFaraFruit(void)
{
	int result = 0;
	int titleNo = 640; 

	memset (&faraBasket, 0x00, sizeof(FaraBasket));

	faraBasket.faraGoods[0].guild = FG_FRUIT;
	getUiMessage(641, faraBasket.faraGoods[0].gName); 
	strcpy (faraBasket.faraGoods[0].barCode, "6653000000001");
	faraBasket.faraGoods[0].count = 0;

	faraBasket.faraGoods[1].guild = FG_FRUIT;
	getUiMessage(642, faraBasket.faraGoods[1].gName); 
	strcpy (faraBasket.faraGoods[1].barCode, "6654000000001");
	faraBasket.faraGoods[1].count = 0;

	faraBasket.faraGoods[2].guild = FG_FRUIT;
	getUiMessage(627, faraBasket.faraGoods[2].gName); // Other
	strcpy (faraBasket.faraGoods[2].barCode, "000000");
	faraBasket.faraGoods[2].count = 0;

	result = faraGetDataReady(titleNo, 3);

	return result;
}
int customerMenuFara(void)
{
	int result = 0;

	if (setting.Fara > 0)
	{

		 switch (setting.Fara)
		 {

		 case 1: // Groceries
		 	customerMenuFaraGroceries();
		 	break;

		 case 2: // Dairies
		 	customerMenuFaraDairies();
		 	break;

		 case 3: // Protein
	     	customerMenuFaraProtein();
		 	break;
         case 4: // Protein
	     	customerMenuFaraFruit();
		 	break;
		 default:
		 	break;

	   } // switch (setting.Fara)

	} if (setting.Fara > 0)

	return result;
}
int FaraMenu(void)
{
	if (setting.Fara > 0)
	{
		int result = getPosStateFirst();

		if (result != SDK_OK)
		{
			return result;
		}

		return customerMenuFara();
	}
	return SDK_ERR;
}
//************************************************************************************************/
