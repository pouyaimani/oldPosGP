

#ifndef _DDI_RF_H_
#define _DDI_RF_H_


#include "ddi_common.h"


/*非接卡阅读器控制命令*/
#define     DDI_RF_CTL_VER              (0) //获取非接读卡器设备版本
#define     DDI_RF_CTL_SAK              (1) //获取选择应答SAK值
#define     DDI_RF_CTL_UID              (2) //卡片ID
#define     DDI_RF_CTL_MF_AUTH          (3) //Mifare卡认证
#define     DDI_RF_CTL_MF_READ_RAW      (4) //读取原始二进制数据
#define     DDI_RF_CTL_MF_WRITE_RAW     (5) //写原始二进制数据
#define     DDI_RF_CTL_MF_READ_VALUE    (6) //读取块值
#define     DDI_RF_CTL_MF_WRITE_VALUE   (7) //写块值
#define     DDI_RF_CTL_MF_INC_VALUE     (8) //增值操作
#define     DDI_RF_CTL_MF_DEC_VALUE     (9) //减值操作
#define     DDI_RF_CTL_MF_BACKUP_VALUE  (10) //块值备份
#define     DDI_RF_CTL_SET_PARAM        (11) //设置非接控制芯片参数
#define     DDI_RF_CTL_GET_PARAM        (12) //读非接控制芯片参数
#define     DDI_RF_CTL_EXCHANGE         (13) //非接交互(透传)
#define     DDI_RF_CTL_EXCHANGE_EXIST   (14) //判断非接交互(透传)接口是否存在

//ISO15693
#define DDI_RF_CTL_15693VTAG_GETUID                (20) //卡片ID
#define DDI_RF_CTL_15693VTAG_QUIET   			   (21) //保持静默
#define DDI_RF_CTL_15693VTAG_READY                 (22) //复位成READY
#define DDI_RF_CTL_15693VTAG_SELECT                (23) //选中卡片
#define DDI_RF_CTL_15693VTAG_GET_SYSINFO           (24) //获取系统信息
#define DDI_RF_CTL_15693VTAG_GET_BLOCK_STAT        (25) //获取数据块状态
#define DDI_RF_CTL_15693VTAG_SINGLE_B_READ         (26) //读单块
#define DDI_RF_CTL_15693VTAG_SINGLE_B_WRITE        (27) //写单块
#define DDI_RF_CTL_15693VTAG_MULT_B_READ           (28) //连续读读多块
#define DDI_RF_CTL_15693VTAG_MULT_B_WRITE          (29) //连续写多块
#define DDI_RF_CTL_15693VTAG_LOCK_BLOCK            (30) //锁定某一单块
#define DDI_RF_CTL_15693VTAG_WRITE_AFI             (31) //修改应用标识
#define DDI_RF_CTL_15693VTAG_LOCK_AFI              (32) //锁定应用标识
#define DDI_RF_CTL_15693VTAG_WRITE_DSFID           (33) //修改DSFID
#define DDI_RF_CTL_15693VTAG_LOCK_DSFID            (34) //锁定DSFID

//felica
#define	DDI_RF_CTL_FELICA_POLLING                  (40) //卡片IDm PMm SYSCODE
#define	DDI_RF_CTL_FELICA_REQ_SERVICE              (41) //请求服务
#define	DDI_RF_CTL_FELICA_REQ_RESPONSE             (42) //请求应答
#define	DDI_RF_CTL_FELICA_R_WHITOUT_ENCRYPTION     (43) //读取不带加密的数据
#define	DDI_RF_CTL_FELICA_W_WHITOUT_ENCRYPTION     (44) //写不带加密的块数据
#define	DDI_RF_CTL_FELICA_W_WHIT_ENCRYPTION        (45) //写带加密的块
#define	DDI_RF_CTL_FELICA_R_WHIT_ENCRYPTION        (46) //读带加密的块
#define	DDI_RF_CTL_FELICA_W_WHIT_ENCRYPTION_V2     (47) //新版写带加密的块数据
#define	DDI_RF_CTL_FELICA_R_WHIT_ENCRYPTION_V2     (48) //新版读带加密的块数据
#define	DDI_RF_CTL_FELICA_AUTH                     (49) //认证秘钥命令
#define	DDI_RF_CTL_FELICA_AUTH_V2                  (50) //新版认证秘钥命令
#define	DDI_RF_CTL_FELICA_RESET_MODE               (51) //将模式复位成MODE0
#define	DDI_RF_CTL_FELICA_REQ_CARD_VER             (52) //获取卡片系统版本
#define	DDI_RF_CTL_FELICA_REQ_SYSCODE              (53) //获取卡片系统版本

#if 0
//下面命令用于测试，不作为DDI接口使用
#define     DDI_RF_CTL_SET_LPMOD        (0x80) //设置循环模式(主要用于测试)
#define     DDI_RF_CTL_TEST_RTSA        (0x81) //Requirements for Transaction Send Application
#endif
//============================================
//对外函数声明
extern s32 ddi_rf_open (void);
extern s32 ddi_rf_close(void);
extern s32 ddi_rf_poweron (u32 nType);
extern s32 ddi_rf_poweroff (void);
extern s32 ddi_rf_get_status (void);
extern s32 ddi_rf_activate (void);
extern s32 ddi_rf_exchange_apdu (const u8*lpCApdu, u32 nCApduLen, u8*lpRApdu, u32 *lpRApduLen, u32 nRApduSize);
extern s32 ddi_rf_remove (void);
extern s32 ddi_rf_ioctl(u32 nCmd, u32 lParam, u32 wParam);
//============================================
typedef s32 (*core_ddi_rf_open) (void);
typedef s32 (*core_ddi_rf_close)(void);
typedef s32 (*core_ddi_rf_poweron) (u32 nType);
typedef s32 (*core_ddi_rf_poweroff) (void);
typedef s32 (*core_ddi_rf_get_status) (void);
typedef s32 (*core_ddi_rf_activate) (void);
typedef s32 (*core_ddi_rf_exchange_apdu) (const u8*lpCApdu, u32 nCApduLen, u8*lpRApdu, u32 *lpRApduLen, u32 nRApduSize);
typedef s32 (*core_ddi_rf_remove) (void);
typedef s32 (*core_ddi_rf_ioctl)(u32 nCmd, u32 lParam, u32 wParam);

#endif




