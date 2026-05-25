/**
* @file  SdkPrint.h
* @brief Printer related control functions
* @author   zzx
* @date     2021-07-01
* @copyright Shenzhen Trendit Technology Co., LTD.
*/

#include "ddiglobal.h"

#ifndef _SDK_PRINT_H_
#define _SDK_PRINT_H_

#define SDK_PRINT_OK                      0                           ///<PRINT function returns success
#define SDK_PRINT_ERR_BASE                -900                        ///<The PRINT function returns a failed start error
#define SDK_PRINT_ERR_INPUT               (SDK_PRINT_ERR_BASE - 1)    ///<input parameter error
#define SDK_PRINT_ERR_TIMEOUT             (SDK_PRINT_ERR_BASE - 2)    ///<time out
#define SDK_PRINT_ERR_NO_PAPER            (SDK_PRINT_ERR_BASE - 3)    ///<out of paper
#define SDK_PRINT_ERR_OVER_HEAT           (SDK_PRINT_ERR_BASE - 4)    ///<printer over heat

#define PRINT_CANVAS_WIDTH 384
#define PRINT_CANVAS_HEIGHT 100

#define MAX_PRINT_LINE 50

/**
 * print position
 */
typedef enum
{
    PRINT_ALIGN_LEFT,           ///<Print on left
    PRINT_ALIGN_MIDDLE,         ///<Centered print
    PRINT_ALIGN_RIGHT,          ///<Print on right
} PRINT_ALIGN;

/**
 * Print Font Scaling
 */
typedef enum
{
    FONT_SCALE_NORMAL,              ///<No scaling
    FONT_SCALE_WIDTH_DOUBLE,        ///<Double the width
    FONT_SCALE_HEIGHT_DOUBLE,       ///<Double the height
    FONT_SCALE_WIDTH_HEIGHT_DOUBLE  ///<Double the height and width
} PRINT_FONT_SCALE;

/**
 * reverse mode
 */
typedef enum
{
    PRINT_REV_NONE,               ///<no reverse
    PRINT_REV_STR_FILL,           ///<reverse string , fill a rectangle
    PRINT_REV_LINE_FILL,          ///<reverse total line, fill a rectangle
    PRINT_REV_STR_RECT,           ///<reverse string, draw a rectangle
    PRINT_REV_LINE_RECT,          ///<reverse total line, draw a rectangle
} PRINT_REVERSE;

/**
 * Print text format
 */
typedef struct
{
    uint32_t mOffset;               ///<Print text offset (mAlign is offset from the left side of the screen when leaning left, offset from the right side of the screen when leaning right, and offset from the middle of the screen when centered)
    PRINT_ALIGN mAlign;             ///<Print text position
    uint32_t mFontHeight;           ///<Print font height
    uint32_t mFontWidth;            ///<Print font width
    PRINT_FONT_SCALE mFontScale;    ///<Text Scaling
    bool mBold;                  ///<Bold printing
    PRINT_REVERSE mReverse;               ///<Reverse Print
} PrintFormat;

/**
 * Printer Status
 */
typedef enum
{
    SDK_PRINT_FREE = 0,         ///<free
    SDK_PRINT_PRINTING,         ///<printing
    SDK_PRINT_NO_PAPER,         ///<out of paper
    SDK_PRINT_OVER_TEMP,        ///<Printer overheat
    SDK_PRINT_ERR               ///<Printer error
} PRINTER_TASK_STATUS;

enum
{
    DRAW_DATA_OK,
    DRAW_DATA_FULL,
    DRAW_DATA_ERROR,
};

enum
{
    TYPE_TEXT,
    TYPE_COMBIN_TEXT,
    TYPE_IMG,
    TYPE_IMG_FILE,
};

typedef struct
{
    uint8_t type;
    char *text1;
    char *text2;
    const uint8_t *img;
    uint32_t width;
    uint32_t height;
    PrintFormat *format;
} PRINT_NODE;

typedef struct
{
    PRINT_NODE *node;
    uint8_t *buf;
    uint32_t offset;
    bool renderFlag;
} PRINT_DATA;

/**
 * Print gray
 */
typedef enum
{
    SDK_PRINT_GRAY_L,
    SDK_PRINT_GRAY_M,
    SDK_PRINT_GRAY_H
} PRINTER_GRAY_LEVEL;

/**
 * Open the printer device
 * @return @ref SDK_PRINT_OK success
 * @attention This function must be called before calling other printer operation functions
 */
int32_t sdkPrintOpen(void);

/**
 * Shutting down printer devices
 * @return @ref SDK_PRINT_OK success
 * @attention This function needs to be called after each print and recall @ref sdkPrintOpen before the next print
 */
