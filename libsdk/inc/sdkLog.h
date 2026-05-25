/**
* @file  SdkLog.h
* @brief log Related control functions
* @author   zzx
* @date     2021-07-06
* @copyright Shenzhen Trendit Technology Co., LTD.
*/

#include "ddiglobal.h"

#ifndef _SDK_LOG_H_
#define _SDK_LOG_H_

#define SDK_LOG_OK                      0                               ///<LOG function returns success
#define SDK_LOG_ERR_BASE                -1300                           ///<LOG function returns a failure start error
#define SDK_LOG_ERR_BAD_INPUT_DATA      SDK_LOG_ERR_BASE - 1           ///<Input parameter error
#define SDK_LOG_ERR_TIMEOUT             SDK_LOG_ERR_BASE - 2           ///<Timeout

/**
 * Same usage as printf, output to USB serial port
 */
int sdkLogPrintf(const char *format, ...);

/**
 * Print general Info，Usage：LOG_I("the time is %s \r\n", "2021:07:06");
 */
#define LOG_I(arg...)     sdkLog("INFO", __FUNCTION__,  __LINE__, ##arg)

/**
 * Print hexadecimal data general information，Usage：LOG_I_HEX("the time is \r\n", "\x20\x21\x07\x06", 4);
 */
#define LOG_I_HEX(info, data, dataLen)   sdkLogHex("INFO", info, (uint8_t *)data, dataLen, __FUNCTION__,__LINE__)

/**
 * Print debug information，Usage：LOG_D("the time is %s \r\n", "2021:07:06");
 */
#define LOG_D(arg...)     sdkLog("DEBUG", __FUNCTION__,  __LINE__, ##arg)

/**
 *Print hexadecimal data debugging information，Usage：LOG_I_HEX("the time is \r\n", "\x20\x21\x07\x06", 4);
 */
#define LOG_D_HEX(info, data, dataLen)   sdkLogHex("DEBUG", info, (uint8_t *)data, dataLen, __FUNCTION__,__LINE__)

/**
 *print warning message，Usage：LOG_W("the time is %s \r\n", "2021:07:06");
 */
#define LOG_W(arg...)     sdkLog("WARN", __FUNCTION__,  __LINE__, ##arg)

/**
 *print warning message，Usage：LOG_I_HEX("the time is \r\n", "\x20\x21\x07\x06", 4);
 */
#define LOG_W_HEX(info, data, dataLen)   sdkLogHex("WARN", info, (uint8_t *)data, dataLen, __FUNCTION__,__LINE__)

/**
 *print error message，Usage：LOG_E("the time is %s \r\n", "2021:07:06");
 */
#define LOG_E(arg...)     sdkLog("ERROR", __FUNCTION__,  __LINE__, ##arg)

/**
 *print hexadecimal data error message，Usage：LOG_I_HEX("the time is \r\n", "\x20\x21\x07\x06", 4);
 */
#define LOG_E_HEX(info, data, dataLen)   sdkLogHex("ERROR", info, (uint8_t *)data, dataLen, __FUNCTION__,__LINE__)


void sdkLog(char const *tag, char const *file, uint32_t line, char const *fmt, ...);

void sdkLogHex(const char *tag, char *info, uint8_t *data, int32_t dataLen, const char *file, int32_t line);

void sdkLogOut(const char *p);

#define TrackLog sdkLogTrack(__FUNCTION__, __LINE__)

void sdkLogTrack(char const *func, int line);
/**
 * Set the print log level
 * @param level 0-No print，1-print ERROR information merely 2-PRINT ERROR+WARN，3-PRINT ERROR+WARN+DEBUG，4.print all
 */
void sdkLogSetLevel(const uint32_t level);

/**
 * dump sdk error info via USB
 */
void sdkLogDumpErrorLog(void);

void log_out(char const *tag, char const *file, uint32_t line, char const *fmt, ...);
#define logout(arg...) log_out("logout", __FUNCTION__, __LINE__, ##arg)

#endif
