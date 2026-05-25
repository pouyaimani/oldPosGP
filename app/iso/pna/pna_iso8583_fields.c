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
/* ISO8583 field packers / unpackers                                          */
/*                                                                            */
/******************************************************************************/

#include "pna_iso8583_fields.h"
#include "crossCutting.h"


/******************************************************************************/
//
// FIELD HANDLER PROTOTYPES
//

ISO_ERR _SIPA_pack_iso_ASCHEX ( ISO_UINT16                    iField,
						  const SIPA_ISO8583_MSG        *iMsg,
						  const SIPA_ISO8583_FIELD_DEF  *iFieldDefPtr,
						  ISO_UINT8                   **ioPtr );

// unpacks ISO Numeric (bcd format)
// NB if iSize is odd then we have a padding char on left
//    (but don't include when unpacking)
ISO_ERR _SIPA_unpack_iso_ASCHEX ( ISO_UINT16                    iField,
						    SIPA_ISO8583_MSG              *ioMsg,
						    const SIPA_ISO8583_FIELD_DEF  *iFieldDefPtr,
						    ISO_UINT8                   **ioPtr );

ISO_ERR _SIPA_pack_iso_ASCII ( ISO_UINT16                    iField,
						 const SIPA_ISO8583_MSG        *iMsg,
						 const SIPA_ISO8583_FIELD_DEF  *iFieldDefPtr,
						 ISO_UINT8                   **ioPtr );

ISO_ERR _SIPA_unpack_iso_ASCII ( ISO_UINT16                    iField,
						   SIPA_ISO8583_MSG              *ioMsg,
						   const SIPA_ISO8583_FIELD_DEF  *iFieldDefPtr,
						   ISO_UINT8                   **ioPtr );

ISO_ERR _SIPA_pack_iso_BINARY ( ISO_UINT16                    iField,
						  const SIPA_ISO8583_MSG        *iMsg,
						  const SIPA_ISO8583_FIELD_DEF  *iFieldDefPtr,
						  ISO_UINT8                   **ioPtr );

ISO_ERR _SIPA_unpack_iso_BINARY ( ISO_UINT16                    iField,
						    SIPA_ISO8583_MSG              *ioMsg,
						    const SIPA_ISO8583_FIELD_DEF  *iFieldDefPtr,
						    ISO_UINT8                   **ioPtr );

ISO_ERR _SIPA_pack_iso_BITMAP ( ISO_UINT16                    iField,
						  const SIPA_ISO8583_MSG        *iMsg,
						  const SIPA_ISO8583_FIELD_DEF  *iFieldDefPtr,
						  ISO_UINT8                   **ioPtr );

ISO_ERR _SIPA_unpack_iso_BITMAP ( ISO_UINT16                    iField,
						    SIPA_ISO8583_MSG              *ioMsg,
						    const SIPA_ISO8583_FIELD_DEF  *iFieldDefPtr,
						    ISO_UINT8                   **ioPtr );

/******************************************************************************/
//
// LENGTH HANDLER PROTOTYPES
//

// outputs the variable length element
// iVarLenType - e.g. kSIPA_ISO8583_LLVAR
static ISO_ERR _SIPA_VarLen_Put ( ISO_UINT8    iVarLenType,
						   ISO_UINT32   iActLen,
						   ISO_UINT32  *ioReqLen,
						   ISO_UINT8  **ioPtr );
static ISO_ERR _SIPA_VarLen_Puti( ISO_UINT8    iVarLenType,
						   ISO_UINT32   iActLen,
						   ISO_UINT32  *ioReqLen,
						   ISO_UINT8  **ioPtr,
							 ISO_UINT16	 iField );


// determines variable length element
static ISO_ERR _SIPA_VarLen_Get ( const ISO_UINT8 **ioPtr,
			               ISO_UINT8         iVarLenDigits,
				           ISO_UINT16        iMaxValue,
				           ISO_UINT16       *oLen );
static ISO_ERR _SIPA_VarLen_Geti( const ISO_UINT8 **ioPtr,
			               ISO_UINT8    iVarLenDigits,
										 ISO_UINT16   iMaxValue,
										 ISO_UINT16   *oLen,
										 ISO_UINT16	 iField );

