#ifndef __DDI_GPRS_H__
#define __DDI_GPRS_H__


#include "ddi_common.h"

#define DDI_GPRS_CTL_CHECKSIM                          0  //检测SIM是否存在
#define DDI_GPRS_GET_NET_INFO                          1  //获取无线网络信息
#define DDI_GPRS_INSER_HOME_CARD_CFG                   2  //将当前mcc和mnc插入配置文件
#define DDI_GPRS_DEL_HOME_CARD_CFG                     3  //将当前mcc和mnc从配置文件中删除
#define DDI_GPRS_SET_SWITCH_CELL_THRESHOLD             4  //设置切换基站的阈值
#define DDI_GPRS_HAPPENED_SWITCH_CELL                  5  //是否发生基站切换，通信压力测试程序记录使用
#define DDI_GPRS_CTL_CLOSE_PS                          6  //关闭数据模式
#define DDI_GPRS_HAPPENED_CLOSE_PS                     7  //是否发生关闭数据模式，通信压力测试程序记录使用
#define DDI_GPRS_CTL_PING_COMM                         8  //ping服务器
#define DDI_GPRS_CTL_LOCK_CELLS                        9 //锁定可切基站
#define DDI_GPRS_CTL_UNLOCK_CELLS                      10 //解锁可切基站
#define DDI_GPRS_CTL_GET_CELLS                         11 //获取附近的基站信息
#define DDI_GPRS_CTL_SWITCH_CELL                       12 //请求切换基站
#define DDI_GPRS_CTL_GET_SERVER_CELL                   13 //获取当前基站信息
#define DDI_GPRS_CTL_SET_OPTIMIZATION_SWITCH           14 //设置置优化策略开关
#define DDI_GPRS_CTL_REG_NET                           15 //repower sim and register net
#define DDI_GPRS_DISABLE_SWITCH_CELL                   16

#define DDI_GPRS_GET_MODULE_VER                        20//获取固件版本
#define DDI_GPRS_REPOWER                               21
#define DDI_GPRS_CTL_OPEN_AIRPLANE                     22
#define DDI_GPRS_CTL_CLOSE_AIRPLANE                    23
#define DDI_GPRS_CTL_CFG_NTP_SERVER                    24
#define DDI_GPRS_CTL_QRY_NTP                           25
#define DDI_GPRS_CTL_QRY_CGREG                         26   //查询是否注网
#define DDI_GPRS_GET_MODULE_APPVER                     27   //获取模块App版本
#define DDI_GPRS_GET_SSLCERTFIRST                      28   //判断SSL是否证书优先
#define DDI_GPRS_SET_SSLMOD                            29   //设置SSL模式
#define DDI_GPRS_SET_SSLVER                            30   //设置SSL版本

#define DDI_GPRS_GET_MODULE_ID                         31   //获取模块id
#define DDI_GPRS_SUPPORT_OTA                           32   //获取模块是否支持OTA
#define DDI_GPRS_EXC_OTA                               33   //执行ota升级
#define DDI_GPRS_GET_OTA_PROCESS                       34   //获取ota升级过程
#define DDI_GPRS_SET_SSLFILTE                          35   //设置SSL过滤协议

#define DDI_GPRS_CHANGE_BAUD                           36   //改变波特率
#define DDI_GPRS_GET_CURRENT_NET_TYPE                  37   //获取当前通讯的网络制式  LPARAM和WPARAM可不用设置，成功返回WIRE_CUR_NET_MODE_E，失败返回其它值
#define DDI_GPRS_GET_HOSTBYNAME                        38   //域名解析

