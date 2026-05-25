/**
 * @file lv_port_indev_templ.c
 *
 */

/*Copy this file as "lv_port_indev.c" and set this value to "1" to enable content*/
#if 1

/*********************
 *      INCLUDES
 *********************/
#include "sdkGlobal.h"
#include "lv_port_indev.h"
#include "../lvgl/lvgl.h"
#include "sdkKey.h"
#include "sdkTP.h"
#include "sdkSys.h"

/*********************
 *      DEFINES
 *********************/
lv_indev_t * indev_touchpad;
lv_indev_t * indev_keypad;

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/
static void touchpad_init(void);
static void touchpad_read(lv_indev_drv_t * indev_drv, lv_indev_data_t * data);

static void keypad_init(void);
static void keypad_read(lv_indev_drv_t * indev_drv, lv_indev_data_t * data);
static uint32_t keypad_get_key(void);

/**********************
 *  STATIC VARIABLES
 **********************/
static bool touchpad_enabled = true;

/**********************
 *      MACROS
 **********************/
#define ENABLE_TP 1

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

void lv_port_indev_init(void)
{
    /**
     * Here you will find example implementation of input devices supported by LittelvGL:
     *  - Touchpad
     *  - Mouse (with cursor support)
     *  - Keypad (supports GUI usage only with key)
     *  - Encoder (supports GUI usage only with: left, right, push)
     *  - Button (external buttons to press points on the screen)
     *
     *  The `..._read()` function are only examples.
     *  You should shape them according to your hardware
     */


    /*------------------
     * Touchpad
     * -----------------*/
#if ENABLE_TP    
    static lv_indev_drv_t indev_drv_tp;

    /*Initialize your touchpad if you have*/
    touchpad_init();

    /*Register a touchpad input device*/
    lv_indev_drv_init(&indev_drv_tp);
    indev_drv_tp.type = LV_INDEV_TYPE_POINTER;
    indev_drv_tp.read_cb = touchpad_read;
    indev_touchpad = lv_indev_drv_register(&indev_drv_tp);
#endif
    /*------------------
     * Keypad
     * -----------------*/
    static lv_indev_drv_t indev_drv_key;

    /*Register a keypad input device*/
    lv_indev_drv_init(&indev_drv_key);
    indev_drv_key.type = LV_INDEV_TYPE_KEYPAD;
    indev_drv_key.read_cb = keypad_read;
    indev_keypad = lv_indev_drv_register(&indev_drv_key);

    /*Later you should create group(s) with `lv_group_t * group = lv_group_create()`,
     *add objects to the group with `lv_group_add_obj(group, obj)`
     *and assign this input device to group to navigate in it:
     *`lv_indev_set_group(indev_keypad, group);`*/

}

void lv_port_touchpad_set_enable(bool en)
{
    touchpad_enabled = en;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/
/*------------------
 * Touchpad
 * -----------------*/

/*Initialize your touchpad*/
static void touchpad_init(void)
{
    /*Your code comes here*/
    sdkTPOpen();
}

/*Will be called by the library to read the touchpad*/
static void touchpad_read(lv_indev_drv_t * indev_drv, lv_indev_data_t * data)
{
    static lv_coord_t last_x = 0;
    static lv_coord_t last_y = 0;
    static TpEvent ev = {0};

    sdkTPRead(&ev);

    if (!touchpad_enabled)
    {
        //LOG_D("touchpad disabled \r\n");
        data->state = LV_INDEV_STATE_REL;
        return;
    }

    if(ev.type == EVENT_TOUCH_HOLD || ev.type == EVENT_TOUCH_BEGIN) {
        last_x = ev.x;
        last_y = ev.y;
        data->state = LV_INDEV_STATE_PR;
    }
    else {
        data->state = LV_INDEV_STATE_REL;
    }

    /*Set the last pressed coordinates*/
    data->point.x = last_x;
    data->point.y = last_y;
}

/*------------------
 * Keypad
 * -----------------*/

/*Will be called by the library to read the mouse*/
static void keypad_read(lv_indev_drv_t * indev_drv, lv_indev_data_t * data)
{
    static uint32_t last_key = 0;

    /*Get whether the a key is pressed and save the pressed key*/
    uint32_t act_key = keypad_get_key();
    if(act_key != 0) {
        data->state = LV_INDEV_STATE_PR;

        /*Translate the keys to LVGL control characters according to your key definitions*/
        switch(act_key) {
            case KEY_VALUE_DOWN:
                act_key = LV_KEY_NEXT;
                break;
            case KEY_VALUE_UP:
                act_key = LV_KEY_PREV;
                break;
            case KEY_VALUE_ENTER:
                act_key = LV_KEY_ENTER;
                break;
            case KEY_VALUE_ESC:
                act_key = LV_KEY_ESC;
                break;
            case KEY_VALUE_CLEAR:
                act_key = LV_KEY_BACKSPACE;
                break;
            case KEY_VALUE_POWER:
                act_key = LV_KEY_POWEROFF;
                break;
            
            case KEY_VALUE_POWER_SHORT:
                act_key = 0;
            }

        last_key = act_key;
    }
    else {
        data->state = LV_INDEV_STATE_REL;
    }

    data->key = last_key;
}

/*Get the currently being pressed key.  0 if no key is pressed*/
static uint32_t keypad_get_key(void)
{
    /*Your code comes here*/
    return sdkKeyGet();
}

#else /*Enable this file at the top*/

/*This dummy typedef exists purely to silence -Wpedantic.*/
typedef int keep_pedantic_happy;
#endif
