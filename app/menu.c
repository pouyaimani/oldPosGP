/*
 ============================================================================
  menu.c
  Created on: Sep 06, 2024
  Author: Mo
 ============================================================================
 */
/**************************************************************************************/
#include "menu.h"
#include "crossCutting.h"
#include "display.h"
#include "libUi.h"
#include "messages.h"
/**************************************************************************************/

unsigned int getDefaultAlignment(void)
{
	return LV_ALIGN_TOP_RIGHT; // (setting.Language == 0) ? RDISP : LDISP;
}
void initMenuItem(int index, int titleId, int enabled, MenuItems *menuItem)
{
	memset(menuItem->title, 0x00, sizeof(menuItem->title));
	menuItem->index = index;
	getUiMessage(titleId, menuItem->title);
	menuItem->enabled = enabled;
	menuItem->code = 0;
	menuItem->price = 0;
	menuItem->align = LV_ALIGN_TOP_RIGHT;
}
void initMenuItemEx(int index, char *title, int enabled, int code, int align, MenuItems *menuItem)
{
	memset(menuItem->title, 0x00, sizeof(menuItem->title));
	menuItem->index = index;
	strcpy(menuItem->title, title);
	menuItem->enabled = enabled;
	menuItem->code = code;
	menuItem->price = 0;
	menuItem->align = align;
}
void initMenuItemExt(int index, char *title, int enabled, long price, long code, int align, MenuItems *menuItem)
{
	memset(menuItem->title, 0x00, sizeof(menuItem->title));
	menuItem->index = index;
	strcpy(menuItem->title, title);
	menuItem->enabled = enabled;
	menuItem->price = price;
	menuItem->code = code;
	menuItem->align = align;
}

void setMenuIndex(int index, char *mnuStr)
{
	char menuIdx[8] = {0};

	sprintf(menuIdx, "%d", index);
	pubReverseStr2(menuIdx, strlen(menuIdx), mnuStr);
	strcat(mnuStr, ". ");
}

