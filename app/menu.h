/*
 ============================================================================
  menu.h
  Created on: Sep 06, 2024
  Author: Mo
 ============================================================================
 */
/**************************************************************************************/
#include "posInterface.h"
/**************************************************************************************/
#ifndef MENU_H_
#define MENU_H_
/**************************************************************************************/

unsigned int getDefaultAlignment(void);
void initMenuItem	(int index, int titleId, int enabled, MenuItems* menuItem);
void initMenuItemEx	(int index, char *title, int enabled, int code, int align, MenuItems* menuItem);
void initMenuItemExt(int index, char *title, int enabled, long price, long code, int align, MenuItems* menuItem);
int  showMenu(int menuSize, MenuItems *menuItems, int selected, int titleNo);

int showActivationMenu(int currentValue, int titleNo);
int showConnectionMenu(int currentValue, int titleNo);
int showSimIndexMenu(int currentValue, int titleNo);
int showTrxFilterMenu(int titleNo);
int showTrxFilterMenuRePrint(int titleNo);
int showWifiApMenu(WifiAPInfo *apInfos, int apNum, int selected, int titleNo);
int showBillInputTypeMenu(int titleNo);
int showSoundVolumeMenu(int currentValue, int titleNo);
int showScreenLightMenu(int currentValue, int titleNo);
int showBillTypeMenu(int currentValue, int titleNo);


/**************************************************************************************/
#endif /* MENU_H_ */
