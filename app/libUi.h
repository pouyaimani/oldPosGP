#ifndef LIBUI_H_
#define LIBUI_H_

#include "posInterface.h"



#define LVGL_START_ADDR  0x1D8000

#define FILE_SPLASH         getImgAddr("splash_pna")
#define FILE_BACK_SWIPE     getImgAddr("back_swipe")
#define FILE_BACK_NFC       getImgAddr("back_nfc")
//#define FILE_BACK_BUTTON    getImgAddr("back_btn")
//#define FILE_BACK_EMPTY     getImgAddr("back_empty")
//#define FILE_BACK_RESULT    getImgAddr("back_res")
//#define FILE_BACK_LOADING   getImgAddr("back_loading")
#define FILE_BACK_CHARGE    getImgAddr("battery_charg")
#define FILE_BACK_SND_ON    getImgAddr("sndOn")
#define FILE_BACK_SND_OFF   getImgAddr("sndOff")
#define FILE_BACK_SND_REC   getImgAddr("send_rec")
#define FILE_BACK_OP_MCI    getImgAddr("op_mci")
#define FILE_BACK_OP_MTN    getImgAddr("op_mtn")
#define FILE_BACK_OP_RTL    getImgAddr("op_rightel")
#define FILE_BACK_OP_SHTL   getImgAddr("op_shatel")

typedef int (*lvgl_func_t)(char *, void **);

static int g_menu_state = 0;

typedef enum
{
    SPLASH = 0,
    BACKSWIPE,
    BACKNFC,
    BACKBUTTON,
    BACKEMPTY,    
    BACKRESULT,    
    BACKLOADING,
    BACKINPUT,
    BACKMENU,
    BACKPROGRESS,   
    
}pageType;

void create_ui(void);

int createPageGeneric(pageType type, int titleId, int messageId, int messageId2, char* title, char* message, char* message2, int timeout, void (*callback)(int result));

lv_obj_t* create_blue_loading_spinner(lv_obj_t* parent);
void *getImgAddr(const char *name);
const char *getImgVer(void);
#endif