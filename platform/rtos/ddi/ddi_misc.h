

#ifndef _DDI_MISC_H_
#define _DDI_MISC_H_

//#include "ddi.h"
//#include "pciglobal.h"

#include "ddi_common.h"

#define RTC_ENABLE
//-------------------------
//机身号
typedef enum _SNType
{
     SNTYPE_POSSN,
     SNTYPE_APCUPID,
     SNTYPE_SPCUPID,
     SNTYPE_CSN
}SNType;
//------------------------------
//底层固件版本
typedef enum _FIRMWARETYPE
{
    FIRMWARETYPE_APBOOT,
    FIRMWARETYPE_APCORE,
    FIRMWARETYPE_APVIVA,
    FIRMWARETYPE_APMANAGE,
    FIRMWARETYPE_APAPP,
    FIRMWARETYPE_SPBOOT,
    FIRMWARETYPE_SPCORE,
    FIRMWARETYPE_SPAPP,
    FIRMWARETYPE_ROMTYPE,
    FIRMWARETYPE_HW,
}FIRMWARETYPE;
//-----------------------------------------
//电池
#define     DDI_POWER_NULL               0//电池电量不足，关机
#define     DDI_POWER_ZERO               1//电池0格
#define     DDI_POWER_ONE                2//电池1格
#define     DDI_POWER_TWO                3//电池2格
#define     DDI_POWER_THREE              4//电池3格
#define     DDI_POWER_FOUR               5//电池4格
#define     DDI_POWER_FIVE               6//电池5格

#define     DDI_POWER_NO_AD              0 //无外电
#define     DDI_POWER_AD_CHARGE          1//有外电，充电中
#define     DDI_POWER_AD_NO_CHARGE       2//有外电，未充电
#define     DDI_POWER_AD_CHARGE_FULL     3//有外电，充电满
#define     DDI_POWER_AD_BATTERY_ERR     4//有外电，电池故障

#define     DDI_POWER_CHARGE_FULL_VOL    4091  //充电满的阈值

typedef enum
{
   //DDI_BATTERY_LOW_POWEROFF = 0,
   //DDI_BATTERY_LOW_TX_PROHIBIT,
   DDI_BATTERY_LOW_WARNING = 0,
   DDI_BATTERY_LEVEL_0,
   DDI_BATTERY_LEVEL_1,
   DDI_BATTERY_LEVEL_2,
   DDI_BATTERY_LEVEL_3, 
   DDI_BATTERY_LEVEL_4, /* BATTERY_LEVEL_4 */
   DDI_BATTERY_LEVEL_5, /* BATTERY_LEVEL_5 */
   DDI_BATTERY_LEVEL_6 = DDI_BATTERY_LEVEL_5, /* BATTERY_LEVEL_6 */
   DDI_BATTERY_LEVEL_LAST = 9,
}DDI_battery_level_enum;

typedef struct __POWER_STATUS
{
    u8 m_aclinestate;       //USB充电状态,  0:USB已拔出 1:USB正在充电
    u8 m_batteryflg;        //电池的从点状态,0:未充电(电池满也是这个状态) 
                            //               4:充电中
    DDI_battery_level_enum m_batterylevel;
    u8 m_batterylifepercent;    //电池电量百分比
    u8 m_batteryisexist;    //电池在位判断, 0: 不存在， 1: 存在
    u32 m_batteryvol;       //电池电压，单位:mV
    u32 m_batterytemper;    //电池温度，单位为0.01C,获取不到温度为0
}power_status_t; 

#if 0
struct _strBatSta
{
    u16 vol;//电压值，mv
    u8 per;//电量 0-100;
    u8 exp;//是否有外电，1，有，0 无
    u8 chg;//是否在充电，
    u8 stag;//电量格数
    u16 bottonvol;//纽扣电池电压，先要打开检测，数据才是有效的
/*    
#define PWR_BAT_CHG_NO      0//未充电
#define PWR_BAT_CHG_ING     1//正在充电(快充)
#define PWR_BAT_CHG_SLOW    2//慢充(充满后再充半小时)
#define PWR_BAT_CHG_OK      3//充电结束   
*/    
};
#endif