/******************************************************************************/
//
// TYPES
//

struct SIPA_ISO8583_TYPE_S
{
	ISO_ERR    (*unpackFuncPna)(ISO_UINT16,SIPA_ISO8583_MSG*,const SIPA_ISO8583_FIELD_DEF*,ISO_UINT8**);
	ISO_ERR    (*packFuncPna  )(ISO_UINT16,const SIPA_ISO8583_MSG*,const SIPA_ISO8583_FIELD_DEF*,ISO_UINT8**);
};
typedef struct SIPA_ISO8583_TYPE_S SIPA_ISO8583_TYPE;

/******************************************************************************/
//
// VARIABLES
//

static SIPA_ISO8583_TYPE fieldTypeArr[] = {
/* ISO_N    */ {_SIPA_unpack_iso_ASCHEX,_SIPA_pack_iso_ASCHEX},
/* ISO_NS   */ {_SIPA_unpack_iso_BINARY,_SIPA_pack_iso_BINARY},
/* ISO_XN   */ {_SIPA_unpack_iso_ASCHEX,_SIPA_pack_iso_ASCHEX},
/* ISO_A    */ {_SIPA_unpack_iso_ASCII ,_SIPA_pack_iso_ASCII },
/* ISO_AN   */ {_SIPA_unpack_iso_ASCII ,_SIPA_pack_iso_ASCII },
/* ISO_ANS  */ {_SIPA_unpack_iso_ASCII ,_SIPA_pack_iso_ASCII },
/* ISO_ANSB */ {_SIPA_unpack_iso_ASCII ,_SIPA_pack_iso_ASCII },
/* ISO_ANP  */ {_SIPA_unpack_iso_ASCII ,_SIPA_pack_iso_ASCII },
/* ISO_B    */ {_SIPA_unpack_iso_BINARY,_SIPA_pack_iso_BINARY},
/* ISO_Z    */ {_SIPA_unpack_iso_BINARY,_SIPA_pack_iso_BINARY},
/* ISO_BMAP */ {_SIPA_unpack_iso_BITMAP,_SIPA_pack_iso_BITMAP} };

/******************************************************************************/
//
// MACROS
//

// gets the field type details
#define GetFieldType(fieldType)\
 (&fieldTypeArr[fieldType])

/******************************************************************************/

ISO_ERR _SIPA_ISO8583_FIELD_Pack ( ISO_UINT16                iField,
								const SIPA_ISO8583_MSG      *iMsg,
								const SIPA_ISO8583_HANDLER  *iHandler,
								ISO_UINT8                 **ioPtr )
{
	ISO_ERR                err          = kISO_ERR_NONE;
	SIPA_ISO8583_FIELD_DEF *fieldDefPtr  = SIPA_ISO8583_GetFieldDef(iField,iHandler);
	SIPA_ISO8583_TYPE      *fieldTypePtr = GetFieldType(fieldDefPtr->fieldType);

	err = fieldTypePtr->packFuncPna(iField,iMsg,fieldDefPtr,ioPtr);

	// printf ("[%s][%s](%d) >>> iField[%d] err[%d] \r\n", __FILE__, __FUNCTION__, __LINE__, iField, err);

	return err;
}

/******************************************************************************/

ISO_ERR _SIPA_ISO8583_FIELD_Unpack ( ISO_UINT16                  iField,
								  SIPA_ISO8583_MSG            *ioMsg,
								  const SIPA_ISO8583_HANDLER  *iHandler,
								  ISO_UINT8                 **ioPtr )
{
	ISO_ERR                err          = kISO_ERR_NONE;
	SIPA_ISO8583_FIELD_DEF *fieldDefPtr  = SIPA_ISO8583_GetFieldDef(iField,iHandler);
	SIPA_ISO8583_TYPE      *fieldTypePtr = GetFieldType(fieldDefPtr->fieldType);

	err = fieldTypePtr->unpackFuncPna(iField,ioMsg,fieldDefPtr,ioPtr);

	return err;
}

