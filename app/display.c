/*
 ============================================================================
  display.c
  Created on: Sep 08, 2024
  Author: Mo
 ============================================================================
 */
/**************************************************************************************/
#include "display.h"
#include "crossCutting.h"
#include "statusBar.h"
#include "messages.h"
#include "libUi.h"
#include "business_common.h"
/**************************************************************************************/
#define MCU_BASE_ADDR    0x1000000
extern FaraBasket faraBasket;

/**************************************************************************************/
lv_color_t getTitleColor(void)
{
	lv_color_t _color ;

	_color = VIOLET_COLOR;

	return _color;
}
lv_color_t getMenuColor(void)
{
	lv_color_t _color = DGREEN_COLOR;
	return _color;
}
lv_color_t getTitleForeColor(void)
{
	lv_color_t _color = FORE_COLOR;

	_color = BACK_COLOR;

	
	return _color;
}
//=================================================================================================
int lcdPrintId(int row, int col, int msgId, int align, lv_font_t *font, lv_color_t fgcolor)
{
	char msg[128] = { 0 };
	getUiMessage(msgId, msg);
	scrPrintTransparent(row, col, msg, align, font, fgcolor);
}
//=================================================================================================
void drawHeader(char* title)
{
	scrClearScreen();
	// scrPrint(TITLE_ROW, 0, title, LV_ALIGN_TOP_MID, FONT_L, getTitleColor(), getTitleForeColor());
	uiStBarRefreshTitle(title);
	lv_timer_handler();	// Update UI for example StatusBar
	TraceTxt("PrintScreen in drawHeader::title[%s]", title);
}
void drawHeaderId(int titleId)
{
	char title[128] = { 0 };
	getUiMessage(titleId, title);
	drawHeader(title);
}
void drawHeaderEx(char* title, const void *back)
{
	scrClearScreen();
	//scrShowPicture(back, 0, 0, 0);
	// scrPrintTransparent(TITLE_ROW, 0, title, LV_ALIGN_TOP_MID, FONT_L, getTitleForeColor());
	createPageGeneric(BACKMENU, -1, -1 , -1, "", "", "", 0, NULL);
	uiStBarRefreshTitle(title);
	lv_timer_handler();	// Update UI for example StatusBar
	TraceTxt("PrintScreen in drawHeaderEx::title[%s]", title);
}
void drawHeaderIdEx(int titleId, const void *back)
{
	char title[128] = { 0 };
	getUiMessage(titleId, title);
	drawHeaderEx(title, back);
}
//************************************************************************************************/
int drawPage (char *title, char *msg, const void *back, int timeout)
{
	int key = KEY_VALUE_ENTER;
	drawHeaderEx(title, back);
	scrPrintTransparent(SEC_MSG_ROW, 0, msg, LV_ALIGN_TOP_MID, FONT_M, FORE_COLOR);
	if (timeout > 0)
		key = kbWaitEnterAndEscKey(timeout);
  	return key;
}
int drawPageId (int titleId, int msgId, const void *back, int timeout)
{
	char title[128] = { 0 };
	char msg[128] = { 0 };
	int key = KEY_VALUE_ENTER;

	getUiMessage(titleId, title);
	getUiMessage(msgId, msg);
	key = drawPage(title, msg, back, timeout);
  	return key;
}
int drawPage2 (char *title, char *msg1, char *msg2, const void *back, int timeout)
{
	int key = KEY_VALUE_ENTER;
	drawHeaderEx(title, back);
	scrPrintTransparent(FIRST_MSG_ROW, 0, msg1, LV_ALIGN_TOP_MID, FONT_M, getMenuColor());
	scrPrintTransparent(SEC_MSG_ROW, 0, msg2, LV_ALIGN_TOP_MID, FONT_M, FORE_COLOR);
	if (timeout > 0)
		key = kbWaitEnterAndEscKey(timeout);
  	return key;
}
int drawPageId2 (int titleId, int msgId1, int msgId2, const void *back, int timeout)
{
	char title[128] = { 0 };
	char msg1[128] = { 0 };
	char msg2[128] = { 0 };
	int key = KEY_VALUE_ENTER;

	getUiMessage(titleId, title);
	getUiMessage(msgId1, msg1);
	getUiMessage(msgId2, msg2);
	key = drawPage2(title, msg1, msg2, back, timeout);
  	return key;
}
int drawPageIdx (int titleId, int msgId, int msgIdx, const char *back, int timeout)
{
	char title[128] = { 0 };
	char msg[128] = { 0 };
	char msg2[128] = { 0 };
	int key = KEY_VALUE_ENTER;

	getUiMessage(titleId, title);
	getUiMessage(msgId, msg);
	getUiMessage(msgIdx, msg2);

	drawHeaderEx(title, back);
	scrPrintTransparent(SEC_MSG_ROW, 0, msg, LV_ALIGN_TOP_MID, FONT_M, FORE_COLOR);
	scrPrintTransparent(THIRD_MSG_ROW, 0, msg2, LV_ALIGN_TOP_MID, FONT_M, FORE_COLOR);
	if (timeout > 0)
		key = kbWaitEnterAndEscKey(timeout);

	return key;
}
int drawPageR (char *title, char *msg, int row, const void *back, int timeout)
{
	int key = KEY_VALUE_ENTER;
	drawHeaderEx(title, back);
	scrPrintTransparent(row, 0, msg, LV_ALIGN_TOP_MID, FONT_M, FORE_COLOR);
	if (timeout > 0)
		key = kbWaitEnterAndEscKey(timeout);
  	return key;
}
int drawPageIdR (int titleId, int msgId, int row, const void *back, int timeout)
{
	char title[128] = { 0 };
	char msg[128] = { 0 };
	int key = KEY_VALUE_ENTER;

	getUiMessage(titleId, title);
	getUiMessage(msgId, msg);
	key = drawPageR(title, msg, row, back, timeout);
  	return key;
}
int drawPageC (char *title, char *msg, lv_color_t fgcolor, const void *back, int timeout)
{
	int key = KEY_VALUE_ENTER;
	drawHeaderEx(title, back);
	scrPrintTransparent(SEC_MSG_ROW, 0, msg, LV_ALIGN_TOP_MID, FONT_M, fgcolor);
	if (timeout > 0)
		key = kbWaitEnterAndEscKey(timeout);
  	return key;
}
int drawPageIdC (int titleId, int msgId, lv_color_t fgcolor, const void *back, int timeout)
{
	char title[128] = { 0 };
	char msg[128] = { 0 };
	int key = KEY_VALUE_ENTER;

	getUiMessage(titleId, title);
	getUiMessage(msgId, msg);
	key = drawPageC(title, msg, fgcolor, back, timeout);
  	return key;
}
int drawPageLoading (int titleId, int msgId, const char *back, int timeout)
{
	char title[128] = { 0 };
	char msg[128] = { 0 };
	int key = KEY_VALUE_ENTER;

	getUiMessage(titleId, title);
	drawHeaderEx(title, back);

	getUiMessage(msgId, msg);
	scrPrintTransparent(BUTTONS_ROW, 0, msg, LV_ALIGN_TOP_MID, FONT_M, getTitleForeColor());

 	if (timeout > 0)
		key = kbWaitKeys(KEY_VALUE_ENTER|KEY_VALUE_ESC, timeout);
 	return key;
}
//************************************************************************************************/
void create_speaker_icon(lv_obj_t *parent) {
    // Create main container with rounded corners
    lv_obj_t *cont = lv_obj_create(parent);
    lv_obj_set_size(cont, 30, 30);
    lv_obj_set_style_bg_color(cont, lv_color_hex(0x1c9d98), 0); // Teal background
    lv_obj_set_style_radius(cont, 4, 0);
    lv_obj_set_style_border_width(cont, 0, 0);
    lv_obj_set_style_shadow_width(cont, 5, 0);
    lv_obj_set_style_shadow_color(cont, lv_color_hex(0x108880), 0); // Darker teal for shadow
    lv_obj_set_style_shadow_ofs_x(cont, 1, 0);
    lv_obj_set_style_shadow_ofs_y(cont, 1, 0);
    lv_obj_center(cont);
    
    // ======= RIGHT SIDE: SPEAKER BOX =======
    // Speaker box (right side of the icon)
    lv_obj_t *speaker_box = lv_obj_create(cont);
    lv_obj_set_size(speaker_box, 9, 14);  // Slightly smaller for better spacing
    lv_obj_set_style_bg_color(speaker_box, lv_color_hex(0x00e676), 0); // Bright green
    lv_obj_set_style_radius(speaker_box, 1, 0);
    lv_obj_set_style_border_width(speaker_box, 1, 0);
    lv_obj_set_style_border_color(speaker_box, lv_color_hex(0x00c066), 0); // Slightly darker green border
    lv_obj_align(speaker_box, LV_ALIGN_RIGHT_MID, -3, 0); // Right side position with more margin
    
    // Speaker grille lines (horizontal lines in the box) - just 2 for cleaner look
    for (int i = 0; i < 2; i++) {
        lv_obj_t *grille_line = lv_obj_create(cont);
        lv_obj_set_size(grille_line, 5, 1);
        lv_obj_set_style_bg_color(grille_line, lv_color_hex(0x00c066), 0); // Darker green for contrast
        lv_obj_set_style_border_width(grille_line, 0, 0);
        lv_obj_align(grille_line, LV_ALIGN_RIGHT_MID, -5, -3 + (i * 6)); // Better spacing between lines
    }
    
    // ======= CENTER: SPEAKER CONE (pointing left) =======
    // Simplified cone with clearer shape
    lv_obj_t *cone = lv_obj_create(cont);
    lv_obj_set_size(cone, 8, 14);  // Narrower and smaller for better spacing
    lv_obj_set_style_bg_color(cone, lv_color_hex(0x00e676), 0); // Bright green
    lv_obj_set_style_radius(cone, 0, 0);  // No rounded corners
    lv_obj_set_style_border_width(cone, 1, 0);
    lv_obj_set_style_border_color(cone, lv_color_hex(0x00c066), 0);
    
    // Transform to create a triangle effect pointing left
    lv_obj_set_style_transform_width(cone, 6, 0);  // Widen on one side
    lv_obj_set_style_transform_pivot_x(cone, 0, 0);  // Set pivot for transform
    
    // Position in center with space between speaker box
    lv_obj_align(cone, LV_ALIGN_CENTER, -1, 0);
    
    // ======= LEFT SIDE: SOUND WAVES (only 2) =======
    // First sound wave (closer to cone)
    lv_obj_t *wave1 = lv_obj_create(cont);
    lv_obj_set_size(wave1, 2, 10);  // Smaller for better visibility
    lv_obj_set_style_bg_color(wave1, lv_color_hex(0x00e676), 0); // Bright green
    lv_obj_set_style_radius(wave1, 2, 0); // Rounded edges
    lv_obj_set_style_border_width(wave1, 0, 0);
    lv_obj_align(wave1, LV_ALIGN_LEFT_MID, 3, 0);  // More margin from left
    
    // Second sound wave (further from cone)
    lv_obj_t *wave2 = lv_obj_create(cont);
    lv_obj_set_size(wave2, 2, 16);  // Larger than first wave
    lv_obj_set_style_bg_color(wave2, lv_color_hex(0x00e676), 0); // Bright green
    lv_obj_set_style_radius(wave2, 2, 0); // Rounded edges
    lv_obj_set_style_border_width(wave2, 0, 0);
    lv_obj_align(wave2, LV_ALIGN_LEFT_MID, 7, 0);  // More space between waves
    
    // Add a highlight effect at the top to give it a glossy look
    lv_obj_t *highlight = lv_obj_create(cont);
    lv_obj_set_size(highlight, 26, 2);  // Smaller for subtlety
    lv_obj_set_style_bg_color(highlight, lv_color_hex(0xFFFFFF), 0); // White
    lv_obj_set_style_bg_opa(highlight, 20, 0); // 20% opacity (more subtle)
    lv_obj_set_style_radius(highlight, 2, 0);
    lv_obj_set_style_border_width(highlight, 0, 0);
    lv_obj_align(highlight, LV_ALIGN_TOP_MID, 0, 2);
}
void drawSplash(void)
{

	char merchantName[128] = { 0 };
	char dateTime[64] = { 0 };
	char weekDay[128] = { 0 };
	lv_color_t _color = FORE_COLOR;

	_color = BACK_COLOR;


	// // 1
	// scrClearScreen();
	//scrShowPicture(FILE_SPLASH, 0, 0, 0);

	// // 2
	memset (dateTime, 0x00, sizeof(dateTime));
	memset (weekDay, 0x00, sizeof(weekDay));
	dtGetDateTimeWeekDayPersian(dateTime, weekDay, 0);
	dateTime[10-2] = 0x00; // discard time  // remove 14
	strcat (weekDay, " - ");
	strcat (weekDay, dateTime);
	// uiStBarRefreshTitle(weekDay);
	// lv_timer_handler();

	drawHeaderEx(weekDay, FILE_SPLASH);

	// lv_obj_t *charg = lv_img_create(lv_disp_get_layer_top(NULL));
    // lv_img_set_src(charg, FILE_BACK_CHARGE);
    // lv_obj_align(charg, LV_ALIGN_TOP_RIGHT, 0, 50);
    // lv_obj_add_flag(charg, LV_OBJ_FLAG_HIDDEN);


	// 3
	TraceTxt("****************************************************");
	TraceTxt("config.MerchantName(%d) ==> [%s]", strlen(config.MerchantName), config.MerchantName);
	TraceTxt("****************************************************");
	memset (merchantName, 0x00, sizeof(merchantName));
	if (strlen(config.MerchantName) <= 0)
	{
		getUiMessage(371, config.MerchantName);
		pubSaveSetting();
	}
	memcpy (merchantName, config.MerchantName, strlen(config.MerchantName));
	TraceTxt("drawSplash::strlen(%s) <=> [%d]", merchantName, strlen(merchantName));
	// if (strlen(merchantName) >= 40) // uiMaxCharNums)
	{
		scrPrintTransparent(BUTTONS_ROW, 0, merchantName,  LV_ALIGN_TOP_MID, FONT_S, _color);
	}
	// else
	// {
	// 	scrPrintTransparent(BUTTONS_ROW, 0, merchantName,  LV_ALIGN_TOP_MID, FONT_M, _color);
	// }

	//lv_obj_t *scr = lv_scr_act();
    
    // Create the speaker icon
    //create_speaker_icon(scr);


}
//************************************************************************************************/
static void pubEditCellphon(char *orgStr, int len, char *dstStr)
{
	int pos1 = 4;
	int pos2 = 7;


	if (len > 7)
	{
		memcpy (dstStr, orgStr, pos1);
		strcat (dstStr, "-");
		memcpy (dstStr+pos1+1, orgStr+pos1, (len>pos2?pos2:len)-pos1);
		strcat (dstStr, "-");
		strcat (dstStr, orgStr+pos2);
	}
	else if (len > 4)
	{
		memcpy (dstStr, orgStr, pos1);
		strcat (dstStr, "-");
		memcpy (dstStr+pos1+1, orgStr+pos1, len-pos1);
	}
	else
	{
		strcpy (dstStr, orgStr);
	}
}
static void pubEditDate(char *orgStr, int len, char *dstStr)
{
	int pos1 = 4;
	int pos2 = 6;


	if (strlen(orgStr) > 6)
	{
		memcpy (dstStr, orgStr, pos1);
		strcat (dstStr, "/");
		memcpy (dstStr+pos1+1, orgStr+pos1, (strlen(orgStr)>pos2?pos2:strlen(orgStr))-pos1);
		strcat (dstStr, "/");
		strcat (dstStr, orgStr+pos2);
	}
	else if (strlen(orgStr) > 4)
	{
		memcpy (dstStr, orgStr, pos1);
		strcat (dstStr, "/");
		memcpy (dstStr+pos1+1, orgStr+pos1, strlen(orgStr)-pos1);
	}
	else
	{
		strcpy (dstStr, orgStr);
	}
}
static void pubEditTime(char *orgStr, int len, char *dstStr)
{
	int pos1 = 2;
	int pos2 = 4;


	if (strlen(orgStr) > 4)
	{
		memcpy (dstStr, orgStr, pos1);
		strcat (dstStr, ":");
		memcpy (dstStr+pos1+1, orgStr+pos1, (strlen(orgStr)>pos2?pos2:strlen(orgStr))-pos1);
		strcat (dstStr, ":");
		strcat (dstStr, orgStr+pos2);
	}
	else if (strlen(orgStr) > 2)
	{
		memcpy (dstStr, orgStr, pos1);
		strcat (dstStr, ":");
		memcpy (dstStr+pos1+1, orgStr+pos1, strlen(orgStr)-pos1);
	}
	else
	{
		strcpy (dstStr, orgStr);
	}
}
static lv_obj_t *inputLabel = NULL;
static int showInputDataSimple(char *pStrDisp, int len, int siDispRow, MaskType maskType)
{
	char strDisp[32] = { 0 };

	switch (maskType)
	{
		case MT_PASSWORD:
		{
			int i = 0;
			for (i=0; i<len; i++)
				strDisp[i] = '*';

			break;
		}
		case MT_PRICE:
		{
			pubSplitAmount(pStrDisp, ',', strDisp);
			break;
		}
		case MT_CELLPHON:
		{
			pubEditCellphon(pStrDisp, len, strDisp);
			break;
		}
		case MT_DATE:
		{
			pubEditDate(pStrDisp, len, strDisp);
			break;
		}
		case MT_TIME:
		{
			pubEditTime(pStrDisp, len, strDisp);
			break;
		}

		case MT_NONE:
		default:
		{
			memcpy (strDisp, pStrDisp, len);
			break;
		}

	}

	// scrDrawRect(10, siDispRow*ROW_HEIGHT, 300, ROW_HEIGHT+5, FONT_L, getMenuColor(), FORE_COLOR, strDisp);
	if (inputLabel == NULL)
		inputLabel = scrDrawRect(10, siDispRow*ROW_HEIGHT, 300, ROW_HEIGHT+5, FONT_L, getMenuColor(), FORE_COLOR, strDisp);
	else
		scrUpdateRectText(inputLabel, FORE_COLOR, strDisp);

	return SDK_OK;
}
static int showInputDataPurchaseId(char *pStrDisp, int len, int siDispRow)
{
	char strDisp[32] = { 0 };

	memcpy (strDisp, pStrDisp, len);

	if (inputLabel == NULL)
		inputLabel = scrDrawRect(10, (siDispRow-1)*ROW_HEIGHT, 300, (ROW_HEIGHT*2)+5, FONT_L, getMenuColor(), FORE_COLOR, strDisp);
	else
		scrUpdateRectText(inputLabel, FORE_COLOR, strDisp);

	return SDK_OK;
}
static int showInputData(char *pStrDisp, int len, int siDispRow, MaskType maskType)
{
	if (maskType == MT_PURCHASE_ID)
		showInputDataSimple(pStrDisp, len, siDispRow, maskType); // showInputDataPurchaseId(pStrDisp, len, siDispRow);
	else
		showInputDataSimple(pStrDisp, len, siDispRow, maskType);
}
int getString(int row, int minLen, int maxLen, int timeout, MaskType maskType, char *data, int *len)
{
	int result = SDK_OK;
	char tmpData[128] = { 0 };
	int counter = 0;
	int myKey;
	int inputTimer = 6;
	int minCounter = 0;

	if (*len > 0)
	{
		strcpy (tmpData, data);
		counter = *len;
	}
	inputLabel = NULL;
	showInputData(tmpData, strlen(tmpData), row, maskType);
	sysTimerSet(inputTimer, timeout);

	myKey = kbWaitAnyKey(1000);
	while (1)
	{

		if (myKey == KEY_VALUE_ESC)
		{
			break;
		}

		else if (myKey == KEY_VALUE_ENTER)
		{
			if (counter >= minLen)
			{
				break;
			}
			else
			{
				sdkSysBeepOnce();
			}
		}

		else if (myKey == KEY_VALUE_CLEAR)
		{
			counter--;
			if (maskType == MT_IP_ADDRESS)
			{
				if (counter%4 == 0)
					counter--;
				if (counter<0)
					counter = 0;
				tmpData[counter] = 0x00;

			}
			else
			{
				if (counter < minCounter)
					counter = minCounter;
				tmpData[counter] = '\0';
				TraceTxt("********************* CLEAR *********************");
			}
			showInputData(tmpData, strlen(tmpData), row, maskType);
		}

		else if ((myKey >= KEY_VALUE_0) && (myKey <= KEY_VALUE_9) && (counter <= maxLen - 1))
		{


			if (maskType == MT_IP_ADDRESS)
			{
				if (counter % 4 == 3)
				{
					tmpData[counter] = '.';
					counter++;
				}
				if (counter%4 == 0)
				{
					if (myKey > KEY_VALUE_2)
					{
						result = -1;
					}
					else
					{
						result = 0;
						tmpData[counter] = myKey;
						counter++;
					}
				}
				else if (counter%4 == 1)
				{
					int temp = (tmpData[counter-1]-0x30)*100 + (myKey-0x30)*10 + 0;
					if (temp > 250)
					{
						result = -1;
					}
					else
					{
						result = 0;
						tmpData[counter] = myKey;
						counter++;
					}
				}
				else if (counter%4 == 2)
				{
					int temp = (tmpData[counter-2]-0x30)*100 + (tmpData[counter-1]-0x30)*10 + (myKey-0x30);
					if (temp > 254)
					{
						result = -1;
					}
					else
					{
						result = 0;
						tmpData[counter] = myKey;
						counter++;
					}
				}
				else
				{
					tmpData[counter] = myKey;
				}

			}
			else if (maskType == MT_DATE)
			{
				int month = 0;
				int day = 0;

				if (counter == 0)
				{
					if (myKey >= KEY_VALUE_2) {
						result = -1;
					} else {
						result = 0;
						tmpData[counter] = myKey;
						counter++;
					}
				}
				else if (counter == 4)
				{
					if (myKey > KEY_VALUE_1) {
						result = -1;
					} else {
						result = 0;
						tmpData[counter] = myKey;
						counter++;
					}
				}
				else if (counter == 5) //
				{
					month = (tmpData[counter - 1] - 0x30) * 10 + (myKey - 0x30);
					if ((month > 12) || (month < 1)) {
						result = -1;
					} else {
						result = 0;
						tmpData[counter] = myKey;
						counter++;
					}
				}
				else if (counter == 6)
				{
					if (myKey > KEY_VALUE_3) {
						result = -1;
					} else {
						result = 0;
						tmpData[counter] = myKey;
						counter++;
					}
				} else if (counter == 7) {
					month = (tmpData[4] - 0x30) * 10 + (tmpData[5] - 0x30);
					day = (tmpData[counter - 1] - 0x30) * 10 + (myKey - 0x30);
					TraceTxt("@(00)@ +++++++++++ month [%d] day[%d] +++++++++++ @(00)@", month, day);
					if ((day > 31) || (day < 1)) {
						result = -1;
					} else if ((month == 12) && (day == 31)) {
						result = -1;
					} else {
						result = 0;
						tmpData[counter] = myKey;
						counter++;
					}
				} else {
					result = 0;
					tmpData[counter] = myKey;
					counter++;
				}

			}
			else if (maskType == MT_TIME)
			{
				int temp = 0;

				TraceTxt("******* @(00)@ counter[%d] tmpData[%s] @(00)@ *******", counter, tmpData);

				if (counter == 0)
				{
					if (myKey > KEY_VALUE_2) {
						result = -1;
					} else {
						result = 0;
						tmpData[counter] = myKey;
						counter++;
					}
				}
				else if (counter == 1)
				{
					temp = (tmpData[counter - 1] - 0x30) * 10 + (myKey - 0x30);
					if (temp >= 24) {
						result = -1;
					} else {
						result = 0;
						tmpData[counter] = myKey;
						counter++;
					}
				} else if (counter == 2) {
					if (myKey > KEY_VALUE_5) {
						result = -1;
					} else {
						result = 0;
						tmpData[counter] = myKey;
						counter++;
					}
				} else if (counter == 3) {
					temp = (tmpData[counter - 1] - 0x30) * 10 + (myKey - 0x30);
					if (temp > 59) {
						result = -1;
					} else {
						result = 0;
						tmpData[counter] = myKey;
						counter++;
					}
				} else if (counter == 4) {
					if (myKey > KEY_VALUE_5) {
						result = -1;
					} else {
						result = 0;
						tmpData[counter] = myKey;
						counter++;
					}
				} else if (counter == 5) {
					temp = (tmpData[counter - 1] - 0x30) * 10 + (myKey - 0x30);
					if (temp > 59) {
						result = -1;
					} else {
						result = 0;
						tmpData[counter] = myKey;
						counter++;
					}
				} else {
					result = 0;
					tmpData[counter] = myKey;
					counter++;
				}
			}
			else if ((maskType == MT_PRICE) || (maskType == MT_NUMBER))
			{
				char localTemp[128] = { 0 };

				result = 0;
				tmpData[counter++] = myKey;
//				TraceTxt("tmpData(%d)[%s]", counter, tmpData);
				pubRemoveLeadingZero(tmpData, localTemp);
				memset (tmpData, 0x00, sizeof(tmpData));
				strcpy (tmpData, localTemp);
				counter = strlen(tmpData);
//				TraceTxt("tmpData(%d)[%s]", counter, tmpData);
			}
			else
			{
				result = 0;
				tmpData[counter++] = myKey;
			}

			showInputData(tmpData, strlen(tmpData), row, maskType);

		} // else if ((myKey >= KEY0) && (myKey <= KEY9) && (counter <= maxLen - 1))
		else
		{
		}

//		TraceTxt("tmpData[%s], tmpDataLen[%d], counter[%d]", tmpData, strlen(tmpData), counter);


		if (sysTimerCheck(inputTimer) <= 0)
		{
			result = SDK_TIME_OUT;
			break;
		}

		myKey = kbWaitAnyKey(1000);

	} // while ((myKey != KEYENTER || i<14) && myKey != KEYCANCEL)

	if (myKey == KEY_VALUE_ENTER)
	{
		strcpy (data, tmpData);
		*len = strlen(tmpData);
		result = SDK_OK;
	}
	else if (myKey == KEY_VALUE_ESC)
	{
		result = SDK_ESC;
	}
	return result;
}
//************************************************************************************************/
#define FONT_R	FONT_S
static int showDateTime(Transaction trx, int line, lv_color_t color)
{
	char rightMsg[128] = { 0 };
	char leftMsg[128] = { 0 };
	// char temp[128] = { 0 };
	
	getUiMessage(147, rightMsg); // Time
	TraceTxt("----> showDateTime : %s", trx.sqlTrx.DateTime);
	dtExtractTransactionDateTime (trx.sqlTrx.DateTime, leftMsg, 1);
	//pubReverseSeparatedStr(temp, strlen(temp), '-', leftMsg);
	scrPrintCombinedTransparent(line, rightMsg, leftMsg, FONT_R, color, 0);
	return line+1;
}
static int showTerminal(int line, lv_color_t color)
{
	char rightMsg[128] = { 0 };
	char leftMsg[128] = { 0 };

	getUiMessage(166, rightMsg); // Terminal
	strcpy(leftMsg, config.TerminalNo);
	scrPrintCombinedTransparent(line, rightMsg, leftMsg, FONT_R, color, 0);
	return line+1;
}
static int showMerchant(int line, lv_color_t color)
{
	char rightMsg[128] = { 0 };
	char leftMsg[128] = { 0 };

	getUiMessage(105, rightMsg); // Merchant
	strcpy(leftMsg, config.MerchantNo);
	scrPrintCombinedTransparent(line, rightMsg, leftMsg, FONT_R, color, 0);
	return line+1;
}
static int showMerchgantUniquId(int line, lv_color_t color)
{
	if (strlen(config.MerchantUniqueId) > 0)
	{
		char rightMsg[128] = { 0 };
		char leftMsg[128] = { 0 };
		getUiMessage(369, rightMsg); // Merchant Unique Id
		strcpy(leftMsg, config.MerchantUniqueId);
		scrPrintCombinedTransparent(line, rightMsg, leftMsg, FONT_R, color, 0);
		return line+1;
	}
	else
	{
		// return line;
		return showTerminal(line, color);
	}
}
static int showTraceTxt(Transaction trx, int line, lv_color_t color)
{
	char rightMsg[128] = { 0 };
	char leftMsg[128] = { 0 };

	getUiMessage(146, rightMsg); // TraceTxt
	strcpy(leftMsg, trx.sqlTrx.STAN);
	scrPrintCombinedTransparent(line, rightMsg, leftMsg, FONT_R, color, 0);
	return line+1;
}
static int showTraceRrn(Transaction trx, int line, lv_color_t color)
{
	int row = line;
	if (strlen(trx.sqlTrx.RRN) == 0)
	{
		row = showTraceTxt(trx, line, color);
	}
	else
	{
		char rightMsg[128] = { 0 };
		char leftMsg[128] = { 0 };

		getUiMessage(146, rightMsg);
		strcat (rightMsg, ":");
	
		strcat (rightMsg, trx.sqlTrx.Trace);


		getUiMessage(12, leftMsg); // RRN
		strcat (leftMsg, ":");
		strcat (leftMsg, trx.sqlTrx.RRN);

		scrPrintCombinedTransparent(line, rightMsg, leftMsg, FONT_R, color, 0);

		row = line +1;
	}
	return row;
}
static int showBankCardInfo(int line, char *_pan, lv_color_t color)
{
	char rightMsg[128] = { 0 };
	char leftMsg[128] = { 0 };

	getBankCardInfo(_pan, rightMsg, leftMsg);
	scrPrintCombinedTransparent(line, rightMsg, leftMsg, FONT_R, color, 0);
	return line+1;
}
static int showBankCardInfoKahroba(int line, char *_pan, lv_color_t color)
{	
	
	char rightMsg[128] = { 0 };
	char leftMsg[128] = { 0 };

    int result = 0;
	char bin[6+1] = { 0 };
	char last[4+1] = { 0 };
    char maskedPan[16+1] = { 0 };

	TraceTxt("*************************************");
	TraceTxt("**** showBankCardInfoKahroba ****");
	TraceTxt("*************************************");
	TraceTxt("**** pan[%s]  ****", _pan);

	TraceTxt("*************************************");

	getUiMessage(505, rightMsg);
    strcpy(leftMsg, _pan + 12);
	//pubReverseStr1(leftMsg);
	TraceTxt("*************************************");
	TraceTxt("**** pan[%s] right[%s] left [%s] ****", _pan, rightMsg, leftMsg);
	TraceTxt("*************************************");
	scrPrintCombinedTransparent(line, rightMsg, leftMsg, FONT_R, color, 0);
	return line+1;
}