// sxl?2022需要增加这些DDI //todo_add
#define DDI_GPRS_INPUT_SIM_PSW 39               // 设置sim卡密码
#define DDI_GPRS_CHANGE_SIM_PSW 40              // 修改sim卡密码
#define DDI_GPRS_FTM_MASTER_SWITCH 41           // 强发模式总开关
#define DDI_GPRS_FTM_BAND 42                    // 强发模式设置频段
#define DDI_GPRS_EXC_OTA_UPGRADE 43             // start OTA upgrade
#define DDI_GPRS_EXC_OTA_STOP 44                // stop OTA
#define DDI_GPRS_CTL_QUERYNETWORKINFO 45        // query network information
#define DDI_GPRS_CHANGE_SIM_CARD_ID 46          // 修改SIM卡座
#define DDI_GPRS_CHECK_SIM_CARD_ID 47           // 查询SIM卡座
#define DDI_GPRS_SET_FTM_MODE 48                // 设置强发模式，移远强发模式必须退出cumx，拨号
#define DDI_GPRS_TSET_8960_MODE 49              // 设置8960测试模式
#define DDI_GPRS_GET_SUPPORT_NET_TYPE 50        // 获取模块支持网络类型
#define DDI_GPRS_GET_SET_NET_TYPE 51            // 获取2G+4G模组当前设置的网络模式
#define DDI_GPRS_TSET_GPRS_MODE 52              // 设置GPRS测试模式，2G+4G模组才支持
#define DDI_GPRS_USSD_INIT 53                   // USSD初始化
#define DDI_GPRS_USSD_REQ 54                    // 设置USSD
#define DDI_GPRS_USSD_RSP 55                    // 请求USSD
#define DDI_GPRS_USSD_STOP 56                   // 关闭USSD测试
#define DDI_GPRS_SIM_CARD_STATUS 57             // 获取sim卡模式(双/单卡)
#define DDI_GPRS_SET_CSCS 58                    // 设置CSCS格式
#define DDI_GPRS_GET_CSCS 59                    // 获取CSCS格式
#define DDI_GPRS_TRANSPARENT_SWITCH 60          // 透传开关
#define DDI_GPRS_GET_TRANSPARENT_BUFF 61        // 获取透传数据
#define DDI_GPRS_GET_WIRE_MODULE_VENDER_TYPE 62 // 获取无线模块厂商、类型
#define DDI_GPRS_GET_WIRE_TEST_8960_STATUS 63   // 获取8960测试拨号状态
#define DDI_GPRS_SET_FOTA_APN              64   //设置FOTA APN
#define DDI_GPRS_GET_FOTA_APN              65   //获取FOTA APN
#define DDI_GPRS_OPEN_LOCAL_FOTA                       66   //打开无线模块本地fota
#define DDI_GPRS_CLOSE_LOCAL_FOTA                      67   //关闭无线模块本地fota
#define DDI_GPRS_GET_MODULE_TYPE_VER                   68   //获取无线模块类型、版本ID

#define DDI_GPRS_CMD_TRANSPARENT                       0xf0
#define DDI_GPRS_CTL_GET_CELLINFO                      0xf1
#define DDI_GPRS_CTL_CCIPCVERSION 0xf2
#define DDI_GPRS_CTL_ENTERSLEEP 0xf3
#define DDI_GPRS_CTL_EXITSLEEP 0xf4
#define DDI_GPRS_CTL_GETLASTERR 0xf5 // 获取上一次错误
#define DDI_GPRS_CTL_PING 0xf6       // send ping command
#define DDI_GPRS_CTL_GETLINKSTATUS 0xf7
#define DDI_GPRS_CTL_CTRLPOWEROFF 0xf8


typedef enum _SSL_AUTHEN_MOD
{
    SSL_AUTHEN_MOD_NONE=0,                  //不是用SSL模式
    SSL_AUTHEN_MOD_NOCERT,                  //SSL无证书模式
    SSL_AUTHEN_MOD_TRUST,                   //SSL TRUST认证(单向)
    SSL_AUTHEN_MOD_BIDIRECT,                //SSL 双向认证

}SSL_AUTHEN_MOD_t;


typedef enum{
    GPRS_STATUS_NONE = 0,               //空闲
    GPRS_STATUS_CONNECTING = 1,         //正在连接
    GPRS_STATUS_CONNECTED = 2,          //连接成功
    GPRS_STATUS_DISCONNECTED = 3        //连接断开
}SOCKET_STATUS_E;

