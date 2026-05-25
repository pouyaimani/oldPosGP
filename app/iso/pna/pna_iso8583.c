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
/* SIPA_iso8583.c - An implementation of the ISO-8583 message protocol          */
/*                                                                            */
/******************************************************************************/

#include "pna_iso8583.h"


/******************************************************************************/

void SIPA_ISO8583_MSG_Init ( ISO_UINT8       *_iStaticBuf,
				           ISO_UINT16       _iStaticBufSize,
				           SIPA_ISO8583_MSG *ioMsg )
{
	/* init structure */
	ISO_MEM_memset((void*)ioMsg,0,sizeof(SIPA_ISO8583_MSG));

	/* set mode to 'static' if required */
	if ( _iStaticBuf )
	{
		ioMsg->sPtrNext = _iStaticBuf;
		ioMsg->sPtrEnd  = (ioMsg->sPtrNext) + _iStaticBufSize;
	}

	return;
}

/******************************************************************************/

void SIPA_ISO8583_MSG_Free ( SIPA_ISO8583_MSG *ioMsg )
{
	if ( NULL == ioMsg->sPtrNext ) /* dynamic mode */
	{
		int i;

		for ( i=0; i<=kSIPA_ISO8583_MAX_FIELD_IDX ; i++ )
		{
			/* free memory (if allocated) */
			ISO_MEM_free(ioMsg->field[i].ptr);
		} /* end-for(i) */
	}

	/* init structure */
	ISO_MEM_memset((void*)ioMsg,0,sizeof(SIPA_ISO8583_MSG));

	return;
}

/******************************************************************************/

// allocates and sets the specified (string) field
// NB iField range is 0..kSIPA_ISO8583_MAX_FIELD_IDX
// returns: error code
ISO_ERR SIPA_ISO8583_MSG_SetField_Str ( ISO_UINT16       iField,
					                 const ISO_UINT8 *iDataStr,
						             SIPA_ISO8583_MSG *ioMsg )
{
	ISO_ERR err = kISO_ERR_NONE;

	err = SIPA_ISO8583_MSG_SetField_Bin(iField,
									  iDataStr,
									  (ISO_UINT16)ISO_STR_StrLen(iDataStr),
									  ioMsg);

	return err;
}

/******************************************************************************/

// allocates and sets the specified field
// NB iField range is 0..kSIPA_ISO8583_MAX_FIELD_IDX
// NB iDataLen indicates the length of the data (0..n)
// NB iData can be NULL if iDataLen is 0
// returns: error code
ISO_ERR SIPA_ISO8583_MSG_SetField_Bin ( ISO_UINT16       iField,
					                 const ISO_UINT8 *_iData,
					                 ISO_UINT16       _iDataLen,
					                 SIPA_ISO8583_MSG *ioMsg )
{
	ISO_ERR    err = kISO_ERR_NONE;
	ISO_UINT8 *ptr = NULL;

	if ( iField > kSIPA_ISO8583_MAX_FIELD_IDX )
		return kISO_ERR_OTHER;

	/* allocate memory for the field content */
	err = _SIPA_ISO8583_MSG_AllocField(iField,_iDataLen,ioMsg,&ptr);

	if ( !err )
	{
		ISO_MEM_memcpy(ptr,_iData,_iDataLen);
		/* null terminate */
		ptr[_iDataLen] = kISO_ASCII_NULL;
	}

	return err;
}

/******************************************************************************/

// NB iField range is 0..kSIPA_ISO8583_MAX_FIELD_IDX
// returns: 1 if the field is set / 0 otherwise
int SIPA_ISO8583_MSG_HaveField ( ISO_UINT16             iField,
					           const SIPA_ISO8583_MSG *iMsg )
{
	if ( (NULL != iMsg) &&
		 (iField <= kSIPA_ISO8583_MAX_FIELD_IDX) &&
		 (NULL != iMsg->field[iField].ptr) )
	{
		return 1;
	}

	return 0;
}

/******************************************************************************/

// NB iField range is 0..kSIPA_ISO8583_MAX_FIELD_IDX
// outputs: oPtr - static pointer to field data
// returns: error code
ISO_ERR SIPA_ISO8583_MSG_GetField_Str ( ISO_UINT16              iField,
							         const SIPA_ISO8583_MSG  *iMsg,
									 ISO_UINT8             **oPtr )
{
	ISO_ERR err = kISO_ERR_OTHER; /* assume error */

	/* init outputs */
	*oPtr = NULL;

	if ( (NULL != iMsg) &&
		 (iField <= kSIPA_ISO8583_MAX_FIELD_IDX) &&
		 (NULL != iMsg->field[iField].ptr) )
	{
		err   = kISO_ERR_NONE;
		*oPtr = iMsg->field[iField].ptr;
	}

	return err;
}

/******************************************************************************/

