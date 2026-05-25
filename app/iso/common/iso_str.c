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

#include "iso_str.h"
/******************************************************************************/

ISO_CHAR kISO_STR_EmptyStr[1] = {kISO_ASCII_NULL};

/******************************************************************************/

/* unescapes the specified string (ie modifies the passed data)               */
/* discards any occurances or 'iEscCh', if double sequenced escaped character */
/* then discards 1st (e.g. '\\' -> '\')                                       */
/* returns: n/a                                                               */
static void unescape_string ( ISO_CHAR  iEscCh,
							  ISO_CHAR *ioStr );

/******************************************************************************/

ISO_CHAR *ISO_STR_GetEnv ( const ISO_CHAR *iEnvStr )
{
    return (ISO_CHAR*)ISO_STR_SafeStr((void*)getenv((char*)iEnvStr));
}

/******************************************************************************/

int ISO_STR_StrLen ( const ISO_CHAR *iStr )
{
	int len = 0;

	if ( iStr != NULL )
		len = (int)strlen((char*)iStr);

	return len;
}

/******************************************************************************/

int ISO_STR_StrLenExWS ( const ISO_CHAR *iStr )
{
    int len = 0;

    iStr = ISO_STR_SafeStr(iStr);

    while ( *iStr != kISO_ASCII_NULL )
    {
		if ( !ISO_STR_IsWS(*iStr) )
			len++;
        
        iStr++;
    }
    
    return len;
}

/******************************************************************************/

int ISO_STR_StrCmp ( const ISO_CHAR *iStr1,
		    const ISO_CHAR *iStr2,
		    int            iIgnoreCase )
{
	return ISO_STR_StrNCmp(iStr1,iStr2,iIgnoreCase,
						  ISO_MAX(ISO_STR_StrLen(iStr1),ISO_STR_StrLen(iStr2)));
}

/******************************************************************************/

int ISO_STR_StrNCmp ( const ISO_CHAR *iStr1,
		     const ISO_CHAR *iStr2,
		     int            iIgnoreCase,
		     int            iMaxChars )
{
	int retVal = 0;
	int ch1,ch2;
	int charCnt = 0;

	/* ensure we don't have any NULL pointers */
	iStr1 = ISO_STR_SafeStr((ISO_CHAR*)iStr1);
	iStr2 = ISO_STR_SafeStr((ISO_CHAR*)iStr2);

	while ( charCnt <= iMaxChars )
	{
		if ( !(*iStr1) && !(*iStr2) )
		{
			/* reached end of both strings */
			retVal = 0;
			break;
		}
		else if ( !(*iStr1) )
		{
			/* reached end of str1 */
			retVal = -1;
			break;
		}
		else if ( !(*iStr2) )
		{
			/* reach end of str2 */
			retVal = 1;
			break;
		}
		else /* perform character level compare */
		{
			/* get current characters */
			if ( iIgnoreCase )
			{
				ch1 = toupper((int)*iStr1);
				ch2 = toupper((int)*iStr2);
			}
			else
			{
				ch1 = (int)*iStr1;
				ch2 = (int)*iStr2;
			}

			if ( ch1 < ch2 )
			{
				retVal = -1;
				break;
			}
			else if ( ch1 > ch2 )
			{
				retVal = 1;
				break;
			}
		}

		iStr1++;
		iStr2++;
		charCnt++;
	} /* end-while */

	return retVal;
}

/******************************************************************************/

void ISO_STR_StrCpy ( ISO_CHAR       *ioToPtr,
		     const ISO_CHAR *iFromPtr,
		     int            iMaxChars )
{
	if ( iFromPtr == NULL ) /* have NULL */
	{
		ioToPtr[0] = kISO_ASCII_NULL;
	}
	else if ( ISO_STR_StrLen(iFromPtr) <= iMaxChars ) /* within length */
	{
		/* simple string copy */
		(void)strcpy((char*)ioToPtr, (char*)iFromPtr);
	}
	else /* too long - so chop */
	{
		/* chop - add null */
		ISO_MEM_memcpy(ioToPtr,iFromPtr,iMaxChars);
		ioToPtr[iMaxChars] = kISO_ASCII_NULL;
	}

	return;
}

