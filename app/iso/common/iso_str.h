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
/*                                                                            */
/* String manipulation module                                                 */
/*                                                                            */
/******************************************************************************/

#ifndef __INC_ISO_STR
#define __INC_ISO_STR

#include "iso_base.h"
#include "iso_err.h"
#include "iso_mem.h"
#include "ctype.h"
#include "../../posInterface.h"

/******************************************************************************/

extern ISO_CHAR kISO_STR_EmptyStr[1];

/******************************************************************************/
//
// MACROS
//

/* returns an empty string if the pointer is NULL */
#define ISO_STR_SafeStr(str)\
 ((str)==NULL?kISO_STR_EmptyStr:(str))

/* accepts a pointer to a numeric - outputs safe values (ie 0 if NULL) */
#define ISO_STR_SafeNum(a)\
 ((a)==NULL?0:*(a))

#define ISO_STR_StrChr	strchr

/* returns 1 if character is whitespace / 0 otherwise */
/* NB whitespace: 0x09-0x0D or 0x20 */
#define ISO_STR_IsWS(iCh)\
 ((((iCh) >= kISO_ASCII_HT)&&((iCh)<=kISO_ASCII_CR))||((iCh)==kISO_ASCII_SP) )

/******************************************************************************/

/* returns: static pointer to the request environment variable OR empty */
/*          string if not found / set                                   */
ISO_CHAR *ISO_STR_GetEnv ( const ISO_CHAR *iEnvStr );

/******************************************************************************/

/* returns: length of string */
int ISO_STR_StrLen ( const ISO_CHAR *iStr );

/* returns length of string excluding whitespace characters */
int ISO_STR_StrLenExWS ( const ISO_CHAR *iStr );

/******************************************************************************/

/* compares two strings                                     */
/* returns: -1 if str1<str2, 0 if str1=str2, 1 if str1>str2 */
int ISO_STR_StrCmp ( const ISO_CHAR *iStr1,
			        const ISO_CHAR *iStr2,
				    int            iIgnoreCase );

/* compares two string up to maximum length (iMaxChars)     */
/* returns: -1 if str1<str2, 0 if str1=str2, 1 if str1>str2 */
/* NB compares at most 'maxCompareChars'                    */
int ISO_STR_StrNCmp ( const ISO_CHAR *iStr1,
				     const ISO_CHAR *iStr2,
				     int            iIgnoreCase,
				     int            iMaxChars );

/******************************************************************************/

/* copies a string (iFromPtr) to another string (ioToPtr) up to a maximum */
/* length (iMaxChars)                                                     */
/* returns: n/a                                                           */
/* NB if 'ioToPtr' is NULL then empty string is copied                    */
void ISO_STR_StrCpy ( ISO_CHAR       *ioToPtr,
				     const ISO_CHAR *iFromPtr,
				     int            iMaxChars );

/* outputs an allocated copy of the string (caller must free) */
/* NB if 'iStr' is NULL then empty string is output           */
/* returns: error code                                        */
ISO_ERR ISO_STR_StrDup ( const ISO_CHAR  *iStr,
					   ISO_CHAR       **oStr );

/* as per 'ISO_STR_StrDup' but limited to 'iMaxChars' */
/* NB if 'iStr' is NULL then empty string is output  */
/* returns: error code                               */
ISO_ERR ISO_STR_StrNDup ( const ISO_CHAR  *iStr,
					    ISO_UINT32       iMaxChars,
						ISO_CHAR       **oStr );

/* concatenates the two specified strings and outputs an allocated string */
/* NB caller must free                                                    */
/* returns: error code                                                    */
ISO_ERR ISO_STR_StrCat ( const ISO_CHAR  *iStr1,
					   const ISO_CHAR  *iStr2,
					   ISO_CHAR       **oStr );

/******************************************************************************/

/* trims any occurances of the specified character from the left of the */
/* string and shifts the string to the left                             */
void ISO_STR_LTrim ( ISO_CHAR *ioStr,
				    ISO_CHAR  iTrimCh );

/* trims any occurances of the specified character from the right of the */
/* string                                                                */
void ISO_STR_RTrim ( ISO_CHAR *ioStr,
					ISO_CHAR  iTrimCh );

/* converts all lowercase characters to uppercase */
void ISO_STR_ToUpper ( ISO_CHAR *ioStr );

/* moves past whitespace characters                           */
/* returns: pointer to character following whitespace or NULL */
ISO_CHAR *ISO_STR_SkipWS ( const ISO_CHAR *iStr );

/******************************************************************************/

/* indicates if the specified string comprises only of digits */
/* NULL is treated as a non-numeric string                    */
/* returns: 1 if numeric / 0 otherwise                        */
int ISO_STR_IsNumeric ( const ISO_CHAR *iStr );

/* returns: 1 if string is valid / otherwise 0                     */
/* minLen: indicates minimum length of the string (-1 if no check) */
/* maxLen: indicates maximum length of the string (-1 if no check) */
/* validChars: string of valid characters (NULL if no check)       */
int ISO_STR_Validate ( const ISO_CHAR *iStr,
					  int            iMinLen,
				      int            iMaxLen,
					  const ISO_CHAR *iValidChars );

/* returns: 1 if the string (iStr) contains any of the characters in */
/*          'iContains', 0 otherwise                                 */
int ISO_STR_Contains ( const ISO_CHAR *iStr,
					  const ISO_CHAR *iContains );

/******************************************************************************/

/* encapsulates the input string (iStr) using the encapsulation character  */
/* (iEncapChar) - outputting an allocated string (oStr) - caller must free */
/* returns: error code                                                     */
ISO_ERR ISO_STR_EncapsulateStr ( const ISO_CHAR  *iStr,
							   ISO_CHAR         iEncapChar,
							   ISO_CHAR       **oStr );

/* gets the (escaped) content of an encapsulated string                  */
/* outputs: oDataStr - content of encapsulated string (caller MUST free) */
/*          oNextPtr - pointer to next character OR 'iStr' if error      */
/* returns: error code                                                   */
ISO_ERR ISO_STR_GetEncapsulatedStr ( const ISO_CHAR  *iStr,
								   ISO_CHAR         iEncapChar,
								   ISO_CHAR       **oDataStr,
								   ISO_CHAR       **oNextPtr );

/******************************************************************************/

/* reads characters (from 'iStr') into the specified buffer (oBuffer) until   */
/* an invalid character is encountered (based on 'iValidChars') or the buffer */
/* if full (i.e. contains 'iBufferSize'-1 characters)                         */
/* returns: pointer to next character in 'iStr'                               */
ISO_CHAR *ISO_STR_ReadToBuffer ( const ISO_CHAR *iStr,
						       const ISO_CHAR *iValidChars,
						       int            iBufferSize,
						       ISO_CHAR       *oBuffer );

/******************************************************************************/

#endif /* __INC_ISO_STR */
