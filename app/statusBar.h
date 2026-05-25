/*
 ============================================================================
  statusBar.h
  Created on: Sep 17, 2024
  Author: Mo
 ============================================================================
 */
/**************************************************************************************/
#include "posInterface.h"
/**************************************************************************************/
#ifndef STATUSBAR_H_
#define STATUSBAR_H_
/**************************************************************************************/

void setStatusBarOpType(char *_opType);
void uiStBarInit(void);
void uiStBarRefrNet(int netType, int sigLv);
void uiStBarPageInfoUpdate(int current, int total);
void uiStBarPageInfoShow(void);
void uiStBarPageInfoHide(void);
void stBarRefreshEnable(bool onoff);
void stBarGprsRefreshEnable(bool onoff);
void stBarWifiRefreshEnable(bool onoff);
void uiStBarRefreshTitle(char *text);
void stSetLinkIcon(bool onoff);
/**************************************************************************************/
#endif /* STATUSBAR_H_ */
