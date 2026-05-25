/*
 ============================================================================
  business_pna.h
  Created on: Sep 08, 2024
  Author: Mo
 ============================================================================
 */
/**************************************************************************************/
#include "posInterface.h"
/**************************************************************************************/
#ifndef BUSINESS_PNA_H_
#define BUSINESS_PNA_H_
/**************************************************************************************/
// #define USE_MASTER_CARD
// #define REMOTE_KEY_INJECTION
/**************************************************************************************/

int loadDefaultSettingPna(SOCKET_ROUTE ct);
int loadChargeValuesMenuPna(int titleNo, int chargeType/*1:TopupCharge;2:PinCharge*/, int operator, char *opType);
int setChargePricePna(int chargeType, int priceType, int operator, char *opType);

int splashMenuActionPna(int action);

int merchantMenuSettingPna(void);
int merchantMenuReportRePrintPna(void);

/**************************************************************************************/
#endif /* BUSINESS_PNA_H_ */
