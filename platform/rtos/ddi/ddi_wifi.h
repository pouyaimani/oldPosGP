#ifndef __DDI_WIFI_H__
#define __DDI_WIFI_H__


#include "ddi_common.h"




#define WIFI_WORK_MODE_STATION (1)
#define WIFI_WORK_MODE_SOFTAP (2)
#define WIFI_WORK_MODE_SOFTAT_STATION (3)

#define WIFI_TRANSFER_MODE_NORMAL (0)
#define WIFI_TRANSFER_MODE_TRANSPARENT (1)

#define WIFI_CONNECT_MODE_SINGLE (0)
#define WIFI_CONNECT_MODE_MULTIPLE (1)

#define WIFI_SLEEP_MODE_DISABLE (0)
#define WIFI_SLEEP_MODE_LIGHT (1)
#define WIFI_SLEEP_MODE_MODEM (2)

#define WIFI_SOCKET_TYPE_TCP (0)
#define WIFI_SOCKET_TYPE_UDP (1)
#define WIFI_SOCKET_TYPE_SSL (2)

#define WIFI_STATUS_CONNECTING (0)
#define WIFI_STATUS_INITIALIZED (1)
#define WIFI_STATUS_CONNECTED 	(2)

#define WIFI_STATUS_CONNECT_AP_CONNECTING (0)
#define WIFI_STATUS_CONNECT_AP_DISCONNECTED (1)
#define WIFI_STATUS_CONNECT_AP_CONNECTED  (2)
#define WIFI_STATUS_CONNECT_AP_PASSWORD_INVALID  (3)


#define WIFI_STATUS_SCAN_AP_PROCEEING  (0)
#define WIFI_STATUS_SCAN_AP_SUCCESSED  (1)

#define WIFI_SOCKET_STATUS_DISCONNECTED (0)
#define WIFI_SOCKET_STATUS_CONNECTING (1)
#define WIFI_SOCKET_STATUS_CONNECTED (2)

#define WIFI_STATUS_CONNECT_WEB_START (0)
#define WIFI_STATUS_CONNECT_WEB_FINISH (1)
#define WIFI_STATUS_CONNECT_WEB_FAIL (2)
#define WIFI_STATUS_CONNECT_WEB_CLOSE (3)




//kal events defines
#if 0
#define KAL_EVENT_AT_RESPONSE_SUCCESS (0x1 << 1)
#define KAL_EVENT_AT_READER_CLOSED (0x1 << 2)
#define KAL_EVENT_AT_READER_CLOSED_CONFIRM (0x1 << 3)
#define KAL_EVENT_AT_WRITE_SOCKET_DATA (0x1 << 4)
#define KAL_EVENT_DATA_CONSUMED (0x1 << 5)
#endif

#define WIFI_IOCTL_UPDATE    			1
#define WIFI_IOCTL_GET_FIRMWARE_VER 	2  //增加获取WIFI版本接口
#define WIFI_IOCTL_GET_SSID             3  //增加获取WIFI SSID
#define WIFI_IOCTL_GET_NET_INFO         4
#define WIFI_IOCTL_CREAT_TCP_SERVER     5
#define WIFI_IOCTL_TCP_SERVER_ACCEPT    6
#define WIFI_IOCTL_TCP_SERVER_CLOSE     7
#define WIFI_IOCTL_CFG_NTP_SERVER       8
#define WIFI_IOCTL_GET_NTP              9
#define WIFI_IOCTL_REG_EVENT            10          //注册事件上报
#define WIFI_IOCTL_GET_CONNECTAP_ERRNO  11          //获取连接热点失败信息
#define WIFI_IOCTL_GET_LOCATION         12          //获取定位的经纬度
#define WIFI_IOCTL_SET_OTA_UPGRADE      13          //设置wifi模块OTA自升级，需传URL
#define WIFI_IOCTL_GET_MAC_ADDR         14          //获取wifi MAC地址
#define WIFI_IOCTL_SET_MAC_ADDR         15          //设置wifi MAC地址
#define WIFI_IOCTL_GET_AP_CONNECT_CLIENT_INFO   16          //获取AP配网时已连接的客户端信息
#define WIFI_IOCTL_IS_DUAL_FREQUENCY    17          //是否是双频的WIFI
#define WIFI_IOCTL_GET_MODULE_TYPE      18          //获取wifi模块型号
#define WIFI_IOCTL_GET_MODULE_ID        19          //获取模块id
#define WIFI_IOCTL_SUPPORT_OTA          20          //获取模块是否支持OTA
#define WIFI_IOCTL_EXC_OTA              21          //执行OTA升级
#define WIFI_IOCTL_GET_OTA_PROCESS      22          //获取OTA状态
#define WIFI_IOCTL_CREATE_SOCKET		23			//创建wifi socket, lParam传递wifi_socket_info_t
#define WIFI_IOCTL_CREAT_WEB_SERVER     24          //创建web server网页配网
#define WIFI_IOCTL_GET_CREAT_WEB_STATUS 25          //创建web server网页配网状态
#define WIFI_IOCTL_WEB_SERVER_CLOSE     26          //关闭web server网页配网
#define WIFI_IOCTL_GET_WEB_CONFIG       27          //获取web server网页配网参数
#define WIFI_IOCTL_CREAT_AP_SERVER      28          //AP配网带多参数模式
#define WIFI_IOCTL_ASSIGN_MODULE_MAC    29
#define WIFI_IOCTL_CLEAR_RF_PARAM       0xf0          //清除RF射频参数
#define WIFI_IOCTL_CMD_TRANSPARENT      0xf1          //透明传输     由应用层直接发送wifi指令
#define WIFI_IOCTL_CMD_REPOWER          0xf2          //透明传输     由应用层直接发送wifi指令