#if 0
typedef struct _PCI_CORE_VERINFO
{
	u8 ver[20];
}PCI_CORE_VERINFO;
#endif


//SP security status
#define SPSTATUSMACHINE_BOOTSTART     0
#define SPSTATUSMACHINE_BOOTDOWNLOAD  1
#define SPSTATUSMACHINE_CORESTART     2
#define SPSTATUSMACHINE_APPRUN        3



typedef struct{
    
	u8 spstatusmachine;
	
	u8 spsecurestatus_secureenableflag:1;  //bit 0
	u8 spsecurestatus_tamperstatus:1;      //bit 1
	u8 spsecurestatus_bootstatus:1;        //bit 2
	u8 spsecurestatus_corestatus:1;        //bit 3
	u8 spsecurestatus_appstatus:1;         //bit 4
	u8 spsecurestatus_seucerkeystatus:1;   //bit 5
	u8 spsecurestatus_lock:1;              //bit6
	u8 spsecurestatus_resettype:1;         //bit7
    
	u8 spsecurestatus_trenditpkstatus:1;   //bit 0
	u8 spsecurestatus_acquirerpkstatus:1;  //bit 1
	u8 spsecurestatus_fanqieenableflag:1;  //bit 2
	u8 spsecurestatus_fanqiestatus:1;      //bit 3
	u8 spsecurestatus_fanqiejiexist:1;    //bit 4
	u8 spsecurestatus_authenskexist:1;    //bit 5
	u8 spsecurestatus_updateflag:1;       //bit 6
	u8 spsecurestatus_reserved:1;         // bit 7 
	u8 reserved[5];                      // reserved for future use

	u8 tamperdetectedreg[4];            //触发时触发寄存器值
	u8 currenttamperreg[4];           //当前触发寄存器值
	u8 tampercount[4];
	u8 unlockmode; 
    
	
}SPSTATUS;

//--------------------------------------------
typedef struct _strMCUPARAM_IOCTL
{
    u8* m_param;
    u16 m_sn;
    u16 m_paramlen;
    u16 m_offset;
    u16 m_ruf;
}strMCUparam_ioctl_t;


typedef struct _mem_info{
    u32 m_remaining_memory;   //
    u32 m_remaining_block;    
    s8 reserve[12];
}mem_info_t;

typedef struct _mem_realloc{
    void *m_ap;
    u16  m_size;
    u8   m_id;
    u8   m_rfu[1];
}mem_realloc_t;

typedef struct _cmdparse_result{
    u16 m_cmd;
    u16 m_result;            //处理状态
}cmdparse_result_t;

//#define MISC_IOCTL_MCUCALIBRATE     0       //MCU内部震荡校准
#define MISC_IOCTL_SET_UPDATEFLG    1       //设置UPDATE标志
#define MISC_IOCTL_CLR_UPDATEFLG    2       //清除UPDATE标志
#define MISC_IOCTL_GET_WAKEUPPIN    3       //获取WAKEUP管脚状态
//#define MISC_IOCTL_SETHWSNANDSNKEY  4       //设置硬件序列号及序列号密钥
#define MISC_IOCTL_SETMCUPARAM      4       //设置参数
#define MISC_IOCTL_GETMCUPARAM      5       //获取参数
#define MISC_IOCTL_MCUPARAMINITIAL  6       //参数初始化
#define MISC_IOCTL_GETHWVER         7       //获取硬件版本号
#define MISC_IOCTL_GETGPRSMODULEVERSION 8    //获取GPRS模块版本号
#define MISC_IOCTL_GETTMSMACHINETYPEID 9   //获取TMS升级机器类型设别号
#define MISC_IOCTL_GET_DEBUGFLAG      11       //获取DEBUG标志
#define MISC_IOCTL_SPCANCEL        12     //取消sp发送指令
#define MISC_IOCTL_SETCHARGESTATUS 13     //设置充电状态，wParam为1开始充电 0停止充电
#define MISC_IOCTL_GET_SYSTEM_MEM         14        //获取系统剩余内存
//sxl20190929 在这里获取SP CHIP ID
#define MISC_IOCTL_GET_SPCHIPID           15        //获取 SP chip ID