static int showAmount(int titleId, char *amount, int line, lv_color_t color)
{
	char temp1[128] = { 0 };
	char temp2[128] = { 0 };
	char leftMsg[128] = { 0 };
	char rightMsg[128] = { 0 };

	getUiMessage(titleId, rightMsg);	// ...

	pubRemoveLeadingZero(amount, temp1);
	pubCommaSeparatedValue(temp1, leftMsg);

	CLRBUF(temp2);
	getUiMessage(5, temp2); // Rial
	strcat (leftMsg, " ");
	strcat (leftMsg, temp2);
	
	scrPrintCombinedTransparent(line, rightMsg, leftMsg, FONT_R, color, 0);
	return line+1;
}
static int showBillId(Transaction trx, int line, lv_color_t color)
{
	char rightMsg[128] = { 0 };
	char leftMsg[128] = { 0 };

	getUiMessage(41, rightMsg); // Bill Id
	strcpy (leftMsg, trx.sqlTrx.BillId);
	scrPrintCombinedTransparent(line, rightMsg, leftMsg, FONT_R, color, 0);
	return line+1;
}
static int showPaymentId(Transaction trx, int line, lv_color_t color)
{
	char rightMsg[128] = { 0 };
	char leftMsg[128] = { 0 };

	getUiMessage(90, rightMsg); // Payment Id
	strcpy (leftMsg, trx.sqlTrx.PaymentId);
	scrPrintCombinedTransparent(line, rightMsg, leftMsg, FONT_R, color, 0);
	return line+1;
}
static int showVoucherSerial(Transaction trx, int line, lv_color_t color)
{
	char rightMsg[128] = { 0 };
	char leftMsg[128] = { 0 };

	getUiMessage (122, rightMsg); // Charge Serial
	strcpy(leftMsg, trx.sqlTrx.BillId);
	scrPrintCombinedTransparent(line, rightMsg, leftMsg, FONT_R, color, 0);
	return line+1;
}
static int showCellphone(Transaction trx, int line, lv_color_t color)
{
	char rightMsg[128] = { 0 };
	char leftMsg[128] = { 0 };
	char startCell[8] = { 0 };
	char stopCell[8] = { 0 };

	getUiMessage (43, rightMsg); // Phone Number
	memcpy (startCell, trx.sqlTrx.CellphonNumber, 4);
	memcpy (stopCell, trx.sqlTrx.CellphonNumber+7, 4);
	sprintf(leftMsg, "%s***%s", startCell, stopCell);
	TraceTxt("%s %s", rightMsg, leftMsg);
	scrPrintCombinedTransparent(line, rightMsg, leftMsg, FONT_R, color, 0);
	return line+1;
}
static int showAccountInfo(int titleId, char *acc, int line, lv_color_t color)
{
	char rightMsg[128] = { 0 };
	char leftMsg[128] = { 0 };

	getUiMessage(titleId, rightMsg); // ...
	strcpy(leftMsg, acc);
	scrPrintCombinedTransparent(line, rightMsg, leftMsg, FONT_R, color, 0);
	return line+1;
}
//------------------------------------------------------------------------------------------------/
static int showErrorMessageAcc(int responseCode, int line, lv_color_t color)
{
	char description[128] = { 0 };
	char temp[16] = { 0 };
	sprintf (temp, "%d", responseCode);
	getUiMessage(440, description); // ACCOUNTS_UPDATED
	strcat (description, " - ");
	strcat (description, temp);
	return scrPrintTransparent(line, 0, description, LV_ALIGN_TOP_MID, FONT_R, color);
}
static int showErrorMessage(int responseCode, int line, lv_color_t color)
{
	if ((responseCode == 34) || (responseCode == 43) || (responseCode == 63))
	{
		// Show Nothing
		return line;
	}
	else
	{
		char description[128] = { 0 };
		char errorCode[128] = { 0 };
		char temp[16] = { 0 };

		if (responseCode >= 0)
			getResponseCode(responseCode, errorCode);
		else if (responseCode < 0)
			getUiMessage(6, errorCode); // Error Code

		sprintf (temp, "%d", responseCode);
		strcpy (description, errorCode);
		strcat (description, " - ");
		strcat (description, temp);
		scrPrintTransparent(line, 0, description, LV_ALIGN_TOP_MID, FONT_R, color);
	}
	return line+1;
}
static int showDetailData(Transaction trx, lv_color_t color)
{
	int row = FIRST_MSG_ROW;
	row = showDateTime(trx, row, getColor(row, color));
	// row = showTerminal(row, getColor(row, color));
	// row = showMerchant(row, getColor(row, color));
	row = showMerchgantUniquId(row, getColor(row, color));
	row = showTraceRrn(trx, row, getColor(row, color));
	if(strlen(trx.sqlTrx.companyName) == 0)
		row = showBankCardInfo(row, trx.sqlTrx.MaskedPan, getColor(row, color));
	else
		row = showBankCardInfoKahroba(row, trx.sqlTrx.companyName, getColor(row, color));
	return row;
}
static int showDetailDataKahroba(Transaction trx, lv_color_t color)
{
	int row = FIRST_MSG_ROW;
	row = showDateTime(trx, row, getColor(row, color));
	// row = showTerminal(row, getColor(row, color));
	// row = showMerchant(row, getColor(row, color));
	row = showMerchgantUniquId(row, getColor(row, color));
	row = showTraceRrn(trx, row, getColor(row, color));
	if(strlen(trx.sqlTrx.companyName) != 0)
		row = showBankCardInfoKahroba(row, trx.sqlTrx.companyName, getColor(row, color));



	return row;
}
//================================================================================================/
static void showBalanceResult(Transaction trx, int titleId)
{
	int responseCode = convertToInt(trx.sqlTrx.ResponseCode, -1);
	char title[128] = { 0 };
	getUiMessage(titleId, title);
	scrSetRowHeight(20);

	createPageGeneric(BACKRESULT, title, -1, -1, "", "", "", 0, NULL);
	//drawHeaderEx(title, FILE_BACK_RESULT);
	if (responseCode == 0)
	{
		char msg[128] = { 0 };
		int row = showDetailData(trx, DGREEN_COLOR);
    	if (strlen((char*)trx.BalanceAvailable) > 0)
    	{
    		row = showAmount(276/*Real Balance*/, trx.sqlTrx.Amount, row, getColor(row, DGREEN_COLOR));
    		row = showAmount(275/*Available Balance*/, trx.BalanceAvailable, row, getColor(row, DGREEN_COLOR));

    	}
    	else
    	{
    		row = showAmount(0/*Successfull Transaction*/, trx.sqlTrx.Amount, row, getColor(row, DGREEN_COLOR));
		}
		getUiMessage(0, msg); // Successfull Transaction
		scrPrintTransparent(row, 0, msg, LV_ALIGN_TOP_MID, FONT_R, getColor(row, DGREEN_COLOR));

	}
	else
	{
		char msg[128] = { 0 };
		int row = 1;
		row = showDetailData(trx, RED_COLOR);
		row = showErrorMessage(responseCode, row, getColor(row, RED_COLOR));
		getUiMessage(1, msg); // Failed Transaction
		scrPrintTransparent(row, 0, msg, LV_ALIGN_TOP_MID, FONT_R, getColor(row, RED_COLOR));
	}
	
	scrSetRowHeight(ROW_HEIGHT);
}
static void showPurchaseResult(Transaction trx, int titleId)
{
	int responseCode = convertToInt(trx.sqlTrx.ResponseCode, -1);
	char title[128] = { 0 };
	getUiMessage(titleId, title);
	scrSetRowHeight(20);
	
	createPageGeneric(BACKRESULT, titleId, -1, -1, "", "", "", 0, NULL);

	//drawHeaderEx(title, FILE_BACK_RESULT);
	TraceTxt("Response Code: %d", responseCode);
	if (responseCode == 0)
	{

		char msg[128] = { 0 };
		int row = showDetailData(trx, DGREEN_COLOR);

		if ((trx.sqlTrx.companyId == 313) &&
			(strlen(trx.sqlTrx.AccountIndex) > 0) &&
			(strlen(trx.sqlTrx.AccountCaption) > 0))
		{
			row = showAccountInfo(441/*SETTLEMENT_ACCOUNT*/,  trx.sqlTrx.AccountCaption, row, getColor(row, DGREEN_COLOR));
		}


		row = showAmount(4/*Price*/, trx.sqlTrx.Amount, row, getColor(row, DGREEN_COLOR));
		getUiMessage(0, msg); // Successfull Transaction
		scrPrintTransparent(row, 0, msg, LV_ALIGN_TOP_MID, FONT_R, getColor(row, DGREEN_COLOR));
	}
	else
	{
		char msg[128] = { 0 };
		int row = showDetailData(trx, RED_COLOR);
		if ((trx.sqlTrx.companyId == 313) && (responseCode == 58))
		{
			row = showErrorMessageAcc(responseCode, row, getColor(row, RED_COLOR));
		}
		else
		{
			row = showErrorMessage(responseCode, row, getColor(row, RED_COLOR));
		}
		getUiMessage(1, msg); // Failed Transaction
		scrPrintTransparent(row, 0, msg, LV_ALIGN_TOP_MID, FONT_R, getColor(row, RED_COLOR));
	}
	
	scrSetRowHeight(ROW_HEIGHT);
}
static void showBillInquiryResult(Transaction trx, int titleId)
{
	int responseCode = convertToInt(trx.sqlTrx.ResponseCode, -1);
	char title[128] = { 0 };
	getUiMessage(titleId, title);
	scrSetRowHeight(20);
	createPageGeneric(BACKRESULT, title, -1, -1, "", "", "", 0, NULL);
	//drawHeaderEx(title, FILE_BACK_RESULT);	
	int row = showDetailData(trx, RED_COLOR);
	row = showErrorMessage(responseCode, row, getColor(row, RED_COLOR));
	scrSetRowHeight(ROW_HEIGHT);
}

