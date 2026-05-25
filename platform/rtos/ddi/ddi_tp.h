#ifndef __DDI_TP_H
#define __DDI_TP_H


typedef enum _TP_EVENT_TYPE
{
    EVENT_TOUCH_BEGIN = 0x01,   //下笔
    EVENT_TOUCH_HOLD,           //保持
    EVENT_TOUCH_END,            //提笔
} TP_EVENT_TYPE;

typedef struct _tp_event
{
    int x;      //x轴的数据
    int y;      //y轴的数据
    TP_EVENT_TYPE event_type;     //主要用来指出是下笔还是提笔,或者是触摸中的变化
} tp_event;

s32 ddi_tp_open(void);
s32 ddi_tp_close(void);
s32 ddi_tp_read(tp_event *event);
s32 ddi_tp_flush(void);
s32 ddi_tp_ioctl(u32 nCmd, u32 lParam, u32 wParam);


//===============================================
typedef	s32 (*core_ddi_tp_open)(void);
typedef	s32 (*core_ddi_tp_close)(void);
typedef	s32 (*core_ddi_tp_read)(tp_event *event);
typedef	s32 (*core_ddi_tp_flush)(void);
typedef	s32 (*core_ddi_tp_ioctl)(u32 nCmd, u32 lParam, u32 wParam);


#endif

