/******************************************************************************/
/*                                                                            */
/* Copyright (C) 2001-2007 Oscar Sanderson                                    */
/*                                                                            */
/* This software is provided 'as-is', without any express or implied          */
/* warranty.  In no event will the author(s) be held liable for any damages   */
/* arising from the use of this software.                                     */
/*                                                                            */
/* Permission is granted to anyone to use this software for any purpose,      */
/* including commercial applications, and to alter it and redistribute it     */
/* freely, subject to the following restrictions:                             */
/*                                                                            */
/* 1. The origin of this software must not be misrepresented; you must not    */
/*    claim that you wrote the original software. If you use this software    */
/*    in a product, an acknowledgment in the product documentation would be   */
/*    appreciated but is not required.                                        */
/*                                                                            */
/* 2. Altered source versions must be plainly marked as such, and must not be */
/*    misrepresented as being the original software.                          */
/*                                                                            */
/* 3. This notice may not be removed or altered from any source distribution. */
/*                                                                            */
/******************************************************************************/
/*                                                                            */
/* Base Types / Constants                                                     */
/*                                                                            */
/******************************************************************************/

#ifndef __INC_ISO_BASE
#define __INC_ISO_BASE

#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <assert.h>

/******************************************************************************/
//
// OPERATING SYSTEM / ENVIRONMENT SETTINGS
//

// ISO_WIN32	(Target = Windows 32)
// ISO_UNIX	(Target = UNIX)

#ifdef WIN32
/* Win32 */
#define ISO_WIN32
#else
/* Unix (assumed) */
#define ISO_UNIX
#endif

#if 0
#ifdef ISO_WIN32
/* Include Windows header file */
#include <windows.h>
#endif /* ISO_WIN32 */
#endif

// Debug
#ifdef DEBUG
#define ISO_DEBUG
#endif

/******************************************************************************/
//
// TYPES
//

#ifdef ISO_WIN32
typedef unsigned char   ISO_UINT8;
typedef char            ISO_SINT8;
typedef unsigned short	ISO_UINT16;
typedef short           ISO_SINT16;
typedef unsigned int	ISO_UINT32;
typedef int				ISO_SINT32;
#elif defined ISO_UNIX
typedef unsigned char   ISO_UINT8;
typedef char            ISO_SINT8;
typedef unsigned int	ISO_UINT16;
typedef int 		ISO_SINT16;
typedef unsigned long	ISO_UINT32;
typedef long	        ISO_SINT32;
#else
// Unsupported platform
#error Platform Not Supported
#endif

// NB not used by all library code!
typedef ISO_UINT8 ISO_CHAR;
typedef ISO_UINT32 ISO_UCHAR; // unicode character

/******************************************************************************/
//
// CONSTANTS (INTEGER TYPES)
//

#define ISO_SIZE_OF_UINT8	3	/* 0..255    */
#define ISO_SIZE_OF_SINT8	4	/* -127..128 */
#define ISO_SIZE_OF_UINT16	5	/* 0-65535   */
#define ISO_SIZE_OF_SINT16	6

#define ISO_SIZE_OF_UINT24	8

#define ISO_SIZE_OF_UINT32	10
#define ISO_SIZE_OF_SINT32	11

#define ISO_MAX_UINT8		0xff
#define ISO_MAX_UINT16		0xffff
#define ISO_MAX_UINT24		0xffffffL
#define ISO_MAX_UINT32		0xffffffffL

/******************************************************************************/
//
// CONSTANTS (ASCII CHARACTERS)
//

#define kISO_ASCII_NULL			0x00
#define kISO_ASCII_HT			0x09
#define kISO_ASCII_LF			0x0A
#define kISO_ASCII_CR			0x0D
#define kISO_ASCII_SP			0x20

#define kISO_ASCII_QUOTE			0x22
#define kISO_ASCII_APOSTROPHE	0x27
#define kISO_ASCII_FORWARDSLASH	0x2F
#define kISO_ASCII_BACKSLASH		0x5C

/******************************************************************************/
//
// MACROS (BIT MANIPULATION)
//

#define isoMIN(x,y) ((x)<(y)?(x):(y))

#define isoMAX(x,y) ((x)>(y)?(x):(y))


#define ISO_BIT_TEST(value,bit)\
 ((((ISO_UINT32)(value)) & ((ISO_UINT32)1 << (bit))) ? 1 : 0)

#define ISO_BIT_SET(value,bit)\
 (((ISO_UINT32)(value)) |= ((ISO_UINT32)1 << (bit)))

