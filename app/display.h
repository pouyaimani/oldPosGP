/*
 ============================================================================
  display.h
  Created on: Sep 08, 2024
  Author: Mo
 ============================================================================
 */
/**************************************************************************************/
#include "posInterface.h"
/**************************************************************************************/
#ifndef DISPLAY_H_
#define DISPLAY_H_
/**************************************************************************************/
//#define FILE_SPLASH         getImgAddr("splash")
#define FILE_BACK_SWIPE     getImgAddr("back_swipe")
#define FILE_BACK_BUTTON    getImgAddr("back_btn")
#define FILE_BACK_NFC       getImgAddr("back_nfc")

//#define FILE_BACK_EMPTY     getImgAddr("back_empty")
//#define FILE_BACK_RESULT    getImgAddr("back_res")
#define FILE_BACK_LOADING   getImgAddr("back_loading")

#define FILE_BACK_CHARGE    getImgAddr("battery_charg")
//#define FILE_BACK_SND_ON    getImgAddr("sndOn")
//#define FILE_BACK_SND_OFF   getImgAddr("sndOff")
//#define FILE_BACK_SND_REC   getImgAddr("send_rec")
#define FILE_BACK_OP_MCI    getImgAddr("op_mci")
#define FILE_BACK_OP_MTN    getImgAddr("op_mtn")
#define FILE_BACK_OP_RTL    getImgAddr("op_rightel")
#define FILE_BACK_OP_SHTL   getImgAddr("op_shatel")
/**************************************************************************************/

void *getImgAddr(const char *name);
const char *getImgVer(void);

lv_color_t getTitleColor(void);
lv_color_t getMenuColor(void);
lv_color_t getTitleForeColor(void);

int lcdPrintId(int row, int col, int msgId, int align, lv_font_t *font, lv_color_t fgcolor);

void drawHeader(char* title);
void drawHeaderId(int titleId);
void drawHeaderEx(char* title, const void *back);
void drawHeaderIdEx(int titleId, const void *back);

int drawPage (char *title, char *msg, const void *back, int timeout);
int drawPageId (int titleId, int msgId, const void *back, int timeout);
int drawPage2 (char *title, char *msg1, char *msg2, const void *back, int timeout);
int drawPageId2 (int titleId, int msgId1, int msgId2, const void *back, int timeout);
int drawPageIdx (int titleId, int msgId, int msgIdx, const char *back, int timeout);
int drawPageR (char *title, char *msg, int row, const void *back, int timeout);
int drawPageIdR (int titleId, int msgId, int row, const void *back, int timeout);
int drawPageC (char *title, char *msg, lv_color_t fgcolor, const void *back, int timeout);
int drawPageIdC (int titleId, int msgId, lv_color_t fgcolor, const void *back, int timeout);
int drawPageLoading (int titleId, int msgId, const char *back, int timeout);

void drawSplash(void);

int getString(int row, int minLen, int maxLen, int timeout, MaskType maskType, char *data, int *len);

int pubShowTransactionsTotal(QueryComponents *qc);

int displayTransactionResult(Transaction trx, int timeoutS);
/**************************************************************************************/
#endif /* DISPLAY_H_ */
