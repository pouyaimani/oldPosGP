#include "libUi.h"
#include "crossCutting.h"
#include "business_common.h"
#include "messages.h"
#include "display.h"
#include "tmsApi.h"

typedef struct {
    int titleId;
    int messageId;
    int messageId2;
    char* titleArg;
    char* messageArg;
    char* message2Arg;
    int timeout;
    void (*callback)(int result);
} PageParams;

#define HEADER_HEIGHT 33
#define TOP_PART_HEIGHT 23
#define BUTTON_HEIGHT 30
#define BUTTON_SPACING 5
#define BUTTON_RADIUS 8
#define BORDER_WIDTH 2

static const lv_color_t HEADER_COLOR = {.full = 0x430099};
static const lv_color_t CANCEL_COLOR = {.full = 0xFF2A6A}; 
static const lv_color_t CONFIRM_COLOR = {.full = 0x68DD40};
static const lv_color_t WHITE_COLOR = {.full = 0xFFFFFF};

static int g_button_result = -1;
static void (*g_button_callback)(int result) = NULL;


void *getImgAddr(const char *name) {
    int ret = 0;
    void *p = NULL;
    lvgl_func_t fun = *((unsigned int *)(LVGL_START_ADDR + 0x200 + MCU_BASE_ADDR));

    ret = fun(name, &p);
    return (ret == 0) ? p : "";
}


const char *getImgVer(void) {
    return (const char *)(LVGL_START_ADDR + MCU_BASE_ADDR);
}