typedef enum{
    SOCKET_TYPE_TCP,
    SOCKET_TYPE_UDP
}SOCKET_TYPE;

typedef enum{
    HOST_TYPE_IPADDR,     //ip地址形式
    HOST_TYPE_URL         //网址形式
}HOST_TYPE;

typedef enum
{
    WS_NO_ERR = 0,                     // 无错误信息
    WS_REGISTRATION_DENIED = 1,        // 注册网络被拒
    WS_NO_INSERT_SIM = 2,              // 未插入 SIM 卡
    WS_UNKNOW_SIM = 3,                 // 未知类型 SIM 卡
    WS_NEED_INPUT_SIM_PIN = 4,         // 需要输入 PIN
    WS_NEED_INPUT_SIM_PUK = 5,         // 需要输入 PUK
    WS_NEED_INPUT_SIM_PIN2 = 6,        // 需要输入 PIN2
    WS_NEED_INPUT_SIM_PUK2 = 7,        // 需要输入 PUK2
    WS_UNKNOW_WIRELESS_MODULE = 8,     // 未知无线模块
    WS_UNKNOW_MACHINE_TYPE = 9,        // 未知机型
    WS_NO_WIRELESS_MODULE = 10,        // 缺少无线模块
    WS_NO_CERT_SIM_DATA_ILLEGAL = 11,  // 认证 SIM 数据不合法
    WS_NO_CERT_SIM_MODULE_NOT_SUPPORT= 12, // 无线模块不支持认证 SIM 文件
}WIRE_CONTROL_FAIL_REASON_E;

//网络控制策略步骤
typedef enum
{
    WS_MODULE_POWER_ON = 0,         //上电
    WS_MODULES_INIT = 1,            // 模块初始化
    WS_SEARCHING_NETWORK = 2,       // 寻网中
    WS_ACTIVE_PDP,                  // 激活数据模式
    WS_ACTIVE_PDP_SUCCESS,          // 激活数据模式成功
    WS_INACTIVE_PDP,                // 去激活数据模式
    WS_MODULE_POWER_OFF,            //下电
    WS_MODULE_POWER_OFF_RELEASE_TIME,
    WS_CHECK_CMD                    //指令异常，检查指令执行是否ok
}WIRE_CONTROL_STRATEGY_STEP_E;

typedef enum
{
    WS_GET_WIRELESS_STATE = 0,          //获取无线状态类型
    WS_GET_REG_NETWORK_FAIL_REASON     //获取无线注册网络失败原因类型
}wireless_status_type_e;

//GPRS通讯
typedef struct
{
	u8 iccid[32];   //- SIM卡ID号
	u8 imsi[32];    //-SIM卡IMSI
}strSimInfo;
typedef struct
{
	u8 asLac[5+1];//localization area code or CDMA sid
	u8 asCi[9+1];	//cell identifier  or CDMA nid
	u8 asMcc[3+1];//country code
	u8 asMnc[2+1];//network operator code
	u8 asBsic[5+1];//CDMA bid
	//u8 asBaseStatinInfoGsm[512];//若终端可获取多组则以竖线分割。每组格式为：5位（10进制）LAC + 5位（10进制）cell
	u8 bIsBaseStationOK;
}strBasestationInfo;

typedef struct
 {
    s8 m_localip[16];   //本地 IP
    s8 m_gateway [16];  //本地网关
    s8 m_mask [16];     //子网掩码
    s8 m_dns1 [16];     //默认 dns
    s8 m_dns2 [16];     //备用 dns
    s8 m_default[32];
 }wireless_net_info_t;

typedef struct
{
    u16       mcc;
    u16       mnc;
    u32       lac;
    u32       cid;
    u8        bsic;
    u16       arfcn;
    s16       rxlev;
}str_cell_info;

