/**
 * @file lv_port_disp_templ.c
 *
 */

/*Copy this file as "lv_port_disp.c" and set this value to "1" to enable content*/

/*********************
 *      INCLUDES
 *********************/
#include "lv_port_disp.h"
#include "ddi.h"
#include "sdkGlobal.h"
#include <stdbool.h>

/*********************
 *      DEFINES
 *********************/
#ifndef MY_DISP_HOR_RES
#warning Please define or replace the macro MY_DISP_HOR_RES with the actual screen width, default value 320 is used for now.
#define MY_DISP_HOR_RES 320
#endif

#ifndef MY_DISP_VER_RES
#warning Please define or replace the macro MY_DISP_HOR_RES with the actual screen height, default value 240 is used for now.
#define MY_DISP_VER_RES 240
#endif

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/
static void disp_init(void);

static void disp_flush(lv_disp_drv_t *disp_drv, const lv_area_t *area, lv_color_t *color_p);
// static void gpu_fill(lv_disp_drv_t * disp_drv, lv_color_t * dest_buf, lv_coord_t dest_width,
//         const lv_area_t * fill_area, lv_color_t color);

/**********************
 *      MACROS
 **********************/
#define USE_DYNAMIC_MEM  1

#define BUF_NUM 1
#define PX_SIZE_CNT (MY_DISP_HOR_RES * 20)

/**********************
 *  STATIC VARIABLES
 **********************/
#if USE_DYNAMIC_MEM
static lv_color_t *disp_buf[BUF_NUM] = {NULL};
#else
static lv_color_t disp_buf[BUF_NUM][PX_SIZE_CNT] = {0};
#endif

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

#if USE_DYNAMIC_MEM
static void buf_init(void)
{
    size_t buf_size = PX_SIZE_CNT * sizeof(lv_color_t);
    for (size_t i = 0; i < BUF_NUM; i++)
    {
        disp_buf[i] = sdkSysGetMem(buf_size);
        LV_ASSERT_MALLOC(disp_buf[i]);
        memset(disp_buf[i], 0, buf_size);
    }
}
static void buf_deinit(void)
{
    for (size_t i = 0; i < BUF_NUM; i++)
    {
        if(disp_buf[i] != NULL)
        {
            sdkSysFreeMem(disp_buf[i]);
            disp_buf[i] = NULL;
        }
    }
}
#else
static void buf_init(void)
{
    memset(disp_buf, 0, sizeof(disp_buf));
}
static void buf_deinit(void){}
#endif

void lv_port_disp_init(void)
{
    /*-------------------------
     * Initialize your display
     * -----------------------*/
    disp_init();

    /*-----------------------------
     * Create a buffer for drawing
     *----------------------------*/
    buf_init();
    static lv_disp_draw_buf_t draw_buf_dsc;

    #if (BUF_NUM == 2)
    lv_disp_draw_buf_init(&draw_buf_dsc, disp_buf[0], disp_buf[1], PX_SIZE_CNT);
    #else
    lv_disp_draw_buf_init(&draw_buf_dsc, disp_buf[0], NULL, PX_SIZE_CNT);
    #endif
    /*-----------------------------------
     * Register the display in LVGL
     *----------------------------------*/

    static lv_disp_drv_t disp_drv; /*Descriptor of a display driver*/
    lv_disp_drv_init(&disp_drv);   /*Basic initialization*/

    /*Set up the functions to access to your display*/

    /*Set the resolution of the display*/
    disp_drv.hor_res = MY_DISP_HOR_RES;
    disp_drv.ver_res = MY_DISP_VER_RES;

    /*Used to copy the buffer's content to the display*/
    disp_drv.flush_cb = disp_flush;

    /*Set a display buffer*/
    disp_drv.draw_buf = &draw_buf_dsc;

    /*Finally register the driver*/
    lv_disp_drv_register(&disp_drv);
}

void lv_port_disp_deinit(void)
{
    buf_deinit();
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

/*Initialize your display and the required peripherals.*/
static void disp_init(void)
{
    /*You code here*/
    // disp_enable_update();
}

volatile bool disp_flush_enabled = true;

/* Enable updating the screen (the flushing process) when disp_flush() is called by LVGL
 */
void disp_enable_update(void)
{
    disp_flush_enabled = true;
}

/* Disable updating the screen (the flushing process) when disp_flush() is called by LVGL
 */
void disp_disable_update(void)
{
    disp_flush_enabled = false;
}

/*Flush the content of the internal buffer the specific area on the display
 *You can use DMA or any hardware acceleration to do this operation in the background but
 *'lv_disp_flush_ready()' has to be called when finished.*/
static void disp_flush(lv_disp_drv_t *disp_drv, const lv_area_t *area, lv_color_t *color_p)
{
    if (disp_flush_enabled)
    {
        strRect rect = {
            .m_x0 = area->x1,
            .m_x1 = area->x2,
            .m_y0 = area->y1,
            .m_y1 = area->y2
        };
        strPicture pic = {
            .m_width = area->x2 - area->x1 + 1,
            .m_height = area->y2 - area->y1 + 1,
            .m_pic = color_p,
        };
        ddi_lcd_show_picture(&rect, &pic);
    }

    /*IMPORTANT!!!
     *Inform the graphics library that you are ready with the flushing*/
    lv_disp_flush_ready(disp_drv);
}
