/*
 ============================================================================
  statusBar.c
  Created on: Sep 17, 2024
  Author: Mo
 ============================================================================
 */
/**************************************************************************************/
#include "statusBar.h"
#include "crossCutting.h"
#include "display.h"
#include "libUi.h"
/**************************************************************************************/
#define STB_COLOR               getTitleColor() // lv_color_hex(0xd5d5d5)
#define BAT_COLOR               getTitleForeColor() // lv_color_hex(0x63D452)
#define DEACTIVE_SIG_COLOR      lv_color_hex(0xb4b4b4)
#define ACTIVE_SIG_COLOR        getTitleForeColor() // lv_color_black()
#define CHARG_WIDTH             10
#define CHARG_HEIGHT            12
#define REFRESH_NET_INTERVAL    (5 * 1000)
#define CANVAS_WIDTH            14
#define CANVAS_HEIGHT           11
#define WIFI_ICON_W             20
#define WIFI_ICON_H             18
#define RSSI_LEVELS             4
#define MAX_RSSI                -55
#define MIN_RSSI                -100

static lv_obj_t *opr;
static lv_obj_t *wifi;
static lv_obj_t *body;
static lv_obj_t *head;
static lv_obj_t *charg;
static lv_obj_t *times;
static lv_obj_t *tamper;
static lv_obj_t *gprs;
static lv_obj_t *title;
static lv_obj_t *snd;
static lv_obj_t *sr;

static bool enable_refresh = true;
static bool is_gprs_refresh = true;
static bool is_wifi_refresh = true;
static lv_obj_t *pageLabel;
static lv_obj_t *pageDown;
static lv_obj_t *pageUp;

static u8 opType;