int32_t sdkPrintClose(void);

/**
 * Printer paper walk
 * @param[in] pixel Pixel points that require paper walking
 * @return @ref SDK_PRINT_OK success
 * @details After printing, an empty section of paper comes out, so that users can tear off the small ticket.
 */
int32_t sdkPrintFeed(uint32_t pixel);

/**
 * Set the printer to print in grayscale
 * @param[in] gray @ref PRINTER_GRAY_LEVEL
 * @return @ref SDK_PRINT_OK success
 * @attention The system will not save the settings and will have to be reset every time you turn on the system
 */
int32_t sdkPrintSetGray(PRINTER_GRAY_LEVEL gray);

/**
 * Get the current printer print grayscale
 * @return @ref PRINTER_GRAY_LEVEL Printer Grayscale
 */
PRINTER_GRAY_LEVEL sdkPrintGetGray(void);

/**
 * Setting the print row spacing
 * @param[in] lineGap Row spacing
 * @param[in] colGap column spacing, not supported now
 * @return @ref SDK_PRINT_OK success
 * @attention At present, you can only set the line spacing, the system will not save the setting, each time you turn on the computer to set again
 */
int32_t sdkPrintSetGap(uint32_t lineGap, uint32_t colGap);

/**
 * Print text
 * @param[in] format Format of printed text
 * @param[in] text Text content
 * @return @ref SDK_PRINT_OK success
 * @attention This function just writes the data to the print cache and calls @ref sdkPrintStart to start printing
 */
int32_t sdkPrintText(const PrintFormat *format, const char *text);

/**
 * Print combined text
 * @param[in] format Format of printed text
 * @param[in] text1 left-aligned text
 * @param[in] text2 right-aligned text
 * @return @ref SDK_PRINT_OK success
 * @attention This function just writes the data to the print cache and calls @ref sdkPrintStart to start printing
 */
int32_t sdkPrintCombinedText(const PrintFormat *format, const char *text1, const char *text2);

/**
 * Print images
 * @param[in] format Format of printed images
 * @param[in] imageBuf Image content (Monochrome, bmp format images are required)
 * @param[in] imageWidth Width of the image
 * @param[in] imageHeight Height of the image
 * @return @ref SDK_PRINT_OK success
 * @attention This function just writes the data to the print cache and calls @ref sdkPrintStart to start printing
 */
int32_t sdkPrintImage(const PrintFormat *format, const uint8_t *imageBuf, uint32_t imageWidth, uint32_t imageHeight);

/**
 * Print image files
 * @param[in] format Format of printed images
 * @param[in] fileName Image file name (Monochrome, bmp format images are required)
 * @param[in] imageWidth Width of the image
 * @param[in] imageHeight Height of the image
 * @return @ref SDK_PRINT_OK success
 * @attention This function just writes the data to the print cache and calls @ref sdkPrintStart to start printing
 */
int32_t sdkPrintImageFile(const PrintFormat *format, const char *fileName, uint32_t imageWidth, uint32_t imageHeight);

/**
 * Start printing
 * @return SDK_PRINT_OK success，others are corresponding error codes
 * @details print data in the cache
 */
int32_t sdkPrintStart(void);

/**
 * get printer status
 * @return @ref SDK_PRINT_FREE free
 * @return @ref SDK_PRINT_PRINTING printing
 * @return @ref SDK_PRINT_NO_PAPER Printer out of paper
 * @return @ref SDK_PRINT_OVER_TEMP Printer temperature is too high
 * @return @ref SDK_PRINT_ERR error
 */
PRINTER_TASK_STATUS sdkPrintGetStatus(void);

/**
 * Set the print font
 * @param[in] filepath ttf font file path
 * @return @ref SDK_PRINT_OK success
 * @attention The system will not save the settings and will have to be reset every time you turn on the system
 */
int32_t sdkPrintSetFont(const void *font);

void * sdkPrintGetFont(void);

int32_t sdkPrintSetDrawFunc(u32 (*callback)(void *arg));

void sdkPrintClear(void);

/**
 * Extended functions, refer to the corresponding cmd use
 * @param[in] cmd command
 * @param[in] paramIn Input parameter, can be passed into the structure pointer address
 * @param[out] paramOut Output parameters, which can be passed into the structure pointer address
 * @return SDK_PRINT_OK success，others are error codes
 * @attention Subsequent extensions, not yet used
 */
int32_t sdkPrintIoctl(uint8_t cmd, uintptr_t paramIn, uintptr_t paramOut);

#endif
