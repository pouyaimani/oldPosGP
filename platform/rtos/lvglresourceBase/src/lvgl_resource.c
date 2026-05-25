#include "stdio.h"
#include "stdint.h"
#include "string.h"
#include "lvgl.h"

typedef struct
{
    char name[20];
    const void *addr;
} lvgl_resource_t;

extern const lv_img_dsc_t splash_pna;
extern const lv_img_dsc_t back_swipe;
extern const lv_img_dsc_t back_nfc;
extern const lv_img_dsc_t battery_charg;
extern const lv_img_dsc_t sndOn;
extern const lv_img_dsc_t sndOff;
extern const lv_img_dsc_t send_rec;
extern const lv_img_dsc_t op_mci;
extern const lv_img_dsc_t op_mtn;
extern const lv_img_dsc_t op_rightel;
extern const lv_img_dsc_t op_shatel;


static const lvgl_resource_t table[] =
    {
        {.name = "splash_pna",.addr = &splash_pna},
        {.name = "back_swipe",.addr = &back_swipe},
        {.name = "back_nfc",.addr = &back_nfc},
        {.name = "battery_charg",.addr = &battery_charg},
        {.name = "sndOn",.addr = &sndOn},
        {.name = "sndOff",.addr = &sndOff},
        {.name = "send_rec",.addr = &send_rec},
        {.name = "op_mci",.addr = &op_mci},
        {.name = "op_mtn",.addr = &op_mtn},
        {.name = "op_rightel",.addr = &op_rightel},
        {.name = "op_shatel",.addr = &op_shatel},
    };

int lvgl_resource_get(char *name, void **addr)
{
    size_t count = sizeof(table) / sizeof(table[0]);

    for (size_t i = 0; i < count; i++)
    {
        if (strcmp(name, table[i].name) == 0)
        {
            *addr = (void *)table[i].addr;
            return 0;
        }
    }
    *addr = NULL;
    return -1;
}

#define MCU_BASE_ADDR    0x1000000
#define LVGL_START_ADDR  0x1D8000

const char ver[20] __attribute__((at(LVGL_START_ADDR + MCU_BASE_ADDR))) = "V1.0.0";

typedef int (*lvgl_func_t)(char *, void **);
const lvgl_func_t func __attribute__((at(LVGL_START_ADDR + 0x200 + MCU_BASE_ADDR))) = lvgl_resource_get;