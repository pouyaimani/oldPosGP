/******************************************************************************/
/*                                                                            */
/* Copyright (C) 2005-2007 Oscar Sanderson                                    */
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

#ifndef __INC_SIPA_ISO8583_COMMON
#define __INC_SIPA_ISO8583_COMMON

#include "../common/iso_base.h"
#include "../common/iso_err.h"
#include "../common/iso_mem.h"

/******************************************************************************/
//
// CONSTANTS
//

#define kSIPA_ISO8583_MAX_FIELD_IDX		128

/******************************************************************************/
//
// CONSTANTS (Fixed/Variable size indicators)
//
// ** DO NOT MODIFY - used by 'SIPA_iso8583_field.c' **
//

#define kSIPA_ISO8583_FIXED		0	/* Fixed              */
#define kSIPA_ISO8583_LLVAR		2	/* Variable - 0..99   */
#define kSIPA_ISO8583_LLLVAR		3	/* Variable - 0..999  */
#define kSIPA_ISO8583_LLLLVAR		4	/* Variable - 0..9999 */

// NB special type for bitmap continuation bit
#define kSIPA_ISO8583_CONTVAR		0

/******************************************************************************/
//
// CONSTANTS (Field Types)
//
// ** DO NOT MODIFY - used by 'SIPA_iso8583_field.c' **
//

#define kSIPA_ISO8583_N			0
#define kSIPA_ISO8583_NS			1
#define kSIPA_ISO8583_XN			2
#define kSIPA_ISO8583_A			3
#define kSIPA_ISO8583_AN			4
#define kSIPA_ISO8583_ANS			5
#define kSIPA_ISO8583_ANSB		6
#define kSIPA_ISO8583_ANP			7
#define kSIPA_ISO8583_B			8
#define kSIPA_ISO8583_Z			9
#define kSIPA_ISO8583_BMP			10

/******************************************************************************/
//
// MACROS
//

// Indicates whether the field type is BITMAP
#define SIPA_ISO8583_IS_BITMAP(fieldType)\
 (kSIPA_ISO8583_BMP==(fieldType))

// Gets the field definition for the specified handler
#define SIPA_ISO8583_GetFieldDef(fieldIdx,handler)\
 ((SIPA_ISO8583_FIELD_DEF*)(((handler)->fieldArr) + (fieldIdx)))

/******************************************************************************/
//
// TYPES
//

struct SIPA_ISO8583_FIELD_DEF_S
{
	ISO_UINT8   fieldType;
	ISO_UINT16  len;        /* length for fixed size / max-len for variables */
	ISO_UINT8   varLen;     /* number of variable length digits - e.g. 0-4   */
};
typedef struct SIPA_ISO8583_FIELD_DEF_S SIPA_ISO8583_FIELD_DEF;

struct SIPA_ISO8583_HANDLER_S
{
	SIPA_ISO8583_FIELD_DEF *fieldArr;
	ISO_UINT8              fieldItems;
};
typedef struct SIPA_ISO8583_HANDLER_S SIPA_ISO8583_HANDLER;

struct SIPA_ISO8583_MSG_FIELD_S
{
	ISO_UINT16  len; /* used mainly for binary fields               */
	ISO_UINT8  *ptr; /* null terminated data bytes (even if binary) */
};
typedef struct SIPA_ISO8583_MSG_FIELD_S SIPA_ISO8583_MSG_FIELD;

struct SIPA_ISO8583_MSG_S
{
	/* static memory details */
	ISO_UINT8 *sPtrNext; /* next static point - NULL if dynamic mode  */
	ISO_UINT8 *sPtrEnd;  /* end of the static buffer (if static mode) */

	/* NB bitmap is not stored, it is implied if the field is set */

	/* fields */
	SIPA_ISO8583_MSG_FIELD field[1+kSIPA_ISO8583_MAX_FIELD_IDX];
};
typedef struct SIPA_ISO8583_MSG_S SIPA_ISO8583_MSG;

/******************************************************************************/

// attempts to allocate memory for a field within the ISO8583 message
// NB used internally - not for client usage
// returns: error code
ISO_ERR _SIPA_ISO8583_MSG_AllocField ( ISO_UINT16        iField,
					                ISO_UINT16        iSize,
						            SIPA_ISO8583_MSG  *ioMsg,
								    ISO_UINT8       **oPtr );

/******************************************************************************/

// sets the handler details in 'oData'
// returns: none
void SIPA_ISO8583_COMMON_SetHandler ( SIPA_ISO8583_FIELD_DEF *iFieldDefArr,
								    ISO_UINT8              iFieldDefItems,
								    SIPA_ISO8583_HANDLER   *oData );

/******************************************************************************/

#endif /* __INC_SIPA_ISO8583_COMMON */