//当前使用的无线网络是哪种
typedef enum
{
    WIRE_NET_2G,
    WIRE_NET_3G,
    WIRE_NET_4G
}WIRE_CUR_NET_MODE_E;

typedef enum{
    WIRE_VENDER_MTK             = 0x00,
    WIRE_VENDER_FIBOCOM         = 0x10,      //广和通
    WIRE_VENDER_LUAT            = 0x20,      //合众
    WIRE_VENDER_CHEERZING       = 0x30,      //骐俊
    WIRE_VENDER_QUECTEL         = 0x40,      //移远
    WIRE_VENDER_SIMCOM          = 0x50,      //simcom
    WIRE_VENDER_LONGSUNG        = 0x60,      //龙尚
    WIRE_VENDER_MEIGE           = 0x70,      //美格
    WIRE_VENDER_XINWEI          = 0x80,      //信位
    WIRE_VENDER_NEOWAY          = 0x90,      //有方
    WIRE_VENDER_YIWEN           = 0xA0,      //移文
    WIRE_VENDER_AILIAN          = 0xB0,      //爱联
    WIRE_VENDER_HUAXIN          = 0xC0,      //华芯
    WIRE_VENDER_JIULIAN         = 0xD0,      //九联
    WIRE_VENDER_CHEERZING_ASR   = 0xE0,      //骐俊ASR
    WIRE_VENDER_ZHONGYUNXINAN   = 0xF0,      //中云信安
    WIRE_VENDER_GAOXINXING      = 0x0100,    //高新兴
    WIRE_VENDER_XIAXIN          = 0x0200     //夏新
}WIRE_MODULE_VENDER_ID_E;

