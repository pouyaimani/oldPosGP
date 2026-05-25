

#ifndef _DDI_THMPRN_H_
#define _DDI_THMPRN_H_

#include "ddi_common.h"

#define THMPRN_TX_LINE_MAX      8          //打印每次传输最大行数
#define THMPRN_ONELINE_BYTES    48         //打印一行数据字节数

typedef struct _strPrnTextCtrl
{
    u32  m_align;           //????
    u32  m_offset;           //???
    u32  m_font;            //??,??ASCII??
    u32  m_ascsize;         //ASCII????
    u32  m_asczoom;        //ASCII??????
    u32  m_nativesize;       //????
    u32  m_nativezoom;     //??????
} strPrnTextCtrl;

typedef struct _strPrnCombTextCtrl
{
    u32  m_x0;             //???????? 
    u32  m_y0;             //???????? 
    u32  m_font;            //??,??ASCII??
    u32  m_ascsize;         //ASCII????
    u32  m_asczoom;        //ASCII??????
    u32  m_nativesize;       //????
    u32  m_nativezoom;     //??????
    u8*  m_text;           //??????
} strPrnCombTextCtrl;

typedef enum eFont
{
    E_PRN_FONT_SONGTI   = 0,     //??
    E_PRN_FONT_HEITI    = 1,     //??
    E_PRN_FONT_YOUYUAN  = 2,     //??
    E_PRN_FONT_YOUHEI   = 3,     //??
}eFont;

typedef enum _PRINTERSTATUS
{
    PRN_FREE = 0,
    PRN_PRINTING,
    PRN_NO_PAPER,
    PRN_OVER_TEMP,
    PRN_PRINTERERR
} PRINTERSTATUS;


typedef enum _PRN_CMD_SET
{
    PRN_CMD_SET_SPEED,
    PRN_CMD_SET_VOLTAGE
} PRN_CMD_SET;

union read_bmp
{
    u16 bufu16[20];
    u8    bufu8[40];
};

/*打印机控制命令*/
#define     DDI_THMPRN_CTL_VER          (0) //获取热敏打印版本
#define     DDI_THMPRN_CTL_GRAY         (1) //设置打印灰度
#define     DDI_THMPRN_CTL_LINEGAP      (2) //设置打印文本行间距
#define     DDI_THMPRN_CTL_COLGAP       (3) //设置打印文本列间距
#define     DDI_THMPRN_CTL_SETBATVOL    (4) //设置电池电压
#define     DDI_THMPRN_GET_BUFLINE      (5) //获取打印缓冲剩余行数
 

extern s32 ddi_thmprn_open (void);
extern s32 ddi_thmprn_close(void);
extern s32 ddi_thmprn_feed_paper(s32 nPixels);
extern s32 ddi_thmprn_print_image_file(u32 nOrgLeft, u32 nImageWidth, u32 nImageHeight, const u8 *lpImageName);
extern s32 ddi_thmprn_print_image (u32 nOrgLeft, u32 nImageWidth, u32 nImageHeight, const u8 *lpImage);
extern s32 ddi_thmprn_print_comb_text (u32 nNum, const strPrnCombTextCtrl* lpPrnCombTextCtrl[]);
extern s32 ddi_thmprn_print_text (strPrnTextCtrl *lpPrnCtrl, const u8 *lpText );
extern s32 ddi_thmprn_get_status (void);
extern s32 ddi_thmprn_ioctl(u32 nCmd, u32 lParam, u32 wParam);

//==============================================
typedef s32 (*core_ddi_thmprn_open) (void);
typedef s32 (*core_ddi_thmprn_close)(void);
typedef s32 (*core_ddi_thmprn_feed_paper)(s32 nPixels);
typedef s32 (*core_ddi_thmprn_print_image) (u32 nOrgLeft, u32 nImageWidth, u32 nImageHeight, const u8 *lpImage);
typedef s32 (*core_ddi_thmprn_print_image_file)(u32 nOrgLeft, u32 nImageWidth, u32 nImageHeight, const u8 *lpImageName);
typedef s32 (*core_ddi_thmprn_print_text) (strPrnTextCtrl *lpPrnCtrl, const u8 *lpText );
typedef s32 (*core_ddi_thmprn_print_comb_text) (u32 nNum, const strPrnCombTextCtrl* lpPrnCombTextCtrl[] );
typedef s32 (*core_ddi_thmprn_get_status) (void);
typedef s32 (*core_ddi_thmprn_ioctl)(u32 nCmd, u32 lParam, u32 wParam);
    

#endif