#define MISC_IOCTL_SUPPORT_FILESIGNVERIFY  16       //是否支持文件验签

#if 0
#define MISC_IOCTL_SETHWSN                 20       //设置硬件SN号

#define MISC_IOCTL_GETRESETFLAG            21       //获取reset flag
#endif

//增加设置休眠关机时间
#define MISC_IOCTL_SET_SLEEPPOWEROFFTIME               20
#define MISC_IOCTL_GET_SLEEPPOWEROFFTIME               21

#define MISC_IOCTL_CMDPARSE_EN             22       //指令解析使能0：关闭, 1:允许
#define MISC_IOCTL_CMDPARSE_LOOP           23       //循环处理指令

#define MISC_IOCTL_MEM_MALLOC              40       //从第二个堆申请内存
#define MISC_IOCTL_MEM_FREE                41       //释放第二个堆的内存

#define MISC_IOCTL_MEM_EXIST               42       //判断第二个堆是否存在

#define MISC_IOCTL_MEM_REALLOC             43       //realloc函数接口

//测试用----------------------
#define MISC_IOCTL_GET_MACHINE_VOLT       50       //获取机型电压//冲突


#define MISC_IOCTL_READHWSN         0x80       //读SN
#define MISC_IOCTL_CLEARHWSN        0x81      //清硬件序列号

#define MISC_IOCTL_SET_TESTFLG      0xF0        //设置测试标志

typedef enum _SysDevProbe
{
	DEV_IC_CARD = 0,
	DEV_MAG_CARD,
	DEV_RF_CARD,
	DEV_TOUCH_SCREEN,
	DEV_BLUETOOTH,
	DEV_WIRELESS_MODULE,
	DEV_MODEM,
	DEV_WIFI,
	DEV_ETHERNET,
	DEV_GPS,
	DEV_SD_CARD,
	DEV_BARCODE_GUN,
	DEV_FINGERPRINT_ID,
	DEV_CAMERA,
	DEV_PRINTER,
	DEV_LED,
	DEV_BEEP,
	DEV_AUDIO,
	DEV_RFBITMAP,
	DEV_SPMCU,      //从CPU判断
	DEV_LCD,         //LCD类型
	DEV_PSAM_CARD,	
}SysDevProbe;

typedef struct{
	u8 possnlen;
	u8 possn[33];
	u8 possnkeylen;  
	u8 possnkey[32];
	u8 releasedebugstatus;
	u8 poscsnlen;     //sxl20191224增加一个pos csn,用来保存客户CSN
	u8 poscsn[32];		  
	u8 reserved[27];  //备份用，不要删除
	
} DEVICE_INFO_T;




typedef struct _str_bat_vol
{
    u32 m_batteryvol_null;            //电池关机电压
    u32 m_batteryvol_zero;            //电池0格电压
    u32 m_batteryvol_one;             //电池1格电压
    u32 m_batteryvol_two;             //电池2格电压
    u32 m_batteryvol_three;           //电池3格电压
    u32 m_batteryvol_four;            //电池4格电压
//    u32 m_batteryvol_five;            //电池5格电压
    u32 m_batteryvol_FULL;            //电池6格电压
    
}str_bat_vol_t;


typedef struct _BATTERY_PROFILE_STRUC
{
    s16 percentage;
    s16 voltage;
    
} BATTERY_PROFILE_STRUC;


s32 ddi_misc_get_currentcommumode(void);
s32 ddi_misc_check_devicesupport(u32 ndev);