/******************************************************************************/

ISO_ERR ISO_STR_StrDup ( const ISO_CHAR  *iStr, ISO_CHAR       **oStr )
{
	return ISO_STR_StrNDup(iStr,ISO_STR_StrLen(iStr),oStr);
}

/******************************************************************************/

ISO_ERR ISO_STR_StrNDup ( const ISO_CHAR  *iStr,
			ISO_UINT32       iMaxChars,
			ISO_CHAR        **oStr )
{
	ISO_ERR err = kISO_ERR_NONE;

	/* init outputs */
	*oStr = NULL;

	if ( NULL == iStr )
	{
		err = kISO_ERR_OTHER;
	}
	else if (err == ISO_MEM_malloc(iMaxChars+1,(void**)oStr))
	{
		/* error - do nothing */
	}
	else
	{
		ISO_STR_StrCpy(*oStr,iStr,iMaxChars);
	}

	return err;
}

/******************************************************************************/

ISO_ERR ISO_STR_StrCat ( const ISO_CHAR  *iStr1,
		       const ISO_CHAR  *iStr2,
		       ISO_CHAR       **oStr )
{
	ISO_ERR err     = kISO_ERR_NONE;
	int    str1len = 0;
	int    str2len = 0;

	/* init outputs */
	*oStr = NULL;

	/* ensure inputs are valid */
	iStr1 = ISO_STR_SafeStr(iStr1);
	iStr2 = ISO_STR_SafeStr(iStr2);

	/* determine string lengths */
	str1len = ISO_STR_StrLen(iStr1);
	str2len = ISO_STR_StrLen(iStr2);

	/* allocate memory for combined string */
	err = ISO_MEM_malloc(str1len+str2len+1,(void**)oStr);

	if ( !err )
	{
		ISO_MEM_memcpy(oStr        ,iStr1,str1len);
		ISO_MEM_memcpy(oStr+str1len,iStr2,str2len);
		oStr[str1len+str2len] = kISO_ASCII_NULL;
	}

	return err;
}

/******************************************************************************/

void ISO_STR_LTrim ( ISO_CHAR *ioStr, ISO_CHAR  iTrimCh )
{
	ISO_CHAR *ptr = NULL;

	/* ensure 'str' is not null */
	ioStr = ISO_STR_SafeStr(ioStr);

	/* get pointer to start of string */
	ptr = ioStr;

	/* move past leading trim characters */
	while ( *ptr == iTrimCh )
		ptr++;

	/* shift characters back */
	if ( ptr > ioStr )
	{
		ISO_CHAR *ptr2 = ioStr;

		while ( *ptr != kISO_ASCII_NULL )
			*ptr2++ = *ptr++;

		/* null terminate */
		*ptr2 = kISO_ASCII_NULL;
	}

	return;
}

/******************************************************************************/

void ISO_STR_RTrim ( ISO_CHAR *ioStr, ISO_CHAR  iTrimCh )
{
	ISO_CHAR *ptr = NULL;

	/* ensure 'str' is not null */
	ioStr = ISO_STR_SafeStr(ioStr);

	/* get pointer to end of string */
	ptr = ioStr + ISO_STR_StrLen(ioStr);

	while ( ptr > ioStr )
	{
		--ptr;

		if ( *ptr == iTrimCh )
			*ptr = kISO_ASCII_NULL;
		else
			break;
	}

	return;
}

/******************************************************************************/

void ISO_STR_ToUpper ( ISO_CHAR *ioStr )
{
	if ( ioStr != NULL )
	{
		while ( *ioStr++ != kISO_ASCII_NULL )
		{
			*ioStr = (ISO_CHAR)toupper((int)*ioStr);
		}
	}

	return;
}

/******************************************************************************/

ISO_CHAR *ISO_STR_SkipWS ( const ISO_CHAR *iStr )
{
	ISO_CHAR *ptr = (ISO_CHAR*)iStr;

	while ( ISO_STR_IsWS(*ptr) )
		ptr++;

	return ptr;
}