static void showKahrobaBalanceResult(Transaction trx, int titleId)
{
	int responseCode = convertToInt(trx.sqlTrx.ResponseCode, -1);
	char title[128] = { 0 };
	getUiMessage(titleId, title);
	scrSetRowHeight(20);

	createPageGeneric(BACKRESULT, title, -1, -1, "", "", "", 0, NULL);
	//drawHeaderEx(title, FILE_BACK_RESULT);
	if (responseCode == 0)
	{
		char msg[128] = { 0 };
		int row = showDetailDataKahroba(trx, DGREEN_COLOR);
    	if (strlen((char*)trx.BalanceAvailable) > 0)
    	{
    		row = showAmount(276/*Real Balance*/, trx.sqlTrx.Amount, row, getColor(row, DGREEN_COLOR));
    		row = showAmount(275/*Available Balance*/, trx.BalanceAvailable, row, getColor(row, DGREEN_COLOR));

    	}
    	else
    	{
    		row = showAmount(0/*Successfull Transaction*/, trx.sqlTrx.Amount, row, getColor(row, DGREEN_COLOR));
		}
		getUiMessage(0, msg); // Successfull Transaction
		scrPrintTransparent(row, 0, msg, LV_ALIGN_TOP_MID, FONT_R, getColor(row, DGREEN_COLOR));

	}
	else
	{
		char msg[128] = { 0 };
		int row = 1;
		row = showDetailDataKahroba(trx, RED_COLOR);
		row = showErrorMessage(responseCode, row, getColor(row, RED_COLOR));
		getUiMessage(1, msg); // Failed Transaction
		scrPrintTransparent(row, 0, msg, LV_ALIGN_TOP_MID, FONT_R, getColor(row, RED_COLOR));
	}
	
	scrSetRowHeight(ROW_HEIGHT);
}