#define ISO_BIT_CLEAR(value,bit)\
 (((ISO_UINT32)(value)) &= ~((ISO_UINT32)1 << (bit)))

/******************************************************************************/
//
// MACROS (BYTE-ARR -> INTEGER)
//

// converts 2 bytes to UINT16 - assumes logical ordering of the integer
#define ISO_BYTES_TO_UINT16(byteArr)\
 ((((ISO_UINT16)((byteArr)[0]) & ISO_MAX_UINT8) << 8) +\
   ((ISO_UINT16)((byteArr)[1]) & ISO_MAX_UINT8))

// converts 3 bytes to UINT24 (ie 32) - assumes logical ordering of the integer
#define ISO_BYTES_TO_UINT24(byteArr)\
 ((((ISO_UINT32)((byteArr)[0]) & ISO_MAX_UINT8) << 16) +\
  (((ISO_UINT32)((byteArr)[1]) & ISO_MAX_UINT8) <<  8) +\
   ((ISO_UINT32)((byteArr)[2]) & ISO_MAX_UINT8))

// converts 4 bytes to UINT32 - assumes logical ordering of the integer
#define ISO_BYTES_TO_UINT32(byteArr)\
 ((((ISO_UINT32)((byteArr)[0]) & ISO_MAX_UINT8) << 24) +\
  (((ISO_UINT32)((byteArr)[1]) & ISO_MAX_UINT8) << 16) +\
  (((ISO_UINT32)((byteArr)[2]) & ISO_MAX_UINT8) <<  8) +\
   ((ISO_UINT32)((byteArr)[3]) & ISO_MAX_UINT8))

/******************************************************************************/
//
// MACROS (INTEGER -> BYTE-ARR)
//

// writes the UINT16 to the specified memory address (logical ordering)
// NB this macro DOES NOT advance the pointer
#define ISO_UINT16_TO_BYTES(iVal,oArr)\
{ (oArr)[0]=((iVal) >> 8) & ISO_MAX_UINT8;\
  (oArr)[1]= (iVal)       & ISO_MAX_UINT8; }

// writes the UINT24 to the specified memory address (logical ordering)
// NB this macro DOES NOT advance the pointer
#define ISO_UINT24_TO_BYTES(iVal,oArr)\
 {(oArr)[0]=((iVal) >> 16) & ISO_MAX_UINT8;\
  (oArr)[1]=((iVal) >>  8) & ISO_MAX_UINT8;\
  (oArr)[2]= (iVal)        & ISO_MAX_UINT8;};

// writes the UINT32 to the specified memory address (logical ordering)
// NB this macro DOES NOT advance the pointer
#define ISO_UINT32_TO_BYTES(iVal,oArr)\
 {(oArr)[0]=((iVal) >> 24) & ISO_MAX_UINT8;\
  (oArr)[1]=((iVal) >> 16) & ISO_MAX_UINT8;\
  (oArr)[2]=((iVal) >>  8) & ISO_MAX_UINT8;\
  (oArr)[3]= (iVal)        & ISO_MAX_UINT8;};

/******************************************************************************/
//
// MACROS (ASCII-HEX <--> NIBBLE)
//

#define ISO_ASCHEX_2_NIBBLE(aschex)\
 ( ((aschex) >= 'a') ? (((aschex)-'a')%6)+10 : (((aschex) >= 'A') ? (((aschex)-'A')%6)+10 : ((aschex)-'0')%10) )

#define ISO_NIBBLE_2_ASCHEX(nibble)\
 ( ((nibble)>9) ? (((nibble)-10)%6)+'A' : ((nibble)+'0') )

/******************************************************************************/
//
// MACROS (INTEGER COMPARISON)
//

#define ISO_MIN(x,y) ((x)<(y)?(x):(y))

#define ISO_MAX(x,y) ((x)>(y)?(x):(y))

/******************************************************************************/
//
// MACROS (INTEGER ADDITION)
//

// adds the amount indicated by 'addition' to 'initial' unless it would exceed
// the value indicated by 'limit', in which case the returned amount is limited
#define ISO_UINT32_AddWithLimit(initial,addition,limit)\
 ((((ISO_UINT32)(initial) => (ISO_UINT32)(limit))||\
   ((ISO_UINT32)(addition) => (ISO_UINT32)(limit))||\
   (((ISO_UINT32)(limit)-(ISO_UINT32)(initial))<(ISO_UINT32)(addition)))\
   ? (ISO_UINT32)limit : (ISO_UINT32)(initial)+(ISO_UINT32)(addition))