/******************************************************************************/

ISO_ERR _SIPA_pack_iso_ASCHEX ( ISO_UINT16                    iField,
						  const SIPA_ISO8583_MSG        *iMsg,
						  const SIPA_ISO8583_FIELD_DEF  *iFieldDefPtr,
						  ISO_UINT8                   **ioPtr )
{
	ISO_ERR                err           = kISO_ERR_NONE;
	ISO_UINT8             *tmpPtr        = *ioPtr;
	SIPA_ISO8583_MSG_FIELD *fieldPtr      = ((SIPA_ISO8583_MSG*)iMsg)->field + iField;
	ISO_UINT32             actLen        = fieldPtr->len;
	ISO_UINT8             *dataPtr       = fieldPtr->ptr;
	ISO_UINT32             reqLen        = iFieldDefPtr->len;
	ISO_UINT32             wholeActBytes = 0;
	ISO_UINT32             wholeReqBytes = 0;
	ISO_UINT32             i;

	/* variable length handling */
	err = _SIPA_VarLen_Puti(iFieldDefPtr->varLen,actLen,&reqLen,&tmpPtr, iField);

	if ( !err )
	{
		if ( actLen > reqLen ) /* too long */
		{
			err = kISO_ERR_OTHER;
		}
		else
		{
			/* determine numbers of bytes for required / actual lengths      */
			/* NB 'required bytes' are rounded up, 'actual' are rounded down */
			wholeActBytes = actLen / 2;
			wholeReqBytes = (reqLen + 1) / 2;

      /* output left padding (00h) bytes - where required */
			/* NB less one if the actual length has an odd number of digits */
			i = wholeReqBytes - wholeActBytes;
			if ( actLen % 2 )
					i--;
			ISO_MEM_memset(tmpPtr,0,i);
			tmpPtr += i;


			/* handle partial digit - if required */
			if ( actLen % 2 ) /* have partial digit */
			{
				if (iField == 2)
				{
					/* handle complete digit pairs */
					for ( i=0 ; i<wholeActBytes; i++,dataPtr+=2 )
					{
							*tmpPtr++ = (ISO_UINT8)((ISO_ASCHEX_2_NIBBLE(dataPtr[0]) << 4) |
																			ISO_ASCHEX_2_NIBBLE(dataPtr[1]));
					} /* end-for */

					*tmpPtr++ = (ISO_UINT8)((ISO_ASCHEX_2_NIBBLE(dataPtr[0]) << 4) |
																			ISO_ASCHEX_2_NIBBLE(0x30));

				}
				else
				{
					*tmpPtr++ = (ISO_UINT8)ISO_ASCHEX_2_NIBBLE(dataPtr[0]);
					dataPtr++;

					/* handle complete digit pairs */
					for ( i=0 ; i<wholeActBytes ; i++,dataPtr+=2 )
					{
							*tmpPtr++ = (ISO_UINT8)((ISO_ASCHEX_2_NIBBLE(dataPtr[0]) << 4) |
																			ISO_ASCHEX_2_NIBBLE(dataPtr[1]));
					} /* end-for */

				}
			}
			else
			{

				/* handle complete digit pairs */
				for ( i=0 ; i<wholeActBytes ; i++,dataPtr+=2 )
				{
						*tmpPtr++ = (ISO_UINT8)((ISO_ASCHEX_2_NIBBLE(dataPtr[0]) << 4) |
																		ISO_ASCHEX_2_NIBBLE(dataPtr[1]));
				} /* end-for */

			}



		}
	}

	*ioPtr = tmpPtr;

	return err;
}

/******************************************************************************/