static void showKahrobaPurchaseResult(Transaction trx, int titleId)
 {
	int responseCode = convertToInt(trx.sqlTrx.ResponseCode, -1);
	char title[128] = { 0 };
	getUiMessage(titleId, title);
	scrSetRowHeight(20);

	createPageGeneric(BACKRESULT, -1, -1, -1, title, "", "", 0, NULL);
	//drawHeaderEx(title, FILE_BACK_RESULT);
	TraceTxt("Response Code: %d", responseCode);
	if (responseCode == 0)
	{
		char msg[128] = { 0 };
		int row = showDetailDataKahroba(trx, DGREEN_COLOR);

		row = showAmount(4/*Price*/, trx.sqlTrx.Amount, row, getColor(row, DGREEN_COLOR));
		getUiMessage(0, msg); // Successfull Transaction
		scrPrintTransparent(row, 0, msg, LV_ALIGN_TOP_MID, FONT_R, getColor(row, DGREEN_COLOR));
	}
	else
	{
		char msg[128] = { 0 };
		int row = showDetailDataKahroba(trx, RED_COLOR);
		if ((trx.sqlTrx.companyId == 313) && (responseCode == 58))
		{
			row = showErrorMessageAcc(responseCode, row, getColor(row, RED_COLOR));
		}
		else
		{
			row = showErrorMessage(responseCode, row, getColor(row, RED_COLOR));
		}
		getUiMessage(1, msg); // Failed Transaction
		scrPrintTransparent(row, 0, msg, LV_ALIGN_TOP_MID, FONT_R, getColor(row, RED_COLOR));
	}
	
	scrSetRowHeight(ROW_HEIGHT);
 } 

