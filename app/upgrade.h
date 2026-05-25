#ifndef _UPGRADE_H_
#define _UPGRADE_H_

#include "upgrade.h"
#include "typedefine.h"
#include "crossCutting.h"
#include "libUi.h"
#include "posInterface.h"
#include "LibTms.h"
#include "posplatform.h"
#include "tmsApi.h"

#define PLATFORM_DL_BLOCK_SIZE (5 * 1024)
#define PLATFORM_STATUSBAR_COLOR 0xe0e0e0
#define PLATFORM_BATTERYICON_COLOR 0x18AD22

#define TMS_BLOCK_SIZE  PLATFORM_DL_BLOCK_SIZE
#define CRC_BUFFER_SIZE 4096

// 2048 -> 4096
#define TMS_RESPONSE_HEAD_MAX_LEN       2048

#define READ_BAG_BUF_MAX   (TMS_BLOCK_SIZE + TMS_RESPONSE_HEAD_MAX_LEN)

#define PROGRESS_UPDATE_INTERVAL 1000  // Update progress display every 1 second
#define MIN(a,b) ((a) < (b) ? (a) : (b))


/**
 * 开始TMS更新流程（查询版本，请求下载）
 * @param[in] showErrTips  失败后是否需要错误提示
 * @return 成功返回SDK_OK,失败返回其他
 */
s32 tmsUpdate(bool showErrTips);

s32 tmsInstall(bool showTips, APPListInfo *appInfo,bool showMessage);

s32 downloadVersionHeader(TmsVersion *tv);

#endif