//=====================================================
//对外函数声明
void ddi_misc_appprinf(const char *fmt,...);
s32 ddi_misc_msleep(u32 nMs);
s32 ddi_misc_set_time(const u8 *lpTime);
s32 ddi_misc_get_time(u8 *lpTime);
s32 ddi_misc_get_tick(u32 *nTick);  //系统滴答
s32 ddi_misc_read_dsn(SNType sntype, u8 *lpOut);
s32 ddi_misc_sleep(s32 status);
s32 ddi_misc_get_firmwareversion(FIRMWARETYPE firmwaretype, u8 *lpOut);
s32 ddi_misc_bat_status(power_status_t *lp_power_status );
s32 ddi_misc_poweroff(void);
void *k_mallocapp(unsigned nbytes);
void k_freeapp(void *ap);
s32 ddi_misc_sleep_with_alarm(s32 sec, s32 type, s32 status);
s32 ddi_misc_reboot(void);
s32 ddi_misc_probe_dev(u32 nDev);
s32 ddi_user_timer_open(u32 *timer);
s32 ddi_user_timer_close(u32 *timer);
u32 ddi_pci_readtamperstatus(u8 *unlocktimes);
u32 ddi_pci_getcurrenttamperstatus(void);
u32 ddi_pci_unlock(void);
u32 ddi_pci_opendryice(u8 dryicetype);
u32 ddi_pci_getdryiceconfig(void);
SPSTATUS* ddi_pci_getspstatuspointer(void);
s32 ddi_misc_ioctl(u32 nCmd, u32 lParam, u32 wParam);
s32 ddi_manage_get_hwsninfo(DEVICE_INFO_T *lp_hwsn_info);
s32 ddi_manage_set_hwsninfo(u8 type, DEVICE_INFO_T *lp_hwsn_info);
s32 ddi_manage_read_devicecsn(u8 type, u8 *sn);
s32 ddi_misc_get_currentlcdtype(void);
void ddi_mem_printfallinfo(u8 type);
s32 ddi_misc_check_devicesupport(u32 ndev);
// void ddi_misc_printposcfgvalue(POSCFGSETTING *poscfgsetting);
void dev_misc_batresumegetvoltimer_close(void);



//=======================================================
typedef void (*core_ddi_misc_appprinf)(const char *fmt,...);
typedef s32 (*core_ddi_misc_msleep)(u32 nMs);
typedef s32 (*core_ddi_misc_set_time)(const u8 *lpTime);
typedef s32 (*core_ddi_misc_get_time)(u8 *lpTime);
typedef s32 (*core_ddi_misc_get_tick)(u32 *nTick);  //系统滴答
typedef s32 (*core_ddi_misc_read_dsn)(SNType sntype, u8 *lpOut);
typedef s32 (*core_ddi_misc_sleep) (s32 status);
typedef s32 (*core_ddi_misc_get_firmwareversion)(FIRMWARETYPE firmwaretype, u8 *lpOut);
typedef s32 (*core_ddi_misc_bat_status) (power_status_t *lp_power_status );
typedef s32 (*core_ddi_misc_poweroff)(void);
typedef void *(*core_k_mallocapp)(unsigned nbytes);
typedef void (*core_k_freeapp)(void *ap);
typedef s32 (*core_ddi_misc_sleep_with_alarm)(s32 sec, s32 type, s32 status);
typedef s32 (*core_ddi_misc_reboot)(void);
typedef s32 (*core_ddi_misc_probe_dev)(u32 nDev);
typedef s32 (*core_ddi_user_timer_open)(u32 *timer);
typedef s32 (*core_ddi_user_timer_close)(u32 *timer);
typedef u32  (*core_ddi_pci_readtamperstatus)(u8 *unlocktimes);
typedef u32  (*core_ddi_pci_getcurrenttamperstatus)(void);
typedef u32  (*core_ddi_pci_unlock)(void);
typedef u32  (*core_ddi_pci_opendryice)(u8 dryicetype);
typedef u32  (*core_ddi_pci_getdryiceconfig)(void);
typedef SPSTATUS* (*core_ddi_pci_getspstatuspointer)(void);
typedef s32 (*core_ddi_misc_ioctl)(u32 nCmd, u32 lParam, u32 wParam);
typedef void (*core_ddi_spsecuremanage_dump_memoryinfo)(u8 type);


#endif