// NB iField range is 0..kSIPA_ISO8583_MAX_FIELD_IDX
// outputs: oPtr     - static pointer to field data
//			oByteLen - byte length of field data
// returns: error code
ISO_ERR SIPA_ISO8583_MSG_GetField_Bin ( ISO_UINT16              iField,
								     const SIPA_ISO8583_MSG  *iMsg,
									 ISO_UINT8             **oPtr,
									 ISO_UINT16             *oByteLen )
{
	ISO_ERR err = kISO_ERR_OTHER; /* assume error */

	/* init outputs */
	*oPtr     = NULL;
	*oByteLen = 0;

	if ( (NULL != iMsg) &&
		 (iField <= kSIPA_ISO8583_MAX_FIELD_IDX) &&
		 (NULL != iMsg->field[iField].ptr) )
	{
		err       = kISO_ERR_NONE;
		*oPtr     = iMsg->field[iField].ptr;
		*oByteLen = iMsg->field[iField].len;
	}

	return err;
}

/******************************************************************************/

ISO_ERR SIPA_ISO8583_MSG_Pack ( const SIPA_ISO8583_HANDLER *iHandler,
					         const SIPA_ISO8583_MSG     *iMsg,
		                     ISO_UINT8                 *ioByteArr,
			                 ISO_UINT16                *oNumBytes )
{
	ISO_ERR     err       = kISO_ERR_NONE;
	ISO_UINT8  *curPtr    = ioByteArr;
	ISO_UINT16  fieldIdx;

	/* init outputs */
	*oNumBytes = 0;

	/* pack any fields that are present */
	for ( fieldIdx=0 ; (fieldIdx<isoMIN(iHandler->fieldItems,kSIPA_ISO8583_MAX_FIELD_IDX+1)) && !err ; fieldIdx++ )
	{
		if ( (NULL != iMsg->field[fieldIdx].ptr) || // present
			 SIPA_ISO8583_IS_BITMAP(iHandler->fieldArr[fieldIdx].fieldType) ) // bitmap
		{
			/* pack field */
			err = _SIPA_ISO8583_FIELD_Pack(fieldIdx,iMsg,iHandler,&curPtr);
		}
	} /* end-for(i) */

	if ( !err )
	{
		/* determine the number of bytes output */
		*oNumBytes = (int)(curPtr - ioByteArr);
	}

	return err;
}

/******************************************************************************/

ISO_ERR SIPA_ISO8583_MSG_Unpack ( const SIPA_ISO8583_HANDLER *iHandler,
					           const ISO_UINT8           *iByteArr,
			                   ISO_UINT16                 iByteArrSize,
			                   SIPA_ISO8583_MSG           *ioMsg )
{
	ISO_ERR     err         = kISO_ERR_NONE;
	ISO_UINT8  *curPtr      = (ISO_UINT8*)iByteArr;
	ISO_UINT8  *endPtr      = curPtr + iByteArrSize;
	ISO_UINT16  curFieldIdx = 0;
	ISO_UINT16  maxFieldIdx = isoMIN(kSIPA_ISO8583_MAX_FIELD_IDX,(iHandler->fieldItems)-1);
	int        haveBitmap  = 0;

	/* unpack all fields until we've encountered a bitmap field */
	while ( !err && (curFieldIdx < maxFieldIdx) && (curPtr < endPtr) && !haveBitmap )
	{
		err = _SIPA_ISO8583_FIELD_Unpack(curFieldIdx,ioMsg,iHandler,&curPtr);

		if ( SIPA_ISO8583_IS_BITMAP(iHandler->fieldArr[curFieldIdx].fieldType) )
			haveBitmap = 1;

        curFieldIdx++;

	} /* end-while */

	/* unpack only present fields (if any) after bitmap field */
    while ( !err && (curFieldIdx <= maxFieldIdx) && (curPtr < endPtr) )
	{
		if ( 0 != ioMsg->field[curFieldIdx].len ) /* present */
		{
			err = _SIPA_ISO8583_FIELD_Unpack(curFieldIdx,ioMsg,iHandler,&curPtr);
		}

		curFieldIdx++;
	} /* end-while */

	/* check for under/over read condition */
	if ( !err && (curPtr != endPtr) )
		err = kISO_ERR_OTHER;

	return err;
}

/******************************************************************************/

void SIPA_ISO8583_MSG_Dump ( const SIPA_ISO8583_HANDLER *iHandler,
					       const SIPA_ISO8583_MSG     *iMsg,
					       char                     *dump )
{
    ISO_UINT16 i;
	char tmpEOL[4];
	char tempDump[1024];

	strcpy (tmpEOL, "\r\n");
    sprintf(dump, "%s--------------- ISO8583 MSG DUMP ---------------%s", tmpEOL, tmpEOL);

    /* for each field */
    for ( i=0 ; i<(iHandler->fieldItems) ; i++ )
    {
        if ( NULL != iMsg->field[i].ptr ) /* present */
        {
            sprintf(tempDump, "[%03d] [%02d] ", (int)i, iMsg->field[i].len);
            strcat (dump, tempDump);
            sprintf(tempDump, "%s%s", iMsg->field[i].ptr, tmpEOL);
            strcat (dump, tempDump);
        }

    } /* end-for(i) */
    sprintf(tempDump, "------------------------------------------------%s%s", tmpEOL, tmpEOL);
    strcat (dump, tempDump);
}

/******************************************************************************/