static void showPaymentResult(Transaction trx, int titleId)
 {
	int responseCode = convertToInt(trx.sqlTrx.ResponseCode, -1);
	char title[128] = { 0 };
	getUiMessage(titleId, title);
	scrSetRowHeight(20);

	createPageGeneric(BACKRESULT, title, -1, -1, "", "", "", 0, NULL);
	//drawHeaderEx(title, FILE_BACK_RESULT);
	TraceTxt("Response Code: %d", responseCode);

	if (responseCode == 0)
	{
		char msg[128] = { 0 };
		int row = showDetailData(trx, DGREEN_COLOR);
		char prc[6 + 1] = {0};
		memset(prc, 0x00, sizeof(prc));

		row = showAmount(4/*Price*/, trx.sqlTrx.Amount, row, getColor(row, DGREEN_COLOR));
		getUiMessage(0, msg); // Successfull Transaction
		scrPrintTransparent(row, 0, msg, LV_ALIGN_TOP_MID, FONT_R, getColor(row, DGREEN_COLOR));
	}
	else
	{
		char msg[128] = { 0 };
		int row = showDetailData(trx, RED_COLOR);
		if ((trx.sqlTrx.companyId == 313) && (responseCode == 58))
		{
			row = showErrorMessageAcc(responseCode, row, getColor(row, RED_COLOR));
		}
		else
		{
			row = showErrorMessage(responseCode, row, getColor(row, RED_COLOR));
		}
		getUiMessage(1, msg); // Failed Transaction
		scrPrintTransparent(row, 0, msg, LV_ALIGN_TOP_MID, FONT_R, getColor(row, RED_COLOR));
	}
	
	scrSetRowHeight(ROW_HEIGHT);
 } 

