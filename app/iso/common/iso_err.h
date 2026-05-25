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
/* Error code definitions                                                     */
/*                                                                            */
/******************************************************************************/

#ifndef __INC_ISO_ERR
#define __INC_ISO_ERR

#include "iso_base.h"

/******************************************************************************/
//
// TYPES
//

typedef ISO_UINT32	ISO_ERR;

/******************************************************************************/
//
// GENERIC ERROR CODES
//

#define kISO_ERR_NONE					(ISO_ERR)0

#define kISO_ERR_OTHER					(ISO_ERR)1
#define kISO_ERR_NOT_IMPLEMENTED			(ISO_ERR)2

/******************************************************************************/
//
// ALLOCATED ERROR CODES
//

// 0000-0019	<RESERVED>
// 0020-0999
// 1000-1019	ISO_mem
// 1020-1039	ISO_cgi
// 1040-1059	ISO_hash
// 1060-1079	ISO_sess
// 1080-1099	<RFU>
// 1100-1119	ISO_file
// 1120-1139	ISO_dblib
// 1140-1159	ISO_socket
// 1160-1179	ISO_smtp
// 1180-2499	<RFU>
// 2500-2519	ISO_avl
// 2520-2999	<RFU>
// 3000-3019	ISO_threadpool
// 3020-3999	<RFU>
// 4000-4019	ISO_staticQ

/******************************************************************************/

#endif /* __INC_ISO_ERR */