/******************************************************************************/

#endif /* __INC_ISO_BASE *//******************************************************************************/
/*                                                                            */
/* Copyright (C) 2001-2007 Oscar Sanderson                                    */
/*                                                                            */
/* This software is provided 'as-is', without any express or implied          */
/* warranty.  In no event will the author(s) be held liable for any damages   */
/* arising from the use of this software.                                     */
/*                                                                            */
/* Permission is granted to anyone to use this software for any purpose,      */
/* including commercial applications, and to alter it and redistribute it     */
/* freely, subject to the following restrictions:                             */
/*                                                                            */
/* 1. The origin of this software must not be misrepresented; you must not    */
/*    claim that you wrote the original software. If you use this software    */
/*    in a product, an acknowledgment in the product documentation would be   */
/*    appreciated but is not required.                                        */
/*                                                                            */
/* 2. Altered source versions must be plainly marked as such, and must not be */
/*    misrepresented as being the original software.                          */
/*                                                                            */
/* 3. This notice may not be removed or altered from any source distribution. */
/*                                                                            */
/******************************************************************************/
/*                                                                            */
/* Base Types / Constants                                                     */
/*                                                                            */
/******************************************************************************/

#ifndef __INC_ISO_BASE
#define __INC_ISO_BASE

#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <assert.h>

/******************************************************************************/
//
// OPERATING SYSTEM / ENVIRONMENT SETTINGS
//

// ISO_WIN32	(Target = Windows 32)
// ISO_UNIX	(Target = UNIX)

#ifdef WIN32
/* Win32 */
#define ISO_WIN32
#else
/* Unix (assumed) */
#define ISO_UNIX
#endif

#if 0
#ifdef ISO_WIN32
/* Include Windows header file */
#include <windows.h>
#endif /* ISO_WIN32 */
#endif

// Debug
#ifdef DEBUG
#define ISO_DEBUG
#endif

/******************************************************************************/
//
// TYPES
//

#ifdef ISO_WIN32
typedef unsigned char   ISO_UINT8;
typedef char            ISO_SINT8;
typedef unsigned short	ISO_UINT16;
typedef short			ISO_SINT16;
typedef unsigned int	ISO_UINT32;
typedef int				ISO_SINT32;
#elif defined ISO_UNIX
typedef unsigned char   ISO_UINT8;
typedef char            ISO_SINT8;
typedef unsigned int	ISO_UINT16;
typedef int 			ISO_SINT16;
typedef unsigned long	ISO_UINT32;
typedef long			ISO_SINT32;
#else
// Unsupported platform
#error Platform Not Supported
#endif

// NB not used by all library code!
typedef ISO_UINT8 ISO_CHAR;
typedef ISO_UINT32 ISO_UCHAR; // unicode character

/******************************************************************************/
//
// CONSTANTS (INTEGER TYPES)
//

#define ISO_SIZE_OF_UINT8	3	/* 0..255    */
#define ISO_SIZE_OF_SINT8	4	/* -127..128 */
#define ISO_SIZE_OF_UINT16	5	/* 0-65535   */
#define ISO_SIZE_OF_SINT16	6

#define ISO_SIZE_OF_UINT24	8

#define ISO_SIZE_OF_UINT32	10
#define ISO_SIZE_OF_SINT32	11

#define ISO_MAX_UINT8		0xff
#define ISO_MAX_UINT16		0xffff
#define ISO_MAX_UINT24		0xffffffL
#define ISO_MAX_UINT32		0xffffffffL

/******************************************************************************/
//
// CONSTANTS (ASCII CHARACTERS)
//

#define kISO_ASCII_NULL			0x00
#define kISO_ASCII_HT			0x09
#define kISO_ASCII_LF			0x0A
#define kISO_ASCII_CR			0x0D
#define kISO_ASCII_SP			0x20

#define kISO_ASCII_QUOTE			0x22
#define kISO_ASCII_APOSTROPHE	0x27
#define kISO_ASCII_FORWARDSLASH	0x2F
#define kISO_ASCII_BACKSLASH		0x5C

/******************************************************************************/
//
// MACROS (BIT MANIPULATION)
//

#define ISO_BIT_TEST(value,bit)\
 ((((ISO_UINT32)(value)) & ((ISO_UINT32)1 << (bit))) ? 1 : 0)

#define ISO_BIT_SET(value,bit)\
 (((ISO_UINT32)(value)) |= ((ISO_UINT32)1 << (bit)))