static void uiStBarPageInfoInit(lv_obj_t *parent);
/**************************************************************************************/
s32 apiBcdToAsc(u8 *pasDest, const u8 *pbcSrc, s32 siBcdSrclen)
{
    s32 i = 0;

    if ((NULL == pbcSrc) || (NULL == pasDest) || (siBcdSrclen < 0))
    {
        return (-4);
    }

    for (i = 0; i < siBcdSrclen; i++)
    {
        // é«˜Nibbleè½?æ?
        if (((*(pbcSrc + i) & 0xF0) >> 4) <= 9)
        {
            *(pasDest + 2 * i) = ((*(pbcSrc + i) >> 4) & 0X0F) + 0x30;
        }
        else
        {
            *(pasDest + 2 * i) = ((*(pbcSrc + i) >> 4) & 0x0F) + 0x37; // å¤§å†™A~F
        }

        // ä½ŽNibbleè½?æ?
        if ((*(pbcSrc + i) & 0x0F) <= 9)
        {
            *(pasDest + 2 * i + 1) = (*(pbcSrc + i) & 0x0F) + 0x30;
        }
        else
        {
            *(pasDest + 2 * i + 1) = (*(pbcSrc + i) & 0x0F) + 0x37; // å¤§å†™A~F
        }
    }

    return siBcdSrclen * 2;
}
/**************************************************************************************/
void setStatusBarOpType(char *_opType)
{
    char opt[2+1] = { 0 };
    memcpy(opt, &_opType[3], 2);
	opType = my_atoi(opt);
    TraceTxt("_opType[%s] opt[%s] opType[%d]", _opType, opt, opType);
    is_gprs_refresh = true;
}
/**************************************************************************************/
void chargeIconInit(lv_obj_t *parent)
{
    charg = lv_img_create(parent);
    lv_img_set_src(charg, FILE_BACK_CHARGE);
    lv_obj_align(charg, LV_ALIGN_RIGHT_MID, -3, 0);
    lv_obj_add_flag(charg, LV_OBJ_FLAG_HIDDEN);
    // TraceTxt("sizeof charg [%d]", sizeof(cbuf) + sizeof(points));
}
void batIconInit(lv_obj_t *parent)
{
    body = lv_obj_create(parent);
    head = lv_obj_create(parent);

    lv_obj_set_size(body, 23, 12);
    lv_obj_set_style_pad_all(body, 0, 0);
    lv_obj_set_style_border_width(body, 1, 0);
    lv_obj_set_style_bg_color(body, STB_COLOR, 0);
    lv_obj_set_style_border_color(body, lv_color_hex(0), 0);
    lv_obj_set_style_radius(body, 2, 0);
    lv_obj_clear_flag(body, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_set_size(head, 2, 6);
    lv_obj_set_style_border_color(head, lv_color_hex(0), 0);
    lv_obj_set_style_bg_color(head, lv_color_hex(0), 0);
    lv_obj_set_style_radius(head, 0, 0);
    lv_obj_clear_flag(head, LV_OBJ_FLAG_SCROLLABLE);
}
void gprsIconInit(lv_obj_t *parent)
{
    gprs = lv_obj_create(parent);

    lv_obj_set_style_bg_color(gprs, STB_COLOR, 0);
    lv_obj_set_style_pad_all(gprs, 0, 0);
    lv_obj_set_style_border_width(gprs, 0, 0);
    lv_obj_set_style_radius(gprs, 1, 0);
    lv_obj_clear_flag(gprs, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_size(gprs, 20, 14);
    lv_obj_align(gprs, LV_ALIGN_LEFT_MID, 25, 0); // 5
}
void wifiIconInit(lv_obj_t *parent)
{
    static lv_color_t cbuf[LV_CANVAS_BUF_SIZE_TRUE_COLOR(WIFI_ICON_W, WIFI_ICON_H)];

    wifi = lv_canvas_create(parent);
    lv_canvas_set_buffer(wifi, cbuf, WIFI_ICON_W, WIFI_ICON_H, LV_IMG_CF_TRUE_COLOR);
    lv_canvas_fill_bg(wifi, STB_COLOR, LV_OPA_COVER);
    lv_obj_align(wifi, LV_ALIGN_LEFT_MID, 25, 0); // 5
    // TraceTxt(">>>>>>>>>>>>>>>>>>>> wifi icon buf [%d]", sizeof(cbuf));
}
/**************************************************************************************/
int getNetType(void)
{
    static int type = 0;
    static int t = 0;

    if (sdkSysIsTimerEnd(t, 15 * 1000))
    {
        type = sdkCellularGetNetType();
        t = sdkSysGetTicks();
    }
    return type;
}
u8 getGprsSigLv(void)
{
    u8 rssi = 0;
    s32 ret = 0;

    ret = sdkCellularGetSignal(&rssi);
    if (ret != SDK_CELLULAR_OK)
    {
        return 0;
    }

    if (rssi >= 15 && rssi < 32)
    {
        return 4;
    }
    else if (rssi >= 10)
    {
        return 3;
    }
    else if (rssi >= 5)
    {
        return 2;
    }
    else if (rssi > 0)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}
static u8 getWifiSigLv(void)
{
    s32 inputRange = 0;
    s32 wifiRssi = 0;
    WIFI_CONNECT_AP_STATUS status;

    status = sdkWifiGetConnectAPStatus();
    if (status != WIFI_CONNECT_AP_SUCCESS)
    {
        return 0;
    }

    sdkWifiGetConnectAPRssi(&wifiRssi);
    if (wifiRssi <= MIN_RSSI)
    {
        return 0;
    }
    else if (wifiRssi >= MAX_RSSI)
    {
        return 4;
    }
    else
    {
        inputRange = (MAX_RSSI - MIN_RSSI);
        return (u8) ((wifiRssi - MIN_RSSI) * RSSI_LEVELS / inputRange);
    }
}
/**************************************************************************************/
void wifiIconHide(void)
{
    lv_obj_add_flag(wifi, LV_OBJ_FLAG_HIDDEN);
}
void gprsIconHide(void)
{
    lv_obj_add_flag(gprs, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(opr, LV_OBJ_FLAG_HIDDEN);
}
static void gprsShowNetType(int sigLv)
{
    int netType = 0;
    const char *net[3] = {"2G", "3G", "4G"};

    // update network type
    if (netType < 0)
    {
        netType = getNetType();
    }
    TraceTxt ("===== [%d] = getNetType(); =====", netType);
    if (netType >= WIRE_NET_2G && netType <= WIRE_NET_4G) // && sigLv > 0)
    {
        lv_label_set_text(opr, net[netType]);
    }
    else
    {
        lv_label_set_text(opr, "");
    }
}
void gprsIconUpdate(int netType, int sigLv)
{

    int x = 0;

    TraceTxt("===== opType is [%d] =====", opType);  
    switch (opType)
	{
	case 11:
		lv_img_set_src(opr, FILE_BACK_OP_MCI);
		break;
	case 35:
		lv_img_set_src(opr, FILE_BACK_OP_MTN);
		break;
	case 20:
		lv_img_set_src(opr, FILE_BACK_OP_RTL);
		break;
	case 8:
		lv_img_set_src(opr, FILE_BACK_OP_SHTL);
		break;
	default:
		gprsShowNetType(sigLv);
		break;
	}
    lv_obj_clear_flag(gprs, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(opr, LV_OBJ_FLAG_HIDDEN);

    // update signal level
    if (sigLv < 0)
    {
        sigLv = getGprsSigLv();
    }

    lv_obj_clean(gprs);
    for (size_t i = 0; i < 4; i++)
    {
        lv_obj_t *lv = lv_obj_create(gprs);
        lv_obj_set_style_border_width(lv, 0, 0);
        lv_obj_set_style_radius(lv, 0, 0);
        lv_obj_set_size(lv, 3, 3 * (i + 1));
        lv_obj_align(lv, LV_ALIGN_BOTTOM_LEFT, x, -1);
        lv_obj_set_style_bg_color(lv, DEACTIVE_SIG_COLOR, 0);
        x += 5;

        if (sigLv == 0)
        {
            static lv_point_t points[] = {{6, 2}, {16, 14}};
            lv_obj_t *line = lv_line_create(gprs);
            lv_obj_set_style_line_width(line, 2, 0);
            lv_line_set_points(line, points, 2);

            static lv_point_t points2[] = {{8, 0}, {18, 14}};
            lv_obj_t *line2 = lv_line_create(gprs);
            lv_obj_set_style_line_width(line2, 2, 0);
            lv_obj_set_style_bg_color(line2, STB_COLOR, 0);
            lv_obj_set_style_line_color(line2, STB_COLOR, 0);
            lv_line_set_points(line2, points2, 2);

            lv_obj_set_style_bg_color(lv, DEACTIVE_SIG_COLOR, 0);           
        }
        else if (i < sigLv)
        {
            lv_obj_set_style_bg_color(lv, ACTIVE_SIG_COLOR, 0);
        }
    }
    lv_obj_clear_flag(gprs, LV_OBJ_FLAG_HIDDEN);
}
void wifiIconUpdate(int sigLv)
{
    lv_draw_arc_dsc_t arc_dsc;
    lv_draw_arc_dsc_init(&arc_dsc);
    arc_dsc.width = 2;

    if (sigLv < 0)
    {
        sigLv = getWifiSigLv();
    }

    lv_canvas_fill_bg(wifi, STB_COLOR, LV_OPA_COVER);
    for (size_t i = 0; i < 4; i++)
    {
        if (i >= sigLv && sigLv != 0)
        {
            arc_dsc.color = DEACTIVE_SIG_COLOR;
        }
        else
        {
            arc_dsc.color = ACTIVE_SIG_COLOR;
        }

        int len = 74;
        int start = 225 + ((90 - len) / 2);
        int end = start + len;
        lv_canvas_draw_arc(wifi, WIFI_ICON_W / 2, WIFI_ICON_H, (i + 1) * 4, start, end, &arc_dsc);
    }

    if (sigLv == 0)
    {
        lv_draw_line_dsc_t line_dsc;
        lv_draw_line_dsc_init(&line_dsc);

        static lv_point_t points[] = {{2, 2}, {16, 14}};
        line_dsc.width = 2;
        lv_canvas_draw_line(wifi, points, 2, &line_dsc);

        static lv_point_t points2[] = {{4, 1}, {18, 14}};
        line_dsc.width = 2;
        line_dsc.color = STB_COLOR;
        lv_canvas_draw_line(wifi, points2, 2, &line_dsc);
    }
    lv_obj_clear_flag(wifi, LV_OBJ_FLAG_HIDDEN);
}
/**************************************************************************************/
void uiStBarRefrNet(int netType, int sigLv)
{
    if (setting.connectionType == SOCKET_ROUTE_CELLULAR)
    {
        wifiIconHide();
        gprsIconUpdate(netType, sigLv);
    }
    else
    {
        gprsIconHide();
        wifiIconUpdate(sigLv);
    }
    scrBrushScreen();
}
static void refreshBat(void)
{
    static int lv = 1;
    BatteryStatus batSt = {0};

    sdkSysGetBatteryStatus(&batSt);

    if (batSt.mIsCharging)
    {
        lv++;
        if (lv > SYS_BATTERY_LEVEL_4)
        {
            lv = batSt.mBatteryLevel;
        }      
        lv_obj_clear_flag(charg, LV_OBJ_FLAG_HIDDEN);
    }
    else
    {
        lv = batSt.mBatteryLevel;
        lv_obj_add_flag(charg, LV_OBJ_FLAG_HIDDEN);
    }
    lv_obj_align(body, LV_ALIGN_LEFT_MID, 281, 0);
    lv_obj_align_to(head, body, LV_ALIGN_OUT_RIGHT_MID, -1, 0);

    lv_obj_clean(body);
    if (lv == SYS_BATTERY_LEVEL_NULL || lv == SYS_BATTERY_LEVEL_0)
    {
        lv_obj_set_style_border_color(body, lv_color_hex(0xff0000), 0);
        lv_obj_set_style_border_color(head, lv_color_hex(0xff0000), 0);
        lv_obj_set_style_bg_color(head, lv_color_hex(0xff0000), 0);
    }
    else
    {
        int x = 1;
        lv_obj_set_style_border_color(body, BAT_COLOR, 0);
        lv_obj_set_style_border_color(head, BAT_COLOR, 0);
        lv_obj_set_style_bg_color(head, BAT_COLOR, 0);
        for (size_t i = 0; i < lv - 1; i++)
        {
            lv_obj_t *lv = lv_obj_create(body);
            lv_obj_set_style_border_color(lv, BAT_COLOR, 0);
            lv_obj_set_style_bg_color(lv, BAT_COLOR, 0);
            lv_obj_set_style_radius(lv, 0, 0);
            lv_obj_clear_flag(lv, LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_size(lv, 4, 8);
            lv_obj_align(lv, LV_ALIGN_LEFT_MID, x, 0);
            x += 5;
        }
    }

    scrBrushScreen();
}
static void refreshTime(void)
{
    u8 rtc[6] = {0};
    char buf[32] = {0};

    sdkSysGetRtcTime(rtc);
    apiBcdToAsc(buf, rtc, 6);
    lv_label_set_text_fmt(times, "%02x:%02x", rtc[3], rtc[4]);
    scrBrushScreen();
}
static void refreshSound(void)
{
    lv_img_set_src(snd, (setting.SoundVolume == 0) ? FILE_BACK_SND_OFF : FILE_BACK_SND_ON);
    scrBrushScreen();
}
void uiStBarRefreshTitle(char *text)
{
    lv_label_set_text(title, text);
    scrBrushScreen();
}
/*********************************************************/
void stBarRefreshEnable(bool onoff)
{
    enable_refresh = onoff;
}
void stBarGprsRefreshEnable(bool onoff)
{
    is_gprs_refresh = onoff;
}
void stBarWifiRefreshEnable(bool onoff)
{
    is_wifi_refresh = onoff;
}
void stSetLinkIcon(bool onoff)
{
    if (setting.connectionType == SOCKET_ROUTE_WIFI)
        lv_obj_align(sr, LV_ALIGN_LEFT_MID, 50, 0);
    else
        lv_obj_align(sr, LV_ALIGN_LEFT_MID, 73, 0);

    if (onoff == FALSE)
        lv_obj_add_flag(sr, LV_OBJ_FLAG_HIDDEN);
    else
        lv_obj_clear_flag(sr, LV_OBJ_FLAG_HIDDEN);    
}
/*********************************************************/
static void stBarRefNet(void)
{
    static int last_signal_level = 0;
    static int last_net_type = 0;
    static int last_op_type = 0;
    static int t = 0;
    int sigLv = 0;
    int netType = 0;

    if(!sdkSysIsTimerEnd(t, REFRESH_NET_INTERVAL))
    {
        return;
    }
    t = sdkSysGetTicks();

    if ((setting.connectionType == SOCKET_ROUTE_CELLULAR) && is_gprs_refresh)
    {
        netType = getNetType();
        sigLv = getGprsSigLv();
        if (sigLv != last_signal_level || netType != last_net_type || opType != last_op_type)
        {
            uiStBarRefrNet(netType, sigLv);
        }
    }
    else if ((setting.connectionType == SOCKET_ROUTE_WIFI) && is_wifi_refresh)
    {
        sigLv = getWifiSigLv();
        if (sigLv != last_signal_level)
        {
            uiStBarRefrNet(netType, sigLv);
        }
    }

    last_signal_level = sigLv;
    last_net_type = netType;
    last_op_type = opType;
}
static void stBarRefBat(void)
{
    static BatteryStatus last_bat_st = {0};
    BatteryStatus batSt = {0};
   
    sdkSysGetBatteryStatus(&batSt);
    if (memcmp(&last_bat_st, &batSt, sizeof(BatteryStatus) - sizeof(batSt.mBatteryVol)) 
        || batSt.mIsCharging)
    {
        refreshBat();
    }
    memcpy(&last_bat_st, &batSt, sizeof(BatteryStatus));
}
static void stBarRefTime(void)
{
    static u8 last_rtc[6] = {0};
    u8 rtc[6] = {0};

    sdkSysGetRtcTime(rtc);
    if (memcmp(rtc, last_rtc, sizeof(rtc) - 1))
    {
        refreshTime();
    }
    memcpy(last_rtc, rtc, sizeof(last_rtc));
}
/*********************************************************/
static void timer_cb(lv_timer_t *timer)
{
    if (enable_refresh)
    {
        stBarRefNet();
        stBarRefTime();
        stBarRefBat();
        refreshSound();
    }
}
/*********************************************************/
void uiStBarInit(void)
{
    lv_obj_t *staBar = lv_obj_create(lv_disp_get_layer_top(NULL));
    lv_obj_clear_flag(staBar, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_border_width(staBar, 0, 0);
    lv_obj_set_style_pad_all(staBar, 0, 0);
    lv_obj_set_style_radius(staBar, 0, 0);
    lv_obj_set_style_bg_color(staBar, STB_COLOR, 0);
    lv_obj_set_style_bg_opa(staBar, LV_OPA_TRANSP, 0);

    lv_obj_set_size(staBar, lv_disp_get_hor_res(NULL), STSBAR_HEIGHT);
    lv_obj_align(staBar, LV_ALIGN_TOP_LEFT, 0, 0);

    chargeIconInit(staBar);
    gprsIconInit(staBar);
    wifiIconInit(staBar);
    batIconInit(staBar);

    times = lv_label_create(staBar);
    lv_obj_set_width(times, 55);
    lv_obj_align(times, LV_ALIGN_LEFT_MID, 225, 0);
    lv_obj_set_style_text_align(times, LV_TEXT_ALIGN_RIGHT, 0);
    lv_obj_set_style_text_font(times, FONT_S, 0);
    lv_obj_set_style_text_color(times, getTitleForeColor(), 0);

    title = lv_label_create(staBar);
    lv_obj_set_width(title, 200);
    // lv_obj_align(title, LV_ALIGN_LEFT_MID, 50, 0);
    lv_obj_align(title, LV_ALIGN_CENTER, -12, 0);
    lv_obj_set_style_text_align(title, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_style_text_font(title, FONT_S, 0);
    lv_obj_set_style_text_color(title, getTitleForeColor(), 0);

    opr = lv_img_create(staBar);    
    lv_obj_set_style_text_font(opr, FONT_S, 0);
    lv_obj_align(opr, LV_ALIGN_LEFT_MID, 47, 0); // 27
    lv_obj_set_style_text_color(opr, getTitleColor(), 0);

    snd = lv_img_create(staBar);
    lv_img_set_src(snd, (setting.SoundVolume == 0) ? FILE_BACK_SND_OFF : FILE_BACK_SND_ON);
    lv_obj_align(snd, LV_ALIGN_LEFT_MID, 3, 0); // 49

    sr = lv_img_create(staBar);
    lv_img_set_src(sr, FILE_BACK_SND_REC);
    lv_obj_add_flag(sr, LV_OBJ_FLAG_HIDDEN);
    


    uiStBarRefrNet(-1, 0);
    refreshBat();
    refreshTime();
    refreshSound();

    lv_timer_create(timer_cb, 1000, staBar);
    uiStBarPageInfoInit(staBar);
    uiStBarPageInfoHide();
}

static void uiStBarPageInfoInit(lv_obj_t *parent)
{
    static lv_color_t cbuf[2][LV_CANVAS_BUF_SIZE_TRUE_COLOR(CANVAS_WIDTH, CANVAS_HEIGHT)];

    pageLabel = lv_label_create(parent);
    lv_obj_set_style_text_font(pageLabel, FONT_S, 0);
    lv_obj_align(pageLabel, LV_ALIGN_TOP_LEFT, 82, 12);

    pageUp = lv_canvas_create(parent);
    lv_canvas_set_buffer(pageUp, cbuf[0], CANVAS_WIDTH, CANVAS_HEIGHT, LV_IMG_CF_TRUE_COLOR);

    pageDown = lv_canvas_create(parent);
    lv_canvas_set_buffer(pageDown, cbuf[1], CANVAS_WIDTH, CANVAS_HEIGHT, LV_IMG_CF_TRUE_COLOR);

    uiStBarPageInfoHide();
    TraceTxt("page buf [%d]", sizeof(cbuf));
}
void uiStBarPageInfoUpdate(int current, int total)
{
    lv_draw_rect_dsc_t rect_dsc;
    lv_draw_rect_dsc_init(&rect_dsc);

    static lv_point_t points_down[] = {{0, 0}, {CANVAS_WIDTH, 0}, {CANVAS_WIDTH / 2, CANVAS_HEIGHT}};
    static lv_point_t points_up[] = {{0, CANVAS_HEIGHT}, {CANVAS_WIDTH / 2, 0}, {CANVAS_WIDTH, CANVAS_HEIGHT}};

    lv_label_set_text_fmt(pageLabel, "%d/%d", current, total);
    lv_obj_set_size(pageLabel, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
    lv_obj_align_to(pageUp, pageLabel, LV_ALIGN_OUT_LEFT_MID, -4, -1);
    lv_obj_align_to(pageDown, pageLabel, LV_ALIGN_OUT_RIGHT_MID, 4, -1);

    lv_canvas_fill_bg(pageUp, STB_COLOR, LV_OPA_COVER);
    lv_canvas_fill_bg(pageDown, STB_COLOR, LV_OPA_COVER);
    if (current == 1)
    {
        rect_dsc.bg_color = lv_color_black();
        lv_canvas_draw_polygon(pageDown, points_down, sizeof(points_down) / sizeof(points_down[0]), &rect_dsc);
        rect_dsc.bg_color = lv_color_hex(0xa0a0a0);
        lv_canvas_draw_polygon(pageUp, points_up, sizeof(points_down) / sizeof(points_down[0]), &rect_dsc);
    }
    else if (current == total)
    {
        rect_dsc.bg_color = lv_color_hex(0xa0a0a0);
        lv_canvas_draw_polygon(pageDown, points_down, sizeof(points_down) / sizeof(points_down[0]), &rect_dsc);
        rect_dsc.bg_color = lv_color_black();
        lv_canvas_draw_polygon(pageUp, points_up, sizeof(points_down) / sizeof(points_down[0]), &rect_dsc);
    }
    else
    {
        rect_dsc.bg_color = lv_color_black();
        lv_canvas_draw_polygon(pageDown, points_down, sizeof(points_down) / sizeof(points_down[0]), &rect_dsc);
        lv_canvas_draw_polygon(pageUp, points_up, sizeof(points_down) / sizeof(points_down[0]), &rect_dsc);
    }

    if(total > 1)
    {
        uiStBarPageInfoShow();
    }
}
void uiStBarPageInfoShow(void)
{
    lv_obj_clear_flag(pageLabel, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(pageDown, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(pageUp, LV_OBJ_FLAG_HIDDEN);
}
void uiStBarPageInfoHide(void)
{
    lv_obj_add_flag(pageLabel, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(pageDown, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(pageUp, LV_OBJ_FLAG_HIDDEN);
}
