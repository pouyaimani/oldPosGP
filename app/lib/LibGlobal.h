/**
  * @file LibGlobal.h
  * @author chensr
  * @date 2022-04-07
  * @copyright Shenzhen Trendit Technology Co., LTD.
  */
#ifndef _APP_LIB_GLOBAL_H
#define _APP_LIB_GLOBAL_H

#include "ddiglobal.h"
#include "sdkGlobal.h"

#include "stdio.h"
#include "stdlib.h"
#include "time.h"


#include "cJSON.h"



#include "CONFIG.h"



#include "LibCommu.h"
#include "LibTransmit.h"
#include "LibTransmitHttp.h"
#include "crossCutting.h"

#define MAX_PARTS 10

#define LIB_ERR_BASE                       (-19900)
#define LIB_ERR_REVERSE                    LIB_ERR_BASE + (-1)
#define LIB_ERR_RESPONSE                   LIB_ERR_BASE + (-2)
#define LIB_ERR_PARAM                      LIB_ERR_BASE + (-3)
#define LIB_ERR_MALLOC                     LIB_ERR_BASE + (-4)
#define LIB_ERR_ELEC_READ                  LIB_ERR_BASE + (-5)
#define LIB_TRANSMIT_ERR_BUILD_DATA -101

#define TraceE LOG_E
#define TraceD LOG_D

#define Assert(exp) (exp)
#define Verify(exp)   (exp)

#define sdkKeyEqual(key1, key2) (key1 == key2)

#define sdkGetMem sdkSysGetMem
#define sdkFreeMem sdkSysFreeMem

#define sdkGetPersistentMem sdkSysGetMem
#define sdkFreePersistentMem sdkSysFreeMem

#define ATTRIBUTE __attribute__((packed))

#define KEY_MASK_0 (0x01<<0)
#define KEY_MASK_1 (0x01<<1)
#define KEY_MASK_2 (0x01<<2)
#define KEY_MASK_3 (0x01<<3)
#define KEY_MASK_4 (0x01<<4)
#define KEY_MASK_5 (0x01<<5)
#define KEY_MASK_6 (0x01<<6)
#define KEY_MASK_7 (0x01<<7)
#define KEY_MASK_8 (0x01<<8)
#define KEY_MASK_9 (0x01<<9)
#define KEY_MASK_ENTER (0x01<<10)
#define KEY_MASK_ESC (0x01<<11)
#define KEY_MASK_UP (0x01<<12)
#define KEY_MASK_DOWN (0x01<<13)
#define KEY_MASK_FUNCTION (0x01<<13)
#define KEY_MASK_CLEAR (0x01<<15)
#define KEY_MASK_ALL   (0xFFFFFFFF)

#define SDK_KEY_ESC KEY_VALUE_ESC
#define SDK_KEY_UP KEY_VALUE_UP
#define SDK_KEY_DOWN KEY_VALUE_DOWN
#define SDK_KEY_ENTER KEY_VALUE_ENTER
#define SDK_KEY_0 KEY_VALUE_0
#define SDK_KEY_9 KEY_VALUE_9
#define sdkTimerGetId sdkSysGetTicks
#define sdkTimerIsEnd sdkSysIsTimerEnd



#endif