// unpacks ISO Numeric (bcd format)
// NB if iSize is odd then we have a padding char on left
//    (but don't include when unpacking)
// NB doesn't remove any leading padding (0 nibbles)
ISO_ERR _SIPA_unpack_iso_ASCHEX ( ISO_UINT16                    iField,
						    SIPA_ISO8583_MSG              *ioMsg,
						    const SIPA_ISO8583_FIELD_DEF  *iFieldDefPtr,
						    ISO_UINT8                   **ioPtr )
{
	ISO_ERR     err        = kISO_ERR_NONE;
	ISO_UINT8  *tmpPtr     = *ioPtr;
	ISO_UINT16  size       = 0;
	ISO_UINT8  *tmpDataPtr = NULL;

	/* variable length handling */
	err = _SIPA_VarLen_Geti((const ISO_UINT8**)&tmpPtr,iFieldDefPtr->varLen,iFieldDefPtr->len,&size, iField); // ToDoWarning

	/* allocate field */
	if ( !err )
		err = _SIPA_ISO8583_MSG_AllocField(iField,size,ioMsg,&tmpDataPtr);

	if ( !err )
	{
		ISO_UINT8 ch;

		/* if size is 'odd' then ignore the leading nibble, as this is a pad character */
		if ((iField == 32) || (iField == 35))
		{
			//if (size % 2) /* odd */
			//{
			//	ch = *tmpPtr & 0x0f;
			//	*tmpDataPtr++ = ISO_NIBBLE_2_ASCHEX(ch);
			//	tmpPtr++;
			//	size -= 1;
			//}
			size-=1;
			size /= 2;
			while (size-- > 0)
			{
				ch = (*tmpPtr >> 4) & 0xf;
				*tmpDataPtr++ = ISO_NIBBLE_2_ASCHEX(ch);
				ch = *tmpPtr & 0xf;
				*tmpDataPtr++ = ISO_NIBBLE_2_ASCHEX(ch);
				tmpPtr++;
			}

			ch = (*tmpPtr >> 4) & 0xf;
			*tmpDataPtr++ = ISO_NIBBLE_2_ASCHEX(ch);
			//*tmpDataPtr++;
			tmpPtr++;

			//tmpPtr--;
		}
		else
		{
			if (size % 2) /* odd */
			{
				ch = *tmpPtr & 0x0f;
				*tmpDataPtr++ = ISO_NIBBLE_2_ASCHEX(ch);
				tmpPtr++;
				size -= 1;
			}

			size /= 2;
			while (size-- > 0)
			{
				ch = (*tmpPtr >> 4) & 0xf;
				*tmpDataPtr++ = ISO_NIBBLE_2_ASCHEX(ch);
				ch = *tmpPtr & 0xf;
				*tmpDataPtr++ = ISO_NIBBLE_2_ASCHEX(ch);
				tmpPtr++;
			}
		}
		
		*tmpDataPtr = kISO_ASCII_NULL; /* null terminate */
	}

	*ioPtr = tmpPtr;

	return err;
}

/******************************************************************************/

ISO_ERR _SIPA_pack_iso_ASCII ( ISO_UINT16                    iField,
						 const SIPA_ISO8583_MSG        *iMsg,
						 const SIPA_ISO8583_FIELD_DEF  *iFieldDefPtr,
						 ISO_UINT8                   **ioPtr )
{
	ISO_ERR                err      = kISO_ERR_NONE;
	ISO_UINT8             *tmpPtr   = *ioPtr;
	SIPA_ISO8583_MSG_FIELD *fieldPtr = ((SIPA_ISO8583_MSG*)iMsg)->field + iField;
	ISO_UINT32             actLen   = fieldPtr->len;
	ISO_UINT8             *dataPtr  = fieldPtr->ptr;
	ISO_UINT32             reqLen   = iFieldDefPtr->len;

	/* variable length handling */
    err = _SIPA_VarLen_Puti(iFieldDefPtr->varLen,actLen,&reqLen,&tmpPtr, iField);

	if ( !err )
	{
		if ( actLen > reqLen ) /* too long */
		{
			err = kISO_ERR_OTHER;
		}
		else if ( actLen == reqLen ) /* exact size */
		{
			/* copy up to 'required' amount */
			ISO_MEM_memcpy(tmpPtr,dataPtr,reqLen);
			tmpPtr += reqLen;
		}
		else /* shorter - so need to right pad (space) */
		{
			/* copy what data we have (actual length) */
			ISO_MEM_memcpy(tmpPtr,dataPtr,actLen);
			/* right pad as required */
			ISO_MEM_memset(tmpPtr+actLen,(int)kISO_ASCII_SP,reqLen-actLen);
			tmpPtr += reqLen;
		}
	}

	*ioPtr = tmpPtr;

	return err;
}