static void showFaraPurchaseResult(Transaction trx, int titleId)
{
	int responseCode = convertToInt(trx.sqlTrx.ResponseCode, -1);
	char title[128] = { 0 };
	getUiMessage(titleId, title);
	scrSetRowHeight(20);

	createPageGeneric(BACKRESULT, title, -1, -1, "", "", "", 0, NULL);
	//drawHeaderEx(title, FILE_BACK_RESULT);
	TraceTxt("Response Code: %d", responseCode);
	if (responseCode == 0)
	{
		char msg[128] = { 0 };
		int row = showDetailData(trx, DGREEN_COLOR);
		row = showAmount(623, trx.sqlTrx.CellphonNumber, row, getColor(row, DGREEN_COLOR));
		row = showAmount(624, trx.sqlTrx.Amount, row, getColor(row, DGREEN_COLOR));

		getUiMessage(0, msg); // Successfull Transaction
		scrPrintTransparent(row, 0, msg, LV_ALIGN_TOP_MID, FONT_R, getColor(row, DGREEN_COLOR));
	}
	else
	{
		char msg[128] = { 0 };
		int row = showDetailData(trx, RED_COLOR);
		if ((trx.sqlTrx.companyId == 313) && (responseCode == 58))
		{
			row = showErrorMessageAcc(responseCode, row, getColor(row, RED_COLOR));
		}
		else
		{
			row = showErrorMessage(responseCode, row, getColor(row, RED_COLOR));
		}
		getUiMessage(1, msg); // Failed Transaction
		scrPrintTransparent(row, 0, msg, LV_ALIGN_TOP_MID, FONT_R, getColor(row, RED_COLOR));
	}
	
	scrSetRowHeight(ROW_HEIGHT);
 } 