int showMenu(int menuSize, MenuItems *menuItems, int selected, int titleNo)
{
	int result = 0;
	int i = 0;
	MenuItems activeMenuItems[MAX_ITEMS];
	int activeMenuSize = 0;
	int cursor = 0;
	int menuWindowSize = 6;
	unsigned int menuTimer = 1;
	int overtime = 30 * 1000;
	int tmpCursor = 0;
	int goon = 1;
	int veryFirstItemsCount = 0;
	int tpx = 0;
	int tpy = 0;
	int tpRes = tpOpen();

	memset(activeMenuItems, 0, sizeof(activeMenuItems));

	// drawHeaderIdEx(titleNo, FILE_BACK_EMPTY);

	createPageGeneric(BACKMENU, titleNo, -1, -1, "", "", "", 0, NULL);

	// cursor = selected;
	if (selected > 0)
	{
		cursor = selected - 1;
	}
	else
	{
		cursor = 0;
	}

	veryFirstItemsCount = lv_obj_get_child_cnt(lv_scr_act());
	TraceTxt("@(00)@ Items in the View [%d]@(00)@", veryFirstItemsCount);

	kbFlush();
	tpFlush();

	for (i = 0; i < menuSize; i++)
	{
		if (menuItems[i].enabled == TRUE)
		{

			activeMenuItems[activeMenuSize].index = menuItems[i].index;
			activeMenuItems[activeMenuSize].enabled = menuItems[i].enabled;
			strcpy(activeMenuItems[activeMenuSize].title, menuItems[i].title);
			activeMenuItems[activeMenuSize].code = menuItems[i].code;
			activeMenuItems[activeMenuSize].align = menuItems[i].align;

			if (activeMenuSize < menuWindowSize)
			{
				if (activeMenuSize == cursor)
				{
					scrPrintWithIndex(activeMenuSize + 1, 5, activeMenuItems[activeMenuSize].title, activeMenuSize + 1, activeMenuItems[activeMenuSize].align, FONT_L, getMenuColor());
				}
				else
				{
					scrPrintWithIndex(activeMenuSize + 1, 5, activeMenuItems[activeMenuSize].title, activeMenuSize + 1, activeMenuItems[activeMenuSize].align, FONT_L, FORE_COLOR);
				}

				// TraceTxt ("activeMenuSize [%d]", activeMenuSize);

			} // if (activeMenuSize < menuWindowSize)

			activeMenuSize += 1;

		} // if (menuItems[i].enabled == TRUE)

	} // for

	// scrBrushScreen();

	if (activeMenuSize == 0)
	{
		return -110;
	}

	sysTimerSet(menuTimer, overtime);
	while (goon)
	{
		int mykey = 0;

		mykey = pubKeyGet(FALSE);
		tpRes = tpRead(&tpx, &tpy);
		if (tpRes == SDK_TP_OK)
		{
			if ((tpx > 0) && (tpx < 320))
			{
				if ((tpy >= 34) && (tpy < 68))
				{
					if (activeMenuSize >= 1)
					{
						result = activeMenuItems[0].index;
						break;
					}
				}
				else if ((tpy >= 68) && (tpy < 102))
				{
					if (activeMenuSize >= 2)
					{
						result = activeMenuItems[1].index;
						break;
					}
				}
				else if ((tpy >= 102) && (tpy < 136))
				{
					if (activeMenuSize >= 3)
					{
						result = activeMenuItems[2].index;
						break;
					}
				}
				else if ((tpy >= 136) && (tpy < 170))
				{
					if (activeMenuSize >= 4)
					{
						result = activeMenuItems[3].index;
						break;
					}
				}
				else if ((tpy >= 170) && (tpy < 204))
				{
					if (activeMenuSize >= 5)
					{
						result = activeMenuItems[4].index;
						break;
					}
				}
				else if ((tpy >= 204) && (tpy < 240))
				{
					if (activeMenuSize >= 6)
					{
						result = activeMenuItems[5].index;
						break;
					}
				}

			} // if ((tpx > 0) && (tpx < 320))

		} // if (tpRes == SDK_TP_OK)
		else
		{
			result = 0;
		}

		// mykey = pubKeyGet(FALSE);
		if (mykey > 0)
		{

			// TraceTxt("++++ showMenu::showMenuRows::pubKeyGet[%d]activeMenuSize[%d]", mykey, activeMenuSize);

			//			menuTimer = sysTimerSet(menuTimer, overtime); // reset start timer

			switch (mykey)
			{
			case KEY_VALUE_ENTER:
			{
				result = activeMenuItems[cursor].index;
				goon = 0;
				break;
			}
			case KEY_VALUE_1:
			{
				if (activeMenuSize >= 1)
				{
					result = activeMenuItems[0].index;
					goon = 0;
				}
				break;
			}
			case KEY_VALUE_2:
			{
				if (activeMenuSize >= 2)
				{
					result = activeMenuItems[1].index;
					goon = 0;
				}
				break;
			}
			case KEY_VALUE_3:
			{
				if (activeMenuSize >= 3)
				{
					result = activeMenuItems[2].index;
					goon = 0;
				}
				break;
			}
			case KEY_VALUE_4:
			{
				if (activeMenuSize >= 4)
				{
					result = activeMenuItems[3].index;
					goon = 0;
				}
				break;
			}
			case KEY_VALUE_5:
			{
				if (activeMenuSize >= 5)
				{
					result = activeMenuItems[4].index;
					goon = 0;
				}
				break;
			}
			case KEY_VALUE_6:
			{
				if (activeMenuSize >= 6)
				{
					result = activeMenuItems[5].index;
					goon = 0;
				}
				break;
			}
			case KEY_VALUE_7:
			{
				if (activeMenuSize >= 7)
				{
					result = activeMenuItems[6].index;
					goon = 0;
				}
				break;
			}
			case KEY_VALUE_8:
			{
				if (activeMenuSize >= 8)
				{
					result = activeMenuItems[7].index;
					goon = 0;
				}
				break;
			}
			case KEY_VALUE_9:
			{
				if (activeMenuSize >= 9)
				{
					result = activeMenuItems[8].index;
					goon = 0;
				}
				break;
			}
			case KEY_VALUE_UP:
			{
				int prevCursor = cursor;

				cursor--;
				if (cursor < 0)
					cursor = activeMenuSize - 1;

				int currentPage = cursor / menuWindowSize;
				int prevPage = prevCursor / menuWindowSize;

				if (currentPage != prevPage && activeMenuSize > menuWindowSize)
				{
					TraceTxt("Page changed from %d to %d, cursor=%d", prevPage, currentPage, cursor);

					createPageGeneric(BACKMENU, titleNo, -1, -1, "", "", "", 0, NULL);

					int startItem = currentPage * menuWindowSize;
					int endItem = ((startItem + menuWindowSize) > activeMenuSize) ? activeMenuSize : (startItem + menuWindowSize);

					veryFirstItemsCount = lv_obj_get_child_cnt(lv_scr_act());
					TraceTxt("@(00)@ Items in the View [%d]@(00)@", veryFirstItemsCount);

					for (i = startItem; i < endItem; i++)
					{
						int displayIndex = i - startItem; // موقعیت نمایش (0-5)

						if (i == cursor)
						{
							scrPrintWithIndex(displayIndex + 1, 5, activeMenuItems[i].title,
											  i + 1, activeMenuItems[i].align, FONT_L, getMenuColor());
						}
						else
						{
							scrPrintWithIndex(displayIndex + 1, 5, activeMenuItems[i].title,
											  i + 1, activeMenuItems[i].align, FONT_L, FORE_COLOR);
						}
					}

					tmpCursor = cursor % menuWindowSize;
				}
				else
				{
					// همان صفحه - فقط تغییر رنگ
					int prevDisplayIndex = prevCursor % menuWindowSize;
					int currentDisplayIndex = cursor % menuWindowSize;

					TraceTxt("Same page navigation: prev=%d, current=%d", prevDisplayIndex, currentDisplayIndex);

					// پاک کردن highlight قبلی
					setTextColorWithIndex(prevDisplayIndex, veryFirstItemsCount, FORE_COLOR, 0);

					// اعمال highlight جدید
					setTextColorWithIndex(currentDisplayIndex, veryFirstItemsCount, getMenuColor(), 1);

					tmpCursor = currentDisplayIndex;
				}

				break;
			}

			case KEY_VALUE_DOWN:
			{
				// ذخیره cursor قبلی
				int prevCursor = cursor;

				cursor++;
				if (cursor >= activeMenuSize)
					cursor = 0;

				// محاسبه صفحه فعلی و قبلی
				int currentPage = cursor / menuWindowSize;
				int prevPage = prevCursor / menuWindowSize;

				// اگر صفحه تغییر کرده، نمایش مجدد
				if (currentPage != prevPage && activeMenuSize > menuWindowSize)
				{
					TraceTxt("Page changed from %d to %d, cursor=%d", prevPage, currentPage, cursor);

					// پاک کردن صفحه
					createPageGeneric(BACKMENU, titleNo, -1, -1, "", "", "", 0, NULL);

					// محاسبه محدوده آیتم‌های نمایشی
					int startItem = currentPage * menuWindowSize;
					int endItem = ((startItem + menuWindowSize) > activeMenuSize) ? activeMenuSize : (startItem + menuWindowSize);

					veryFirstItemsCount = lv_obj_get_child_cnt(lv_scr_act());
					TraceTxt("@(00)@ Items in the View [%d]@(00)@", veryFirstItemsCount);

					// نمایش آیتم‌های صفحه جدید
					for (i = startItem; i < endItem; i++)
					{
						int displayIndex = i - startItem; // موقعیت نمایش (0-5)

						if (i == cursor)
						{
							scrPrintWithIndex(displayIndex + 1, 5, activeMenuItems[i].title,
											  i + 1, activeMenuItems[i].align, FONT_L, getMenuColor());
						}
						else
						{
							scrPrintWithIndex(displayIndex + 1, 5, activeMenuItems[i].title,
											  i + 1, activeMenuItems[i].align, FONT_L, FORE_COLOR);
						}
					}

					tmpCursor = cursor % menuWindowSize;
				}
				else
				{
					// همان صفحه - فقط تغییر رنگ
					int prevDisplayIndex = prevCursor % menuWindowSize;
					int currentDisplayIndex = cursor % menuWindowSize;

					TraceTxt("Same page navigation: prev=%d, current=%d", prevDisplayIndex, currentDisplayIndex);

					// پاک کردن highlight قبلی
					setTextColorWithIndex(prevDisplayIndex, veryFirstItemsCount, FORE_COLOR, 0);

					// اعمال highlight جدید
					setTextColorWithIndex(currentDisplayIndex, veryFirstItemsCount, getMenuColor(), 1);

					tmpCursor = currentDisplayIndex;
				}

				break;
			}
			case KEY_VALUE_ESC:
			{
				result = -1;
				goon = 0;
				break;
			}
			case KEY_VALUE_CLEAR:
			{
				result = -1;
				goon = 0;
				break;
			}

			default:
			{
				break;
			}

			} // switch (mykey)

			// scrBrushScreen();
			// TraceTxt ("showMenu::EndOfWhile-----------------------------");

		} // if (kbHit() == 0)

		if (sysTimerCheck(menuTimer) <= 0)
		{
			TraceTxt("Timeout Expired!!!");
			result = -3;
			break;
		}

	} // while (goon)

	kbFlush();
	tpRes = tpClose();

	return result;
}