/******************************************************************************/

// NB doesn't remove any trailing padding (spaces)
ISO_ERR _SIPA_unpack_iso_ASCII ( ISO_UINT16                    iField,
						   SIPA_ISO8583_MSG              *ioMsg,
						   const SIPA_ISO8583_FIELD_DEF  *iFieldDefPtr,
						   ISO_UINT8                   **ioPtr )
{
	ISO_ERR     err        = kISO_ERR_NONE;
	ISO_UINT8  *tmpPtr     = *ioPtr;
	ISO_UINT16  size       = 0;
	ISO_UINT8  *tmpDataPtr = NULL;

	/* variable length handling */
    err = _SIPA_VarLen_Geti((const ISO_UINT8**)&tmpPtr,iFieldDefPtr->varLen,iFieldDefPtr->len,&size, iField); // ToDoWarning

	/* allocate field */
	if ( !err )
		err = _SIPA_ISO8583_MSG_AllocField(iField,size,ioMsg,&tmpDataPtr);

	if ( !err )
	{
		ISO_MEM_memcpy(tmpDataPtr,tmpPtr,size);
		tmpPtr     += size;
		tmpDataPtr += size;

		*tmpDataPtr = kISO_ASCII_NULL; /* null terminate */
	}

	*ioPtr = tmpPtr;

	return err;
}

/******************************************************************************/

int char2intPna(char input)
{
	int res = -100;
    if (input  >=  '0' && input <= '9')
        res = input - '0';
    if (input  >=  'A' && input <= 'F')
        res = input - 'A' + 10;
    if (input  >=  'a' && input <= 'f')
        res = input - 'a' + 10;
		return res;
}

ISO_ERR _SIPA_pack_iso_BINARY ( ISO_UINT16                    iField,
                          const SIPA_ISO8583_MSG        *iMsg,
                          const SIPA_ISO8583_FIELD_DEF  *iFieldDefPtr,
                          ISO_UINT8                   **ioPtr )
{
    ISO_ERR                err      = kISO_ERR_NONE;
    ISO_UINT8             *tmpPtr   = *ioPtr;
    SIPA_ISO8583_MSG_FIELD *fieldPtr = ((SIPA_ISO8583_MSG*)iMsg)->field + iField;
    ISO_UINT32             actLen   = fieldPtr->len;
    ISO_UINT8             *dataPtr  = fieldPtr->ptr;
    ISO_UINT32             reqLen   = iFieldDefPtr->len;
    ISO_UINT16			  size	   = 0;
    ISO_UINT8			  ch;
    int i, ii, iii;

	TraceTxt("1)iFieldDefPtr->varLen : %d", iFieldDefPtr->varLen);
	TraceTxt("1)actLen: %d", actLen);
	TraceTxt("1)reqLen: %d", reqLen);

    /* variable length handling */
    err = _SIPA_VarLen_Put(iFieldDefPtr->varLen,actLen,&reqLen,&tmpPtr);

	TraceTxt("2)iFieldDefPtr->varLen : %d", iFieldDefPtr->varLen);
	TraceTxt("2)actLen: %d", actLen);
	TraceTxt("2)reqLen: %d", reqLen);

    if ( !err )
    {
        //if ( actLen > reqLen ) /* too long */
        //{
        //	err = kISO_ERR_OTHER;
        //}
        //else
        if ( actLen == reqLen * 2) /* exact size */
        {
			if (iField == 55)
			{
				/* copy up to 'required' amount */
				ISO_MEM_memcpy(tmpPtr, dataPtr, reqLen);
				tmpPtr += reqLen;
			}
			else
			{
				for (size = 0; size < reqLen; size++)
				{
					ch = *dataPtr++;
					i = char2intPna(ch);

					ch = *dataPtr++;
					ii = char2intPna(ch);

					iii = i * 16 + ii;
					*tmpPtr++ = iii;
				}
			}
			//tmpPtr += reqLen;
        }
        else /* shorter - so need to right pad (space) */
        {
            /* copy what data we have (actual length) */
            ISO_MEM_memcpy(tmpPtr,dataPtr,actLen);
            /* right pad as required */
            ISO_MEM_memset(tmpPtr+actLen,(int)0,reqLen-actLen);
            tmpPtr += reqLen;
        }
    }

    *ioPtr = tmpPtr;

    return err;
}

