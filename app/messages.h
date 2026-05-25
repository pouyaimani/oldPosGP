/*
 ============================================================================
  messages.h
  Created on: Aug 29, 2024
  Author: Mo
 ============================================================================
 */
/**************************************************************************************/
#include "posInterface.h"
/**************************************************************************************/
#ifndef MESSAGES_H_
#define MESSAGES_H_
/**************************************************************************************/

void getUiMessage		(int index, char* message);
void getResponseCode	(int index, char* message);

char * getUiMessageR(int index);

int  getIbanBankName(char *iban, char *bankName);
int  getBankCardInfo(char *pan, char *bankName, char *maskedPan);

void convertStrNoNumber(char *source, int len, unsigned char hex, int startCompare, int endCompare, char *dest);
void convertStr(char *source, int len, unsigned char hex, int startCompare, int endCompare, char *dest);
void convertStrX(char *source, int len, unsigned char hex, int startCompare, int endCompare, char *dest);

/**************************************************************************************/
#endif /* MESSAGES_H_ */
