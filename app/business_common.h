/*
 ============================================================================
  business_common.h
  Created on: Sep 08, 2024
  Author: Mo
 ============================================================================
 */
/**************************************************************************************/
#include "posInterface.h"
/**************************************************************************************/
#ifndef BUSINESS_H_
#define BUSINESS_H_
/**************************************************************************************/
#define MAX_FARA_GOODS_COUNT 10
typedef enum FG_FARA_GUILDS
{
	FG_GROCERIES = 1,
	FG_DAIRIES = 2,
	FG_PROTEINS = 3,
    FG_FRUIT = 4,

}FaraGuilds;
typedef struct FG_FARA_GOODS
{
	FaraGuilds guild;
	char gName[64];
	char barCode[14];
	int  count;
	char gPrice[12+1];

}FaraGoods;
typedef struct FB_FARA_BASKET
{
	FaraGoods faraGoods[MAX_FARA_GOODS_COUNT];
	char cPrice[12+1];

}FaraBasket;


enum ActionEnum
{
	ActionCardSwipe,
	ActionReset,
	ActionKeyF1,
	ActionKeyF2,
	ActionKeyFunction,
	ActionKeyCancle,
	ActionKeyClear,
	ActionKeyEnter,
	ActionKey0,
	ActionKey1,
	ActionKey4,
    ActionKey9,
	ActionKeyPower,

};

typedef struct {
    uint8_t aip[2];
    uint8_t track2[19];
    int track2_len;
    uint8_t pan[10];
    int pan_len;
    uint8_t iad[32];
    int iad_len;
    uint8_t arqc[8];
    uint8_t cid;
    uint8_t atc[2];
    uint8_t app_label[16];
    int app_label_len;
    uint8_t cdol1_template[64];
    int cdol1_template_len;
    int cdol1_found;
} emv_card_data_t;

typedef struct {
    uint8_t unpredictable_number[4];
    uint8_t current_date[3];
    uint8_t current_time[3];
    uint8_t amount_bcd[6];
    char amount_str[16];
    int is_balance_inquiry;
} emv_transaction_data_t;


int moduleInit(void);

int checkTerminalPassword(int titleId, char *sPass);
int checkManagerPassword(int titleId, char *sPass);
int terminalChangePassword(void);
int checkSupervisorPassword(void);
int checkSupportPassword(void);

int pubGetResponseCodeDescription(int responseCode, char* description);
void managePrintReceit(Transaction *trx, TransactionType tt);

int customerMenuMobileChargeCommon(int chargeType/*1:TopupCharge;2:PinCharge*/);
int customerMenu(void);

int merchantMenuReportsRePrintByLast(int kv);
int merchantMenuReportsRePrintByStan(void);
int merchantMenuReportsRePrintByRrn(void);
int doReport(QueryComponents *qc, int trxFilter);
int terminalMenuReportsSummary(int trxFiletr);
int terminalMenuReportsTransactions(int trxFiletr);
int terminalMenuReportsCashierTotal(void);

int closeShift(int ui);
void showShift(int titleId, Shift shift);

int changeConnectionSetting(void);
int terminalKeypadSound(void);
int terminalPowerManagement(void);
int terminalTicketSetting(void);
int merchantsetScreenLight(void);
int merchantTouchStatus(void);
int merchantTimeSync(void);

int f1Menu(void);
int f2Menu(void);
int turnoffMenu(void);
int zeroMenu(void);
int escMenu(void);
int enterMenu(void);
int clearMenu(void);

int splashMenuAction(int action);
int splashMenu(void);

//Kahroba

int getNFC(int, char*);
void processAFL(uint8_t *, uint8_t );
int kahrobaMenu(void);

int splashMenuAction(int action);
int splashMenu(void);

int kahrobaMenu();

int FaraMenu(void);


/**************************************************************************************/
#endif /* BUSINESS_H_ */