/******************************************************************************/

// NB doesn't remove any trailing padding (0's)
ISO_ERR _SIPA_unpack_iso_BINARY ( ISO_UINT16                    iField,
						    SIPA_ISO8583_MSG              *ioMsg,
						    const SIPA_ISO8583_FIELD_DEF  *iFieldDefPtr,
						    ISO_UINT8                   **ioPtr )
{
	ISO_ERR     err        = kISO_ERR_NONE;
	ISO_UINT8  *tmpPtr     = *ioPtr;
	ISO_UINT16  size       = 0;
	ISO_UINT8  *tmpDataPtr = NULL;

	/* variable length handling */
    err = _SIPA_VarLen_Get((const ISO_UINT8**)&tmpPtr,iFieldDefPtr->varLen,iFieldDefPtr->len,&size); // ToDoWarning

	/* allocate field */
	if ( !err )
		err = _SIPA_ISO8583_MSG_AllocField(iField,size,ioMsg,&tmpDataPtr);

	if ( !err )
	{
		ISO_MEM_memcpy(tmpDataPtr,tmpPtr,size);
		tmpPtr     += size;
		tmpDataPtr += size;

		*tmpDataPtr = kISO_ASCII_NULL; /* null terminate */
	}

	*ioPtr = tmpPtr;

	return err;
}

/******************************************************************************/

ISO_ERR _SIPA_pack_iso_BITMAP ( ISO_UINT16                    iField,
						  const SIPA_ISO8583_MSG        *iMsg,
						  const SIPA_ISO8583_FIELD_DEF  *iFieldDefPtr,
						  ISO_UINT8                   **ioPtr )
{
	ISO_ERR     err         = kISO_ERR_NONE;
	ISO_UINT8  *tmpPtr      = *ioPtr;
	ISO_UINT16  curFieldIdx = iField;
	int        i;

	/* for each possible bitmap segment */
	for ( i=0 ; i<((kSIPA_ISO8583_MAX_FIELD_IDX-iField+1)+63)/64 ; i++ )
	{
		ISO_UINT32 ms=0,
				  ls=0;
		int       j;

		/* move to next field */
		curFieldIdx++;

		for ( j=0 ; j<31 ; j++,curFieldIdx++ )
		{
			ms <<= 1;
			if ( (curFieldIdx <= kSIPA_ISO8583_MAX_FIELD_IDX) &&
				 (NULL != iMsg->field[curFieldIdx].ptr) )
				ms++;
		}

        for ( j=0 ; j<32 ; j++,curFieldIdx++ )
		{
			ls <<= 1;
			if ( (curFieldIdx <= kSIPA_ISO8583_MAX_FIELD_IDX) &&
				 (NULL != iMsg->field[curFieldIdx].ptr) )
				ls++;
		}

		/* output bitmap segment (if required) */
		if ( 0 == i )
		{
			/* NB 1st segment is always output */
			ISO_UINT32_TO_BYTES(ms,tmpPtr);
			ISO_UINT32_TO_BYTES(ls,tmpPtr+4);
			tmpPtr += 8;
		}
		else
		{
			if ( ms || ls )
			{
				/* set continuation bit of previous segment */
				*(tmpPtr-8) |= 0x80;

				ISO_UINT32_TO_BYTES(ms,tmpPtr);
				ISO_UINT32_TO_BYTES(ls,tmpPtr+4);
				tmpPtr += 8;
			}
			else
			{
				/* no fields present, so don't output */
				break;
			}
		}
	} /* end-for(i) */

	*ioPtr = tmpPtr;

	return err;
}

/******************************************************************************/

