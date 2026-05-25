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
/* SIPA_iso8583_defs_1987.c - ISO8583 1987 Definitions                          */
/*                                                                            */
/******************************************************************************/

#include "pna_iso8583_defs.h"

/******************************************************************************/

static SIPA_ISO8583_FIELD_DEF _iso8583_sipa_fields[] = {
/*   0 */ {kSIPA_ISO8583_N  ,  4,kSIPA_ISO8583_FIXED  }, // Message Type Indicator
/*   1 */ {kSIPA_ISO8583_BMP, 16,kSIPA_ISO8583_CONTVAR}, // Bitmap
/*   2 */ {kSIPA_ISO8583_N  , 19,kSIPA_ISO8583_LLVAR  }, // Primary Account Number
/*   3 */ {kSIPA_ISO8583_N  ,  6,kSIPA_ISO8583_FIXED  }, // Processing Code
/*   4 */ {kSIPA_ISO8583_N  , 12,kSIPA_ISO8583_FIXED  }, // Amount, Txn
/*   5 */ {kSIPA_ISO8583_N  , 12,kSIPA_ISO8583_FIXED  }, // Amount, Settlement
/*   6 */ {kSIPA_ISO8583_N  , 12,kSIPA_ISO8583_FIXED  }, // Amount, Cardholder Billing
/*   7 */ {kSIPA_ISO8583_N  , 10,kSIPA_ISO8583_FIXED  }, // Date and Time, Transmission
/*   8 */ {kSIPA_ISO8583_N  ,  8,kSIPA_ISO8583_FIXED  }, // Amount, Cardholder Billing Fee
/*   9 */ {kSIPA_ISO8583_N  ,  8,kSIPA_ISO8583_FIXED  }, // Conversion Rate, Settlement
/*  10 */ {kSIPA_ISO8583_N  ,  8,kSIPA_ISO8583_FIXED  }, // Conversion Rate, Cardholder Billing
/*  11 */ {kSIPA_ISO8583_N  ,  6,kSIPA_ISO8583_FIXED  }, // Systems TraceTxt Audit Number
/*  12 */ {kSIPA_ISO8583_N  ,  6,kSIPA_ISO8583_FIXED  }, // Time, Local Txn
/*  13 */ {kSIPA_ISO8583_N  ,  4,kSIPA_ISO8583_FIXED  }, // Date, Local Txn
/*  14 */ {kSIPA_ISO8583_N  ,  4,kSIPA_ISO8583_FIXED  }, // Date, Expiration
/*  15 */ {kSIPA_ISO8583_N  ,  6,kSIPA_ISO8583_FIXED  }, // Date, Settlement
/*  16 */ {kSIPA_ISO8583_N  ,  4,kSIPA_ISO8583_FIXED  }, // Date, Conversion
/*  17 */ {kSIPA_ISO8583_N  ,  4,kSIPA_ISO8583_FIXED  }, // Date, Capture
/*  18 */ {kSIPA_ISO8583_N  ,  4,kSIPA_ISO8583_FIXED  }, // Merchant Type
/*  19 */ {kSIPA_ISO8583_N  ,  3,kSIPA_ISO8583_FIXED  }, // Country Code, Acquiring Inst
/*  20 */ {kSIPA_ISO8583_N  ,  3,kSIPA_ISO8583_FIXED  }, // Country Code, Primary Account Number
/*  21 */ {kSIPA_ISO8583_N  ,  3,kSIPA_ISO8583_FIXED  }, // Country Code, Forwarding Inst
/*  22 */ {kSIPA_ISO8583_N  ,  3,kSIPA_ISO8583_FIXED  }, // Point of Service Entry Mode
/*  23 */ {kSIPA_ISO8583_N  ,  3,kSIPA_ISO8583_FIXED  }, // Application PAN number
/*  24 */ {kSIPA_ISO8583_N  ,  4,kSIPA_ISO8583_FIXED  }, // Network International Identifier
/*  25 */ {kSIPA_ISO8583_N  ,  2,kSIPA_ISO8583_FIXED  }, // Point of Service Condition Code
/*  26 */ {kSIPA_ISO8583_N  ,  2,kSIPA_ISO8583_FIXED  }, // Point of Service PIN Capture Code
/*  27 */ {kSIPA_ISO8583_N  ,  1,kSIPA_ISO8583_FIXED  }, // Authorization Identification Response Length
/*  28 */ {kSIPA_ISO8583_XN ,  9,kSIPA_ISO8583_FIXED  }, // Amount, Txn Fee
/*  29 */ {kSIPA_ISO8583_XN ,  9,kSIPA_ISO8583_FIXED  }, // Amount, Settlement Fee
/*  30 */ {kSIPA_ISO8583_XN ,  9,kSIPA_ISO8583_FIXED  }, // Amount, Txn Processing Fee
/*  31 */ {kSIPA_ISO8583_XN ,  9,kSIPA_ISO8583_FIXED  }, // Amount, Settlement Processing Fee
/*  32 */ {kSIPA_ISO8583_N  , 11,kSIPA_ISO8583_LLVAR  }, // Acquirer Inst Id Code
/*  33 */ {kSIPA_ISO8583_N  , 11,kSIPA_ISO8583_LLVAR  }, // Forwarding Inst Id Code
/*  34 */ {kSIPA_ISO8583_NS , 28,kSIPA_ISO8583_LLVAR  }, // Primary Account Number, Extended
/*  35 */ {kSIPA_ISO8583_N  , 37,kSIPA_ISO8583_LLVAR  }, // Track 2 Data
/*  36 */ {kSIPA_ISO8583_AN ,104,kSIPA_ISO8583_LLLVAR }, // Track 3 Data
/*  37 */ {kSIPA_ISO8583_AN , 12,kSIPA_ISO8583_FIXED  }, // Retrieval Reference Number
/*  38 */ {kSIPA_ISO8583_AN ,  6,kSIPA_ISO8583_FIXED  }, // Approval Code
/*  39 */ {kSIPA_ISO8583_AN ,  2,kSIPA_ISO8583_FIXED  }, // Response Code
/*  40 */ {kSIPA_ISO8583_ANS,  3,kSIPA_ISO8583_FIXED  }, // Service Restriction Code
/*  41 */ {kSIPA_ISO8583_ANS,  8,kSIPA_ISO8583_FIXED  }, // Card Acceptor Terminal Id
/*  42 */ {kSIPA_ISO8583_ANS, 15,kSIPA_ISO8583_FIXED  }, // Card Acceptor Id Code
/*  43 */ {kSIPA_ISO8583_ANS, 40,kSIPA_ISO8583_FIXED  }, // Card Acceptor Name/Location
/*  44 */ {kSIPA_ISO8583_ANS,999,kSIPA_ISO8583_LLLVAR }, // Additional Response Data
/*  45 */ {kSIPA_ISO8583_ANS, 76,kSIPA_ISO8583_LLVAR  }, // Track 1 Data
/*  46 */ {kSIPA_ISO8583_ANS,999,kSIPA_ISO8583_LLLVAR }, // Additional Data - ISO
/*  47 */ {kSIPA_ISO8583_ANS,999,kSIPA_ISO8583_LLLVAR }, // Additional Data - National
/*  48 */ {kSIPA_ISO8583_N,  999,kSIPA_ISO8583_LLLVAR }, // Additional Data - Private
/*  49 */ {kSIPA_ISO8583_ANS,  3,kSIPA_ISO8583_FIXED  }, // Currency Code, Txn
/*  50 */ {kSIPA_ISO8583_AN ,  3,kSIPA_ISO8583_FIXED  }, // Currency Code, Settlement
/*  51 */ {kSIPA_ISO8583_AN ,  3,kSIPA_ISO8583_FIXED  }, // Currency Code, Cardholder Billing
/*  52 */ {kSIPA_ISO8583_B  ,  8,kSIPA_ISO8583_FIXED  }, // Personal Id Number (PIN) Data
/*  53 */ {kSIPA_ISO8583_N  , 16,kSIPA_ISO8583_FIXED  }, // Security Related Control Information
/*  54 */ {kSIPA_ISO8583_ANS,120,kSIPA_ISO8583_LLLVAR }, // Amounts, Additional
/*  55 */ {kSIPA_ISO8583_B ,999,kSIPA_ISO8583_LLLVAR }, // Reserved for ISO use
/*  56 */ {kSIPA_ISO8583_ANS,999,kSIPA_ISO8583_LLLVAR }, // Reserved for ISO use
/*  57 */ {kSIPA_ISO8583_ANS,999,kSIPA_ISO8583_LLLVAR }, // Reserved for National use
/*  58 */ {kSIPA_ISO8583_ANS,999,kSIPA_ISO8583_LLLVAR }, // Reserved for National use
/*  59 */ {kSIPA_ISO8583_N  ,999,kSIPA_ISO8583_LLLVAR }, // Reserved for National use
/*  60 */ {kSIPA_ISO8583_ANS,999,kSIPA_ISO8583_LLLVAR }, // Reserved for Private use
/*  61 */ {kSIPA_ISO8583_ANS,999,kSIPA_ISO8583_LLLVAR }, // Reserved for Private use
/*  62 */ {kSIPA_ISO8583_ANS,999,kSIPA_ISO8583_LLLVAR }, // Reserved for Private use
/*  63 */ {kSIPA_ISO8583_N  ,999,kSIPA_ISO8583_LLLVAR }, // Reserved for Private use
/*  64 */ {kSIPA_ISO8583_ANS,  8,kSIPA_ISO8583_FIXED  }, // Message Authentication Code Field
/*  65 */ {kSIPA_ISO8583_B  ,  8,kSIPA_ISO8583_FIXED  }, // Reserved for ISO use
/*  66 */ {kSIPA_ISO8583_N  ,  1,kSIPA_ISO8583_FIXED  }, // Code, Settlement
/*  67 */ {kSIPA_ISO8583_N  ,  2,kSIPA_ISO8583_FIXED  }, // Extended Payment Code
/*  68 */ {kSIPA_ISO8583_N  ,  3,kSIPA_ISO8583_FIXED  }, // Country Code, Receiving Inst
/*  69 */ {kSIPA_ISO8583_N  ,  3,kSIPA_ISO8583_FIXED  }, // Country Code, Settlement Inst
/*  70 */ {kSIPA_ISO8583_N  ,  3,kSIPA_ISO8583_FIXED  }, // Network Management Information Code
/*  71 */ {kSIPA_ISO8583_N  ,  4,kSIPA_ISO8583_FIXED  }, // Message Number
/*  72 */ {kSIPA_ISO8583_N  ,  4,kSIPA_ISO8583_FIXED  }, // Message Number Last
/*  73 */ {kSIPA_ISO8583_N  ,  6,kSIPA_ISO8583_FIXED  }, // Date, Action
/*  74 */ {kSIPA_ISO8583_N  , 10,kSIPA_ISO8583_FIXED  }, // Credits, Number
/*  75 */ {kSIPA_ISO8583_N  , 10,kSIPA_ISO8583_FIXED  }, // Credits, Reversal Number
/*  76 */ {kSIPA_ISO8583_N  , 10,kSIPA_ISO8583_FIXED  }, // Debits, Number
/*  77 */ {kSIPA_ISO8583_N  , 10,kSIPA_ISO8583_FIXED  }, // Debits, Reversal Number
/*  78 */ {kSIPA_ISO8583_N  , 10,kSIPA_ISO8583_FIXED  }, // Transfer, Number
/*  79 */ {kSIPA_ISO8583_N  , 10,kSIPA_ISO8583_FIXED  }, // Transfer, Reversal Number
/*  80 */ {kSIPA_ISO8583_N  , 10,kSIPA_ISO8583_FIXED  }, // Inquiries, Number
/*  81 */ {kSIPA_ISO8583_N  , 10,kSIPA_ISO8583_FIXED  }, // Authorization, Number
/*  82 */ {kSIPA_ISO8583_N  , 12,kSIPA_ISO8583_FIXED  }, // Credits, Processing Fee
/*  83 */ {kSIPA_ISO8583_N  , 12,kSIPA_ISO8583_FIXED  }, // Credits, Txn Fee
/*  84 */ {kSIPA_ISO8583_N  , 12,kSIPA_ISO8583_FIXED  }, // Debits, Processing Fee
/*  85 */ {kSIPA_ISO8583_N  , 12,kSIPA_ISO8583_FIXED  }, // Debits, Txn Fee
/*  86 */ {kSIPA_ISO8583_N  , 15,kSIPA_ISO8583_FIXED  }, // Credits, Amount
/*  87 */ {kSIPA_ISO8583_N  , 15,kSIPA_ISO8583_FIXED  }, // Credits, Reversal Amount
/*  88 */ {kSIPA_ISO8583_N  , 15,kSIPA_ISO8583_FIXED  }, // Debits, Amount
/*  89 */ {kSIPA_ISO8583_N  , 15,kSIPA_ISO8583_FIXED  }, // Debits, Reversal Amount
/*  90 */ {kSIPA_ISO8583_N  , 42,kSIPA_ISO8583_FIXED  }, // Original Data Elements
/*  91 */ {kSIPA_ISO8583_ANS,  1,kSIPA_ISO8583_FIXED  }, // File Update Code
/*  92 */ {kSIPA_ISO8583_N  ,  2,kSIPA_ISO8583_FIXED  }, // File Security Code
/*  93 */ {kSIPA_ISO8583_N  ,  5,kSIPA_ISO8583_FIXED  }, // Response Indicator
/*  94 */ {kSIPA_ISO8583_ANS,  7,kSIPA_ISO8583_FIXED  }, // Service Indicator
/*  95 */ {kSIPA_ISO8583_ANS,999,kSIPA_ISO8583_LLLVAR }, // Amount, Replacement
/*  96 */ {kSIPA_ISO8583_B  ,  8,kSIPA_ISO8583_FIXED  }, // Message Security Code
/*  97 */ {kSIPA_ISO8583_XN , 17,kSIPA_ISO8583_FIXED  }, // Amount, Net Settlement
/*  98 */ {kSIPA_ISO8583_ANS, 25,kSIPA_ISO8583_FIXED  }, // Payee
/*  99 */ {kSIPA_ISO8583_N  , 11,kSIPA_ISO8583_LLVAR  }, // Settlement Inst Id Code
/* 100 */ {kSIPA_ISO8583_N  , 11,kSIPA_ISO8583_LLVAR  }, // Receiving Inst Id Code
/* 101 */ {kSIPA_ISO8583_ANS, 17,kSIPA_ISO8583_LLVAR  }, // File Name
/* 102 */ {kSIPA_ISO8583_ANS, 28,kSIPA_ISO8583_LLVAR  }, // Account Id 1
/* 103 */ {kSIPA_ISO8583_ANS, 28,kSIPA_ISO8583_LLVAR  }, // Account Id 2
/* 104 */ {kSIPA_ISO8583_ANS,100,kSIPA_ISO8583_LLLVAR }, // Txn Description
/* 105 */ {kSIPA_ISO8583_ANS,999,kSIPA_ISO8583_LLLVAR }, // Reserved for ISO use
/* 106 */ {kSIPA_ISO8583_ANS,999,kSIPA_ISO8583_LLLVAR }, // Reserved for ISO use
/* 107 */ {kSIPA_ISO8583_ANS,999,kSIPA_ISO8583_LLLVAR }, // Reserved for ISO use
/* 108 */ {kSIPA_ISO8583_ANS,999,kSIPA_ISO8583_LLLVAR }, // Reserved for ISO use
/* 109 */ {kSIPA_ISO8583_ANS,999,kSIPA_ISO8583_LLLVAR }, // Reserved for ISO use
/* 110 */ {kSIPA_ISO8583_ANS,999,kSIPA_ISO8583_LLLVAR }, // Reserved for ISO use
/* 111 */ {kSIPA_ISO8583_ANS,999,kSIPA_ISO8583_LLLVAR }, // Reserved for ISO use
/* 112 */ {kSIPA_ISO8583_ANS,999,kSIPA_ISO8583_LLLVAR }, // Reserved for National use
/* 113 */ {kSIPA_ISO8583_ANS,999,kSIPA_ISO8583_LLLVAR }, // Reserved for National use
/* 114 */ {kSIPA_ISO8583_ANS,999,kSIPA_ISO8583_LLLVAR }, // Reserved for National use
/* 115 */ {kSIPA_ISO8583_ANS,999,kSIPA_ISO8583_LLLVAR }, // Reserved for National use
/* 116 */ {kSIPA_ISO8583_ANS,999,kSIPA_ISO8583_LLLVAR }, // Reserved for National use
/* 117 */ {kSIPA_ISO8583_ANS,999,kSIPA_ISO8583_LLLVAR }, // Reserved for National use
/* 118 */ {kSIPA_ISO8583_ANS,999,kSIPA_ISO8583_LLLVAR }, // Reserved for National use
/* 119 */ {kSIPA_ISO8583_ANS,999,kSIPA_ISO8583_LLLVAR }, // Reserved for National use
/* 120 */ {kSIPA_ISO8583_ANS,999,kSIPA_ISO8583_LLLVAR }, // Reserved for Private use
/* 121 */ {kSIPA_ISO8583_ANS,999,kSIPA_ISO8583_LLLVAR }, // Reserved for Private use
/* 122 */ {kSIPA_ISO8583_ANS,999,kSIPA_ISO8583_LLLVAR }, // Reserved for Private use
/* 123 */ {kSIPA_ISO8583_ANS,999,kSIPA_ISO8583_LLLVAR }, // Reserved for Private use
/* 124 */ {kSIPA_ISO8583_ANS,999,kSIPA_ISO8583_LLLVAR }, // Reserved for Private use
/* 125 */ {kSIPA_ISO8583_ANS,999,kSIPA_ISO8583_LLLVAR }, // Reserved for Private use
/* 126 */ {kSIPA_ISO8583_ANS,999,kSIPA_ISO8583_LLLVAR }, // Reserved for Private use
/* 127 */ {kSIPA_ISO8583_ANS,999,kSIPA_ISO8583_LLLVAR }, // Reserved for Private use
/* 128 */ {kSIPA_ISO8583_B,  8,kSIPA_ISO8583_FIXED  }  // Message Authentication Code Field
};

/******************************************************************************/

void SIPA_ISO8583_DEFS_GetHandler ( SIPA_ISO8583_HANDLER *oHandler )
{
	SIPA_ISO8583_COMMON_SetHandler(
        _iso8583_sipa_fields,
        (ISO_UINT8)(sizeof(_iso8583_sipa_fields)/sizeof(SIPA_ISO8583_FIELD_DEF)),
		oHandler);

	return;
}

/******************************************************************************/