static lv_obj_t* createStandardHeader(lv_obj_t* parent) {
    //TraceTxt("=== CREATING STANDARD HEADER ===");
    
    if (parent == NULL) {
        //TraceTxt("ERROR: Parent object is NULL");
        return NULL;
    }
    
    lv_obj_t* header = NULL;
    lv_obj_t* top_part = NULL;
    lv_obj_t* bottom_part = NULL;
    int creation_step = 0;
    int emergencyExit = 0;
    
    //TraceTxt("Step 1: Creating main header container...");
    header = lv_obj_create(parent);
    if (header == NULL) {
        //TraceTxt("ERROR: Failed to create header object");
        emergencyExit = 1;
        goto emergency_exit;
    }
    creation_step = 1;
    
    //TraceTxt("Step 2: Configuring header properties...");
    lv_obj_set_size(header, LV_PCT(100), HEADER_HEIGHT);
    lv_obj_align(header, LV_ALIGN_TOP_MID, 0, 0);
    lv_obj_set_style_bg_color(header, lv_color_hex(0x430099), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(header, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(header, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(header, 0, LV_PART_MAIN);
    lv_obj_set_scrollbar_mode(header, LV_SCROLLBAR_MODE_OFF);
    
    //TraceTxt("Step 3: Creating top part...");
    top_part = lv_obj_create(header);
    if (top_part == NULL) {
        //TraceTxt("ERROR: Failed to create top_part object");
        emergencyExit = 2;
        goto emergency_exit;
    }
    creation_step = 2;
    
    lv_obj_set_size(top_part, LV_PCT(100), TOP_PART_HEIGHT);
    lv_obj_align(top_part, LV_ALIGN_TOP_MID, 0, 0);
    lv_obj_set_style_bg_color(top_part, lv_color_hex(0x430099), LV_PART_MAIN);
    lv_obj_set_style_border_width(top_part, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(top_part, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(top_part, 0, LV_PART_MAIN);
    lv_obj_set_scrollbar_mode(top_part, LV_SCROLLBAR_MODE_OFF);
    
    //TraceTxt("Step 4: Creating bottom part...");
    bottom_part = lv_obj_create(header);
    if (bottom_part == NULL) {
        //TraceTxt("ERROR: Failed to create bottom_part object");
        emergencyExit = 3;
        goto emergency_exit;
    }
    creation_step = 3;
    
    lv_obj_set_size(bottom_part, LV_PCT(100), 10);
    lv_obj_align(bottom_part, LV_ALIGN_TOP_MID, 0, TOP_PART_HEIGHT);
    lv_obj_set_style_bg_color(bottom_part, lv_color_hex(0x430099), LV_PART_MAIN);
    lv_obj_set_style_border_width(bottom_part, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(bottom_part, 10, LV_PART_MAIN);
    lv_obj_set_style_pad_all(bottom_part, 0, LV_PART_MAIN);
    lv_obj_set_scrollbar_mode(bottom_part, LV_SCROLLBAR_MODE_OFF);
    
    lv_obj_set_style_shadow_width(bottom_part, 5, LV_PART_MAIN);
    lv_obj_set_style_shadow_color(bottom_part, lv_color_black(), LV_PART_MAIN);
    lv_obj_set_style_shadow_opa(bottom_part, LV_OPA_50, LV_PART_MAIN);
    lv_obj_set_style_shadow_ofs_y(bottom_part, 3, LV_PART_MAIN);
    lv_obj_set_style_shadow_ofs_x(bottom_part, 0, LV_PART_MAIN);
    lv_obj_set_style_shadow_spread(bottom_part, 0, LV_PART_MAIN);
    
    //TraceTxt("Step 5: Refreshing display...");
    lv_timer_handler();
    
    //TraceTxt("=== HEADER CREATION COMPLETED SUCCESSFULLY ===");
    return header;

emergency_exit:
    //TraceTxt("=== HEADER CREATION FAILED - EMERGENCY EXIT ===");
    //TraceTxt("Emergency code: %d, creation_step: %d", emergencyExit, creation_step);
    
    // پاک‌سازی اضطراری - فقط NULL کردن
    bottom_part = NULL;
    top_part = NULL;
    header = NULL;
    
    //TraceTxt("Emergency exit completed - returning NULL");
    return NULL;
}


static lv_obj_t* createStyledButton(lv_obj_t* parent, const char* text, lv_color_t bg_color, 
                                    lv_color_t border_color, lv_align_t align, int x_offset, 
                                    lv_event_cb_t event_cb) {
    //TraceTxt("=== CREATING STYLED BUTTON ===");
    
    if (parent == NULL) {
        //TraceTxt("ERROR: Parent object is NULL");
        return NULL;
    }
    
    if (text == NULL) {
        //TraceTxt("ERROR: Button text is NULL");
        return NULL;
    }
    
    //TraceTxt("Creating button with text: [%s]", text);
    
    lv_obj_t* button = NULL;
    lv_obj_t* label = NULL;
    int creation_step = 0;
    int emergencyExit = 0;
    
    //TraceTxt("Step 1: Creating button container...");
    button = lv_obj_create(parent);
    if (button == NULL) {
        //TraceTxt("ERROR: Failed to create button object");
        emergencyExit = 1;
        goto emergency_exit;
    }
    creation_step = 1;
    
    //TraceTxt("Step 2: Configuring button properties...");
    lv_obj_set_size(button, LV_HOR_RES / 2 - 10, BUTTON_HEIGHT);
    lv_obj_align(button, align, x_offset, -BUTTON_SPACING);
    lv_obj_set_style_bg_color(button, bg_color, 0);
    lv_obj_set_style_radius(button, BUTTON_RADIUS, 0);
    lv_obj_set_style_border_width(button, BORDER_WIDTH, 0);
    lv_obj_set_style_border_color(button, border_color, 0);
    lv_obj_set_style_bg_opa(button, LV_OPA_COVER, 0);
    lv_obj_set_style_pad_all(button, 5, 0);
    lv_obj_set_scrollbar_mode(button, LV_SCROLLBAR_MODE_OFF);
    
    lv_obj_add_flag(button, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_flag(button, LV_OBJ_FLAG_CLICK_FOCUSABLE);
    lv_obj_clear_flag(button, LV_OBJ_FLAG_SCROLL_ON_FOCUS);
    
    if (event_cb != NULL) {
        //TraceTxt("Step 3: Adding event callbacks...");
        lv_obj_add_event_cb(button, event_cb, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(button, event_cb, LV_EVENT_PRESSED, NULL);
        lv_obj_add_event_cb(button, event_cb, LV_EVENT_RELEASED, NULL);
    }
    
    //TraceTxt("Step 4: Creating button label...");
    label = lv_label_create(button);
    if (label == NULL) {
        //TraceTxt("ERROR: Failed to create button label");
        emergencyExit = 2;
        goto emergency_exit;
    }
    creation_step = 2;
    
    lv_label_set_text(label, text);
    lv_obj_align(label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_text_color(label, WHITE_COLOR, 0);
    lv_obj_set_style_text_align(label, LV_TEXT_ALIGN_CENTER, 0);
    lv_label_set_long_mode(label, LV_LABEL_LONG_CLIP);
    
    // جلوه‌های بصری
    lv_obj_set_style_bg_color(button, lv_color_darken(bg_color, LV_OPA_20), LV_STATE_PRESSED);
    
    lv_timer_handler();
    
    //TraceTxt("=== BUTTON CREATION COMPLETED SUCCESSFULLY ===");
    return button;

emergency_exit:
    //TraceTxt("=== BUTTON CREATION FAILED - EMERGENCY EXIT ===");
    //TraceTxt("Emergency code: %d, creation_step: %d", emergencyExit, creation_step);
    
    // پاک‌سازی اضطراری
    label = NULL;
    button = NULL;
    
    //TraceTxt("Button emergency exit completed - returning NULL");
    return NULL;
}

// === EVENT HANDLERS ===
static void cancel_btn_handler(lv_event_t* e) {
    //TraceTxt("Cancel button handler called");
    g_button_result = 0;

    if (g_button_callback) {
        g_button_callback(g_button_result);
    }

    lv_timer_handler();
}

static void confirm_btn_handler(lv_event_t* e) {
    //TraceTxt("Confirm button handler called");
    g_button_result = 1;

    if (g_button_callback) {
        g_button_callback(g_button_result);
    }

    lv_timer_handler();
}

static void splash_touch_event_cb(lv_event_t* e) {
    lv_event_code_t code = lv_event_get_code(e);

    if (code == LV_EVENT_CLICKED) {
        lv_indev_t* indev = lv_indev_get_act();
        lv_point_t point;
        lv_indev_get_point(indev, &point);

        if (point.x >= 293 && point.y >= 189) {
            g_button_result = 1;

            if (g_button_callback) {
                g_button_callback(g_button_result);
            }
        } else {
            //TraceTxt("Touch outside target area - ignored");
        }
    }
}

static int createSplashPage(const PageParams* params) {
    char merchantName[128] = {0};
    char merchantLine1[64] = {0};
    char merchantLine2[64] = {0};
    char dateTime[64] = {0};
    char weekDay[128] = {0};
    lv_color_t _color = BACK_COLOR;
    unsigned char track2Data[40] = {0};
    uint32_t track2Len;
    int key = 0;
    int result = -1;
    
    // *** تغییرات اصلی: استفاده از زمان واقعی به جای شمارنده ***
    u32 startTime = sysGetTicks();           // زمان شروع (میلی‌ثانیه)
    u32 lastRefreshTime = startTime;         // آخرین بار تازه‌سازی
    u32 refreshInterval = 60 * 1000;         // 60 ثانیه = 60,000 میلی‌ثانیه
    u32 powerOffTimeoutMs = setting.PowerOffTimeout * 60 * 1000;      // تبدیل دقیقه به میلی‌ثانیه
    u32 powerSavingTimeoutMs = setting.PowerSavingTimeout * 60 * 1000; // تبدیل دقیقه به میلی‌ثانیه
    
    // Add variables for secret sequence detection
    int secretCode[4] = {7, 6, 7, 6};
    int inputCode[4] = {-1, -1, -1, -1};
    int codeIndex = 0;
    int secretModeActivated = 0;
    
    // *** متغیرهای مدیریت حافظه ***
    lv_obj_t* img = NULL;
    lv_obj_t* touch_area = NULL;
    lv_obj_t* label_merchant = NULL;
    lv_obj_t* label_merchant1 = NULL;
    lv_obj_t* label_merchant2 = NULL;
    
    // متغیر امنیتی برای جلوگیری از هنگ
    int emergencyExit = 0;
    int loopCounter = 0;
    int maxLoops = 500000; // کاهش تعداد حلقه
    
    g_button_callback = params->callback;
    g_button_result = -1;

    memset(&currentTransaction, 0x00, sizeof(Transaction));

    //TraceTxt("=== STARTING SPLASH PAGE CREATION ===");
    //TraceTxt("PowerOff timeout: %d minutes (%d ms)", setting.PowerOffTimeout, powerOffTimeoutMs);
    //TraceTxt("PowerSaving timeout: %d minutes (%d ms)", setting.PowerSavingTimeout, powerSavingTimeoutMs);

    // ایجاد تصویر پس‌زمینه
    //TraceTxt("Creating splash image...");
    img = lv_img_create(lv_scr_act());
    if (img == NULL) {
        //TraceTxt("ERROR: Failed to create splash image");
        emergencyExit = 1;
        goto emergency_exit;
    }
    lv_img_set_src(img, FILE_SPLASH);
    lv_obj_align(img, LV_ALIGN_CENTER, 0, 0);
    //TraceTxt("✓ Splash image created");

    // ایجاد ناحیه تاچ
    //TraceTxt("Creating touch area...");
    touch_area = lv_obj_create(lv_scr_act());
    if (touch_area == NULL) {
        //TraceTxt("ERROR: Failed to create touch area");
        emergencyExit = 2;
        goto emergency_exit;
    }
    lv_obj_set_size(touch_area, LV_HOR_RES, LV_VER_RES);
    lv_obj_align(touch_area, LV_ALIGN_TOP_LEFT, 0, 0);    
    lv_obj_set_style_bg_opa(touch_area, LV_OPA_TRANSP, 0); 
    lv_obj_set_style_border_width(touch_area, 0, 0);      
    lv_obj_add_flag(touch_area, LV_OBJ_FLAG_CLICKABLE);    
    lv_obj_add_event_cb(touch_area, splash_touch_event_cb, LV_EVENT_CLICKED, NULL);
    //TraceTxt("✓ Touch area created");

    // تنظیم اطلاعات تاریخ و روز هفته
    //TraceTxt("Setting up date and time...");
    dtGetDateTimeWeekDayPersian2(dateTime, weekDay, 0);
    dateTime[8] = 0x00;
    strcat(weekDay, " - ");
    strcat(weekDay, dateTime);

    uiStBarRefreshTitle(weekDay);
    lv_timer_handler();
    //TraceTxt("✓ Date and time setup completed");

    //TraceTxt("PrintScreen in LibUI::title[%s]", weekDay);
    //TraceTxt("****************************************************");
    //TraceTxt("config.MerchantName(%d) ==> [%s]", strlen(config.MerchantName), config.MerchantName);
    //TraceTxt("****************************************************");

    // بررسی و نمایش نام فروشنده
    //TraceTxt("Processing merchant name...");
    if (strlen(config.MerchantName) <= 0) {
        getUiMessage(371, config.MerchantName);
        pubSaveSetting();
    }
    memcpy(merchantName, config.MerchantName, strlen(config.MerchantName));
    //TraceTxt("drawSplash::strlen(%s) <=> [%d]", merchantName, strlen(merchantName));

    // بررسی طول نام فروشنده
    if (strlen(merchantName) > 45) {
        //TraceTxt("Creating two-line merchant display...");
        int splitIndex = 0;
        int foundSpace = 0;
        
        for (int i = strlen(merchantName)/2 + 5; i > strlen(merchantName)/2 - 5; i--) {
            if (merchantName[i] == ' ') {
                splitIndex = i;
                foundSpace = 1;
                break;
            }
        }
        
        if (!foundSpace) {
            splitIndex = strlen(merchantName)/2;
        }
        
        strncpy(merchantLine1, merchantName, splitIndex);
        merchantLine1[splitIndex] = '\0';
        
        if (foundSpace) {
            strcpy(merchantLine2, &merchantName[splitIndex + 1]);
        } else {
            strcpy(merchantLine2, &merchantName[splitIndex]);
        }
        
        //TraceTxt("merchantLine1[%s] merchantLine2[%s]", merchantLine1, merchantLine2);
        
        label_merchant1 = lv_label_create(lv_scr_act());
        if (label_merchant1 == NULL) {
            //TraceTxt("ERROR: Failed to create merchant label 1");
            emergencyExit = 3;
            goto emergency_exit;
        }
        lv_label_set_text(label_merchant1, merchantLine1);
        lv_obj_set_style_text_font(label_merchant1, FONT_M, 0);
        lv_obj_set_style_text_color(label_merchant1, lv_color_black(), 0);
        lv_obj_align(label_merchant1, LV_ALIGN_BOTTOM_MID, 0, -40);
        lv_obj_set_style_text_letter_space(label_merchant1, 1, 0);
        lv_obj_set_style_text_line_space(label_merchant1, 2, 0);
        
        label_merchant2 = lv_label_create(lv_scr_act());
        if (label_merchant2 == NULL) {
           //TraceTxt("ERROR: Failed to create merchant label 2");
            emergencyExit = 4;
            goto emergency_exit;
        }
        lv_label_set_text(label_merchant2, merchantLine2);
        lv_obj_set_style_text_font(label_merchant2, FONT_M, 0);
        lv_obj_set_style_text_color(label_merchant2, lv_color_black(), 0);
        lv_obj_align(label_merchant2, LV_ALIGN_BOTTOM_MID, 0, -15);
        lv_obj_set_style_text_letter_space(label_merchant2, 1, 0);
        lv_obj_set_style_text_line_space(label_merchant2, 2, 0);
        //TraceTxt("✓ Two-line merchant display created");
    } else {
        //TraceTxt("Creating single-line merchant display...");
        label_merchant = lv_label_create(lv_scr_act());
        if (label_merchant == NULL) {
            //TraceTxt("ERROR: Failed to create merchant label");
            emergencyExit = 5;
            goto emergency_exit;
        }
        lv_label_set_text(label_merchant, merchantName);
        lv_obj_set_style_text_font(label_merchant, FONT_M, 0);
        lv_obj_set_style_text_color(label_merchant, lv_color_black(), 0);
        lv_obj_align(label_merchant, LV_ALIGN_BOTTOM_MID, 0, -15);
        lv_obj_set_style_text_letter_space(label_merchant, 1, 0);
        lv_obj_set_style_text_line_space(label_merchant, 2, 0);
        //TraceTxt("✓ Single-line merchant display created");
    }
    
    lv_refr_now(NULL);

    //TraceTxt("=== ENTERING MAIN LOOP ===");

    
    while (g_button_result == -1 && !emergencyExit) {
        loopCounter++;
        
        // جلوگیری از حلقه بی‌نهایت
        if (loopCounter > maxLoops) {
            //TraceTxt("EMERGENCY: Loop exceeded maximum iterations (%d)", maxLoops);
            emergencyExit = 100;
            result = ActionKeyCancle; // خروج ایمن
            g_button_result = result;
            break;
        }
        
        // گزارش وضعیت هر 50000 تکرار
        if (loopCounter % 50000 == 0) {
            //TraceTxt("Loop status: iteration %d, g_button_result: %d", loopCounter, g_button_result);
        }
        
        // *** تغییر اصلی: بررسی زمان واقعی ***
        u32 currentTime = sysGetTicks();
        u32 elapsedTime = currentTime - startTime;
        
        // بررسی timeout های زمانی
        if (powerOffTimeoutMs > 0 && elapsedTime >= powerOffTimeoutMs) {
            //TraceTxt("PowerOff timeout reached: elapsed=%d ms, timeout=%d ms", elapsedTime, powerOffTimeoutMs);
            checkLastTransactionStatusEmpty();
            emergencyExit = 200;
            goto emergency_poweroff;
        }
        
        if (powerSavingTimeoutMs > 0 && elapsedTime >= powerSavingTimeoutMs) {
            //TraceTxt("PowerSaving timeout reached: elapsed=%d ms, timeout=%d ms", elapsedTime, powerSavingTimeoutMs);
            emergencyExit = 201;
            goto emergency_standby;
        }
        
        // *** تغییر اصلی: refresh logic با بازسازی صفحه بعد از checkLastTransactionStatusEmpty ***
        if (currentTime - lastRefreshTime >= refreshInterval) {
            //TraceTxt("Periodic refresh: elapsed=%d ms since last refresh", currentTime - lastRefreshTime);
            
            // اجرای تابع چک وضعیت تراکنش
            checkLastTransactionStatusEmpty();
            
            // *** کلید حل مشکل: بازسازی کامل صفحه splash بعد از checkLastTransactionStatusEmpty ***
            
            // پاک کردن صفحه فعلی
            lv_obj_clean(lv_scr_act());
            
            // بازسازی تصویر پس‌زمینه
            img = lv_img_create(lv_scr_act());
            if (img != NULL) {
                lv_img_set_src(img, FILE_SPLASH);
                lv_obj_align(img, LV_ALIGN_CENTER, 0, 0);
            }
            
            // بازسازی ناحیه تاچ
            touch_area = lv_obj_create(lv_scr_act());
            if (touch_area != NULL) {
                lv_obj_set_size(touch_area, LV_HOR_RES, LV_VER_RES);
                lv_obj_align(touch_area, LV_ALIGN_TOP_LEFT, 0, 0);    
                lv_obj_set_style_bg_opa(touch_area, LV_OPA_TRANSP, 0); 
                lv_obj_set_style_border_width(touch_area, 0, 0);      
                lv_obj_add_flag(touch_area, LV_OBJ_FLAG_CLICKABLE);    
                lv_obj_add_event_cb(touch_area, splash_touch_event_cb, LV_EVENT_CLICKED, NULL);
            }
            
            // بازسازی نام فروشنده
            if (strlen(merchantName) > 45) {
                // دو خط
                label_merchant1 = lv_label_create(lv_scr_act());
                if (label_merchant1 != NULL) {
                    lv_label_set_text(label_merchant1, merchantLine1);
                    lv_obj_set_style_text_font(label_merchant1, FONT_M, 0);
                    lv_obj_set_style_text_color(label_merchant1, lv_color_black(), 0);
                    lv_obj_align(label_merchant1, LV_ALIGN_BOTTOM_MID, 0, -40);
                    lv_obj_set_style_text_letter_space(label_merchant1, 1, 0);
                    lv_obj_set_style_text_line_space(label_merchant1, 2, 0);
                }
                
                label_merchant2 = lv_label_create(lv_scr_act());
                if (label_merchant2 != NULL) {
                    lv_label_set_text(label_merchant2, merchantLine2);
                    lv_obj_set_style_text_font(label_merchant2, FONT_M, 0);
                    lv_obj_set_style_text_color(label_merchant2, lv_color_black(), 0);
                    lv_obj_align(label_merchant2, LV_ALIGN_BOTTOM_MID, 0, -15);
                    lv_obj_set_style_text_letter_space(label_merchant2, 1, 0);
                    lv_obj_set_style_text_line_space(label_merchant2, 2, 0);
                }
            } else {
                // یک خط
                label_merchant = lv_label_create(lv_scr_act());
                if (label_merchant != NULL) {
                    lv_label_set_text(label_merchant, merchantName);
                    lv_obj_set_style_text_font(label_merchant, FONT_M, 0);
                    lv_obj_set_style_text_color(label_merchant, lv_color_black(), 0);
                    lv_obj_align(label_merchant, LV_ALIGN_BOTTOM_MID, 0, -15);
                    lv_obj_set_style_text_letter_space(label_merchant, 1, 0);
                    lv_obj_set_style_text_line_space(label_merchant, 2, 0);
                }
            }
            
            // بازسازی تاریخ و زمان
            dtGetDateTimeWeekDayPersian2(dateTime, weekDay, 0);
            dateTime[8] = 0x00;
            strcat(weekDay, " - ");
            strcat(weekDay, dateTime);
            uiStBarRefreshTitle(weekDay);
            
            // رفرش نهایی
            lv_refr_now(NULL);
            
            lastRefreshTime = currentTime;
            
            //TraceTxt("Splash page fully refreshed after checkLastTransactionStatusEmpty");
        }
        
        // بررسی کلیدها
        key = pubKeyGet(FALSE);
        if (key > 0) {
            //TraceTxt("Key pressed: %d", key);
            
            int digit = -1;
            // switch (key) {
            //     case KEY_VALUE_7: digit = 7; break;
            //     case KEY_VALUE_6: digit = 6; break;
            //     default: digit = -1;
            // }
            
            // // بررسی سکانس مخفی
            // if (digit != -1 && digit == secretCode[codeIndex]) {
            //     inputCode[codeIndex] = digit;
            //     //TraceTxt("Secret sequence digit matched: %d at position %d", digit, codeIndex);
            //     codeIndex++;
                
            //     if (codeIndex == 4) {
            //         // TMS: 1.چک کردن تابع بروزرسانی
            //         //TraceTxt("SECRET CODE DETECTED: 1580");
            //         secretModeActivated = 1;
            //         result = CheckDeviceUpgrade();
            //         if(result != SDK_OK)
            //             goto emergency_exit;
            //         //TraceTxt("Device upgrade check completed");
            //          for (int i = 0; i < 4; i++) {
            //             inputCode[i] = -1;
            //         }
            //         codeIndex = 0;
            //         continue;
            //     }
            //     continue;
            // } else 
            {
            //     // بازنشانی سکانس
            //     if (digit != -1 && codeIndex > 0) {
            //         //TraceTxt("Wrong digit in secret sequence, resetting");
            //     }
                for (int i = 0; i < 4; i++) {
                    inputCode[i] = -1;
                }
                codeIndex = 0;
                
                // پردازش کلید معمولی
                switch (key) {
                    case KEY_VALUE_FUNCTION: result = ActionKeyFunction; break;
                    case KEY_VALUE_UP: result = ActionKeyF1; break;
                    case KEY_VALUE_DOWN: result = ActionKeyF2; break;
                    case KEY_VALUE_CLEAR: result = ActionKeyClear; break;
                    case KEY_VALUE_ESC: result = ActionKeyCancle; break;
                    case KEY_VALUE_ENTER: result = ActionKeyEnter; break;
                    case KEY_VALUE_POWER: result = ActionKeyPower; break;
                    case KEY_VALUE_9: result = ActionKey9; break;
                    default:
                        if (key >= KEY_VALUE_0 && key <= KEY_VALUE_9) {
                            if (key == KEY_VALUE_0) result = ActionKey0;
                            else if (key == KEY_VALUE_1) result = ActionKey1;
                            else if (key == KEY_VALUE_4) result = ActionKey4;
                        }
                }

                if (result != -1) {
                    //TraceTxt("Key processed successfully, result: %d", result);
                    g_button_result = result;
                    if (g_button_callback) {
                        g_button_callback(g_button_result);
                    }
                    break;
                }
            }
        }

        // بررسی کارت مغناطیسی
        if (magnetRead(track2Data, &track2Len) == SDK_OK) {
            //TraceTxt("Card detected: TrackII (%d) [%s]", track2Len, track2Data);
            if (track2Len >= 19) {
                char pan[16 + 1] = {0};
                memcpy(pan, track2Data, 16);
                if (pubCheckLuhnAlgorithm(pan) == 1) {
                    pubExtractTrack((char*)track2Data, strlen((const char*)track2Data));
                    TraceTxt("Valid card detected: PAN[%s]", pan);
                    result = ActionCardSwipe;
                    g_button_result = result;
                    if (g_button_callback) {
                        g_button_callback(g_button_result);
                    }
                    break;
                }
            }
        }

        // بررسی تاچ اسکرین
        int tpx = 0, tpy = 0;
        int tpRes = tpRead(&tpx, &tpy);
        if (SDK_TP_OK == tpRes) {
            if (tpx >= 250 && tpy >= 180) {
                //TraceTxt("Touch detected in target area");
                g_button_result = ActionKeyFunction;
                if (g_button_callback) {
                    g_button_callback(g_button_result);
                }
                break;
            }
        }

        // پردازش LVGL با محافظت
        lv_timer_handler();
        sdkSysSleep(10);
    }

    //TraceTxt("Main loop ended normally. Final result: %d", g_button_result);
    goto normal_exit;

// === خروج‌های اضطراری ===
emergency_standby:
    //TraceTxt("=== EMERGENCY STANDBY PROCEDURE ===");
    //TraceTxt("Emergency code: %d", emergencyExit);
    
    // پاک‌سازی فوری و ایمن
    //TraceTxt("Emergency cleanup: Setting all pointers to NULL without deletion");
    img = NULL;
    touch_area = NULL;
    label_merchant = NULL;
    label_merchant1 = NULL;
    label_merchant2 = NULL;
    
    // پاک‌سازی سیستم
    //TraceTxt("Emergency: Clearing system buffers");
    sdkMagClear();
    kbFlush();
    scrClearScreen();
    
    //TraceTxt("Emergency: Entering standby without object cleanup");
    result = sysStandby();
    //TraceTxt("Emergency standby result: %d", result);
    
    return -1;

emergency_poweroff:
    //TraceTxt("=== EMERGENCY POWEROFF PROCEDURE ===");
    //TraceTxt("Emergency code: %d", emergencyExit);
    
    // پاک‌سازی فوری
    img = NULL;
    touch_area = NULL;
    label_merchant = NULL;
    label_merchant1 = NULL;
    label_merchant2 = NULL;
    
    //TraceTxt("Emergency: Powering off immediately");
    sysPowerOff();
    return -1;

emergency_exit:
    //TraceTxt("=== EMERGENCY EXIT PROCEDURE ===");
    //TraceTxt("Emergency code: %d", emergencyExit);
    
    // فقط پوینترها را NULL می‌کنیم، حذف نمی‌کنیم
    img = NULL;
    touch_area = NULL;
    label_merchant = NULL;
    label_merchant1 = NULL;
    label_merchant2 = NULL;
    
    //TraceTxt("Emergency exit completed");
    return -1;

// === خروج عادی ===
normal_exit:
    //TraceTxt("=== NORMAL EXIT PROCEDURE ===");
    
    //TraceTxt("=== 1 ===");

    // پاک‌سازی عادی و ایمن
    if (label_merchant != NULL) {
        //TraceTxt("Cleaning label_merchant...");
        lv_obj_del(label_merchant);
        label_merchant = NULL;
    }
    
    //TraceTxt("=== 2 ===");

    if (label_merchant1 != NULL) {
        //TraceTxt("Cleaning label_merchant1...");
        lv_obj_del(label_merchant1);
        label_merchant1 = NULL;
    }
    
   //TraceTxt("=== 3 ===");

    if (label_merchant2 != NULL) {
        //TraceTxt("Cleaning label_merchant2...");
        lv_obj_del(label_merchant2);
        label_merchant2 = NULL;
    }
    
    //TraceTxt("=== 4 ===");
    if (touch_area != NULL) {
        //TraceTxt("Cleaning touch_area...");
        lv_obj_del(touch_area);
        touch_area = NULL;
    }
    
    //TraceTxt("=== 5 ===");

    if (img != NULL) {
       //TraceTxt("Cleaning img...");
        lv_obj_del(img);
        img = NULL;
    }
    
    //TraceTxt("Normal cleanup completed successfully");
    //TraceTxt("=== SPLASH PAGE FUNCTION COMPLETED ===");
    
    return g_button_result;
}

static int createBackButtonPage(const PageParams* params) {
    //TraceTxt("=== CREATING BACK BUTTON PAGE ===");
    
    if (params == NULL) {
        //TraceTxt("ERROR: params is NULL");
        return -1;
    }
    
    char title[128] = {0};
    char message[128] = {0};
    char message2[128] = {0};
    lv_obj_t* scr = NULL;
    lv_obj_t* header = NULL;
    lv_obj_t* cancel_btn = NULL;
    lv_obj_t* confirm_btn = NULL;
    int emergencyExit = 0;
    int creation_step = 0;
    int loopCounter = 0;
    int maxLoops = 500000;
    int hasNewLine = -1;

    //TraceTxt("Step 1: Setting up screen...");
    lv_obj_clean(lv_scr_act());
    scr = lv_scr_act();
    if (scr == NULL) {
        //TraceTxt("ERROR: Failed to get screen");
        emergencyExit = 1;
        goto emergency_exit;
    }
    lv_obj_set_style_bg_color(scr, lv_color_white(), LV_PART_MAIN);
    creation_step = 1;
    
    //TraceTxt("Step 2: Creating header...");
    header = createStandardHeader(scr);
    if (header == NULL) {
        //TraceTxt("WARNING: Header creation failed - continuing without header");
    }
    creation_step = 2;
    
    //TraceTxt("Step 3: Processing messages...");
    if (params->titleId != -1) {
        getUiMessage(params->titleId, title);
        uiStBarRefreshTitle(title);
    }
    if (params->messageId != -1) {
        getUiMessage(params->messageId, message);
        scrPrintTransparent(SEC_MSG_ROW, 0, message, LV_ALIGN_TOP_MID, FONT_M, BLACK_COLOR);
    }
    if (params->messageId2 != -1) {
        getUiMessage(params->messageId2, message2);
        scrPrintTransparent(THIRD_MSG_ROW, 0, message2, LV_ALIGN_TOP_MID, FONT_M, BLACK_COLOR);
    }

    if (strlen(params->titleArg) != 0) {
        uiStBarRefreshTitle(params->titleArg);
    }
if (strlen(params->messageArg) != 0) {
    char buffer[256];
    strncpy(buffer, params->messageArg, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0';

    char *secondPart = strchr(buffer, '~');
    if (secondPart != NULL) {
        hasNewLine = 1;
        *secondPart = '\0';   
        secondPart++;

        scrPrintTransparent(SEC_MSG_ROW, 0, buffer, LV_ALIGN_TOP_MID, FONT_M, BLACK_COLOR);
        scrPrintTransparent(THIRD_MSG_ROW, 0, secondPart, LV_ALIGN_TOP_MID, FONT_M, BLACK_COLOR);
    } else {
        scrPrintTransparent(SEC_MSG_ROW, 0, buffer, LV_ALIGN_TOP_MID, FONT_M, BLACK_COLOR);
    }
}

if (strlen(params->message2Arg) != 0) {
    if(hasNewLine == 1)
        scrPrintTransparent(EDIT_ROW, 0, params->message2Arg, LV_ALIGN_TOP_MID, FONT_M, BLACK_COLOR);
    else
        scrPrintTransparent(THIRD_MSG_ROW, 0, params->message2Arg, LV_ALIGN_TOP_MID, FONT_M, BLACK_COLOR);

}
    creation_step = 3;
    
    //TraceTxt("Step 4: Creating buttons...");
    cancel_btn = createStyledButton(scr, "انصراف", lv_color_hex(0xFF2A6A), lv_color_hex(0xFF2A6A), 
                                   LV_ALIGN_BOTTOM_LEFT, 5, cancel_btn_handler);
    if (cancel_btn == NULL) {
        //TraceTxt("WARNING: Cancel button creation failed");
    }
    
    confirm_btn = createStyledButton(scr, "تایید", lv_color_hex(0x68DD40), lv_color_hex(0x68DD40), 
                                    LV_ALIGN_BOTTOM_RIGHT, -5, confirm_btn_handler);
    if (confirm_btn == NULL) {
        //TraceTxt("WARNING: Confirm button creation failed");
    }
    creation_step = 4;
    
    g_button_callback = params->callback;
    g_button_result = -1;
    
    lv_timer_handler();
    
    uint32_t timerNo = 1;
    uint32_t timeOutMs = params->timeout;
    sysTimerSet(timerNo, timeOutMs);
    
    //TraceTxt("Step 5: Entering main loop...");
    while (g_button_result == -1 && !emergencyExit) {
        loopCounter++;
        
        if (loopCounter > maxLoops) {
            //TraceTxt("EMERGENCY: Loop exceeded maximum iterations");
            emergencyExit = 100;
            break;
        }
        
        if (sysTimerCheck(timerNo) <= 0) {
            //TraceTxt("Timeout reached");
            tpClose();
            return SDK_KEY_ERR_TIMEOUT;
        }
        
        int key = pubKeyGet(FALSE);
        if (key == KEY_VALUE_ENTER) {
            //TraceTxt("Physical ENTER key pressed");
            g_button_result = 1;
            break;
        } else if (key == KEY_VALUE_ESC) {
            //TraceTxt("Physical ESC key pressed");
            g_button_result = 0;
            break;
        }
        
        int tpx = 0, tpy = 0;
        int tpRes = tpRead(&tpx, &tpy);
        if (SDK_TP_OK == tpRes) {
            if (tpx >= 0 && tpx < LV_HOR_RES / 2 && tpy > 187) {
                //TraceTxt("Cancel button touched");
                g_button_result = 0;
                break;
            } else if (tpx >= LV_HOR_RES / 2 && tpx <= LV_HOR_RES && tpy > 187) {
                //TraceTxt("Confirm button touched");
                g_button_result = 1;
                break;
            }
        }
        
        lv_timer_handler();
        sdkSysSleep(10);
    }
    
    //TraceTxt("=== BACK BUTTON PAGE COMPLETED ===");
    return g_button_result;

emergency_exit:
    //TraceTxt("=== BACK BUTTON PAGE EMERGENCY EXIT ===");
    //TraceTxt("Emergency code: %d, creation_step: %d", emergencyExit, creation_step);
    
    // پاک‌سازی اضطراری - فقط NULL کردن
    confirm_btn = NULL;
    cancel_btn = NULL;
    header = NULL;
    scr = NULL;
    
    return -1;
}

static int createBackResultPage(const PageParams* params) {
    //TraceTxt("=== CREATING BACK RESULT PAGE ===");
    
    if (params == NULL) {
        //TraceTxt("ERROR: params is NULL");
        return -1;
    }
    
    char title[128] = {0};
    char message[128] = {0};
    lv_obj_t* scr = NULL;
    lv_obj_t* header = NULL;
    lv_obj_t* print_btn = NULL;
    int emergencyExit = 0;
    
    //TraceTxt("Step 1: Setting up screen...");
    lv_obj_clean(lv_scr_act());
    scr = lv_scr_act();
    if (scr == NULL) {
        //TraceTxt("ERROR: Failed to get screen");
        emergencyExit = 1;
        goto emergency_exit;
    }
    lv_obj_set_style_bg_color(scr, lv_color_white(), LV_PART_MAIN);
    
    //TraceTxt("Step 2: Creating header...");
    header = createStandardHeader(scr);
    if (header == NULL) {
        //TraceTxt("WARNING: Header creation failed");
    }
    
    //TraceTxt("Step 3: Processing messages...");
    if (params->titleId != -1) {
        getUiMessage(params->titleId, title);
        uiStBarRefreshTitle(title);
    }
    if (params->messageId != -1) {
        getUiMessage(params->messageId, message);
        scrPrintTransparent(SEC_MSG_ROW, 0, message, LV_ALIGN_TOP_MID, FONT_M, RED_COLOR);
    }
    
    if (strlen(params->titleArg) != 0) {
        uiStBarRefreshTitle(params->titleArg);
    }
    if (strlen(params->messageArg) != 0) {
        scrPrintTransparent(SEC_MSG_ROW, 0, params->messageArg, LV_ALIGN_TOP_MID, FONT_M, RED_COLOR);
    }
    
    //TraceTxt("Step 4: Creating print button...");
    print_btn = createStyledButton(scr, "چاپ رسید", lv_color_hex(0x68DD40), lv_color_hex(0x68DD40), 
                                  LV_ALIGN_BOTTOM_MID, 0, confirm_btn_handler);
    if (print_btn == NULL) {
        //TraceTxt("WARNING: Print button creation failed");
    }
    
    g_button_callback = params->callback;
    g_button_result = -1;
    
    lv_timer_handler();
    
    tpOpen();
    
    //TraceTxt("=== BACK RESULT PAGE COMPLETED ===");
    return 0;

emergency_exit:
    //TraceTxt("=== BACK RESULT PAGE EMERGENCY EXIT ===");
    //TraceTxt("Emergency code: %d", emergencyExit);
    
    print_btn = NULL;
    header = NULL;
    scr = NULL;
    
    return -1;
}

static int createBackEmptyPage(const PageParams* params) {
    TraceTxt("=== CREATING BACK EMPTY PAGE ===");
    
    if (params == NULL) {
        TraceTxt("ERROR: params is NULL");
        return -1;
    }
    
    char title[128] = {0};
    char message[128] = {0};
    char message2[128] = {0};
    lv_obj_t* scr = NULL;
    lv_obj_t* header = NULL;
    lv_obj_t* cont = NULL;
    lv_obj_t* label1 = NULL;
    lv_obj_t* label2 = NULL;
    lv_obj_t* label = NULL;
    int emergencyExit = 0;
    int creation_step = 0;
    
    TraceTxt("Step 1: Setting up screen...");
    lv_obj_clean(lv_scr_act());
    scr = lv_scr_act();
    if (scr == NULL) {
        TraceTxt("ERROR: Failed to get screen");
        emergencyExit = 1;
        goto emergency_exit;
    }
    lv_obj_set_style_bg_color(scr, lv_color_white(), LV_PART_MAIN);
    creation_step = 1;
    
    //TraceTxt("Step 2: Creating header...");
    header = createStandardHeader(scr);
    if (header == NULL) {
        //TraceTxt("WARNING: Header creation failed");
    }
    creation_step = 2;
    
    //TraceTxt("Step 3: Creating container...");
    cont = lv_obj_create(lv_scr_act());
    if (cont == NULL) {
        //TraceTxt("ERROR: Failed to create container");
        emergencyExit = 3;
        goto emergency_exit;
    }
    
    lv_obj_set_style_border_width(cont, 0, LV_PART_MAIN);
    lv_obj_set_style_border_opa(cont, LV_OPA_0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(cont, 15, 0);
    lv_obj_set_style_radius(cont, 0, 0);
    lv_obj_clear_flag(cont, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_size(cont, 280, 110);
    lv_obj_set_style_bg_opa(cont, LV_OPA_0, 0);
    lv_obj_set_style_shadow_width(cont, 0, 0);
    lv_obj_set_style_outline_width(cont, 0, 0);
    lv_obj_align(cont, LV_ALIGN_TOP_MID, 0, HEADER_HEIGHT + TOP_PART_HEIGHT - 10);
    creation_step = 3;
    
    lv_color_t text_color = lv_color_make(52, 73, 94);

    //TraceTxt("Step 4: Processing messages...");
    if (params->titleId > 0) {
        getUiMessage(params->titleId, title);
        uiStBarRefreshTitle(title);
    }
    
    if (params->messageId > 0) {
        getUiMessage(params->messageId, message);
    }
    
    if (params->messageId2 > 0) {
        getUiMessage(params->messageId2, message2);
        
        //TraceTxt("Step 5: Creating two labels...");
        label1 = lv_label_create(cont);
        if (label1 == NULL) {
            //TraceTxt("ERROR: Failed to create label1");
            emergencyExit = 5;
            goto emergency_exit;
        }
        
        lv_obj_set_style_text_font(label1, FONT_M, 0);
        lv_obj_set_style_text_color(label1, text_color, 0);
        lv_obj_set_style_text_align(label1, LV_TEXT_ALIGN_CENTER, 0);
        lv_label_set_text(label1, message);
        
        label2 = lv_label_create(cont);
        if (label2 == NULL) {
            //TraceTxt("ERROR: Failed to create label2");
            emergencyExit = 6;
            goto emergency_exit;
        }
        
        lv_obj_set_style_text_font(label2, FONT_M, 0);
        lv_obj_set_style_text_color(label2, text_color, 0);
        lv_obj_set_style_text_align(label2, LV_TEXT_ALIGN_CENTER, 0);
        lv_label_set_text(label2, message2);
        
        lv_obj_set_width(label1, 250);
        lv_obj_set_width(label2, 250);
        
        lv_obj_align(label1, LV_ALIGN_TOP_MID, 0, 15);
        lv_obj_align(label2, LV_ALIGN_BOTTOM_MID, 0, -15);
        
        lv_obj_set_size(cont, 280, 160);
        creation_step = 5;
    } else {
        //TraceTxt("Step 5: Creating single label...");
        label = lv_label_create(cont);
        if (label == NULL) {
            //TraceTxt("ERROR: Failed to create label");
            emergencyExit = 7;
            goto emergency_exit;
        }
        
        lv_obj_set_style_text_font(label, FONT_M, 0);
        lv_obj_set_style_text_color(label, text_color, 0);
        lv_obj_set_style_text_align(label, LV_TEXT_ALIGN_CENTER, 0);
        lv_label_set_text(label, message);
        lv_obj_set_width(label, 250);
        lv_obj_center(label);
        creation_step = 5;
    }
    
    // پردازش پیام‌های رشته‌ای
    if (strlen(params->messageArg) != 0) {
        //TraceTxt("Step 6: Processing string messages...");
        if (strlen(params->message2Arg) != 0) {
            lv_obj_clean(cont);
            
            label1 = lv_label_create(cont);
            if (label1 != NULL) {
                lv_obj_set_style_text_font(label1, FONT_L, 0);
                lv_obj_set_style_text_color(label1, text_color, 0);
                lv_obj_set_style_text_align(label1, LV_TEXT_ALIGN_CENTER, 0);
                lv_label_set_text(label1, params->messageArg);
                
                label2 = lv_label_create(cont);
                if (label2 != NULL) {
                    lv_obj_set_style_text_font(label2, FONT_L, 0);
                    lv_obj_set_style_text_color(label2, text_color, 0);
                    lv_obj_set_style_text_align(label2, LV_TEXT_ALIGN_CENTER, 0);
                    lv_label_set_text(label2, params->message2Arg);
                    
                    lv_obj_set_width(label1, 250);
                    lv_obj_set_width(label2, 250);
                    
                    lv_obj_align(label1, LV_ALIGN_TOP_MID, 0, 15);
                    lv_obj_align(label2, LV_ALIGN_BOTTOM_MID, 0, -15);
                    
                    lv_obj_set_size(cont, 280, 160);
                }
            }
        } else {
            lv_obj_clean(cont);
            
            label = lv_label_create(cont);
            if (label != NULL) {
                lv_obj_set_style_text_font(label, FONT_L, 0);
                lv_obj_set_style_text_color(label, text_color, 0);
                lv_obj_set_style_text_align(label, LV_TEXT_ALIGN_CENTER, 0);
                lv_label_set_text(label, params->messageArg);
                lv_obj_set_width(label, 250);
                lv_obj_center(label);
            }
        }
        creation_step = 6;
    }
    
    //TraceTxt("Step 7: Final refresh...");
    //TraceTxt("BACKEMPTY message: %s", message);
    lv_refr_now(NULL);
    lv_timer_handler();

    tpClose();

    //TraceTxt("Step 8: Waiting for key...");
    int key = kbWaitEnterAndEscKey(params->timeout);
    
    //TraceTxt("=== BACK EMPTY PAGE COMPLETED ===");
    return key;

emergency_exit:
    //TraceTxt("=== BACK EMPTY PAGE EMERGENCY EXIT ===");
    //TraceTxt("Emergency code: %d, creation_step: %d", emergencyExit, creation_step);
    
    // پاک‌سازی اضطراری
    label = NULL;
    label2 = NULL;
    label1 = NULL;
    cont = NULL;
    header = NULL;
    scr = NULL;
    
    return -1;
}

static int createBackProgressPage(const PageParams* params) {
    //TraceTxt("=== CREATING BACK PROGRESS PAGE ===");
    
    if (params == NULL) {
        //TraceTxt("ERROR: params is NULL");
        return -1;
    }
    
    lv_obj_t* scr = NULL;
    lv_obj_t* header = NULL;
    lv_obj_t* download_label = NULL;
    lv_obj_t* bar = NULL;
    lv_obj_t* prg = NULL;
    lv_obj_t* label_filename = NULL;
    int emergencyExit = 0;
    int creation_step = 0;
    
    //TraceTxt("Step 1: Setting up screen...");
    lv_obj_clean(lv_scr_act());
    scr = lv_scr_act();
    if (scr == NULL) {
        //TraceTxt("ERROR: Failed to get screen");
        emergencyExit = 1;
        goto emergency_exit;
    }
    lv_obj_set_style_bg_color(scr, lv_color_white(), LV_PART_MAIN);
    creation_step = 1;
    
    //TraceTxt("Step 2: Creating header...");
    header = createStandardHeader(scr);
    if (header == NULL) {
        //TraceTxt("WARNING: Header creation failed");
    }
    creation_step = 2;
    
    // دریافت پارامترها
    char *progress_str = params->messageArg;
    char *version = params->message2Arg;
    char *filename = params->titleArg;
    
    //TraceTxt("Progress string: [%s], filename: [%s], version: [%s]", progress_str ? progress_str : "NULL", filename ? filename : "NULL", version ? version : "NULL");
    
    //TraceTxt("Step 3: Creating download label...");
    download_label = lv_label_create(lv_scr_act());
    if (download_label == NULL) {
        //TraceTxt("ERROR: Failed to create download label");
        emergencyExit = 3;
        goto emergency_exit;
    }
    
    lv_obj_set_style_text_font(download_label, FONT_M, 0);
    lv_obj_set_style_text_color(download_label, lv_color_black(), 0);
    lv_label_set_text(download_label, "در حال دانلود");
    lv_obj_align(download_label, LV_ALIGN_TOP_MID, 0, HEADER_HEIGHT + TOP_PART_HEIGHT + 15);
    creation_step = 3;
    
    //TraceTxt("Step 4: Creating progress bar...");
    bar = lv_bar_create(lv_scr_act());
    if (bar == NULL) {
        //TraceTxt("ERROR: Failed to create progress bar");
        emergencyExit = 4;
        goto emergency_exit;
    }
    
    lv_obj_set_size(bar, 260, 30);
    lv_obj_align_to(bar, download_label, LV_ALIGN_OUT_BOTTOM_MID, 0, 15);
    
    // تنظیمات ظاهری نوار پیشرفت
    lv_obj_set_style_bg_color(bar, lv_color_hex(0xEEEEEE), 0);
    lv_obj_set_style_bg_opa(bar, LV_OPA_COVER, 0);
    lv_obj_set_style_radius(bar, 8, 0);
    
    lv_color_t green_color = lv_color_hex(0x68DD40);
    lv_obj_set_style_bg_color(bar, green_color, LV_PART_INDICATOR);
    lv_obj_set_style_bg_opa(bar, LV_OPA_COVER, LV_PART_INDICATOR);
    lv_obj_set_style_radius(bar, 8, LV_PART_INDICATOR);
    
    // اضافه کردن سایه
    lv_obj_set_style_shadow_width(bar, 10, 0);
    lv_obj_set_style_shadow_color(bar, green_color, 0);
    lv_obj_set_style_shadow_opa(bar, LV_OPA_30, 0);
    lv_obj_set_style_shadow_ofs_y(bar, 3, 0);
    lv_obj_set_style_shadow_ofs_x(bar, 0, 0);
    
    lv_bar_set_range(bar, 0, 100);
    creation_step = 4;
    
    //TraceTxt("Step 5: Processing progress value...");
    int progress_value = 0;
    if (progress_str && strlen(progress_str) > 0) {
        for (int i = 0; progress_str[i] != '\0'; i++) {
            if (progress_str[i] >= '0' && progress_str[i] <= '9') {
                progress_value = progress_value * 10 + (progress_str[i] - '0');
            }
        }
        
        if (progress_value < 0) progress_value = 0;
        if (progress_value > 100) progress_value = 100;
    }
    
    lv_bar_set_value(bar, progress_value, LV_ANIM_OFF);
    creation_step = 5;
    
    //TraceTxt("Step 6: Creating progress label...");
    prg = lv_label_create(bar);
    if (prg == NULL) {
        //TraceTxt("ERROR: Failed to create progress label");
        emergencyExit = 6;
        goto emergency_exit;
    }
    
    lv_obj_set_style_text_color(prg, lv_color_black(), 0);
    lv_obj_set_style_text_font(prg, FONT_M, 0);
    lv_label_set_text_fmt(prg, "%d%%", progress_value);
    lv_obj_center(prg);
    creation_step = 6;
    
    //TraceTxt("Step 7: Creating filename label...");
    char stage_name[64] = {0};
    if (filename && strlen(filename) > 0) {
        if (strcmp(filename, "apapp.bin") == 0)
            strcpy(stage_name, "مرحله اول");
        else if (strcmp(filename, "lvgl.bin") == 0)
            strcpy(stage_name, "مرحله دوم");
        else
            strcpy(stage_name, filename);
        
        label_filename = lv_label_create(lv_scr_act());
        if (label_filename == NULL) {
            //TraceTxt("WARNING: Failed to create filename label");
        } else {
            lv_obj_set_style_text_font(label_filename, FONT_S, 0);
            lv_obj_set_style_text_color(label_filename, lv_color_black(), 0);
            lv_label_set_text(label_filename, stage_name);
            lv_obj_align_to(label_filename, bar, LV_ALIGN_OUT_BOTTOM_MID, 0, 10);
        }
    }
    creation_step = 7;
    
    //TraceTxt("Step 8: Final refresh...");
    lv_refr_now(NULL);
    lv_timer_handler();
    
    //TraceTxt("=== BACK PROGRESS PAGE COMPLETED ===");
    return 0;

emergency_exit:
    //TraceTxt("=== BACK PROGRESS PAGE EMERGENCY EXIT ===");
    //TraceTxt("Emergency code: %d, creation_step: %d", emergencyExit, creation_step);
    
    // پاک‌سازی اضطراری
    label_filename = NULL;
    prg = NULL;
    bar = NULL;
    download_label = NULL;
    header = NULL;
    scr = NULL;
    
    return -1;
}

static int createBackInputPage(const PageParams* params) {
    //TraceTxt("=== CREATING BACK INPUT PAGE ===");
    
    if (params == NULL) {
        //TraceTxt("ERROR: params is NULL");
        return -1;
    }
    
    char title[128] = {0};
    char message[128] = {0};
    lv_obj_t* scr = NULL;
    lv_obj_t* header = NULL;
    lv_obj_t* cancel_btn = NULL;
    lv_obj_t* confirm_btn = NULL;
    int emergencyExit = 0;
    int creation_step = 0;
    int hasNewLine = -1;
    //TraceTxt("Step 1: Setting up screen...");
    lv_obj_clean(lv_scr_act());
    scr = lv_scr_act();
    if (scr == NULL) {
        //TraceTxt("ERROR: Failed to get screen");
        emergencyExit = 1;
        goto emergency_exit;
    }
    lv_obj_set_style_bg_color(scr, lv_color_white(), LV_PART_MAIN);
    lv_obj_clear_flag(lv_scr_act(), LV_OBJ_FLAG_SCROLLABLE);
    creation_step = 1;

    //TraceTxt("Step 2: Creating header...");
    header = createStandardHeader(scr);
    if (header == NULL) {
        //TraceTxt("WARNING: Header creation failed");
    }
    creation_step = 2;

    //TraceTxt("Parameters: titleId=%d, messageId=%d, messageId2=%d, titleArg len=%d, messageArg len=%d, message2Arg len=%d", params->titleId, params->messageId, params->messageId2,strlen(params->titleArg), strlen(params->messageArg), strlen(params->message2Arg));
    
    //TraceTxt("Step 3: Processing messages...");
    if (params->titleId != -1) {
        getUiMessage(params->titleId, title);
        uiStBarRefreshTitle(title);
    }
    if (params->messageId != -1) {
        getUiMessage(params->messageId, message);
        scrPrintTransparent(SEC_MSG_ROW, 0, message, LV_ALIGN_TOP_MID, FONT_M, RED_COLOR);
    }

    if (strlen(params->titleArg) != 0) {
        uiStBarRefreshTitle(params->titleArg);
    }
if (strlen(params->messageArg) != 0) {
    char buffer[256];
    strncpy(buffer, params->messageArg, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0';

    char *secondPart = strchr(buffer, '~');
    if (secondPart != NULL) {
        hasNewLine = 1;
        *secondPart = '\0';   
        secondPart++;

        scrPrintTransparent(FIRST_MSG_ROW, 0, buffer, LV_ALIGN_TOP_MID, FONT_M, BLACK_COLOR);
        scrPrintTransparent(SEC_MSG_ROW, 0, secondPart, LV_ALIGN_TOP_MID, FONT_M, BLACK_COLOR);
    } else {
        scrPrintTransparent(SEC_MSG_ROW, 0, buffer, LV_ALIGN_TOP_MID, FONT_M, BLACK_COLOR);
    }
}

if (strlen(params->message2Arg) != 0) {

    scrPrintTransparent(THIRD_MSG_ROW, 0, params->message2Arg, LV_ALIGN_TOP_MID, FONT_M, BLACK_COLOR);

}
    creation_step = 3;

    //TraceTxt("Step 4: Setting up timer...");
    uint32_t timerNo = 1;
    uint32_t timeOutMs = params->timeout;
    sysTimerSet(timerNo, timeOutMs);
    creation_step = 4;
    
    //TraceTxt("Step 5: Creating buttons...");
    cancel_btn = createStyledButton(scr, "انصراف", lv_color_hex(0xFF2A6A), lv_color_hex(0xFF2A6A), 
                                   LV_ALIGN_BOTTOM_LEFT, 5, cancel_btn_handler);
    if (cancel_btn == NULL) {
        //TraceTxt("WARNING: Cancel button creation failed");
    }
    
    confirm_btn = createStyledButton(scr, "تایید", lv_color_hex(0x68DD40), lv_color_hex(0x68DD40), 
                                    LV_ALIGN_BOTTOM_RIGHT, -5, confirm_btn_handler);
    if (confirm_btn == NULL) {
        //TraceTxt("WARNING: Confirm button creation failed");
    }
    creation_step = 5;
    
    //TraceTxt("Step 6: Final setup...");
    lv_refr_now(NULL);
    lv_timer_handler();
    
    tpOpen();

    //TraceTxt("=== BACK INPUT PAGE COMPLETED ===");
    return 0;

emergency_exit:
    //TraceTxt("=== BACK INPUT PAGE EMERGENCY EXIT ===");
    //TraceTxt("Emergency code: %d, creation_step: %d", emergencyExit, creation_step);
    
    // پاک‌سازی اضطراری
    confirm_btn = NULL;
    cancel_btn = NULL;
    header = NULL;
    scr = NULL;
    
    return -1;
}

static int createBackMenuPage(const PageParams* params) {
    //TraceTxt("=== CREATING BACK MENU PAGE ===");
    
    if (params == NULL) {
        //TraceTxt("ERROR: params is NULL");
        return -1;
    }
    
    char title[128] = {0};
    lv_obj_t* scr = NULL;
    lv_obj_t* header = NULL;
    int emergencyExit = 0;
    int creation_step = 0;
    
    //TraceTxt("Step 1: Setting up screen...");
    lv_obj_clean(lv_scr_act());
    scr = lv_scr_act();
    if (scr == NULL) {
        //TraceTxt("ERROR: Failed to get screen");
        emergencyExit = 1;
        goto emergency_exit;
    }
    lv_obj_set_style_bg_color(scr, lv_color_white(), LV_PART_MAIN);
    creation_step = 1;

    //TraceTxt("TitleID is: %d", params->titleId);

    //TraceTxt("Step 2: Processing title...");
    if (params->titleId > 0) {
        getUiMessage(params->titleId, title);
        uiStBarRefreshTitle(title);
    }
    creation_step = 2;
    
    //TraceTxt("Step 3: Creating header...");
    header = createStandardHeader(scr);
    if (header == NULL) {
        //TraceTxt("WARNING: Header creation failed");
    }
    creation_step = 3;
    
    //TraceTxt("=== BACK MENU PAGE COMPLETED ===");
    return 0;

emergency_exit:
    //TraceTxt("=== BACK MENU PAGE EMERGENCY EXIT ===");
    //TraceTxt("Emergency code: %d, creation_step: %d", emergencyExit, creation_step);
    
    // پاک‌سازی اضطراری
    header = NULL;
    scr = NULL;
    
    return -1;
}

static int createBackLoadingPage(const PageParams* params) {
    //TraceTxt("=== CREATING BACK LOADING PAGE ===");
    
    lv_obj_t* img = NULL;
    int emergencyExit = 0;
    
    //TraceTxt("Step 1: Creating loading image...");
    img = lv_img_create(lv_scr_act());
    if (img == NULL) {
        //TraceTxt("ERROR: Failed to create loading image");
        emergencyExit = 1;
        goto emergency_exit;
    }
    
    lv_img_set_src(img, FILE_BACK_LOADING);
    lv_obj_align(img, LV_ALIGN_CENTER, 0, 0);
    
    //TraceTxt("Step 2: Closing touchpad...");
    tpClose();
    
    //TraceTxt("=== BACK LOADING PAGE COMPLETED ===");
    return 0;

emergency_exit:
    //TraceTxt("=== BACK LOADING PAGE EMERGENCY EXIT ===");
    //TraceTxt("Emergency code: %d", emergencyExit);
    
    img = NULL;
    
    return -1;
}

static int createBackNFCPage(const PageParams* params) {
    //TraceTxt("=== CREATING BACK SWIPE PAGE ===");
    
    lv_obj_t* scr = NULL;
    lv_obj_t* img = NULL;
    lv_obj_t* header = NULL;

    int emergencyExit = 0;
    int creation_step = 0;
    char title[128] = {0};
    //TraceTxt("Step 1: Setting up screen...");
    lv_obj_clean(lv_scr_act());
    scr = lv_scr_act();
    if (scr == NULL) {
        TraceTxt("ERROR: Failed to get screen");
        emergencyExit = 1;
        goto emergency_exit;
    }
    lv_obj_set_style_bg_color(scr, lv_color_white(), LV_PART_MAIN);
    creation_step = 1;

    //TraceTxt("Step 2: Creating swipe image...");
    img = lv_img_create(scr);
    if (img == NULL) {
        TraceTxt("ERROR: Failed to create swipe image");
        emergencyExit = 2;
        goto emergency_exit;
    }
    
    lv_img_set_src(img, FILE_BACK_NFC);
    lv_obj_align(img, LV_ALIGN_CENTER, 0, 20);
    creation_step = 2;

    TraceTxt("Step 3: Creating header...");
    header = createStandardHeader(scr);
    if (header == NULL) {
        //TraceTxt("WARNING: Header creation failed");
    }
    creation_step = 3;
    if (params->titleId != -1) {
        getUiMessage(params->titleId, title);
        uiStBarRefreshTitle(title);
    }
    //TraceTxt("Step 4: Final refresh...");
    lv_refr_now(NULL);
    lv_timer_handler();

    //TraceTxt("=== BACK SWIPE PAGE COMPLETED ===");
    return 0;

emergency_exit:
    //TraceTxt("=== BACK SWIPE PAGE EMERGENCY EXIT ===");
    //TraceTxt("Emergency code: %d, creation_step: %d", emergencyExit, creation_step);
    
    // پاک‌سازی اضطراری
    header = NULL;
    img = NULL;
    scr = NULL;
    
    return -1;
}

static int createBackSwipePage(const PageParams* params) {
    //TraceTxt("=== CREATING BACK SWIPE PAGE ===");
    
    lv_obj_t* scr = NULL;
    lv_obj_t* img = NULL;
    lv_obj_t* header = NULL;
    int emergencyExit = 0;
    int creation_step = 0;
    char title[128] = {0}; 
    //TraceTxt("Step 1: Setting up screen...");
    lv_obj_clean(lv_scr_act());
    scr = lv_scr_act();
    if (scr == NULL) {
        //TraceTxt("ERROR: Failed to get screen");
        emergencyExit = 1;
        goto emergency_exit;
    }
    lv_obj_set_style_bg_color(scr, lv_color_white(), LV_PART_MAIN);
    creation_step = 1;

    //TraceTxt("Step 2: Creating swipe image...");
    img = lv_img_create(scr);
    if (img == NULL) {
        //TraceTxt("ERROR: Failed to create swipe image");
        emergencyExit = 2;
        goto emergency_exit;
    }
    
    lv_img_set_src(img, FILE_BACK_SWIPE);
    lv_obj_align(img, LV_ALIGN_CENTER, 0, 0);
    creation_step = 2;

    //TraceTxt("Step 3: Creating header...");
    header = createStandardHeader(scr);
    if (header == NULL) {
        //TraceTxt("WARNING: Header creation failed");
    }
    creation_step = 3;
    if (params->titleId != -1) {
        getUiMessage(params->titleId, title);
        uiStBarRefreshTitle(title);
    }

    //TraceTxt("Step 4: Final refresh...");
    lv_refr_now(NULL);
    lv_timer_handler();

    //TraceTxt("=== BACK SWIPE PAGE COMPLETED ===");
    return 0;

emergency_exit:
    //TraceTxt("=== BACK SWIPE PAGE EMERGENCY EXIT ===");
    //TraceTxt("Emergency code: %d, creation_step: %d", emergencyExit, creation_step);
    
    // پاک‌سازی اضطراری
    header = NULL;
    img = NULL;
    scr = NULL;
    
    return -1;
}

// === UTILITY FUNCTION ===
int waitForButtonEvent(int timeout) {
    //TraceTxt("=== WAITING FOR BUTTON EVENT ===");
    
    uint32_t timerNo = 1;
    uint32_t timeOutMs = timeout > 0 ? timeout : 60000;
    int tpx = 0, tpy = 0;
    int tpRes = 0;
    int loopCounter = 0;
    int maxLoops = 500000;
    int emergencyExit = 0;
    
    //TraceTxt("Timeout set to: %d ms", timeOutMs);
    sysTimerSet(timerNo, timeOutMs);
    
    //TraceTxt("Starting button event loop...");
    while (g_button_result == -1 && !emergencyExit) {
        loopCounter++;
        
        if (loopCounter > maxLoops) {
            //TraceTxt("EMERGENCY: Button event loop exceeded maximum iterations");
            emergencyExit = 1;
            break;
        }
        
        if (sysTimerCheck(timerNo) <= 0) {
            //TraceTxt("Button event timeout reached");
            tpClose();
            return SDK_KEY_ERR_TIMEOUT;
        }
        
        int key = pubKeyGet(FALSE);
        if (key == KEY_VALUE_ENTER) {
            //TraceTxt("Physical ENTER key pressed in waitForButtonEvent");
            g_button_result = 1;
            break;
        } else if (key == KEY_VALUE_ESC) {
            //TraceTxt("Physical ESC key pressed in waitForButtonEvent");
            g_button_result = 0;
            break;
        }
        
        if (key == 0) {
            tpRes = tpRead(&tpx, &tpy);
            if (SDK_TP_OK == tpRes) {
                //TraceTxt("Touch detected in waitForButtonEvent: tpx[%d] tpy[%d]", tpx, tpy);
                
                if (tpx >= 0 && tpx < LV_HOR_RES / 2 && tpy > 187) {
                    //TraceTxt("Cancel button touched in waitForButtonEvent");
                    g_button_result = 0;
                    break;
                } else if (tpx >= LV_HOR_RES / 2 && tpx <= LV_HOR_RES && tpy > 187) {
                    //TraceTxt("Confirm button touched in waitForButtonEvent");
                    g_button_result = 1;
                    break;
                }
            }
        }
        
        lv_timer_handler();
        sdkSysSleep(10);
        
        if (g_button_result != -1) {
            //TraceTxt("Button result set by callback: %d", g_button_result);
            break;
        }
    }
    
    int result = g_button_result;
    g_button_result = -1; // ریست برای استفاده بعدی
    
    //TraceTxt("=== BUTTON EVENT COMPLETED - Result: %d ===", result);
    return result;
}


int createPageGeneric(pageType type, int titleId, int messageId, int messageId2, 
                      char* titleArg, char* messageArg, char* message2Arg, int timeout,
                      void (*callback)(int result)) {
    
    //TraceTxt("=== CREATING PAGE GENERIC ===");
    //TraceTxt("Page type: %d, titleId: %d, messageId: %d, messageId2: %d, timeout: %d", type, titleId, messageId, messageId2, timeout);
    
    // بررسی ورودی‌های اجباری
    if (type < 0) {
        //TraceTxt("ERROR: Invalid page type: %d", type);
        return -1;
    }
    
    // تنظیم پارامترهای صفحه
    PageParams params = {
        .titleId = titleId,
        .messageId = messageId,
        .messageId2 = messageId2,
        .titleArg = titleArg ? titleArg : "",
        .messageArg = messageArg ? messageArg : "",
        .message2Arg = message2Arg ? message2Arg : "",
        .timeout = timeout,
        .callback = callback
    };
    
    //TraceTxt("Params configured - titleArg: [%s], messageArg: [%s], message2Arg: [%s]",params.titleArg, params.messageArg, params.message2Arg);
    
    // پاکسازی صف ورودی
    //TraceTxt("Flushing input queues...");
    kbFlush();
    tpFlush();
    
    int result = -1;
    
    // انتخاب نوع صفحه و فراخوانی تابع مربوطه
    //TraceTxt("Calling appropriate page function for type: %d", type);
    switch (type) {
        case SPLASH:
            //TraceTxt("Creating SPLASH page...");
            result = createSplashPage(&params);
            break;
        case BACKSWIPE:
            //TraceTxt("Creating BACKSWIPE page...");
            result = createBackSwipePage(&params);
            break;
        case BACKBUTTON:
            //TraceTxt("Creating BACKBUTTON page...");
            result = createBackButtonPage(&params);
            break;
        case BACKEMPTY:
            //TraceTxt("Creating BACKEMPTY page...");
            result = createBackEmptyPage(&params);
            break;
        case BACKRESULT:
            //TraceTxt("Creating BACKRESULT page...");
            result = createBackResultPage(&params);
            break;
        case BACKLOADING:
            //TraceTxt("Creating BACKLOADING page...");
            result = createBackLoadingPage(&params);
            break;
        case BACKINPUT:
            //TraceTxt("Creating BACKINPUT page...");
            result = createBackInputPage(&params);
            break;
        case BACKMENU:
            //TraceTxt("Creating BACKMENU page...");
            result = createBackMenuPage(&params);
            break;
        case BACKPROGRESS:
            //TraceTxt("Creating BACKPROGRESS page...");
            result = createBackProgressPage(&params);
            break;
        case BACKNFC:
            //TraceTxt("Creating BACKNFC page...");
            result = createBackNFCPage(&params);
            break;
        default:
            //TraceTxt("ERROR: Unknown page type: %d", type);
            tpClose();
            result = -1;
    }
    
    //TraceTxt("=== PAGE GENERIC COMPLETED - Type: %d, Result: %d ===", type, result);
    return result;
}