ISO_ERR _SIPA_unpack_iso_BITMAP ( ISO_UINT16                    iField,
					        SIPA_ISO8583_MSG              *ioMsg,
					        const SIPA_ISO8583_FIELD_DEF  *iFieldDefPtr,
					        ISO_UINT8                   **ioPtr )
{
	ISO_ERR     err    = kISO_ERR_NONE;
	ISO_UINT8  *tmpPtr = *ioPtr;

	{
		ISO_UINT16 curFieldIdx = iField;

		/* for each bitmap segment (8 bytes) */
		do
		{
			ISO_UINT32 ms,ls;
			int       j;

			/* get bitmap segment (8 bytes) */
			ms = ISO_BYTES_TO_UINT32(tmpPtr);
			ls = ISO_BYTES_TO_UINT32(tmpPtr+4);
			tmpPtr += 8;

			/* move to next field */
			curFieldIdx++;

			/* ms part */
			for ( j=30 ; j >= 0 ; j--,curFieldIdx++ )
			{
				if ( ISO_BIT_TEST(ms,j) )
				{
					if ( curFieldIdx > kSIPA_ISO8583_MAX_FIELD_IDX )
						return kISO_ERR_OTHER;

					/* set length to non-zero value to indicate field presence */
					ioMsg->field[curFieldIdx].len = 1;
				}
			} /* end-for(j) */

			/* ls part */
			for ( j=31 ; j >= 0 ; j--,curFieldIdx++ )
			{
				if ( ISO_BIT_TEST(ls,j) )
				{
					if ( curFieldIdx > kSIPA_ISO8583_MAX_FIELD_IDX )
						return kISO_ERR_OTHER;

					/* set length to non-zero value to indicate field presence */
					ioMsg->field[curFieldIdx].len = 1;
				}
			} /* end-for(j) */

			/* stop if no more bitmap segments */
			if ( 0 == ISO_BIT_TEST(ms,31) )
				break;
		} while ( !err );
	}

	*ioPtr = tmpPtr;

	return err;
}

/******************************************************************************/

// returns the bcd encoded value - based on decValue (0..99)
#define output_bcd_byte(decValue)\
 ((ISO_UINT8)((((decValue)/10)<<4)|((decValue)%10)))

// outputs the variable length element
// iVarLenType - e.g. kSIPA_ISO8583_LLVAR
static ISO_ERR _SIPA_VarLen_Put ( ISO_UINT8    iVarLenType,
						   ISO_UINT32   iActLen,
						   ISO_UINT32  *ioReqLen,
						   ISO_UINT8  **ioPtr )
{
	ISO_ERR    err    = kISO_ERR_NONE;
	ISO_UINT8 *tmpPtr = *ioPtr;

	switch ( iVarLenType )
	{
		case kSIPA_ISO8583_FIXED:
			/* do nothing */
			break;
		case kSIPA_ISO8583_LLVAR:
			iActLen   %= 100;
			*ioReqLen  = iActLen;
			*tmpPtr++    = output_bcd_byte(iActLen);
			//*tmpPtr++ = output_bcd_byte(iActLen / 2);
			break;
		case kSIPA_ISO8583_LLLVAR:
			iActLen   %= 1000;
			*ioReqLen  = iActLen;
			*tmpPtr++    = output_bcd_byte(iActLen/100);
			*tmpPtr++    = output_bcd_byte(iActLen%100);
			break;
		case kSIPA_ISO8583_LLLLVAR:
			iActLen   %= 10000;
			*ioReqLen  = iActLen;
			*tmpPtr++    = output_bcd_byte(iActLen/100);
			*tmpPtr++    = output_bcd_byte(iActLen%100);
			break;
		default:
			/* [ERROR] unsupported length type */
			err = kISO_ERR_OTHER;
	} /* end-switch */

	*ioPtr = tmpPtr;

	return err;
}