typedef enum{
    FIBOCOM_G500                    = 0x01 | WIRE_VENDER_FIBOCOM,
    FIBOCOM_L610                    = 0x02 | WIRE_VENDER_FIBOCOM,                //2G+4g
    FIBOCOM_L610_ONLY_4G            = 0x03 | WIRE_VENDER_FIBOCOM,                //仅4G

    LUAT_AIR724                     =0x1 | WIRE_VENDER_LUAT,


    CHEERZING_ML180                 =0x1 | WIRE_VENDER_CHEERZING,
    CHEERZING_MG2260                = 0x2 | WIRE_VENDER_CHEERZING,

    QUECTEL_EG500U                  =0x1 | WIRE_VENDER_QUECTEL,
    QUECTEL_EC600N                  =0x2 | WIRE_VENDER_QUECTEL,
    QUECTEL_EC600U                  =0x3 | WIRE_VENDER_QUECTEL,
    QUECTEL_EC600SLA                =0x4 | WIRE_VENDER_QUECTEL,                   //8M
    QUECTEL_EC600SLB                =0x5 | WIRE_VENDER_QUECTEL,                   //16M
    QUECTEL_EC600E                  =0x6 | WIRE_VENDER_QUECTEL,                   //移芯
    QUECTEL_EC600K                  =0x7 | WIRE_VENDER_QUECTEL,                   //移远1602模块
    QUECTEL_M25                     =0x8 | WIRE_VENDER_QUECTEL,                   //2G

    SIMCOM_A818M6                   =0x1 | WIRE_VENDER_SIMCOM,                    //8M的1601模块
    SIMCOM_A818M7                   =0x2 | WIRE_VENDER_SIMCOM,                    //16M的1601模块
    SIMCOM_A011M6                   =0x3 | WIRE_VENDER_SIMCOM,                    //8M的1603模块
    SIMCOM_A011M7                   =0x4 | WIRE_VENDER_SIMCOM,                    //16M的1603模块
    SIMCOM_A102M6                   =0x5 | WIRE_VENDER_SIMCOM,                    //8M的1603模块
    SIMCOM_A102M7                   =0x6 | WIRE_VENDER_SIMCOM,                    //16M的1603模块
    SIMCOM_2262M5                   =0x7 | WIRE_VENDER_SIMCOM,                    //4M的1606模块

    LONGSUNG_M570                   =0x1 | WIRE_VENDER_LONGSUNG,                  //龙尚模块

    MEIG_SLM322                     =0x1 | WIRE_VENDER_MEIGE,                     //美格模块
    MEIG_SS201                      =0x2 | WIRE_VENDER_MEIGE,                     //天喻模块
    TIANYU_SS201S                   =0x3 | WIRE_VENDER_MEIGE,                     //天喻1603模块
    TIANYU_SS207L                   =0x4 | WIRE_VENDER_MEIGE,                     //天喻1606L模块

    XINWEI_SE36N                    =0x1 | WIRE_VENDER_XINWEI,                    //信位模块

    NEOWAY_N715                     =0x1 | WIRE_VENDER_NEOWAY,                    //有方模块

    YIWEN_LA200                     =0x1 | WIRE_VENDER_YIWEN,                      //移文模块

    AILIAN_LT32                     =0x1 | WIRE_VENDER_AILIAN,                    //爱联模块

    HUAXIN_H606                     =0x1 | WIRE_VENDER_HUAXIN,                    //华芯模块

    JIULIAN_UMA502                  =0x1 | WIRE_VENDER_JIULIAN,                   //九联模块
    JIULIAN_UMA602                  =0x2 | WIRE_VENDER_JIULIAN,                   //移芯模块
    JIULIAN_UMA502_A6               =0x3 | WIRE_VENDER_JIULIAN,                   //8M九联1606模块
    JIULIAN_UMA502_A7               =0x4 | WIRE_VENDER_JIULIAN,                   //4M九联1606模块
    JIULIAN_UMA502_A9               =0x5 | WIRE_VENDER_JIULIAN,                   //4M九联1606L模块
    JIULIAN_UMA502_T9               =0x6 | WIRE_VENDER_JIULIAN,                   //九联1602模块

    QIJUN_ML160R                    =0x1 | WIRE_VENDER_CHEERZING_ASR,             //骐俊ASR160R模块
    QIJUN_ML160T                    =0X2 | WIRE_VENDER_CHEERZING_ASR,             //骐俊ASR160T模块
    QIJUN_ML160U                    =0X3 | WIRE_VENDER_CHEERZING_ASR,             //骐俊RDA160U模块
    QIJUN_ML160A                    =0X4 | WIRE_VENDER_CHEERZING_ASR,             //骐俊ASR160A模块

    GAOXINXING                      =0x1 | WIRE_VENDER_GAOXINXING,                //高新兴模块

    ZHONGYUNXINAN                   =0x1 | WIRE_VENDER_ZHONGYUNXINAN,             //中云信安模块

    XIAXIN_AL28E410                 =0x1 | WIRE_VENDER_XIAXIN,                    //夏新1606模块
    XIAXIN_AL20B600                 =0x2 | WIRE_VENDER_XIAXIN                     //夏新1606L模块

}WIRE_MODULE_ID_E;

typedef enum{
    OTA_DT_HTTP,                        //http方式升级
    OTA_DT_FTP                          //ftp方式升级
}OTA_DOWNLOAD_TYPE_E;

typedef enum{
    OTA_STEP_IDLE,                            //空闲
    OTA_STEP_DOWNLOAD,                        //下载
    OTA_STEP_UPGRADE                          //升级
}OTA_STEP_E;

typedef enum{
    HS_IDLE,                      //空闲
    HS_PROCESSING,                //正在执行
    HS_EXEC_SUCC,                 //执行完成---成功
    HS_EXEC_FAIL                  //执行完成---失败
}HANDLE_STEP_E;

typedef struct{
    HANDLE_STEP_E m_handle_step;
    s32 m_val;                     //step为OTA_STEP_DOWNLOAD，这个值表示下载的百分比
}ota_process_value_t;