/******************************************************************************/

int ISO_STR_IsNumeric ( const ISO_CHAR *iStr )
{
	int ok = 0; /* assume NO */

	if ( iStr != NULL )
	{
		ok = 1;

		while ( (*iStr != kISO_ASCII_NULL) && ok )
		{
			if ( !((*iStr  >=  '0') && (*iStr <= '9')) )
				ok = 0;

			iStr++; /* moved here to satisfy lint */
		} /* end-while */
	} /* end-if */

	return ok;
}

/******************************************************************************/

int ISO_STR_Validate ( const ISO_CHAR *iStr,
                      int            iMinLen,
		      int            iMaxLen,
		      const ISO_CHAR *iValidChars )
{
	int ok = 0; /* default to invalid */
	int i;

	if ( iStr != NULL )
	{
		ok = 1;

		/* check minimum length */
		if ( (iMinLen != -1) && ((int)ISO_STR_StrLen(iStr) < iMinLen) )
			ok = 0;

		/* check maximum length */
		if ( ok && (iMaxLen != -1) && ((int)ISO_STR_StrLen(iStr) > iMaxLen) )
			ok = 0;

		if ( ok && (iValidChars != NULL) )
		{
			/* validate contents */
			for ( i=0 ; (i<(int)ISO_STR_StrLen(iStr)) && ok ; i++ )
				if ( ISO_STR_StrChr((char*)iValidChars,(int)(iStr[i])) == NULL )
					ok = 0;
		}
	}

	return ok;
}

/******************************************************************************/

int ISO_STR_Contains ( const ISO_CHAR *iStr, const ISO_CHAR *iContains )
{
	int ret = 0; /* assume No */

	if ( (iStr != NULL) && (iContains != NULL) )
	{
		while ( *iStr != kISO_ASCII_NULL )
		{
			if ( ISO_STR_StrChr((char*)iContains,(int)(*iStr)) != NULL )
			{
				ret = 1;
				break;
			}

			iStr++;
		} /* end-while */
	}

	return ret;
}

/******************************************************************************/

ISO_ERR ISO_STR_EncapsulateStr ( const ISO_CHAR  *iStr,
                               ISO_CHAR         iEncapChar,
                               ISO_CHAR       **oStr )
{
	ISO_ERR   err    = kISO_ERR_NONE;
	ISO_CHAR *bufPtr = NULL;

	/* init outputs */
	*oStr = NULL;

	/* allocate working buffer (NB (Length(iStr)*2)+2+1 ) */
	err = ISO_MEM_malloc((ISO_STR_StrLen(iStr)*2)+2+1,(void**)(&bufPtr));

	if ( !err )
	{
		ISO_CHAR *readPtr  = (ISO_CHAR*)iStr;
		ISO_CHAR *writePtr = (ISO_CHAR*)bufPtr;

		writePtr[0]  = iEncapChar;
		writePtr    += 1;

		/* escape/copy the string */
		/* NB we only escape characters matching the encapsulator */
		while ( kISO_ASCII_NULL != *readPtr )
		{
			if ( iEncapChar == *readPtr )
			{
				/* encapsulator - so ESCAPE */
				writePtr[0] = kISO_ASCII_BACKSLASH;
				writePtr[1] = iEncapChar;
				writePtr += 2;
			}
			else if ( kISO_ASCII_BACKSLASH == *readPtr )
			{
				/* escape character - so DOUBLE */
				writePtr[0] = kISO_ASCII_BACKSLASH;
				writePtr[1] = kISO_ASCII_BACKSLASH;
				writePtr += 2;
			}
			else
			{
				/* normal character */
				writePtr[0] = readPtr[0];
				writePtr++;
			}

			readPtr++;
		} /* end-while */

		writePtr[0]  = iEncapChar;
		writePtr[1]  = kISO_ASCII_NULL;
		writePtr    += 2;

		/* allocate exact string for caller */
		err = ISO_STR_StrDup(bufPtr,oStr);
	}

	/* free temp memory */
	ISO_MEM_free(bufPtr);

	return err;
}