typedef struct
{
    s8 m_longitude[20];    //经度
    s8 m_latitude[20];     //纬度
}wifi_location_t;




#define WIFI_VER_AT    0
#define WIFI_VER_SDK   1

typedef enum{
    WIFI_AIRKISS_FREE = 0,       //空闲
    WIFI_AIRKISS_SEARCHING,      //正在配网中
    WIFI_AIRKISS_GETCONFIGING,   //正在获取wifi ssid、password
    WIFI_AIRKISS_GETCONFIG,      //已经获取到 wifi ssid、password
    WIFI_AIRKISS_CONNECTING,     //正在连接网络中
    WIFI_AIRKISS_DHCP_TIMEOUT,   //网络获取IP超时
    WIFI_AIRKISS_CONNECT_OK,     //网络连接成功
    WIFI_AIRKISS_CONNECT_ERR,    //网络连接失败
    WIFI_AIRKISS_GETCONFIG_CONNECTFAIL,      //已经获取到 wifi ssid、password，连接失败
}WIFI_AIRKISS_STEP_E;

typedef struct __WIFI_IOCTL_UPDATE
{
    u8 *m_filename;         //下载的文件
    u32 m_start;            //下载的起始位置
    u32 m_size;             //下载的大小
    u32 m_address;          //下载文件类型
}wifi_ioctl_update_t;

typedef struct __WIFI_APINFO{
    u32 m_ecn;
    u8 m_ssid[64];
    s32 m_rssi;
    u8 m_mac[18];
    s32 m_channel;
    s32 m_freq_offset;
    s32 m_freq_cali;
    s32 m_pairwise_cipher;
    s32 m_group_cipher;
    s32 m_bgn;
    s32 m_wps;
} wifi_apinfo_t;

typedef struct 
 {
    s8 m_localip[16]; //本地 IP
    s8 m_gateway [16]; //本地网关
    s8 m_mask [16]; //子网掩码
    s8 m_dns1 [16]; //默认 dns
    s8 m_dns2 [16]; //备用 dns
    s8 m_macid[32];
 }wifi_net_info_t;

typedef enum
{
    WF_NO_ERR = 0,                     // 无错误信息
    WF_AP_IS_NULL = 1,                 // 热点名未配置
    WF_NO_WIFI_MODULE = 2,             // 缺少wifi模块
    WF_WIFI_AP_PASSWORD_IS_INVALID,    // AP密码不对
}WIFI_CONTROL_FAIL_REASON_E;

//网络控制策略步骤
typedef enum
{
    WIFI_MODULE_POWER_ON = 0,         //上电
    WIFI_MODULES_INIT = 1,            // 模块初始化
    WIFI_MODULES_OPEN_SUCCESS,        //wifi模块打开成功
    WIFI_AP_CONNECTTING,              // 连接热点中
    WIFI_AP_CONNECTTED,               // 连接热点成功
    WIFI_AP_DISCONNECT,               // 断开热点连接
    WIFI_MODULE_POWER_OFF,            //下电
    WIFI_CHECK_CMD                    //指令异常，检查指令执行是否ok
}WIFI_CONTROL_STRATEGY_STEP_E;

typedef enum
{
    WIFI_GET_REG_NETWORK_STATE = 0,      //获取wifi状态类型
    WIFI_GET_REG_NETWORK_FAIL_REASON     //获取wifi网络失败原因类型
}wifi_status_type_e;

typedef enum{
    WN_EVENT_TCP_CONNECTED,              //tcp连接成功
    WN_EVENT_TCP_DISCONNECT,             //tcp连接断开
    WN_EVENT_TCP_DATA_IN                 //收到后台数据
}WIFI_NOTIFY_EVENT_E;

//连接ap失败信息
typedef enum{
    WC_NO_ERR,
    WC_CONNECT_OVERTIME,                 //连接超时
    WC_PASSWORD_INVALID,                 //密码错误
    WC_NO_AP,                            //热点不存在
    WC_LINK_FAIL,                        //连接失败
    WC_DHCP_TIMEOUT                      //DHCP获取ip超时
}WIFI_CONNECT_AP_ERR_E;