int showActivationMenu(int currentValue, int titleNo)
{
	int result = 0;
	MenuItems activationMenuItemArray[2];
	char msgText[64];
	char defaultCaption[128];
	int selected = 1;

	getUiMessage(174, msgText); // "Disable"
	if (currentValue == 0)
	{
		snprintf(defaultCaption, sizeof(defaultCaption), "[*] %s", msgText);
		selected = 1;
	}
	else
	{
		snprintf(defaultCaption, sizeof(defaultCaption), "%s", msgText);
	}
	initMenuItemEx(1, defaultCaption, TRUE, 0, getDefaultAlignment(), &activationMenuItemArray[0]);

	getUiMessage(173, msgText); // "Enable"
	if (currentValue != 0)
	{
		snprintf(defaultCaption, sizeof(defaultCaption), "[*] %s", msgText);
		selected = 2;
	}
	else
	{
		snprintf(defaultCaption, sizeof(defaultCaption), "%s", msgText);
	}
	initMenuItemEx(2, defaultCaption, TRUE, 0, getDefaultAlignment(), &activationMenuItemArray[1]);

	result = showMenu(LENSTRUCT(activationMenuItemArray), activationMenuItemArray, selected, titleNo);

	if (result <= 0)
	{
		createPageGeneric(BACKEMPTY, titleNo, 103, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
	}

	return result;
}
int showConnectionMenu(int currentValue, int titleNo)
{
	int result = 0;
	MenuItems ConnectionTypeMenuItemArray[2];
	char oPerator[128];
	int selected = 1;

	// ------------------------------------------------------------
	memset(oPerator, 0x00, sizeof(oPerator));
	getUiMessage(206, (char *)oPerator); // GPRS
	if (currentValue == 0)
		strcat(oPerator, " * ");
	initMenuItemEx(1, oPerator, TRUE, 0, LV_ALIGN_TOP_RIGHT, &ConnectionTypeMenuItemArray[0]);

	memset(oPerator, 0x00, sizeof(oPerator));
	getUiMessage(205, (char *)oPerator); // WiFi
	if (strlen(setting.wifiApInfo.mSsid) > 0)
	{
		char opName[128];
		memset(opName, 0x00, sizeof(opName));
		strcpy(opName, opName);

		strcat(oPerator, " - ");
		strcat(oPerator, setting.wifiApInfo.mSsid);
	}
	if (currentValue != 0)
	{
		strcat(oPerator, " * ");
		selected = 2;
	}
	initMenuItemEx(2, oPerator, TRUE, 0, LV_ALIGN_TOP_RIGHT, &ConnectionTypeMenuItemArray[1]);
	// ------------------------------------------------------------
	result = showMenu(LENSTRUCT(ConnectionTypeMenuItemArray), ConnectionTypeMenuItemArray, selected, titleNo);
	// ------------------------------------------------------------

	if (result <= 0) // Cancel Key Pressed Or Timeout
	{
		createPageGeneric(BACKEMPTY, titleNo, 103, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		// drawPageId(titleNo, 103/*Operation Canceled*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
	}

	return result;
}
int showSimIndexMenu(int currentValue, int titleNo)
{
	int result = 0;
	MenuItems activationMenuItemArray[2];
	char defaultCaption[128];
	int selected = 1;

	memset(defaultCaption, 0x00, sizeof(defaultCaption));
	getUiMessage(250, defaultCaption); // First SimCard
	if (currentValue == GPRS_SIM_1)
		strcat(defaultCaption, " * ");
	initMenuItemEx(1, defaultCaption, TRUE, 0, getDefaultAlignment(), &activationMenuItemArray[0]);

	memset(defaultCaption, 0x00, sizeof(defaultCaption));
	getUiMessage(444, defaultCaption); // Second SimCard
	if (currentValue == GPRS_SIM_2)
	{
		selected = 2;
	}
	initMenuItemEx(2, defaultCaption, TRUE, 0, getDefaultAlignment(), &activationMenuItemArray[1]);

	result = showMenu(LENSTRUCT(activationMenuItemArray), activationMenuItemArray, selected, titleNo); // ...
	if (result <= 0)																				   // Cancel Key Pressed Or Timeout
	{
		createPageGeneric(BACKEMPTY, titleNo, 103, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		// drawPageId(titleNo, 103, FILE_BACK_BUTTON, MESSAGE_TIMEOUT); // Operation Canceled
	}

	return result - 1;
}
int showTrxFilterMenu(int titleNo)
{
	int result = 0;
	MenuItems merchantReportTrxTypeMenuItemArray[5];
	initMenuItem(1, 389, TRUE, &merchantReportTrxTypeMenuItemArray[0]); // All Transactions
	initMenuItem(2, 3, TRUE, &merchantReportTrxTypeMenuItemArray[1]);	// Purchase
	initMenuItem(3, 56, TRUE, &merchantReportTrxTypeMenuItemArray[2]);	// Bill Payment
	initMenuItem(4, 467, TRUE, &merchantReportTrxTypeMenuItemArray[3]); // Topup
	initMenuItem(5, 468, TRUE, &merchantReportTrxTypeMenuItemArray[4]); // Voucher
	result = showMenu(LENSTRUCT(merchantReportTrxTypeMenuItemArray), merchantReportTrxTypeMenuItemArray, -1, titleNo);
	if (result <= 0) // Cancel Key Pressed Or Timeout
	{
		// ToDo : drawPageId(titleNo, 103/*OperationCanceled*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
		createPageGeneric(BACKEMPTY, titleNo, 103, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
	}

	return result;
}
int showTrxFilterMenuRePrint(int titleNo)
{
	int result = 0;
	MenuItems merchantReportTrxTypeMenuItemArray[8];
	initMenuItem(1, 389, TRUE, &merchantReportTrxTypeMenuItemArray[0]); // All Transactions
	initMenuItem(2, 3, TRUE, &merchantReportTrxTypeMenuItemArray[1]);	// Purchase
	initMenuItem(3, 56, TRUE, &merchantReportTrxTypeMenuItemArray[2]);	// Bill Payment
	initMenuItem(4, 65, TRUE, &merchantReportTrxTypeMenuItemArray[3]);	// Topup
	initMenuItem(5, 64, TRUE, &merchantReportTrxTypeMenuItemArray[4]);	// Voucher
	initMenuItem(6, 304, TRUE, &merchantReportTrxTypeMenuItemArray[5]); // STAN based
	initMenuItem(7, 303, TRUE, &merchantReportTrxTypeMenuItemArray[6]); // RRN based
	if(setting.Fara == 1)
		initMenuItem(8, 617, TRUE, &merchantReportTrxTypeMenuItemArray[7]); // FARA
	else
		initMenuItem(8, 617, FALSE, &merchantReportTrxTypeMenuItemArray[7]); // FARA


	result = showMenu(LENSTRUCT(merchantReportTrxTypeMenuItemArray), merchantReportTrxTypeMenuItemArray, -1, titleNo);
	if (result <= 0) // Cancel Key Pressed Or Timeout
	{
		// ToDo : drawPageId(titleNo, 103/*OperationCanceled*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
		createPageGeneric(BACKEMPTY, titleNo, 103, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
	}

	return result;
}

int showWifiApMenu(WifiAPInfo *apInfos, int apNum, int selected, int titleNo)
{
	int result = 0;
	int i = 0;
	MenuItems apInfosMenuItemArray[MAX_ITEMS];

	for (i = 0; i < apNum; i++)
	{
		if (strlen(apInfos[i].mSsid) == 0)
		{
			continue; 
		}
		initMenuItemEx(i + 1, apInfos[i].mSsid, TRUE, apInfos[i].mSecMode, getDefaultAlignment(), &apInfosMenuItemArray[i]);
	}
	result = showMenu(LENSTRUCT(apInfosMenuItemArray), apInfosMenuItemArray, selected, titleNo);
	if (result <= 0)
	{
		createPageGeneric(BACKEMPTY, titleNo, 103, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
	}

	return result;
}
int showBillInputTypeMenu(int titleNo)
{
	int result = 0;
	MenuItems billInputTypeMenuItemArray[3];
	char defaultCaption[128];

	memset(defaultCaption, 0x00, sizeof(defaultCaption));
	getUiMessage(335, defaultCaption); // Manual Input
	initMenuItemEx(1, defaultCaption, TRUE, 0, getDefaultAlignment(), &billInputTypeMenuItemArray[0]);

	memset(defaultCaption, 0x00, sizeof(defaultCaption));
	getUiMessage(336, defaultCaption); // Barcode Reader
	initMenuItemEx(2, defaultCaption, TRUE, 0, getDefaultAlignment(), &billInputTypeMenuItemArray[1]);

	memset(defaultCaption, 0x00, sizeof(defaultCaption));
	getUiMessage(363, defaultCaption); // Qrcode Reader
	initMenuItemEx(3, defaultCaption, TRUE, 0, getDefaultAlignment(), &billInputTypeMenuItemArray[2]);

	result = showMenu(LENSTRUCT(billInputTypeMenuItemArray), billInputTypeMenuItemArray, -1, titleNo); // ...
	if (result <= 0)																				   // Cancel Key Pressed Or Timeout
	{
		createPageGeneric(BACKEMPTY, titleNo, 103, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		// drawPageId(titleNo, 103, FILE_BACK_BUTTON, MESSAGE_TIMEOUT); // Operation Canceled
	}

	return result;
}
int showSoundVolumeMenu(int currentValue, int titleNo)
{
	int result = 0;
	MenuItems sounfVolumeMenuItemArray[7];
	int i = 0;
	char volume[128] = {0};
	getUiMessage(213, volume);
	for (i = 0; i < 7; i++)
	{
		char defaultCaption[128] = {0};
		memset(defaultCaption, 0x00, sizeof(defaultCaption));
		sprintf(defaultCaption, "%s %d %s", volume, i, (i == currentValue) ? " * " : "");
		initMenuItemEx(i + 1, defaultCaption, TRUE, 0, getDefaultAlignment(), &sounfVolumeMenuItemArray[i]);
	}
	result = showMenu(LENSTRUCT(sounfVolumeMenuItemArray), sounfVolumeMenuItemArray, currentValue + 1, titleNo); // ...
	TraceTxt("[%d] = showSoundVolumeMenu()", result);
	if (result < 0) // Cancel Key Pressed Or Timeout
	{
		createPageGeneric(BACKBUTTON, titleNo, 103, -1, "", "", "", INPUT_TIMEOUT, NULL);
		// drawPageId(titleNo, 103/*Operation Canceled*/, FILE_BACK_BUTTON, MESSAGE_TIMEOUT);
	}
	return result;
}
int showScreenLightMenu(int currentValue, int titleNo)
{
	int result = 0;
	MenuItems screenLight[5];
	int i = 0;
	char msgText[64] = {0};
	char defaultCaption[128];

	getUiMessage(502, msgText); // "Light"

	for (i = 1; i <= 5; i++)
	{
		if (i == currentValue)
			snprintf(defaultCaption, sizeof(defaultCaption), "[*] %s %d", msgText, i);
		else
			snprintf(defaultCaption, sizeof(defaultCaption), "%s %d", msgText, i);

		initMenuItemEx(i, defaultCaption, TRUE, 0, getDefaultAlignment(), &screenLight[i - 1]);
	}

	result = showMenu(LENSTRUCT(screenLight), screenLight, currentValue, titleNo);

	if (result < 0)
	{
		createPageGeneric(BACKEMPTY, titleNo, 103, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
	}

	return result;
}
int showBillTypeMenu(int currentValue, int titleNo)
{
	int result = 0;
	MenuItems activationMenuItemArray[2];
	char defaultCaption[128];
	int selected = 1;

	memset(defaultCaption, 0x00, sizeof(defaultCaption));
	getUiMessage(471, defaultCaption); // BILL_ONE_STEP
	if (currentValue == 0)
		strcat(defaultCaption, " * ");
	initMenuItemEx(1, defaultCaption, TRUE, 0, getDefaultAlignment(), &activationMenuItemArray[0]);

	memset(defaultCaption, 0x00, sizeof(defaultCaption));
	getUiMessage(472, defaultCaption); // BILL_TWO_STEP
	if (currentValue != 0)
	{
		strcat(defaultCaption, " * ");
		selected = 2;
	}
	initMenuItemEx(2, defaultCaption, TRUE, 0, getDefaultAlignment(), &activationMenuItemArray[1]);

	result = showMenu(LENSTRUCT(activationMenuItemArray), activationMenuItemArray, selected, titleNo); // ...
	if (result < 0)																					   // Cancel Key Pressed Or Timeout
	{
		// ToDo : drawPageId(titleNo, 103, FILE_BACK_BUTTON, MESSAGE_TIMEOUT); // Operation Canceled
		createPageGeneric(BACKEMPTY, titleNo, 103, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
	}

	return result;
}