//  static void showPaymentResult(Transaction trx, int titleId)
// {
// 	TraceTxt("In ShowPaymentResult");
// 	TraceTxt("----> %s",trx.sqlTrx.ProcessCode);
// 	int responseCode = convertToInt(trx.sqlTrx.ResponseCode, -1);
// 	char title[128] = { 0 };
// 	getUiMessage(titleId, title);
// 	strcat (title, " ");
// 	strcat (title, trx.sqlTrx.companyName);
// 	TraceTxt("title: %s, companyName: %s", title, trx.sqlTrx.companyName);
// 	scrSetRowHeight(20);

// 	createPageGeneric(BACKRESULT, title, -1, -1, "", "", "", 0, NULL);
// 	//drawHeaderEx(title, FILE_BACK_RESULT);
// 	TraceTxt("Response Code: %d", responseCode);
// 	responseCode = 0;
// 	if (responseCode == 0)
// 	{

// 		int row = showDetailData(trx, DGREEN_COLOR);
// 		TraceTxt("Row: %d", row);
// 		 char prc[6 + 1] = {0};
// 		 memset(prc, 0x00, sizeof(prc));
// 		 if (strcmp(trx.sqlTrx.ProcessCode, PRC_BILL_PAYMENT_PNA) == 0)
// 		 {
// 		 	TraceTxt("strcmp(trx.sqlTrx.ProcessCode, PRC_BILL_PAYMENT_PNA) == 0");
// 		 	row = showBillId(trx, row, getColor(row, DGREEN_COLOR));
// 		 	row = showPaymentId(trx, row, getColor(row, DGREEN_COLOR));
// 		 }
// 		 else if (strcmp(trx.sqlTrx.ProcessCode, PRC_VOUCHER_PNA) == 0)
// 		 {
// 		 	TraceTxt("strcmp (trx.sqlTrx.ProcessCode, PRC_VOUCHER_PNA) == 0");
// 		 	row = showVoucherSerial(trx, row, getColor(row, DGREEN_COLOR));
// 		 }
// 		 else // Topup, InternetPackage
// 		 {
// 		 	TraceTxt("else Topup, InternetPackage");
// 		 	row = showCellphone(trx, row, getColor(row, DGREEN_COLOR));
// 		 }
// 		 row = showAmount(4 /*Price*/, trx.sqlTrx.Amount, row, getColor(row, DGREEN_COLOR));
// 	}
// 	else
// 	{
// 		char msg[128] = { 0 };
// 		int row = showDetailData(trx, RED_COLOR);
// 		row = showErrorMessage(responseCode, row, getColor(row, RED_COLOR));

// 		getUiMessage(1, msg); // Failed Transaction
// 		scrPrintTransparent(row, 0, msg, LV_ALIGN_TOP_MID, FONT_R, getColor(row, RED_COLOR));
// 	}
	
// 	scrSetRowHeight(ROW_HEIGHT);
// } 