typedef struct{
    OTA_DOWNLOAD_TYPE_E m_fota_type;
    s8 m_url[128];
    s8 m_filename[32];     //ftp需要
    s8 m_username[32];     //ftp需要
    s8 m_password[32];     //ftp需要
}module_ota_param_t;

typedef enum{
    WIRELESS_BAUD_TYPE_NORMAL,     //正常波特率115200
    WIRELESS_BAUD_TYPE_PLUS        //为提升下载速度，波特率提到23040
}WIRELESS_BAUD_TYPE_E;

#if(WIRELESS_USE_UART_RING == TRUE)
typedef struct __WIRELESS_SOCKET_QIRD
{
    u8 m_ifgcnt_id;
    u8 m_socket_id;
    u8 m_packe_num;
    u16 m_len;
    u32 m_tlen;
}wireless_socket_qird_t; //socket缓存接收数据
#endif

typedef struct
{
    s8 m_apn[64];
    s8 m_username[64];
    s8 m_password[64];
}wireless_apn_into_t; 

//=====================================================
//对外函数声明
s32 ddi_gprs_open(void);
s32 ddi_gprs_close(void);
s32 ddi_gprs_get_signalquality(u8 *prssi, u16 *prxfull);
s32 ddi_gprs_telephony_dial(u8 *num);
s32 ddi_gprs_telephony_hangup(void);
s32 ddi_gprs_telephony_answer(void);
s32 ddi_gprs_get_pdpstatus(wireless_status_type_e wireless_status_type);
s32 ddi_gprs_set_apn(u8* apn, u8* user, u8* psw);
s32 ddi_gprs_socket_create(u8 type, u8 mode, u8 *param, u16 port);
s32 ddi_gprs_socket_send(s32 socketid, u8 *wbuf, u32 wlen);
s32 ddi_gprs_socket_recv(s32 socketid, u8 *rbuf, u32 rlen);
s32 ddi_gprs_socket_close(s32 socketid);
s32 ddi_gprs_socket_get_status(s32 socketid);
s32 ddi_gprs_get_siminfo(strSimInfo *sim_info);
s32 ddi_gprs_get_imei(u8 *imei_buf, u32 buf_size);
s32 ddi_gprs_get_basestation_info(strBasestationInfo *basestation_info);
s32 ddi_gprs_ioctl(u32 nCmd, u32 lParam, u32 wParam);
//=================================================
typedef s32 (*core_ddi_gprs_open)(void);
typedef s32 (*core_ddi_gprs_close)(void);
typedef s32 (*core_ddi_gprs_get_signalquality)(u8 *prssi, u16 *prxfull);
typedef s32 (*core_ddi_gprs_telephony_dial)(u8 *num);
typedef s32 (*core_ddi_gprs_telephony_hangup)(void);
typedef s32 (*core_ddi_gprs_telephony_answer)(void);
typedef s32 (*core_ddi_gprs_get_pdpstatus)(wireless_status_type_e wireless_status_type);
typedef s32 (*core_ddi_gprs_set_apn)(u8* apn, u8* user, u8* psw);
typedef s32 (*core_ddi_gprs_socket_create)(u8 type, u8 mode, u8 *param, u16 port);
typedef s32 (*core_ddi_gprs_socket_send)(s32 socketid, u8 *wbuf, u32 wlen);
typedef s32 (*core_ddi_gprs_socket_recv)(s32 socketid, u8 *rbuf, u32 rlen);
typedef s32 (*core_ddi_gprs_socket_close)(s32 socketid);
typedef s32 (*core_ddi_gprs_socket_get_status)(s32 socketid);
typedef s32 (*core_ddi_gprs_get_siminfo)(strSimInfo *sim_info);
typedef s32 (*core_ddi_gprs_get_imei)(u8 *imei_buf, u32 buf_size);
typedef s32 (*core_ddi_gprs_get_basestation_info)(strBasestationInfo *basestation_info);
typedef s32 (*core_ddi_gprs_ioctl)(u32 nCmd, u32 lParam, u32 wParam);

#endif /* __DDI_WIFI_H__ */