/******************************************************************************/

ISO_ERR ISO_STR_GetEncapsulatedStr ( const ISO_CHAR  *iStr,
                                   ISO_CHAR         iEncapChar,
                                   ISO_CHAR       **oDataStr,
                                   ISO_CHAR       **oNextPtr )
{
	ISO_ERR   err      = kISO_ERR_NONE;
	ISO_CHAR *startPtr = (ISO_CHAR*)iStr;

	/* init outputs */
	*oDataStr = NULL;
	*oNextPtr = (ISO_CHAR*)iStr;

	/* proceed only if 1st character matches 'encapsulator' */
	if ( *startPtr != iEncapChar ) /* doesn't match */
	{
		/* (error) doesn't start with encapsulator */
		err = kISO_ERR_OTHER;
	}
	else /* does match */
	{
		ISO_CHAR *endPtr = startPtr + 1;

		/* determine end of encapsulated string               */
		/* NB 'endPtr' will point to terminating encapsulator */
		while ( 1 )
		{
			if ( *endPtr == kISO_ASCII_NULL ) /* unexpected end */
			{
				err = kISO_ERR_OTHER;
				break;
			}
			else if ( kISO_ASCII_BACKSLASH == *endPtr ) /* escape sequence (start) */
			{
				/* NB we don't care about decoding the escape, we just want */
				/*    to move past it and continue processing               */

				endPtr++; /* move past escape start */

				if ( *endPtr == kISO_ASCII_NULL ) /* unexpected end (during escape) */
				{
					err = kISO_ERR_OTHER;
					break;
				}

				endPtr++; /* move past escape item */
			}
			else if ( *endPtr == iEncapChar ) /* end found */
			{
				break;
			}
			else /* move to next character */
			{
				endPtr++;
			}
		} /* end-while */

		if ( !err )
		{
			/* copy contents (pre-escaping) of encapsulated string */
			err = ISO_STR_StrNDup(startPtr+1,endPtr-startPtr-1,oDataStr);

			if ( !err )
			{
				/* move past encapsulated string (for caller) */
				*oNextPtr = endPtr + 1;

				/* process escape sequences within the string */
				unescape_string(kISO_ASCII_BACKSLASH,*oDataStr);
			}
		}
	}

	/* cleanup - on error */
	if ( err )
	{
		/* free/init data string */
		ISO_MEM_free(*oDataStr);
		/* indicate start as next character */
		*oNextPtr = (ISO_CHAR*)iStr;
	}

	return err;
}

/******************************************************************************/

ISO_CHAR *ISO_STR_ReadToBuffer ( const ISO_CHAR *iStr,
                               const ISO_CHAR *iValidChars,
                               int            iBufferSize,
                               ISO_CHAR       *oBuffer )
{
	ISO_CHAR *readPtr   = (ISO_CHAR*)iStr;
	int      charsRead = 0;

	while ( (kISO_ASCII_NULL != *readPtr) &&
		    (ISO_STR_StrChr((char*)iValidChars,(int)(*readPtr)) != NULL) &&
		    (charsRead < iBufferSize) )
	{
		*oBuffer = *readPtr;

		charsRead++;
		oBuffer++;
		readPtr++;
	} /* end-while */

	*oBuffer = kISO_ASCII_NULL;

	return readPtr;
}

/******************************************************************************/

static void unescape_string ( ISO_CHAR  iEscCh, ISO_CHAR *ioStr )
{
	ISO_CHAR *readPtr  = ioStr;
	ISO_CHAR *writePtr = ioStr;

	/* until end of string */
	while ( *readPtr != kISO_ASCII_NULL )
	{
		if ( kISO_ASCII_BACKSLASH == *readPtr ) /* escape start */
		{
			/* move past escape start */
			readPtr++;
		}

		*writePtr = *readPtr;
		readPtr++;
		writePtr++;
	} /* end-while */

	/* null terminate */
	*writePtr = kISO_ASCII_NULL;

	return;
}

/******************************************************************************/