static void showBrokerageResult(Transaction trx, int titleId)
{
	int responseCode = convertToInt(trx.sqlTrx.ResponseCode, -1);
	char title[128] = { 0 };
	getUiMessage(titleId, title);
	scrSetRowHeight(20);

	createPageGeneric(BACKRESULT, title, -1, -1, "", "", "", 0, NULL);
	//drawHeaderEx(title, FILE_BACK_RESULT);
	
	if (responseCode == 0)
	{
		char msg[128] = { 0 };
		int row = showDetailData(trx, DGREEN_COLOR);
		row = showAmount(4/*Price*/, trx.sqlTrx.Amount, row, getColor(row, DGREEN_COLOR));
		getUiMessage(0, msg); // Successfull Transaction
		scrPrintTransparent(row, 0, msg, LV_ALIGN_TOP_MID, FONT_R, getColor(row, DGREEN_COLOR));
	}
	else
	{
		char msg[128] = { 0 };
		int row = showDetailData(trx, RED_COLOR);
		row = showErrorMessage(responseCode, row, getColor(row, RED_COLOR));

		getUiMessage(1, msg); // Failed Transaction
		scrPrintTransparent(row, 0, msg, LV_ALIGN_TOP_MID, FONT_R, getColor(row, RED_COLOR));
	}
	
	scrSetRowHeight(ROW_HEIGHT);
}
static void showVoucherInquiryResult(Transaction trx, int titleId)
{
	int responseCode = convertToInt(trx.sqlTrx.ResponseCode, -1);
	char title[128] = { 0 };
	getUiMessage(titleId, title);
	if (responseCode == 0)
	{
		strcat (title, " ");
		strcat (title, trx.sqlTrx.companyName);
	}
	scrSetRowHeight(20);

	createPageGeneric(BACKRESULT, title, -1, -1, "", "", "", 0, NULL);
	//drawHeaderEx(title, FILE_BACK_RESULT);
	
	if (responseCode == 0)
	{
		int row = showDetailData(trx, DGREEN_COLOR);
		char prc[6+1] = { 0 };
		memset (prc, 0x00, sizeof(prc));
		row = showVoucherSerial(trx, row, getColor(row, DGREEN_COLOR));
		row = showAmount(4/*Price*/, trx.sqlTrx.Amount, row, getColor(row, DGREEN_COLOR));
	}
	else
	{
		char msg[128] = { 0 };
		int row = showDetailData(trx, RED_COLOR);
		row = showErrorMessage(responseCode, row, getColor(row, RED_COLOR));

		getUiMessage(1, msg); // Failed Transaction
		scrPrintTransparent(row, 0, msg, LV_ALIGN_TOP_MID, FONT_R, getColor(row, RED_COLOR));
	}
	
	scrSetRowHeight(ROW_HEIGHT);
}
//------------------------------------------------------------------------------------------------/
static void showReverseResult(Transaction trx)
{
	char title[128] = { 0 };
	char msg[128] = { 0 };
	int row = 0;
	char prc[6+1] = { 0 };
	int titleId = 0;

	memset (prc, 0x00, sizeof(prc));
	scrSetRowHeight(20);

	if (strcmp(trx.sqlTrx.ProcessCode, PRC_BALANCE_INQUIRY_PNA) == 0)
	{
		titleId = 2;
		getUiMessage(2, title);
	}
	else if (strcmp(trx.sqlTrx.ProcessCode, PRC_PURCHASE_PNA) == 0)
	{
		titleId = 3;
		getUiMessage(3, title);
	}
	else if (strcmp(trx.sqlTrx.ProcessCode, PRC_BILL_PAYMENT_PNA) == 0)
	{
		titleId = 144;
		getUiMessage(144, title);
	}
	else if (strcmp(trx.sqlTrx.ProcessCode, PRC_VOUCHER_PNA) == 0)
	{
		titleId = 64;
		getUiMessage(64, title);
	}
	else if (strcmp(trx.sqlTrx.ProcessCode, PRC_TOPUP_PNA) == 0)
	{
		titleId = 64;
		getUiMessage(65, title);
	}

	//drawHeaderEx(title, FILE_BACK_EMPTY);
	createPageGeneric(BACKEMPTY, -1, -1, -1, title, "", "", MESSAGE_TIMEOUT, NULL);
	row = showDetailData(trx, RED_COLOR);

	memset (msg, 0x00, sizeof(msg));
	getUiMessage(1, msg); // Failed Transaction
	scrPrintTransparent(row, 0, msg, LV_ALIGN_TOP_MID, FONT_R, getColor(row, RED_COLOR));	row++;

	memset (msg, 0x00, sizeof(msg));
	getUiMessage(406, msg); // Do Reversed
	scrPrintTransparent(row, 0, msg, LV_ALIGN_TOP_MID, FONT_R, getColor(row, RED_COLOR));	row++;

	scrSetRowHeight(ROW_HEIGHT);
}
//================================================================================================/
static void showNumbers(int line, int titleIndex, int count, long long sum)
{
	char rightMsg[128] = { 0 };
	char leftMsg[128] = { 0 };
	char temp[64] = { 0 };

	memset (rightMsg, 0x00, sizeof(rightMsg));
	memset (temp, 0x00, sizeof(temp));
	getUiMessage (titleIndex, rightMsg); // ...
	strcat (rightMsg, " (");
	pubNumberToString(count, temp);
	strcat (rightMsg, temp);
	strcat (rightMsg, " )");

	memset (leftMsg, 0x00, sizeof(leftMsg));
	memset (temp, 0x00, sizeof(temp));
	pubNumberToString(sum, leftMsg);

	scrPrintCombinedTransparent(line, rightMsg, leftMsg, FONT_S, getColor(line, getMenuColor()), 1);
}
int pubShowTransactionsTotal(QueryComponents *qc)
{
	int result = 0;
	int line = 1;

	createPageGeneric(BACKINPUT, qc->titleId, -1, -1, "", "", "", INPUT_TIMEOUT, NULL);
	//drawHeaderIdEx(qc->titleId, FILE_BACK_BUTTON);

	lv_refr_now(NULL);
    lv_timer_handler();

    showNumbers(line++, 3,   qc->trxTotal.purchaseCount,     qc->trxTotal.purchaseSum);
	showNumbers(line++, 622,  qc->trxTotal.faraCount,         qc->trxTotal.faraSum);
    showNumbers(line++, 56,  qc->trxTotal.billPaymentCount,  qc->trxTotal.billPaymentSum);
    showNumbers(line++, 468, qc->trxTotal.voucherCount,      qc->trxTotal.voucherSum);
    showNumbers(line++, 467, qc->trxTotal.topupCount,        qc->trxTotal.topupSum);
 


	result = kbWaitEnterAndEscKey(INFO_TIMEOUT);
	return result;
}
//================================================================================================/
int soundNotification(int responseCode)
{
	int result = 0;

	if (setting.SoundVolume == 0)
		sysSetDeviceVolume(5);

	if (responseCode == 0)
	{
		sysBeepOk();
	}
	else
	{
		sysBeepErr();
		sysBeepErr();
	}

	if (setting.SoundVolume == 0)
		sysSetDeviceVolume(0);

	return result;
}
int waitForDisplayResults(int timeoutMS)
{
	int result = SDK_ESC;
	int key = 0;

	key = kbWaitAnyKey(timeoutMS);
	if (key == KEY_VALUE_ENTER)
		result = SDK_OK;
	else if (key == KEY_VALUE_ESC)
		result = SDK_ESC;
	return result;
}
//------------------------------------------------------------------------------------------------/
int displayTransactionResult(Transaction trx, int timeout)
{
	int result = 0;
	int titleId = 0;
	// -------------------------------------------------------------------
	if (trx.sqlTrx.Status == 110)
	{
		showReverseResult(trx);
	}
	else
	{
		char prc[6+1] = { 0 };

		memset (prc, 0x00, sizeof(prc));

		if (strcmp(trx.sqlTrx.ProcessCode, PRC_BALANCE_INQUIRY_PNA) == 0)
		{
			titleId = 2;
			if( strlen(trx.kahroba.pan) == 0)
				showBalanceResult(trx, titleId);
			else 
			{
				showKahrobaBalanceResult(trx, 504);
			}
		}
		else if (strcmp(trx.sqlTrx.ProcessCode, PRC_REFAHI_PURCHASE_PNA) == 0)
		{
			titleId = 600;
			showFaraPurchaseResult(trx, titleId);
			
		}
		else if (strcmp(trx.sqlTrx.ProcessCode, PRC_PURCHASE_PNA) == 0)
		{

			titleId = 3;
			if (strlen(trx.sqlTrx.companyName) == 0)
			{
				showPurchaseResult(trx, titleId);
			}
			else
			{
				titleId = 503;

				showKahrobaPurchaseResult(trx, titleId);
			}
		}
		else if (strcmp(trx.sqlTrx.ProcessCode, PRC_BILL_PAYMENT_PNA) == 0)
		{
			titleId = 144;
			showPaymentResult(trx, titleId);
		}
		else if (strcmp(trx.sqlTrx.ProcessCode, PRC_VOUCHER_PNA) == 0)
		{
			titleId = 468;
			showPaymentResult(trx, titleId);
		}
		else if (strcmp(trx.sqlTrx.ProcessCode, PRC_TOPUP_PNA) == 0)
		{
			titleId = 467;
			showPaymentResult(trx, titleId);
		}
		else
		{
			return 3; // Invalic Process Code!
		}
	}
	// -------------------------------------------------------------------
	result = soundNotification(convertToInt(trx.sqlTrx.ResponseCode, 2));
	TraceTxt("\r\n @@@@@@ displayTransactionResult::soundNotification[%d] @@@@@@ \r\n", result);
	// -------------------------------------------------------------------
	if (timeout > 0)
	{
		result = waitForDisplayResults(timeout);
	}
	else
	{
		result = SDK_ESC;
	}
	TraceTxt("+++++++++++++++ displayTransactionResult [%d] ++++++++++++++++++++++++", result);
	return result;
}
//************************************************************************************************/