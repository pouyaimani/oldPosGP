#ifndef __SDK_UTILS_H__
#define __SDK_UTILS_H__

#define SDK_OK                       (1) 
#define SDK_EQU                      (0) 
#define SDK_ERR                      (-1)
#define SDK_TIME_OUT                 (-2)
#define SDK_EBUSY                    (-3)
#define SDK_ENODEV                   (-4)
#define SDK_EACCES                   (-5)
#define SDK_PARA_ERR                 (-6)
#define SDK_EIO                      (-7)
#define SDK_EDATA                    (-8)
#define SDK_EPROTOCOL                (-9)
#define SDK_ETRANSPORT               (-10)
#define SDK_ESIM                     (-11)
#define SDK_EOPERATION               (-12)
#define SDK_ESET_APN                 (-13)
#define SDK_EWOULD_BLOCK             (-14)
#define SDK_EOVERFLOW                (-15)
#define SDK_ESC                      (-16)
#define SDK_FUN_NULL                 (-17)
#define SDK_NO_SUPPORT               (-18)
#define SDK_ERR_DEVICE_TRIGGERED     (-19)
#define SDK_ENO_CELL                 (-20)
#define SDK_IDLE                     (-21)
#define SDK_ERR_LINK                 (-22)

#define HASHTYPE_1    0
#define HASHTYPE_256  1

#define NULL ((void*)0)


void sdkUtilBeepOk(void);
void sdkUtilBeepErr(void);
s32 sdkUtilsCalcCrc16(const u8 *pucSrc, u32 siSrcLen);
s32 sdkUtilsBcdToAsc(u8 *pasDest, const u8 *pbcSrc, s32 siBcdSrclen);
s32 sdkUtilsBcdToU16(u16 *pusDest, const u8 *pbcSrc, s32 siSrclen);
s32 sdkUtilsBcdToU32(u32 *puiDest, const u8 *pbcSrc, s32 siSrclen);
s32 sdkUtilsU16ToBcd(u8 *pbcDest, u16 const usSrc, u32 uiDestLen);
s32 sdkUtilsAscToBcd(u8 *pbcDest, const char *pasSrc, u32 siSrclen);

#endif