#define ISO_BIT_CLEAR(value,bit)\
 (((ISO_UINT32)(value)) &= ~((ISO_UINT32)1 << (bit)))

/******************************************************************************/
//
// MACROS (BYTE-ARR -> INTEGER)
//

// converts 2 bytes to UINT16 - assumes logical ordering of the integer
#define ISO_BYTES_TO_UINT16(byteArr)\
 ((((ISO_UINT16)((byteArr)[0]) & ISO_MAX_UINT8) << 8) +\
   ((ISO_UINT16)((byteArr)[1]) & ISO_MAX_UINT8))

// converts 3 bytes to UINT24 (ie 32) - assumes logical ordering of the integer
#define ISO_BYTES_TO_UINT24(byteArr)\
 ((((ISO_UINT32)((byteArr)[0]) & ISO_MAX_UINT8) << 16) +\
  (((ISO_UINT32)((byteArr)[1]) & ISO_MAX_UINT8) <<  8) +\
   ((ISO_UINT32)((byteArr)[2]) & ISO_MAX_UINT8))

// converts 4 bytes to UINT32 - assumes logical ordering of the integer
#define ISO_BYTES_TO_UINT32(byteArr)\
 ((((ISO_UINT32)((byteArr)[0]) & ISO_MAX_UINT8) << 24) +\
  (((ISO_UINT32)((byteArr)[1]) & ISO_MAX_UINT8) << 16) +\
  (((ISO_UINT32)((byteArr)[2]) & ISO_MAX_UINT8) <<  8) +\
   ((ISO_UINT32)((byteArr)[3]) & ISO_MAX_UINT8))

/******************************************************************************/
//
// MACROS (INTEGER -> BYTE-ARR)
//

// writes the UINT16 to the specified memory address (logical ordering)
// NB this macro DOES NOT advance the pointer
#define ISO_UINT16_TO_BYTES(iVal,oArr)\
{ (oArr)[0]=((iVal) >> 8) & ISO_MAX_UINT8;\
  (oArr)[1]= (iVal)       & ISO_MAX_UINT8; }

// writes the UINT24 to the specified memory address (logical ordering)
// NB this macro DOES NOT advance the pointer
#define ISO_UINT24_TO_BYTES(iVal,oArr)\
 {(oArr)[0]=((iVal) >> 16) & ISO_MAX_UINT8;\
  (oArr)[1]=((iVal) >>  8) & ISO_MAX_UINT8;\
  (oArr)[2]= (iVal)        & ISO_MAX_UINT8;};

// writes the UINT32 to the specified memory address (logical ordering)
// NB this macro DOES NOT advance the pointer
#define ISO_UINT32_TO_BYTES(iVal,oArr)\
 {(oArr)[0]=((iVal) >> 24) & ISO_MAX_UINT8;\
  (oArr)[1]=((iVal) >> 16) & ISO_MAX_UINT8;\
  (oArr)[2]=((iVal) >>  8) & ISO_MAX_UINT8;\
  (oArr)[3]= (iVal)        & ISO_MAX_UINT8;};

/******************************************************************************/
//
// MACROS (ASCII-HEX <--> NIBBLE)
//

#define ISO_ASCHEX_2_NIBBLE(aschex)\
 ( ((aschex) => 'a') ? (((aschex)-'a')%6)+10 : (((aschex) => 'A') ? (((aschex)-'A')%6)+10 : ((aschex)-'0')%10) )

#define ISO_NIBBLE_2_ASCHEX(nibble)\
 ( ((nibble)>9) ? (((nibble)-10)%6)+'A' : ((nibble)+'0') )

/******************************************************************************/
//
// MACROS (INTEGER COMPARISON)
//

#define isoMIN(x,y) ((x)<(y)?(x):(y))

#define isoMAX(x,y) ((x)>(y)?(x):(y))

/******************************************************************************/
//
// MACROS (INTEGER ADDITION)
//

// adds the amount indicated by 'addition' to 'initial' unless it would exceed
// the value indicated by 'limit', in which case the returned amount is limited
#define ISO_UINT32_AddWithLimit(initial,addition,limit)\
 ((((ISO_UINT32)(initial) => (ISO_UINT32)(limit))||\
   ((ISO_UINT32)(addition) => (ISO_UINT32)(limit))||\
   (((ISO_UINT32)(limit)-(ISO_UINT32)(initial))<(ISO_UINT32)(addition)))\
   ? (ISO_UINT32)limit : (ISO_UINT32)(initial)+(ISO_UINT32)(addition))

/******************************************************************************/

#endif /* __INC_ISO_BASE */