//wifi模块类型
typedef enum{
    WIFI_MODULE_ESP_8266 = 1,                    //乐鑫wifi esp8266
    WIFI_MODULE_HF_LPD_100,                      //汉枫wifi lpd100

}WIFI_MODULE_TYPE;


typedef enum{
    WIFI_VENDER_ESP             = 0x0100,      //乐鑫
    WIFI_VENDER_HF              = 0x0200,      //汉枫
    
}WIFI_MODULE_VENDER_ID_E;

typedef enum{
    WIFI_OTA_STEP_IDLE,                            //空闲
    WIFI_OTA_STEP_DOWNLOAD,                        //下载
    WIFI_OTA_STEP_UPGRADE                          //升级
}WIFI_OTA_STEP_E;

typedef enum{
    WIFI_HS_IDLE,                      //空闲
    WIFI_HS_PROCESSING,                //正在执行
    WIFI_HS_EXEC_SUCC,                 //执行完成---成功
    WIFI_HS_EXEC_FAIL                  //执行完成---失败
}WIFI_HANDLE_STEP_E;

typedef struct{
    WIFI_HANDLE_STEP_E m_handle_step;
    s32 m_val;                     //step为OTA_STEP_DOWNLOAD，这个值表示下载的百分比
}wifi_ota_process_value_t;


typedef struct __WIFI_SOCKET_INFO{
    u8 m_type;
    u8 m_mode;
    u8 *m_address;
    u16 m_port;
    u32 m_recv_buf_max_len;		//如果为0的话，使用底层默认的socket的值，否则使用传递的值
} wifi_exc_socket_info_t;


typedef s32 (*wifi_notify_event_func)(WIFI_NOTIFY_EVENT_E event, u32 lparam, u32 wparam);


//=====================================================
//对外函数声明
s32 ddi_wifi_open(void);
s32 ddi_wifi_close(void);
s32 ddi_wifi_scanap_start(wifi_apinfo_t *lp_scaninfo, u32 apmax);
s32 ddi_wifi_scanap_status(u32 *ap_num);
s32 ddi_wifi_connectap_start(u8 *ssid, u8 *psw, u8 *bssid);
s32 ddi_wifi_connectap_status (void);
s32 ddi_wifi_disconnectap(void);
s32 ddi_wifi_socket_create_start(u8 type, u8 mode, u8 *param, u16 port);
s32 ddi_wifi_socket_get_status(s32 socketid);
s32 ddi_wifi_socket_send(s32 socketid, u8 *wbuf, s32 wlen);
s32 ddi_wifi_socket_recv(s32 socketid, u8 *rbuf, s32 rlen);
s32 ddi_wifi_socket_close(s32 socketid);
s32 ddi_wifi_get_signal(s32 *rssi);
s32 ddi_wifi_ioctl(u32 nCmd, u32 lParam, u32 wParam);

s32 ddi_wifi_start_airkiss(void);
s32 ddi_wifi_get_airkiss_status(void);
s32 ddi_wifi_get_airkiss_config(    u8 *ssid, u8 *password);
s32 ddi_wifi_stop_airkiss(void);


//===============================================
typedef	s32 (*core_ddi_wifi_open)(void);
typedef	s32 (*core_ddi_wifi_close)(void);
typedef s32 (*core_ddi_wifi_scanap_start)(wifi_apinfo_t *lp_apinfo, u32 ap_num);
typedef s32 (*core_ddi_wifi_scanap_status) (u32 *ap_num);
typedef	s32 (*core_ddi_wifi_connectap_start)(u8 *ssid, u8 *psw, u8 *bssid);
typedef s32 (*core_ddi_wifi_connectap_status)(void);
typedef	s32 (*core_ddi_wifi_disconnectap)(void);
typedef	s32 (*core_ddi_wifi_socket_create_start)(u8 type, u8 mode, u8 *param, u16 port);
typedef s32 (*core_ddi_wifi_socket_get_status)(s32 socketid);
typedef	s32 (*core_ddi_wifi_socket_send)(s32 socketid, u8 *wbuf, s32 wlen);
typedef	s32 (*core_ddi_wifi_socket_recv)(s32 socketid, u8 *rbuf, s32 rlen);
typedef	s32 (*core_ddi_wifi_socket_close)(s32 socketid);
typedef	s32 (*core_ddi_wifi_get_signal)(s32 *rssi);
typedef s32 (*core_ddi_wifi_ioctl)(u32 nCmd, u32 lParam, u32 wParam);
typedef s32 (*core_ddi_wifi_start_airkiss)(void);
typedef s32 (*core_ddi_wifi_get_airkiss_status)(void);
typedef s32 (*core_ddi_wifi_get_airkiss_config)(    u8 *ssid, u8 *password);
typedef s32 (*core_ddi_wifi_stop_airkiss)(void);


#endif /* __DDI_WIFI_H__ */