static ISO_ERR _SIPA_VarLen_Puti(ISO_UINT8    iVarLenType,
	ISO_UINT32   iActLen,
	ISO_UINT32  *ioReqLen,
	ISO_UINT8  **ioPtr,
	ISO_UINT16 iField)
{
	ISO_ERR    err = kISO_ERR_NONE;
	ISO_UINT8 *tmpPtr = *ioPtr;

	switch (iVarLenType)
	{
	case kSIPA_ISO8583_FIXED:
		/* do nothing */
		break;
	case kSIPA_ISO8583_LLVAR:
		iActLen %= 100;
		*ioReqLen = iActLen;
        if ((iField == 2) || (iField == 32))
		{
			*tmpPtr++ = output_bcd_byte(iActLen);
		}
        else if ((iField == 35))
        {
            *tmpPtr++ = output_bcd_byte(iActLen-1);
        }
		else
		{
			*tmpPtr++ = output_bcd_byte(iActLen / 2);
		}
		break;
	case kSIPA_ISO8583_LLLVAR:
		iActLen %= 1000;
		*ioReqLen = iActLen;
        if (iField == 48)
        {
            iActLen /= 2;
        }
        *tmpPtr++ = output_bcd_byte(iActLen / 100);
		*tmpPtr++ = output_bcd_byte(iActLen % 100);
		break;
	case kSIPA_ISO8583_LLLLVAR:
		iActLen %= 10000;
		*ioReqLen = iActLen;
		*tmpPtr++ = output_bcd_byte(iActLen / 100);
		*tmpPtr++ = output_bcd_byte(iActLen % 100);
		break;
	default:
		/* [ERROR] unsupported length type */
		err = kISO_ERR_OTHER;
	} /* end-switch */

	*ioPtr = tmpPtr;

	return err;
}

/******************************************************************************/

// determines variable length element
static ISO_ERR _SIPA_VarLen_Get ( const ISO_UINT8 **ioPtr,
			               ISO_UINT8         iVarLenDigits,
				           ISO_UINT16        iMaxValue,
				           ISO_UINT16       *oLen )
{
	ISO_ERR    err    = kISO_ERR_NONE;
	ISO_UINT8 *tmpPtr = (ISO_UINT8*)*ioPtr;

	/* init outputs */
	*oLen = iMaxValue;

	if ( kSIPA_ISO8583_FIXED != iVarLenDigits )
	{
		*oLen = 0;

		if ( iVarLenDigits % 2 )
			iVarLenDigits++;

		while ( iVarLenDigits > 0 )
		{
			*oLen = (*oLen * 100) +
					((((int)(*tmpPtr) >> 4) & 0xf) * 10) +
					((int)(*tmpPtr) & 0xf);
			iVarLenDigits -= 2;
			tmpPtr++;
		} /* end-while */

		/* limit if exceeds max */
		*oLen = isoMIN(iMaxValue,(*oLen));
		//*oLen = isoMIN(iMaxValue, (*oLen * 2));
	}

	*ioPtr = tmpPtr;

	return err;
}
static ISO_ERR _SIPA_VarLen_Geti(const ISO_UINT8 **ioPtr,
	ISO_UINT8         iVarLenDigits,
	ISO_UINT16        iMaxValue,
	ISO_UINT16       *oLen,
	ISO_UINT16		iField)
{
	ISO_ERR    err = kISO_ERR_NONE;
	ISO_UINT8 *tmpPtr = (ISO_UINT8*)*ioPtr;

	/* init outputs */
	*oLen = iMaxValue;

	if (kSIPA_ISO8583_FIXED != iVarLenDigits)
	{
		*oLen = 0;

		if (iVarLenDigits % 2)
                iVarLenDigits++;

		while (iVarLenDigits > 0)
		{
			*oLen = (*oLen * 100) +
				((((int)(*tmpPtr) >> 4) & 0xf) * 10) +
				((int)(*tmpPtr) & 0xf);
			iVarLenDigits -= 2;
			tmpPtr++;
		} /* end-while */

        /* limit if exceeds max */
        if ((iField == 48)) // || (iField == 61) || (iField == 62))
        {
            *oLen = isoMIN(iMaxValue, (*oLen * 2));
        }
        else
		{
			*oLen = isoMIN(iMaxValue, (*oLen));
		}
	}

	*ioPtr = tmpPtr;

	return err;
}

/******************************************************************************/
