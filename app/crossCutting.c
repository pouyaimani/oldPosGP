/*
 ============================================================================
  crossCutting.c
  Created on: Aug 29, 2024
  Author: Mo
 ============================================================================
 */
/**************************************************************************************/
#include "crossCutting.h"
#include "messages.h"
#include "business_common.h"
#include "business_pna.h"
#include "display.h"
#include "print.h"
#include "libUi.h"
//#include "rsa.h"
/**************************************************************************************/
char* getFileNameFromPath(char* path)
{
    if( path == NULL )
        return NULL;

    char * pFileName = path;
    for( char * pCur = path; *pCur != '\0'; pCur++)
    {
        if( *pCur == '/' || *pCur == '\\' )
            pFileName = pCur+1;
    }
    
    return pFileName;
}
void pubDebugPrint(const char *file, const char *func, const int line, const char *fmt, ...)
{
#if defined DEBUG_MODE
    int     iMaxlen, icount;

    va_list ap;
    char buffer[2048] = {0};
    unsigned short len = 0;
	int dt[6] = { 0 };
	char dateTime[24] = { 0 };

	dtGetSystemDateTime(dt);
	sprintf(dateTime, "%02d-%02d-%02d %02d:%02d:%02d", dt[0], dt[1], dt[2], dt[3], dt[4], dt[5]);
    snprintf(buffer+len, sizeof(buffer)-len, "[%s][%s][%s](%d):", dateTime, getFileNameFromPath(file), func, line);
    len = strlen(buffer);

    va_start(ap, fmt);
    vsnprintf(buffer+len, sizeof(buffer)-len, fmt, ap);
    va_end(ap);
    len = strlen(buffer);

    snprintf(buffer+len, sizeof(buffer)-len,"\r\n");
    len = strlen(buffer);
    len = (len>sizeof(buffer))? sizeof(buffer) : len;
    buffer[len]=0;

    LOG_D("%s", buffer);

#endif
}
void pubDebugPrintHex(const char *file, const char *func, const int line, unsigned char *psData, int iDatalen, const char *fmt, ...)
{
#if defined DEBUG_MODE
    int     iMaxlen, icount;

    va_list ap;
    char buffer[2048] = {0};
	char temp[3+1] = {0};
    unsigned short len = 0;
	int dt[6] = { 0 };
	char dateTime[24] = { 0 };

	dtGetSystemDateTime(dt);
	sprintf(dateTime, "%02d-%02d-%02d %02d:%02d:%02d", dt[0], dt[1], dt[2], dt[3], dt[4], dt[5]);
    snprintf(buffer+len, sizeof(buffer)-len, "[%s][%s][%s](%d):", dateTime, getFileNameFromPath(file), func, line);
    len = strlen(buffer);

    va_start(ap, fmt);
    vsnprintf(buffer+len, sizeof(buffer)-len, fmt, ap);
    va_end(ap);
    len = strlen(buffer);

    snprintf(buffer+len, sizeof(buffer)-len,"\r\n");
    len = strlen(buffer);
    len = (len>sizeof(buffer))? sizeof(buffer) : len;
    buffer[len]=0;

    LOG_D("%s", buffer);


    if (iDatalen == 0)
    {
        printf("[NULL]\r\n");
        return;
    }

    memset (buffer, 0x00, sizeof(buffer));
    // while(iDatalen>0)
    // {
    //     memset(buffer, 0, sizeof(buffer));
    //     // iMaxlen = sizeof(buffer)/3 - 3;
    //     // if (iDatalen <= iMaxlen)   // Single output length
    //     // {
    //     //     iMaxlen = iDatalen;
    //     // }

    //     for (icount=0; icount<iMaxlen; icount++)
    //     {
    //         sprintf(&buffer[icount*3],"%02x ",(unsigned char)psData[icount]);
    //     }

    //     iDatalen -= iMaxlen;
    //     psData += iMaxlen;

    //     strcat(buffer,"\r\n");        // According to the output type, whether to add ??\r\n" or not to avoid displaying black??

    //     // Output debugging information----
    //     LOG_D("%s", buffer);

	// }

	memset(buffer, 0, sizeof(buffer));
	for (icount=0; icount<200; icount++)
	{
		sprintf(temp, "%02X", (unsigned char)psData[icount]);
		strcat(buffer, temp);
		//LOG_D("%d)%s", icount, buffer);
	}
	LOG_D("1.%s", buffer);
	memset(buffer, 0, sizeof(buffer));
	for (icount=200; icount<=iDatalen; icount++)
	{
		sprintf(temp, "%02X", (unsigned char)psData[icount]);
		strcat(buffer, temp);
		//LOG_D("%d)%s", icount, buffer);
	}
	LOG_D("2.%s", buffer);

#endif
}
//=================================================================================================
int pubReadSerialNo(char *serialNo, int len)
{
	if (strlen(CHANGE_SERIAL) > 0)
		strcpy(serialNo, CHANGE_SERIAL);
	else
		return sysReadSn(serialNo, len);
	return 0;
}
//=================================================================================================
void pubRestart(void)
{
	// ToDo : Close Thread 
    //drawPageIdC(215/*Turn Off*/, 313/*Exiting...*/, RED_COLOR, FILE_BACK_EMPTY, 0);
	createPageGeneric(BACKEMPTY, 215, 313, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
    sysReboot();
}
void pubPowerOff(void)
{
	// ToDo : Close Thread
    //sysSleep(500);
    sysPowerOff();
}



int pubDealPowerOff(void)
{
	int result = 0;
	sysBeep();
	result = createPageGeneric(BACKBUTTON, 215, 53, -1, "", "", "", INPUT_TIMEOUT, NULL);
	//result = drawPageIdC(215/*Turn Off*/, 53/*Want to Exit?*/, RED_COLOR, FILE_BACK_BUTTON, MENU_TIMEOUT);
	if (result == KEY_VALUE_ENTER)
	{
		createPageGeneric(BACKEMPTY, 215, 313, -1, "", "", "", MESSAGE_TIMEOUT, NULL);
		//drawPageIdC(215/*Turn Off*/, 313/*Exiting...*/, RED_COLOR, FILE_BACK_EMPTY, 0);
		pubPowerOff();
	}
	return result;
}
int pubKeyGet(bool forceBeep)
{
	int key = 0;

    key = kbGetKey();
    if (key > 0)
    {
		if ((setting.SoundVolume > 0) || (forceBeep))
    		sysBeep();
    }

    if (key == KEY_VALUE_POWER)
    {
    	key = pubDealPowerOff();
    	if (key != KEY_VALUE_ENTER)
    		//drawSplash();
			createPageGeneric(SPLASH, -1, -1, -1, "", "", "", 0, NULL);

    }

	// Update UI for example StatusBar
	// lv_timer_handler();
	// sysSleep(2);

    return key;
}
//=================================================================================================
int pubCheckLuhnAlgorithm(char *pan)
{
	int result = 0;
	int checkSum = 0;
	int i = 0;
	int sum = 0;
	int checkDigit = pan[15]-'0';

	for (i=0; i<15; i++)
	{

		int digit = pan[i]-'0';   		// Char to number
		if  (!(i & 1))  				// Digit 1, 3, 5 not 0, 2, 4 - "even digits" starting at 1
		{
			if  ((digit <<= 1) >= 10) 	//  Double it, check >= 10
			{
				digit -= 9;           	//  Same as summing the digits
			}
		}
		sum += digit;
	}

	checkSum = sum % 10;
	if (checkSum != 0)
		checkSum = 10 - checkSum;

	result = (checkSum == checkDigit);
	TraceTxt("&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&");
	TraceTxt(" result { %d }", result);
	TraceTxt("&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&");

	return result;
}
void pubPadRight(char *unpadded, int unpadlength, int len, char *padded, char p)
{
	int j = 0, i;
	for (i = 0; i < unpadlength; i++)
	{
		padded[i] = unpadded[j++];
	}
	for (i = unpadlength; i < len; i++)
	{
		padded[i] = p;
	}
	padded[len] = '\0';
}
void pubPadLeft(char *unpadded, int unpadlength, int len, char *padded, char p)
{
	int j = 0, i;

	for (i = 0; i < (len - unpadlength); i++)
		padded[i] = p;
	for (i = (len - unpadlength); i < len; i++)
	{
		padded[i] = unpadded[j++];
	}
	padded[len] = '\0';
}
int pubRemoveLeadingZero(const char* input, char* output)
{
	int counter = 0;
	int len = 0;

	len = strlen(input);
	while (*input == '0')
	{
		counter++;
		input++;
	}
	memcpy(output, input, len - counter);
	return counter;
}
void pubRemoveIpAddressLeadingZero(char* str, int len, char* res)
{
	char temp[32] = { 0 };
	const char s[2] = ".";
	char t[8] = { 0 };
	char* token;
	char ip[32] = { 0 };
	char input[32] = { 0 };

	memcpy(input, str, len);

//	TraceTxt("================> input[%s]len[%d] <================", input, len);

	token = strtok(input, s);
	while (token != NULL)
	{
		memset(temp, 0x00, sizeof(temp));
		memset(t, 0x00, sizeof(t));
		strcpy(t, token);
		pubRemoveLeadingZero(t, temp);
		strcat(ip, temp);
		strcat(ip, ".");

//		TraceTxt("================> token[%s]ip[%s] <================", token, ip);

		token = strtok(NULL, s);
	}
	if (strlen(ip) > 0)
	{
		memcpy(res, ip, strlen(ip) - 1);
		res[strlen(ip) - 1] = '\0';
	}
	else
	{
		memcpy(res, input, len);
	}
//	TraceTxt("================> ip[%s]res[%s] <================", ip, res);
}
void pubBytesToHexString(unsigned char* bytes, size_t buflen, char* retval)
{
	int i = 0;
	for (i = 0; i < buflen; i++)
	{
		sprintf(retval + i * 2, "%2.2X", bytes[i]);
	}
}
void pubXor(unsigned char *src1, unsigned char *src2, int len)
{
	int i = 0;
	for (i = 0; i < len; i++)
		src1[i] ^= src2[i];
}
void pubNumberToString(long long number, char* string)
{
	if (number < 0)
	{
		strcpy(string, "0");
	}
	else if (number < 1000)
	{
		sprintf(string, "%lld", number);
	}
	else
	{
		pubNumberToString(number / 1000, string);
		sprintf(string, "%s,%03lld", string, number % 1000);
	}
}
void pubSplitAmount(char *input, char delim, char *output)
{
    int len = strlen(input);
    int k = 0,j = 0;
    for (size_t i = 0; i < len; i++)
    {
        if(k%3 == 0 && k != 0)
        {
            output[j] = delim;
            j++;
        }
        output[j] = input[len -1 - i];
        j++;
        k++;
    }
    pubReverseStr1(output);
}
void pubCommaSeparatedValue(char *_value, char *commaSeparatedValue)
{
	long long inputValue = convertToLongLong(_value);
	pubNumberToString(inputValue, commaSeparatedValue);
}
void pubGetSeparatedValue(char *orgStr)
{
	long long inputValue = convertToLongLong(orgStr);
	pubNumberToString(inputValue, orgStr);
}
static unsigned char nibbleFromChar(char c)
{
	if (c >= '0' && c <= '9')
		return c - '0';
	if (c >= 'a' && c <= 'f')
		return c - 'a' + 10;
	if (c >= 'A' && c <= 'F')
		return c - 'A' + 10;
	return 255;
}
void pubHexStringToBytes(char *inhex, int len, unsigned char *retval)
{
	unsigned char *p;
	int i;

	p = (unsigned char *) inhex;
	for (i = 0; i < len; i++)
	{
		retval[i] = (nibbleFromChar(*p) << 4) | nibbleFromChar(*(p + 1));
		p += 2;
	}
}
void pubRemoveSpaces(char *str)
{
	int i = 0;
	int count = 0;
	for (i = 0; str[i]; i++)
	{
		if (isdigit(str[i]))
		{
			str[count] = str[i];
			count++;
		}
	}
	str[count] = '\0';
}
void pubRemoveChars(char* str, char c)
{
	char *pr = str, *pw = str;
	while (*pr)
	{
		*pw = *pr++;
		pw += (*pw != c);
	}
	*pw = '\0';
}
int  pubStrStartsWith(char *data, char *subStr, int len2Compare)
{
	char subData[16];

	memset(subData, 0x00, len2Compare + 1);
	memcpy(subData, data + 4, len2Compare);

	if (strcmp(subData, (char*) subStr) == 0)
		return 1;
	else
		return 0;
}
void pubReverseStr2(char *in, int len, char *out)
{
	int i = 0;
	int j = 0;
	for (i=len-1; i>=0; i--)
	{
		out[j] = in[i];
		j++;
	}
}
void pubReverseStr3(char *in, int len, unsigned char *out)
{
	int i = 0;
	int j = 0;
	unsigned char rev[32] = { 0 };

	TraceTxt ("==>> in[%s](%d)", in, len);
	pubHexStringToBytes(in, len, rev);
	TraceExt (rev, len, "rev bytes is ");

	for (i = len-1; i >= 0; i--) {
		out[j] = rev[i];
		j++;
	}
	TraceExt (out, len, "reversed is ");
}
void pubReverseStr1(char *str)
{
    char *temp = NULL;
    int len = strlen(str);

    temp = sdkSysGetMem(len + 1);
    memset(temp, 0, len + 1);
    memcpy(temp, str, len);

    for (size_t i = 0; i < len; i++)
    {
        str[i] = temp[len - 1 - i];
    }    
    sdkSysFreeMem(temp);
}
void pubReverseSeparatedStr(char *in, int len, char separator, char *out)
{
	int i, j, offset;

	j = 0;
	offset = 0;
	j = len;

	for (i = len - 1; i >= 0; i--)
	{
		if ((in[i] == ':') || (in[i] == '/') || (in[i] == '-') || (in[i] == ',')
				|| (in[i] == '.'))
		{

			memcpy(out + offset, in + i + 1, j - i - 1);
			offset += (j - i);
			out[offset - 1] = in[i];

			j = i;
		}

	}
	i++;
	memcpy(out + offset, in, j - i);
	out[len] = '\0';

}
int pubHex2data(unsigned char *data, const unsigned char *hexstring, unsigned int len)
{
	unsigned const char *pos = hexstring;
	char *endptr;
	int count = 0;

	if ((hexstring[0] == '\0') || (strlen((char*) hexstring) % 2))
	{
		//hexstring contains no data or hexstring has an odd length
		return -1;
	}

	for (count = 0; count < len; count++)
	{
		char buf[5];
		memset(buf, 0x00, sizeof(buf));
		buf[0] = '0';
		buf[1] = 'x';
		buf[2] = pos[0];
		buf[3] = pos[1];
		data[count] = strtol(buf, &endptr, 0);
		pos += 2 * sizeof(char);

		if (endptr[0] != '\0')
		{
			//non-hexadecimal character encountered
			return -1;
		}
	}

	return 0;
}
void pubDivision(char dividend[], long divisor, char *quotient, long *remainder)
{
    static char quotientsl[1024];
    long temp=0;
    int i=0,j=0;

    while(dividend[i])
	{
         temp = temp*10 + (dividend[i]-48);
         if(temp<divisor)
		 {
             quotientsl[j++] = 48;
         }
         else
		 {
             quotientsl[j++] = (temp / divisor) + 48;
             temp = temp % divisor;
         }
         i++;
    }

    quotientsl[j] = '\0';
    *remainder = temp;
	strcpy (quotient, quotientsl);
}
void pubMultiply (char a[], char b[], char m[])
{
    static char mul[1024];
    char c[1024];
    char temp[1024];
    int la,lb;
    int i,j,k=0,x=0,y;
    long int r=0;
    long sum = 0;

	la=strlen(a)-1;
    lb=strlen(b)-1;

    for(i=0; i<=la; i++)
	{
		a[i] = a[i] - 48;
    }

    for(i=0; i<=lb; i++)
	{
        b[i] = b[i] - 48;
    }

    for(i=lb; i>=0; i--)
	{
         r=0;
         for(j=la; j>=0; j--)
		 {
             temp[k++] = (b[i]*a[j] + r)%10;
             r = (b[i]*a[j]+r)/10;
         }
         temp[k++] = r;
         x++;
         for(y=0; y<x; y++)
		 {
             temp[k++] = 0;
         }
    }

    k=0;
    r=0;
    for(i=0; i<la+lb+2; i++)
	{
         sum = 0;
         y = 0;
         for(j=1; j<=lb+1; j++)
		 {
             if(i <= la+j)
			 {
                 sum = sum + temp[y+i];
             }
             y += j + la + 1;
         }
         c[k++] = (sum+r) %10;
         r = (sum+r)/10;
    }
    c[k] = r;
    j=0;
    for(i=k-1; i>=0; i--)
	{
         mul[j++] = c[i] + 48;
    }
    mul[j] = '\0';
	strcpy (m, mul);
}
int pubIsAlNum(int ch)
{
	if ((ch >= 0x30) && (ch <= 0x39))
		return 1;
	else
		return 0;
}
void pubFormatPersianNumbers(const char *inputBuffer, char *outputBuffer)
{
	int i = 0;
	int counter = 0;

	for (i = 0; inputBuffer[i]; i++)
	{
		char ch = inputBuffer[i];
		if (pubIsAlNum(ch)) // isdigit
		{
			outputBuffer[counter++] = 0xDB;
			switch (ch)
			{
			case 0x30:
				outputBuffer[counter++] = 0xB0;
				break;
			case 0x31:
				outputBuffer[counter++] = 0xB1;
				break;
			case 0x32:
				outputBuffer[counter++] = 0xB2;
				break;
			case 0x33:
				outputBuffer[counter++] = 0xB3;
				break;
			case 0x34:
				outputBuffer[counter++] = 0xB4;
				break;
			case 0x35:
				outputBuffer[counter++] = 0xB5;
				break;
			case 0x36:
				outputBuffer[counter++] = 0xB6;
				break;
			case 0x37:
				outputBuffer[counter++] = 0xB7;
				break;
			case 0x38:
				outputBuffer[counter++] = 0xB8;
				break;
			case 0x39:
				outputBuffer[counter++] = 0xB9;
				break;
			default:
				break;
			}

		}
		else
		{
			outputBuffer[counter++] = inputBuffer[i];
		}
	}
}
int pubHex2Bin(char* hexData, int hexDataLen, unsigned char* binData, unsigned short binDataLen)
{
    static unsigned char temp[128];
    unsigned short i;
    int counter = 0;

    for(i = 0; i < hexDataLen; i++)
    {
        if((hexData[i] >= '0') && (hexData[i] <= '9'))
        	temp[i] = (unsigned char)(hexData[i] - 48);
        else
            if((hexData[i] >= 'a') && (hexData[i] <= 'f'))
            	temp[i] = (unsigned char)(hexData[i] - 87);
            else
                if((hexData[i] >= 'A') && (hexData[i] <= 'F'))
                	temp[i] = (unsigned char)(hexData[i] - 55);
    }
    for(counter = 0, i = 0; counter < binDataLen; counter++, i += 2)
    	binData[counter] = (unsigned char)((temp[i] << 4) | (temp[i + 1] & 0x0f));

    return counter;
}
int pubAscToBcd(u8 *pbcDest, const char *pasSrc, u32 siSrclen)
{
    u32 i = 0;
    u8 high = 0, low = 0;

    if ((NULL == pasSrc) || (NULL == pbcDest) || (siSrclen < 0))
    {
        
        return SDK_PARA_ERR;
    }

    for (i = 0; i < siSrclen; i++)
    {
        if ((pasSrc[i] < '0') || ((pasSrc[i] > '9') && (pasSrc[i] < 'A')) || ((pasSrc[i] > 'F') && (pasSrc[i] < 'a')) || (pasSrc[i] > 'f'))
        {
            return SDK_PARA_ERR;
        }
    }

    for (i = 0; i < siSrclen; i++)
    {
        
        if ((*(pasSrc + i) >= 0x61) && (*(pasSrc + i) <= 0x66))          
        {
            high = (u8) (*(pasSrc + i) - 0x57);
        }
        else if ((*(pasSrc + i) >= 0x41) && (*(pasSrc + i) <= 0x46))      
        {
            high = (u8) (*(pasSrc + i) - 0x37);
        }
        else if ((*(pasSrc + i) >= 0x30) && (*(pasSrc + i) <= 0x39))      
        {
            high = (u8) (*(pasSrc + i) - 0x30);
        }
        else
        {
            high = 0x00;                                        
        }
        
        i++;

        if (i < siSrclen)
        {
            if ((*(pasSrc + i) >= 0x61) && (*(pasSrc + i) <= 0x66))        
            {
                low = (u8) (*(pasSrc + i) - 0x57);
            }
            else if ((*(pasSrc + i) >= 0x41) && (*(pasSrc + i) <= 0x46)) 
            {
                low = (u8) (*(pasSrc + i) - 0x37);
            }
            else if ((*(pasSrc + i) >= 0x30) && (*(pasSrc + i) <= 0x39))      
            {
                low = (u8) (*(pasSrc + i) - 0x30);
            }
            else
            {
                low = 0x00;                                            
            }
        }
        else
        {
            i--;                                                    
            low = 0x00;                                            
        }
        *(pbcDest + i / 2) = (high << 4) | low;                      
    }

    return (siSrclen + 1) / 2;
}
//=================================================================================================
int u8MiladiMonthDays[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
#define MILADI_BASE_YEAR		1900
#define SHAMSI_BASE_YEAR		1300
//=================================================================================================
void dtGetYear(char* year)
{
	int dt[6] = { 0 };
	dtGetSystemDateTime(dt);
	sprintf(year, "20%02d", dt[0]);
}
long *dtShamsiToMilady(long _in[], long out[])
{
	long jy = _in[0];
	long jm = _in[1];
	long jd = _in[2];
	long sal_a[13];

	jy += 1595;
	out[2] = -355668 + (365 * jy) + (((int)(jy / 33)) * 8) + ((int)(((jy % 33) + 3) / 4)) + jd + ((jm < 7) ? (jm - 1) * 31 : ((jm - 7) * 30) + 186);
	out[0] = 400 * ((int)(out[2] / 146097));
	out[2] %= 146097;
	if (out[2] > 36524)
	{
		out[0] += 100 * ((int)(--out[2] / 36524));
		out[2] %= 36524;
		if (out[2] >= 365)
			out[2]++;
	}
	out[0] += 4 * ((int)(out[2] / 1461));
	out[2] %= 1461;
	if (out[2] > 365)
	{
		out[0] += (int)((out[2] - 1) / 365);
		out[2] = (out[2] - 1) % 365;
	}
	sal_a[0] = 0;	sal_a[1] = 31;	sal_a[2] = ((out[0]%4 == 0 && out[0]%100 != 0) || (out[0]%400 == 0))?29:28;
	sal_a[3] = 31;	sal_a[4] = 30;	sal_a[5] = 31;	sal_a[6] = 30;	sal_a[7] = 31;	sal_a[8] = 31;	sal_a[9] = 30;
	sal_a[10] = 31;	sal_a[11] = 30;	sal_a[12] = 31;
	for (out[2]++, out[1] = 0; out[1] < 13 && out[2] > sal_a[out[1]]; out[1]++)
		out[2] -= sal_a[out[1]];
	return out;
}
long *dtMiladyToShamsi(long _in[], long out[])
{
	long gy = _in[0]+2000;
	long gm = _in[1];
	long gd = _in[2];
	long g_d_m[12] = {0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334};
	TraceTxt("****************** gy[%d]", gy);
	if ((gm < 1) ||
			(gm > 12) ||
			(gd < 1) ||
			(gd > u8MiladiMonthDays[gm - 1]) ||
			(gy < 622) ||
			(gy > 2040) ||
			(gy < MILADI_BASE_YEAR))
	{
		TraceTxt("miladyToShamsi::ERROR");
		return(0);
	}
	TraceTxt("10");
	out[0] = (gm > 2) ? (gy + 1) : gy;
	out[3] = 355666 + (365 * gy) + ((int)((out[0] + 3) / 4)) - ((int)((out[0] + 99) / 100)) + ((int)((out[0] + 399) / 400)) + gd + g_d_m[gm - 1];
	out[0] = -1595 + (33 * ((int)(out[3] / 12053)));
	out[3] %= 12053;
	out[0] += 4 * ((int)(out[3] / 1461));
	out[3] %= 1461;
	TraceTxt("11 out[3] is [%d]", out[3]);
	if (out[3] > 365)
	{
		out[0] += (int)((out[3] - 1) / 365);
		out[3] = (out[3] - 1) % 365;
	}
	if (out[3] < 186)
	{
		out[1]/*jm*/ = 1 + (int)(out[3] / 31);
		out[2]/*jd*/ = 1 + (out[3] % 31);
	}
	else
	{
		out[1]/*jm*/ = 7 + (int)((out[3] - 186) / 30);
		out[2]/*jd*/ = 1 + ((out[3] - 186) % 30);
	}
	TraceTxt("******************");
	return out;
}
void dtGetSystemDateTime(int _output[])
{
	unsigned char rtc[6] = { 0 };
	sysGetSystemTime(rtc); // YYMMDDHHMMSS BCD , 6 Bytes
	
   	// TraceTxt("===============>>>>>>> rtc[%02x][%02x][%02x][%02x][%02x][%02x]", rtc[0], rtc[1], rtc[2], rtc[3], rtc[4], rtc[5]);
	_output[0] = (rtc[0] & 0xF) + (((int)rtc[0] & 0xF0) >> 4)*10;
	_output[1] = (rtc[1] & 0xF) + (((int)rtc[1] & 0xF0) >> 4)*10;
	_output[2] = (rtc[2] & 0xF) + (((int)rtc[2] & 0xF0) >> 4)*10;
	_output[3] = (rtc[3] & 0xF) + (((int)rtc[3] & 0xF0) >> 4)*10;
	_output[4] = (rtc[4] & 0xF) + (((int)rtc[4] & 0xF0) >> 4)*10;
	_output[5] = (rtc[5] & 0xF) + (((int)rtc[5] & 0xF0) >> 4)*10;
	// TraceTxt("===============>>>>>>> output[%02d][%02d][%02d][%02d][%02d][%02d]", _output[0], _output[1], _output[2], _output[3], _output[4], _output[5]);
}
int dtSetSystemDateTime(int _input[])
{
	unsigned char timeStr[7] = { 0 };

	timeStr[0] = (_input[0] / 10) * 16 + (_input[0] % 10);
	timeStr[1] = (_input[1] / 10) * 16 + (_input[1] % 10);
	timeStr[2] = (_input[2] / 10) * 16 + (_input[2] % 10);
	timeStr[3] = (_input[3] / 10) * 16 + (_input[3] % 10);
	timeStr[4] = (_input[4] / 10) * 16 + (_input[4] % 10);
	timeStr[5] = (_input[5] / 10) * 16 + (_input[5] % 10);

	return sdkSysSetRtcTime(timeStr); // SDK_SYS_OK
}
static void getWd(int dt[], char *_weekDay)
{
    struct tm st = 
				{
					.tm_sec = dt[5],
                    .tm_min = dt[4],
                    .tm_hour = dt[3],
                    .tm_mday = dt[2],
                    .tm_mon = dt[1] - 1, // 0-based so 6 is July
                    .tm_year = dt[0] + 2000 - 1900, // 1900 + or -
                    .tm_isdst = 0	
				};
	time_t t = mktime(&st);
	int wd = st.tm_wday;

	switch (wd)
	{
	case 0:
		getUiMessage(22, _weekDay); // Sunday
		break;
	case 1:
		getUiMessage(23, _weekDay); // Monday
		break;
	case 2:
		getUiMessage(24, _weekDay); // Tuesday
		break;
	case 3:
		getUiMessage(25, _weekDay); // Wednesday
		break;
	case 4:
		getUiMessage(26, _weekDay); // Thursday
		break;
	case 5:
		getUiMessage(27, _weekDay); // Friday
		break;
	case 6:
		getUiMessage(21, _weekDay); // Saturday
		break;
	default:
		getUiMessage(147, _weekDay); // Time
		break;
	}
	TraceTxt("weekDay is (%d) [%s]", wd, _weekDay);
	return wd;
}
void dtGetWeekDay(char *_dateTime, char *_weekDay)
{
	char tmp[4+1] = { 0 };
	int dt[6] = { 0 };

	memset (tmp, 0x00, sizeof(tmp));
	memcpy (tmp, _dateTime+0, 2);
	dt[0] = my_atoi(tmp);
	memset (tmp, 0x00, sizeof(tmp));
	memcpy (tmp, _dateTime+2, 2);
	dt[1] = my_atoi(tmp);
	memset (tmp, 0x00, sizeof(tmp));
	memcpy (tmp, _dateTime+4, 2);
	dt[2] = my_atoi(tmp);
	memset (tmp, 0x00, sizeof(tmp));
	memcpy (tmp, _dateTime+6, 2);
	dt[3] = my_atoi(tmp);
	memset (tmp, 0x00, sizeof(tmp));
	memcpy (tmp, _dateTime+8, 2);
	dt[4] = my_atoi(tmp);
	memset (tmp, 0x00, sizeof(tmp));
	memcpy (tmp, _dateTime+10, 2);
	dt[5] = my_atoi(tmp);

	getWd(dt, _weekDay);
}
void dtGetDateTime(char *dateTime)
{
	int dt[6] = { 0 };
	dtGetSystemDateTime(dt);
	sprintf(dateTime, "20%02d%02d%02d%02d%02d%02d", dt[0], dt[1], dt[2], dt[3], dt[4], dt[5]);
}
void dtGetMiladyDateTime(char *date ,char * time)
{
	int dt[6] = { 0 };
	dtGetSystemDateTime(dt);
	sprintf(date, "20%02d%02d%02d", dt[0], dt[1], dt[2]);
	sprintf(date, "%02d%02d%02d", dt[3], dt[4], dt[5]);
}
void dtGetDateTimePersian(char* pdt)
{
	int dt[6] = { 0 };
	long mdt[4] = { 0 };
	long sdt[4] = { 0 };

	dtGetSystemDateTime(dt);

	mdt[0] = dt[0];
	mdt[1] = dt[1];
	mdt[2] = dt[2];
	dtMiladyToShamsi(mdt, sdt);
	sprintf(pdt, "%02d:%02d:%02d-%04ld/%02ld/%02ld", dt[3], dt[4], dt[5], sdt[0], sdt[1], sdt[2]);
}
void dtGetDateTimeWeekDayPersian(char* pdt, char* wd, int mode)
{
	int dt[6] = { 0 };
	long mdt[4] = { 0 };
	long sdt[4] = { 0 };

	dtGetSystemDateTime(dt);
	mdt[0] = dt[0];
	mdt[1] = dt[1];
	mdt[2] = dt[2];
	dtMiladyToShamsi(mdt, sdt);
	getWd(dt, wd);
	sprintf(pdt, "%02ld/%02ld/%02ld-%02d:%02d:%02d", mode == 0 ? sdt[0]-1400 : sdt[0], sdt[1], sdt[2] , dt[3], dt[4], dt[5]);
	TraceTxt ("pdt is [%s]", pdt);
}

void dtGetDateTimeWeekDayPersian2(char* pdt, char* wd, int mode)
{
	int dt[6] = { 0 };
	long mdt[4] = { 0 };
	long sdt[4] = { 0 };

	dtGetSystemDateTime(dt);
	mdt[0] = dt[0];
	mdt[1] = dt[1];
	mdt[2] = dt[2];
	dtMiladyToShamsi(mdt, sdt);
	getWd(dt, wd);
	sprintf(pdt, "%02ld/%02ld/%02ld-%02d:%02d:%02d", sdt[2] , sdt[1], mode == 0 ? sdt[0]-1400 : sdt[0] , dt[3], dt[4], dt[5]);
	TraceTxt ("pdt is [%s]", pdt);
}

void dtExtractDateTime(char *dateTime, char *shamsiDate, int dateOnly)
{
	long mdt[4] = { 0 };
	long sdt[4] = { 0 };
	char tempDate[8];
	int year;

	memset(tempDate, 0x00, sizeof(tempDate));
	memcpy(tempDate, dateTime+0, 4);
	year = my_atoi(tempDate);
	mdt[0] = year;

	memset(tempDate, 0x00, sizeof(tempDate));
	memcpy(tempDate, dateTime+4, 2);
	year = my_atoi(tempDate);
	mdt[1] = year;

	memset(tempDate, 0x00, sizeof(tempDate));
	memcpy(tempDate, dateTime+6, 2);
	year = my_atoi(tempDate);
	mdt[2] = year;

	dtMiladyToShamsi(mdt, sdt);

	if (dateOnly)
	{
		sprintf(shamsiDate, "%04ld/%02ld/%02ld",
				sdt[0], sdt[1], sdt[2]);
	}
	else
	{
		sprintf(shamsiDate, "%04ld/%02ld/%02ld-%c%c:%c%c:%c%c",
				sdt[0], sdt[1], sdt[2],
				dateTime[8], dateTime[9], dateTime[10],
				dateTime[11], dateTime[12], dateTime[13]);
	}
}
void dtExtractTransactionDateTime(char *miladiDateTime/*yyyyMMddHHmmss*/, char *shamsiDateTime, int displayMode)
{
	long sdt[4];
	long mdt[4];
	char tempDate[10];

	memset (mdt, 0x00, sizeof(mdt));

	memset (tempDate, 0x00, sizeof(tempDate));
	memcpy (tempDate, miladiDateTime+2, 2);
	mdt[0] = my_atol(tempDate);
	memset (tempDate, 0x00, sizeof(tempDate));
	memcpy (tempDate, miladiDateTime+4, 2);
	mdt[1] = my_atol(tempDate);
	memset (tempDate, 0x00, sizeof(tempDate));
	memcpy (tempDate, miladiDateTime+6, 2);
	mdt[2] = my_atol(tempDate);

	dtMiladyToShamsi (mdt, sdt);

	if (displayMode == 0)
	{
		sprintf (shamsiDateTime, "%c%c:%c%c:%c%c-%04ld/%02ld/%02ld",
				miladiDateTime[8], miladiDateTime[9], miladiDateTime[10], miladiDateTime[11], miladiDateTime[12], miladiDateTime[13],
				sdt[0], sdt[1], sdt[2]);
	}
	else if (displayMode == 1)
	{
		sprintf (shamsiDateTime, "%04ld/%02ld/%02ld-%c%c:%c%c:%c%c",
				sdt[0], sdt[1], sdt[2],
				miladiDateTime[8], miladiDateTime[9], miladiDateTime[10], miladiDateTime[11], miladiDateTime[12], miladiDateTime[13]);
	}
	else if (displayMode == 2)
	{
		sprintf (shamsiDateTime, "%04ld/%02ld/%02ld", sdt[0], sdt[1], sdt[2]);
	}
	else if (displayMode == 3)
	{
		sprintf (shamsiDateTime, "%c%c:%c%c:%c%c-%02ld/%02ld/%02ld",
				miladiDateTime[12], miladiDateTime[13], miladiDateTime[10], miladiDateTime[11], miladiDateTime[8], miladiDateTime[9],
				sdt[2], sdt[1], sdt[0]-1400);
	}
	else if (displayMode == 4)
	{
		sprintf (shamsiDateTime, "%c%c:%c%c:%c%c-%02ld/%02ld/%04ld",
				miladiDateTime[12], miladiDateTime[13], miladiDateTime[10], miladiDateTime[11], miladiDateTime[8], miladiDateTime[9],
				sdt[2], sdt[1], sdt[0]);
	}
	else if (displayMode == 5)
	{
		sprintf (shamsiDateTime, "%c%c:%c%c:%c%c",
				miladiDateTime[12], miladiDateTime[13], miladiDateTime[10], miladiDateTime[11], miladiDateTime[8], miladiDateTime[9]);
	}
	else if (displayMode == 6)
	{
		sprintf (shamsiDateTime, "%02ld/%02ld-%c%c:%c%c",
				sdt[1], sdt[2], miladiDateTime[8], miladiDateTime[9], miladiDateTime[10], miladiDateTime[11]);
	}

	TraceTxt(">>>> --------------------------------------------------------- <<<<");
	TraceTxt(">>>> TransactionDateTime(%d)::miladiDateTime[%s]shamsiDate[%s] <<<<", displayMode, miladiDateTime, shamsiDateTime);
	TraceTxt(">>>> --------------------------------------------------------- <<<<");
}
void dtExtractMiladiFromShamsi(char *dateTime, int len)
{
	long iShamsi[8] = { 0 };
	long iMiladi[8] = { 0 };
	char temp[8];

	// TraceTxt("++++++++++++ dtExtractMiladiFromShamsi::Shamsi[%s] ++++++++++++", dateTime);

	memset (temp, 0x00, sizeof(temp));
	memcpy (temp, dateTime, 4);
	iShamsi[0] = my_atoi(temp);
	// TraceTxt("Year[%s]", temp);

	memset (temp, 0x00, sizeof(temp));
	memcpy (temp, dateTime+4, 2);
	iShamsi[1] = my_atoi(temp);
	// TraceTxt("Month[%s]", temp);

	memset (temp, 0x00, sizeof(temp));
	memcpy (temp, dateTime+6, 2);
	iShamsi[2] = my_atoi(temp);
	// TraceTxt("Day[%s]", temp);

	memset (temp, 0x00, sizeof(temp));
	memcpy (temp, dateTime+9, 2);
	iShamsi[3] = my_atoi(temp);
	// TraceTxt("Hour[%s]", temp);

	memset (temp, 0x00, sizeof(temp));
	memcpy (temp, dateTime+11, 2);
	iShamsi[4] = my_atoi(temp);
	// TraceTxt("Minute[%s]", temp);

	memset (temp, 0x00, sizeof(temp));
	memcpy (temp, dateTime+13, 2);
	iShamsi[5] = my_atoi(temp);
	// TraceTxt("Second[%s]", temp);

	dtShamsiToMilady(iShamsi, iMiladi);

	memset (dateTime, 0x00, len);
	sprintf(dateTime, "%04ld%02ld%02ld%02ld%02ld%02ld", iMiladi[0], iMiladi[1], iMiladi[2], iShamsi[3], iShamsi[4], iShamsi[5]);
	// TraceTxt("++++++++++++ dtExtractMiladiFromShamsi::Miladi[%s] ++++++++++++", dateTime);

}
//=================================================================================================
int  kbWaitAnyKey(unsigned int timeOutMs)
{
    int32_t key = SDK_KEY_ERR_BASE;
    uint32_t timerNo = 1;
    int y = 187;
    int x1 = 0;
    int x2 = 170;
    int width = 155;
    int height = 50;
    int tpx = 0;
	int tpy = 0;
    int tpRes = tpOpen();
	
	kbFlush();
	tpFlush();
	
    sysTimerSet(timerNo, timeOutMs);
    while (1)
    {
         if (sysTimerCheck(timerNo) <= 0)
        {
			tpClose();
            key = SDK_KEY_ERR_TIMEOUT;
            break;
        }

        key = pubKeyGet(FALSE);
        if (key > 0)
            break;


        tpRes = tpRead(&tpx, &tpy);
        if (SDK_TP_OK != tpRes)
            continue;
        TraceTxt ("tpx[%d] tpy[%d]", tpx, tpy);
        if (tpx > x1 && tpx < x1+width &&
            tpy > y && tpy < y+height)
        {
           	TraceTxt("tpRead::KEY_VALUE_ESC");
            key = KEY_VALUE_ESC;
            break;
        }
        else if (tpx > x2 && tpx < x2+width &&
            tpy > y && tpy < y+height)
        {
           	TraceTxt("tpRead::KEY_VALUE_ENTER");
            key = KEY_VALUE_ENTER;
            break;
        }

    } // while
    tpRes = tpClose();
	
    return key;

}
int  kbWaitKeys(uint32_t waitKeys, unsigned int timeOutMs)
{
    int32_t key = SDK_KEY_ERR_BASE;
    uint32_t timerNo = 1;    
    int y = 187;
    int x1 = 0;
    int x2 = 170;
    int width = 155;
    int height = 50;
    int tpx = 0;
	int tpy = 0;
    int tpRes = tpOpen();
	
	kbFlush();
	tpFlush();
	
    sysTimerSet(timerNo, timeOutMs);
    while (1)
    {
        if (sysTimerCheck(timerNo) <= 0)
        {
			tpClose();
            return SDK_KEY_ERR_TIMEOUT;
        }        

		key = pubKeyGet(FALSE);
        if (0 == key)
        {            

			tpRes = tpRead(&tpx, &tpy);
			if (SDK_TP_OK != tpRes)
				continue;
			TraceTxt ("tpx[%d] tpy[%d]", tpx, tpy);
			if (tpx > x1 && tpx < x1+width && tpy > y && tpy < y+height)
			{
				TraceTxt("tpRead::KEY_VALUE_ESC");
				key = KEY_VALUE_ESC;
				break;
			}
			else if (tpx > x2 && tpx < x2+width && tpy > y && tpy < y+height)
			{
				TraceTxt("tpRead::KEY_VALUE_ENTER");
				key = KEY_VALUE_ENTER;
				break;
			}

		}

		if (0 == key)
        {
            continue;
        }

        if (    (key == KEY_VALUE_0 && (waitKeys & KEY_MASK_0)) || 
                (key == KEY_VALUE_1 && (waitKeys & KEY_MASK_1)) || 
                (key == KEY_VALUE_2 && (waitKeys & KEY_MASK_2)) || 
                (key == KEY_VALUE_3 && (waitKeys & KEY_MASK_3)) || 
                (key == KEY_VALUE_4 && (waitKeys & KEY_MASK_4)) || 
                (key == KEY_VALUE_5 && (waitKeys & KEY_MASK_5)) || 
                (key == KEY_VALUE_6 && (waitKeys & KEY_MASK_6)) || 
                (key == KEY_VALUE_7 && (waitKeys & KEY_MASK_7)) || 
                (key == KEY_VALUE_8 && (waitKeys & KEY_MASK_8)) || 
                (key == KEY_VALUE_9 && (waitKeys & KEY_MASK_9)) || 
                (key == KEY_VALUE_ENTER && (waitKeys & KEY_MASK_ENTER)) || 
                (key == KEY_VALUE_ESC && (waitKeys & KEY_MASK_ESC)) || 
                (key == KEY_VALUE_UP && (waitKeys & KEY_MASK_UP)) || 
                (key == KEY_VALUE_DOWN && (waitKeys & KEY_MASK_DOWN)) || 
                (key == KEY_VALUE_FUNCTION && (waitKeys & KEY_MASK_FUNCTION)) || 
                (key == KEY_VALUE_CLEAR && (waitKeys & KEY_MASK_CLEAR)))
        {
			tpClose();
        	return key;
        }

    }
    tpClose();
    return key;

}
int  kbWaitEnterAndEscKey(unsigned int timeOutMs)
{
	int result = SDK_KEY_ERR_BASE;
	result = kbWaitKeys(KEY_MASK_ENTER|KEY_MASK_ESC, timeOutMs);
	return result;
}
//=================================================================================================
int checkLastTransactionStatus(int *incompleteExists)
{

	int result = 0;
	Transaction tmpTrx;

	// memset (&tmpTrx, 0x00, sizeof(Transaction));
	memcpy (&tmpTrx, &currentTransaction, sizeof(Transaction));
	//----------------------------------------

	memset(&currentTransaction, 0x00, sizeof(Transaction));
	result = pubLoadTempTrx();
	TraceTxt ("[%d] = pubLoadTempTrx(); <<<=================[%d]", result, currentTransaction.sqlTrx.Status);
	if (result == SDK_FILE_OK)
	{
		result = 0;
		if ((currentTransaction.sqlTrx.Status < 100) && (currentTransaction.sqlTrx.Status > 0))
		{
			int cmpBalance = 0;
			int cmpPurchace = 0;
			int cmpBill = 0;
			int cmpVoucher = 0;
			int cmpTopup = 0;
			int cmpBalanceKahroba = 0;
			int cmpRefahiPurchase = 0;
			TransactionType tt = TT_BALANCE;

			if(currentTransaction.sqlTrx.ProcessCode == PRC_KAHROBA_BALANCE_PNA)
			{
				tt = TT_KAHROBA_BALANCE;
			}
			
			char prc[6+1] = { 0 };

			memset (prc, 0x00, sizeof(prc));
			TraceTxt(" @@@@@@@@@checkLastTransactionStatus[There is incomplete Transaction]");
			TraceTrx(currentTransaction.sqlTrx);


			cmpBalance = strcmp(currentTransaction.sqlTrx.ProcessCode, PRC_BALANCE_INQUIRY_PNA);
			cmpPurchace = strcmp(currentTransaction.sqlTrx.ProcessCode, PRC_PURCHASE_PNA);
			cmpBill = strcmp(currentTransaction.sqlTrx.ProcessCode, PRC_BILL_PAYMENT_PNA);
			cmpVoucher = strcmp(currentTransaction.sqlTrx.ProcessCode, PRC_VOUCHER_PNA);
			cmpTopup = strcmp(currentTransaction.sqlTrx.ProcessCode, PRC_TOPUP_PNA);
			cmpBalanceKahroba = strcmp(currentTransaction.sqlTrx.ProcessCode, PRC_KAHROBA_BALANCE_PNA);
			cmpRefahiPurchase = strcmp(currentTransaction.sqlTrx.ProcessCode, PRC_REFAHI_PURCHASE_PNA);


			if (cmpPurchace == 0)
				tt = TT_PURCHASE;
			else if (cmpBill == 0)
				tt = TT_BILL_PAYMENT;
			else if (cmpVoucher == 0)
				tt = TT_VOUCHER;
			else if (cmpTopup == 0)
				tt = TT_TOPUP;
			else if(cmpRefahiPurchase == 0)
				tt = TT_REFAHI_PURCHASE;


			TraceTxt("checkLastTransactionStatus::Status[%d]cmpBalance[%d]cmpPurchace[%d]cmpBillPayment[%d]cmpVoucherPayment[%d]cmpTopupPayment[%d]cmpKahrobaBalance[%d] <==> TransactionType[%d]",
					currentTransaction.sqlTrx.Status, cmpBalance, cmpPurchace, cmpBill, cmpVoucher, cmpTopup, cmpBalanceKahroba, tt);


			if ((currentTransaction.sqlTrx.Status == TS_START) ||
				(currentTransaction.sqlTrx.Status == TS_BUILD_REQUEST))
			{
				result = 100;
				TraceTxt(" @@@@@@@@@INFO::checkLastTransactionStatus[TS_START][TS_BUILD_REQUEST]");
				pubRemoveTempTrx();
			}


			if ((currentTransaction.sqlTrx.Status == TS_REQUEST_SEND) ||
				(currentTransaction.sqlTrx.Status == TS_REQUEST_RECIEVE) ||
				(currentTransaction.sqlTrx.Status == TS_REQUEST_HAVE_NO_RESPONSE) )
			{
				setting.IncompleteTransaction = 2;
				TraceTxt(" @@@@@@@@@HERE=>Status[%d]", currentTransaction.sqlTrx.Status);
				printReverseTicket(&currentTransaction, tt, 1); /////////////////////////////////////
				SetTrxStatus(TS_REQUEST_HAVE_NO_RESPONSE, -1, -1);
				*incompleteExists += 1;
				result = 0;
			}


			if (currentTransaction.sqlTrx.Status == TS_REQUEST_HAVE_RESPONSE)
			{
				TraceTxt(">>>> strlen(currentTransaction.sqlTrx.ResponseCode) is [%d]", strlen(currentTransaction.sqlTrx.ResponseCode));
				if (strlen(currentTransaction.sqlTrx.ResponseCode) == 0)
				{
					setting.IncompleteTransaction = 2;
					printReverseTicket(&currentTransaction, tt, 1); /////////////////////////////////////
					SetTrxStatus(TS_REQUEST_HAVE_NO_RESPONSE, -1, -1);
					*incompleteExists += 1;
					result = 0;
				}
				else
				{
					int res = convertToInt(currentTransaction.sqlTrx.ResponseCode, -1);
					SetTrxStatus(TS_REQUEST_HAVE_RESPONSE, 1, res);
					result = 0;
				}
			}


			if (currentTransaction.sqlTrx.Status == TS_REQUEST_SUCCEED)
			{
				setting.IncompleteTransaction = 1;
				printTransactionTicket(&currentTransaction, tt, 1); //////////////////////////////////////////
				SetTrxStatus(currentTransaction.sqlTrx.Status, -1, -1);
				*incompleteExists += 1;
			}
			if (currentTransaction.sqlTrx.Status == TS_REQUEST_SUCCEED_PRINT)
			{
				*incompleteExists += 1;
				result = doTransaction(TT_APPROVE);
				if (setting.useSsl)
					commCloseSsl();
				commCloseSocket(&sockFd);
			}

			if (currentTransaction.sqlTrx.Status == TS_REQUEST_FAILED)
			{
				setting.IncompleteTransaction = 0;
				printTransactionTicket(&currentTransaction, tt, 1); //////////////////////////////////////////
				SetTrxStatus(TS_REQUEST_FAILED, -1, -1);
				TraceTxt("00001");
				*incompleteExists += 1;
				TraceTxt("00002");
				result = 0;
			}


			if (currentTransaction.sqlTrx.Status == TS_REQUEST_FAILED_PRINT)
			{
				SetTrxStatus(TS_REQUEST_FAILED_PRINT, -1, -1);
				result = 0;
			}


			if (currentTransaction.sqlTrx.Status == TS_REQUEST_REVERSE_PRINT_72H)
			{
				TraceTxt(" @@@@@@@@@checkLastTransactionStatus::TS_REQUEST_REVERSE_PRINT_72H");
				if ((cmpTopup != 0) && (strlen(currentTransaction.sqlTrx.ResponseCode) == 0))
				{
					*incompleteExists += 1;
					TraceTxt(" @@@@@@@@@checkLastTransactionStatus::TS_REQUEST_REVERSE_PRINT_72H::REVERSE");
					result = doTransaction(TT_REVERSE);

					if (setting.useSsl)
						commCloseSsl();
					commCloseSocket(&sockFd);
				}
				else
				{
					setting.IncompleteTransaction = 0;
					TraceTxt(" @@@@@@@@@checkLastTransactionStatus::TS_REQUEST_REVERSE_PRINT_72H::FINALIZE");
					SetTrxStatus(TS_REQUEST_REVERSE_PRINT_72H, -1, -1);
					result = 0;
				}
			}

			//*exists = 1;

		}
		else
		{
			//*exists = 0;

			if (currentTransaction.sqlTrx.Status == 100)
			{
				pubAddTransaction(currentTransaction.sqlTrx);
			}

			result = 0;
			TraceTxt(" @@@@@@@@@INFO::checkLastTransactionStatus[EveryThing is OK]");
			pubRemoveTempTrx();
		}
	}
	else
	{
		//*exists = 0;
		result = 0;
		TraceTxt(" @@@@@@@@@INFO::checkLastTransactionStatus[Empty Database]");
	}

	// memset(&currentTransaction, 0x00, sizeof(Transaction));
	memcpy (&currentTransaction, &tmpTrx, sizeof(Transaction));
	//----------------------------------------

	return result;
}
int checkLastTransactionStatusEmpty(void) 
{
	int status = 0;
	return checkLastTransactionStatus(&status);
}
//=================================================================================================
static int getArabic1256(const unsigned char chi, unsigned char *cho)
{
    unsigned char characterMap[][2] =
    {
    {128,48}, // 0
    {129,49}, // 1
    {130,50}, // 2
    {131,51}, // 3
    {132,52}, // 4
    {133,53}, // 5
    {134,54}, // 6
    {135,55}, // 7
    {136,56}, // 8
    {137,57}, // 9
    {138,161}, // ،
    {139,220}, // -
    {140,191}, // ؟
    {141,194}, // آ
    {142,196}, // ﺋ
    {143,154}, // ء
    {144,199}, // ﺍ
    {145,199}, // ﺎ
    {146,200}, // ﺏ
    {147,200}, // ﺑ
    {148,129}, // ﭖ
    {149,129}, // ﭘ
    {150,202}, // ﺕ
    {151,202}, // ﺗ
    {152,203}, // ﺙ
    {153,203}, // ﺛ
    {154,204}, //ﺝ
    {155,204},// ﺟ
    {156,141},//ﭼ
    {157,141},//ﭼ
    {158,205},//ﺡ
    {159,205},//ﺣ
    {160,206},//ﺥ
    {161,206},//ﺧ
    {162,207},//د
    {163,208},//ذ
    {164,209},//ر
    {165,210},//ز
    {166,142},//ژ
    {167,211},//ﺱ
    {168,211},//ﺳ
    {169,212},//ﺵ
    {170,212},//ﺷ
    {171,213},//ﺹ
    {172,213},//ﺻ
    {173,214},//ﺽ
    {174,214},//ﺿ
    {175,216},//ط
    {224,217},//ظ
    {225,218},//ﻉ
    {226,218},//ﻊ
    {227,218},//ﻌ
    {228,218},//ﻋ
    {229,219},//ﻍ
    {230,219},//ﻎ
    {231,219},//ﻐ
    {232,219},//ﻏ
    {233,221},//ﻑ
    {234,221},//ﻓ
    {235,222},//ﻕ
    {236,222},//ﻗ
    {237,152},//ﮎ
    {238,152},//ﮐ
    {239,144},//ﮒ
    {240,144},//ﮔ
    {241,225},//ﻝ
    {242,225},//ﻻ
    {243,225},//ﻟ
    {244,227},//ﻡ
    {245,227},//ﻣ
    {246,228},//ﻥ
    {247,228},//ﻧ
    {248,230},//و
    {249,229},//ﻩ
    {250,229},//ﻬ
    {251,170},//ﻫ
    {252,236},//ﯽ
    {253,237},//ﯼ
    {254,237},//ﯾ
    {255,160} // فاصله
    };
    int len = LENSTRUCT(characterMap);
    int i = 0;
    int found = 0;

    for (i=0; i<len; i++)
    {
        if (characterMap[i][0] == chi)
        {
            found = 1;
            *cho = characterMap[i][1];
            break;
        }
    }

    return found;
}
static int isCharWithSpaceAfter(unsigned char ch)
{
    unsigned char charsWithSpaceAfter[] = {
                                         146, // ب
                                         148, // پ
                                         150, // ت
                                         152, // ث
                                         154, // ج
                                         156, // چ
                                         158, // ح
                                         160, // خ
                                         167, // س
                                         169, // ش
                                         171, // ص
                                         173, // ض
                                         225, // ع
                                         229, // غ
                                         233, // ف
                                         235, // ق
                                         237, // ک
                                         239, // گ
                                         241, // ل
                                         244, // م
                                         246, // ن
                                         249, // ه
                                         252, //ﯽ
                                         253 // ی
                                     };
    int len = sizeof(charsWithSpaceAfter);
    int i = 0;

    for (i=0; i<len; i++)
    {
        if (ch == charsWithSpaceAfter[i])
            return 1;
    }
    return 0;
}
int pubIranSystemToArabic1256(unsigned char * data, int dataLen, unsigned char * newStringBytes)
{
    int index = 0;
    int i = 0;

    for (i=0; i<dataLen; i++)
    {
        unsigned char charByte = data[i];
        if (charByte < 128)
        {
            newStringBytes[index] = charByte;
        }
        else
        {
            unsigned char cho = 0x00;
            getArabic1256(charByte, &cho);
            newStringBytes[index] = cho;
        }

        // For La in iransystem add L then add 'a' after that
        if (charByte == 242)
        {
            newStringBytes[++index] = 199;
        }

        if ((isCharWithSpaceAfter(charByte) == 1) &&
            (i != dataLen-1))
        {
            newStringBytes[++index] = 32;
        }

        index += 1;
    }
    return index;
}
//=================================================================================================
int pubGetResponseCodeDescription(int responseCode, char* description)
{
	int result = 0;
	char errorCode[128] = { 0 };
	char temp[16] = { 0 };

	if (responseCode >= 0)
		getResponseCode(responseCode, description);
	else if (responseCode < 0)
		getUiMessage(17, description); // Connecting Network Failed

	if (strlen(description) == 0)
		getUiMessage(1, description); // Failed Transaction

	sprintf (temp, "%d", responseCode);
	strcpy (errorCode, " - ");
	strcat (errorCode, temp);
	strcat (description, errorCode);
	TraceTxt("pubGetResponseCodeDescription: description[%s]", description);
	return result;
}
//=================================================================================================
int pubLoadSetting(void)
{
	unsigned int length = sizeof(Setting);
	int result = fileRead(FILE_SETTING, (unsigned char *)&setting, 0, &length);
	TraceTxt ("fileRead [%s](%d) => [%d]]", FILE_SETTING, length, result);
	return result;
}
int pubSaveSetting(void)
{
	int result = fileWrite(FILE_SETTING, (unsigned char *)&setting, sizeof(Setting));
	return result;
}
int pubRemoveSetting(void)
{
	int result = fileDelete(FILE_SETTING);
	return result;
}
int pubLoadConfig(void)
{
	unsigned int length = sizeof(Config);
	int result = fileRead(FILE_CONFIG, (unsigned char *)&config, 0, &length);
	return result;
}
int pubSaveConfig(void)
{
	int result = fileWrite(FILE_CONFIG, (unsigned char *)&config, sizeof(Config));
	return result;
}
int pubRemoveConfig(void)
{
	int result = fileDelete(FILE_CONFIG);
	return result;
}
int pubLoadTurnRow(void)
{
	unsigned int length = sizeof(TurnRow);
	int result = fileRead(FILE_TURNROW, (unsigned char *)&turnRow, 0, &length);
	return result;
}
int pubSaveTurnRow(void)
{
	int result = fileWrite(FILE_TURNROW, (unsigned char *)&turnRow, sizeof(TurnRow));
	return result;
}
int pubResetTurnRow(void)
{
	int result = SDK_OK;
	strcpy (turnRow.BachNo, "000000");
	strcpy (turnRow.StanNo, "000000");
	result = fileWrite(FILE_TURNROW, (unsigned char *)&turnRow, sizeof(TurnRow));
	return result;
}
int pubRemoveIbans(void)
{
	int result = 0;
	result = fileDelete(FILE_IBAN);
	return result;
}
int pubSetIbans(IbanInfo ibanInfo[], int ibanCount, int remove)
{
	int result = 0;
	int i = 0;
	int ibanSize = sizeof(IbanInfo);
	int count = 0;

	if (remove == 1)
		pubRemoveIbans();

	TraceTxt("pubGetIbans::ibanCount[%d]", ibanCount);
	for (i=0; i<ibanCount; i++)
	{
		TraceTxt("pubGetIbans::ibanInfo[%d].iban[%s] ==> len[%d]", i, ibanInfo[i].iban, strlen(ibanInfo[i].iban));
		if (strlen(ibanInfo[i].iban) < 20)
			continue;
		result = fileInsert(FILE_IBAN, (unsigned char *)&ibanInfo[i], count*ibanSize, ibanSize);
		TraceTxt("pubGetIbans::fileInsert(%d)[(%d)@(%d)][%s] : [%d]", i, count, count*ibanSize, ibanInfo[i].iban, result);

		count += 1;
	}

	return SDK_OK;
}
int pubGetIbans(IbanInfo ibanInfo[])
{
	int result = SDK_OK;
	int i = 0;
	unsigned int ibanLen = 0;
	unsigned int fileLen = 0;
	int ibanNum = 0;
	int ibanCount = 0;

	memset (ibanInfo, 0x00, sizeof(IbanInfo)*20);
	ibanCount = 0;

	ibanLen = sizeof(IbanInfo);
	fileLen = fileGetSize(FILE_IBAN);
	if (fileLen <= 0)
	{
		return SDK_ERR;
	}
	ibanNum = fileLen / ibanLen;

	TraceTxt("@@ pubSetIbans::ibanCount[%d]ibanNum[%d] @@", ibanCount, ibanNum);

	for (i=0; i<ibanNum; i++)
	{
		result = fileRead(FILE_IBAN, (unsigned char *)&ibanInfo[i], i*ibanLen, &ibanLen);
		if (result != SDK_FILE_OK)
		{
			continue;
		}
		TraceTxt(">>> pubSetIbans::ibanInfo[%d]iban[%s]bankName[%s]", i, ibanInfo[i].iban, ibanInfo[i].bankName);
		ibanCount += 1;
	}

	return ibanCount;
}
int pubLoadAccountInfo(void)
{
	int result = 0;
	unsigned int len = sizeof(AccountInfo);
	int accountSize = sizeof(AccountInfo);
	int index = 0;
	int fSize = fileGetSize(FILE_ACCOUNTS_INFO);
	int cnt = fSize / accountSize;
	AccountInfo accInfo;

	memset (accountInfo, 0x00, sizeof(AccountInfo)*20);

	TraceTxt("pubLoadAccountInfo::cnt[%d] = fSize[%d] / accountSize[%d",
			cnt, fSize, accountSize);
	for (index=0; index<cnt; index++)
	{
		result = fileRead(FILE_ACCOUNTS_INFO, (unsigned char*)&accInfo, index*accountSize, &len);
		TraceTxt("pubLoadAccountInfo::result[%d]len[%d]accountIndex[%s]accountCaption[%s]",
				result, len, accInfo.accountIndex, accInfo.accountCaption);
		if (result >= 0)
		{
			strcpy (accountInfo[index].accountIndex, accInfo.accountIndex);
			strcpy (accountInfo[index].accountCaption, accInfo.accountCaption);
		}
	}
	return cnt;
}
int pubSaveAccountInfo(AccountInfo accountInfo)
{
	unsigned int length = sizeof(AccountInfo);
	int fileLen = fileGetSize(FILE_ACCOUNTS_INFO);
	int result = fileInsert(FILE_ACCOUNTS_INFO, (unsigned char*)&accountInfo, fileLen, length);
	TraceTxt("pubSaveAccountInfo::fileLen[%d]len(%d) => [%d]",
			fileLen, length, result);
	return result;
}
int pubRemoveAccountInfo(void)
{
	int result = fileDelete(FILE_ACCOUNTS_INFO);
	return result;
}
int pubRemoveShiftFile(void)
{
	return fileDelete(FILE_SHIFTS_INFO);
}
int pubSaveShiftFile(Shift *shift)
{
	unsigned int length = sizeof(Shift);
	int fileLen = fileGetSize(FILE_SHIFTS_INFO);
	int result = fileInsert(FILE_SHIFTS_INFO, (unsigned char*)shift, fileLen, length);
	TraceTxt("fileLen[%d]len(%d) => [%d]", fileLen, length, result);
	return result;
}
int pubReadLastShift(Shift *shift)
{
	int result = SDK_OK;
	unsigned int length = sizeof(Shift);
	int fileLen = fileGetSize(FILE_SHIFTS_INFO);
	if (fileLen >= length)
	{
		int shiftSize = sizeof(struct ST_Shift);
		int offset = fileLen-shiftSize;
		TraceTxt ("-------------- fileLen[%d] shiftSize[%d] offset[%d] --------------", fileLen, shiftSize, offset);
		result = fileRead(FILE_SHIFTS_INFO, (unsigned char*)shift, offset, &length);
		TraceTxt("result(len[%d]) => [%d]", length, result);
	}
	else
	{
		result = SDK_ERR;
		TraceTxt("File not exists!!!");
	}
	return result;
}
int pubReadShift(int id, Shift *shift)
{
	int result = 0;
	unsigned int length = sizeof(Shift);
	int fileLen = fileGetSize(FILE_SHIFTS_INFO);
	int shiftSize = sizeof(struct ST_Shift);
	int cnt = fileLen / shiftSize;
	int i = 0;

	for (i=0; i<cnt; i++)
	{
		Shift tmpShift;

		result = fileRead(FILE_SHIFTS_INFO, (unsigned char*)&tmpShift, i*shiftSize, &length);
		TraceTxt("result [%d]", result);
		if (result == SDK_FILE_OK)
		{
			TraceTxt("tmpShift.shiftId [%d] vs id [%d]", tmpShift.shiftId, id);
			if (tmpShift.shiftId == id)
			{
				memcpy (shift, &tmpShift, sizeof(struct ST_Shift));
				result = 0;
				break;

			} // if (tmpShift.shiftId == id)

			else // ToDo : For JTACT
			{
				result = -1;
			}

		} // fileRead

	} // for (i=0; i<cnt; i++)

	return result;
}
int pubUpdateLastShift(Shift shift)
{
	unsigned int length = sizeof(Shift);
	int fileLen = fileGetSize(FILE_SHIFTS_INFO);
	int shiftSize = sizeof(struct ST_Shift);
	int result = fileInsert(FILE_SHIFTS_INFO, (unsigned char*)&shift, fileLen-shiftSize, length);
	TraceTxt("pubSaveConfig::result(%d) => [%d : %d]", result, fileLen-shiftSize, length);
	return result;
}

lv_color_t getColor(int row, lv_color_t color)
{
	return row%2 == 1 ? FORE_COLOR : color;
}

int pubLoadTempTrx(void)
{
	unsigned int length = sizeof(Transaction);
	int result = fileRead(FILE_TEMP_TRX, (unsigned char *)&currentTransaction, 0, &length);
	return result;
}
int pubSaveTempTrx(void)
{
	int result = 0;
	TraceTxt("setting.sqlTrxId [%d]", setting.sqlTrxId);
	if (setting.sqlTrxId <= 0)
	{
		pubRemoveTransactions();
		currentTransaction.sqlTrx.id = 1;
	}
	else
	{
		currentTransaction.sqlTrx.id = setting.sqlTrxId + 1;
	}
	memset(currentTransaction.PrivateData, 0x00, sizeof(currentTransaction.PrivateData));
	memset (currentTransaction.PinBlock, 0x00, sizeof(currentTransaction.PinBlock));
	// currentTransaction.Track2[16] = 0x00;
	result = fileWrite(FILE_TEMP_TRX, (unsigned char *)&currentTransaction, sizeof(Transaction));
	TraceTxt("currentTransaction.sqlTrx.id[%d]result[%d]", currentTransaction.sqlTrx.id, result);
	return result;
}
int pubRemoveTempTrx(void)
{
	TraceTxt("********** ************************************************ **********");
	TraceTxt("********** pubRemoveTempTrx **********");

	int result = fileDelete(FILE_TEMP_TRX);
	TraceTxt("********** ************************************************ **********");

	return result;
}

int pubAddTransaction(SqlTrx sqlTrx)
{
	int result = 0;
	int trxLen = sizeof(SqlTrx);
	int position = (sqlTrx.id-1) % MAX_TRX_COUNT;
	int offset = position*trxLen;
	char prc[6+1] = { 0 };

	memset (prc, 0x00, sizeof(prc));

	if (strcmp (sqlTrx.ProcessCode, PRC_VOUCHER_PNA) == 0)
		memset(sqlTrx.PaymentId, 0x00, sizeof(sqlTrx.PaymentId));

	result = fileInsert(FILE_TRANSACTIONS, (unsigned char *)&sqlTrx, offset, sizeof(SqlTrx));
	TraceTxt("********** ************************************************ **********");
	TraceTxt("********** sqlTrx.id[%d]position[%d]offset[%d]fileInsert[%d] **********", sqlTrx.id, position, offset, result);
	TraceTxt("********** ************************************************ **********");
	TraceTrx(sqlTrx);

	TraceTxt("Result is: %d", result);

	if (result == SDK_FILE_OK)
	{
		setting.sqlTrxId = sqlTrx.id;
		pubSaveSetting();
	}
	return result;
}
int pubGetTransactionCount(void)
{
	int trxNum = 0;
	int trxLen = sizeof(SqlTrx);
	long fileLen = fileGetSize(FILE_TRANSACTIONS);
	if (fileLen < 0)
		return 0;
	trxNum = fileLen / trxLen;
	TraceTxt(" ********** [%d] = [%d] / [%d] ********** ", trxNum, fileLen, trxLen);
	return trxNum;
}
int pubRemoveTransactions(void)
{
	int result = fileDelete(FILE_TRANSACTIONS);
	setting.sqlTrxId = 0;
	return result;
}
int pubGetLastTransaction(QueryComponents *qc)
{
	int ret = SDK_FILE_EOF;
	int lastId = setting.sqlTrxId-1;
	int trxLen = sizeof(SqlTrx);
	int firstOffset = (lastId % MAX_TRX_COUNT)*trxLen;
	int offset = firstOffset;

	while (lastId >= 0)
	{
		int _break = 0;
		char prc[6+1] = { 0 };
		int result = fileRead(FILE_TRANSACTIONS, (unsigned char *)&qc->sqlTrx, offset, &trxLen);
		TraceTxt("********** trxLen[%d]lastId[%d]offset[%d]fileRead[%d] **********qc->qt[%d]qc->whereClause[%s]", trxLen, lastId, offset, result, qc->qt, qc->whereClause);		
		if ((result != SDK_FILE_OK) || (qc->sqlTrx.id <= 0))
		{
			ret = SDK_FILE_CRCERR;
			break;
		}
		TraceTrx(qc->sqlTrx);

		memset (prc, 0x00, sizeof(prc));

		switch (qc->qt)
		{
		case QT_LAST_ID:
			switch (qc->trxFilter)
			{
			case TF_ALL:
				_break = 1;
				break;
			case TF_PURCHASE:
				if (strcmp (PRC_PURCHASE_PNA, qc->sqlTrx.ProcessCode) == 0)
					_break = 1;
				break;
			case TF_BILL:
				if (strcmp (PRC_BILL_PAYMENT_PNA, qc->sqlTrx.ProcessCode) == 0)
					_break = 1;
				break;
			case TF_TOPUP:
				if (strcmp (PRC_TOPUP_PNA, qc->sqlTrx.ProcessCode) == 0)
					_break = 1;
				break;
			case TF_VOUCHER:
				if (strcmp (PRC_VOUCHER_PNA, qc->sqlTrx.ProcessCode) == 0)
					_break = 1;
				break;
			case TF_CHARGE:
				if ((strcmp (PRC_VOUCHER_PNA, qc->sqlTrx.ProcessCode) == 0) ||
					(strcmp (PRC_TOPUP_PNA, qc->sqlTrx.ProcessCode) == 0))
					_break = 1;
				break;
			case TF_REFAHI_PURCHASE:
				if (strcmp (PRC_REFAHI_PURCHASE_PNA, qc->sqlTrx.ProcessCode) == 0)
					_break = 1;
				break;
			default:
				break;
			}
			break;

		case QT_STAN:
			if (strcmp (qc->whereClause, qc->sqlTrx.STAN) == 0)
				_break = 1;
			break;

		case QT_TRACE:
			if (strcmp (qc->whereClause, qc->sqlTrx.Trace) == 0)
				_break = 1;
			break;

		case QT_RRN:
			if (strcmp (qc->whereClause, qc->sqlTrx.RRN) == 0)
				_break = 1;
			break;

		default:
			break;

		} // switch (qc->qt)

		if (_break == 1)
		{
			ret = SDK_FILE_OK;
			break;
		}

		lastId -= 1;
		offset = (lastId % MAX_TRX_COUNT)*trxLen;
		if (offset == firstOffset)
			break;

	}

	return ret;
}
static char lastDateTime[14+1];
int pubGetTransactions(QueryComponents *qc)
{
	int ret = 0;
	int lastId = setting.sqlTrxId-1;
	int counter = 0;
	unsigned int trxLen = sizeof(SqlTrx);
	int firstOffset = (lastId % MAX_TRX_COUNT)*trxLen;
	int offset = firstOffset;

	strcpy (lastDateTime, "");
	while (lastId >= 0)
	{
		int result = 0;
		char prc[6+1] = { 0 };

		memset (prc, 0x00, sizeof(prc));

		if (pubKeyGet(true) == KEY_VALUE_ESC)
		{
			if (ret > 0)
			printTransactionsDetailLast(qc);
			return ret;
		}
		counter += 1;
		TraceTxt("********** counter[%d]lastId[%d]offset[%d]MAX_TRX_COUNT[%d] **********", counter, lastId, offset, MAX_TRX_COUNT);
		if (counter > MAX_TRX_COUNT)
			break;

		result = fileRead(FILE_TRANSACTIONS, (unsigned char *)&qc->sqlTrx, offset, &trxLen);
		TraceTxt("********** lastId[%d]offset[%d]fileRead[%d] **********qc->qt[%d]qc->whereClause[%s]",
				lastId, offset, result, qc->qt, qc->whereClause);

		if ((result != SDK_FILE_OK) || (qc->sqlTrx.id <= 0))
			break;

		TraceTrx(qc->sqlTrx);

		if (strcmp(qc->sqlTrx.DateTime, qc->fromDt) < 0)
		{
			TraceTxt("Trx dateTime older than Report !!!!");
			break;
		}

		if (strcmp(qc->sqlTrx.ResponseCode, qc->whereClause) != 0)
		{
			lastId -= 1;
			offset = (lastId % MAX_TRX_COUNT)*trxLen;
			if (offset == firstOffset)
				break;
			continue;
		}

		switch (qc->trxFilter)
		{
		case TF_ALL:
			break;
		case TF_PURCHASE:
			if (((strcmp(PRC_PURCHASE_PNA, qc->sqlTrx.ProcessCode) != 0)) &&
				(strcmp(PRC_REFAHI_PURCHASE_PNA, qc->sqlTrx.ProcessCode) != 0))
			{
				lastId -= 1;
				offset = (lastId % MAX_TRX_COUNT) * trxLen;
				if (offset == firstOffset)
					break;
				continue;
			}
			break;
		case TF_REFAHI_PURCHASE:
			if (strcmp(PRC_REFAHI_PURCHASE_PNA, qc->sqlTrx.ProcessCode) != 0)
				{
					lastId -= 1;
					offset = (lastId % MAX_TRX_COUNT) * trxLen;
					if (offset == firstOffset)
						break;
					continue;
				}
			break;
		case TF_BILL:
			if (strcmp (PRC_BILL_PAYMENT_PNA, qc->sqlTrx.ProcessCode) != 0)
			{
				lastId -= 1;
				offset = (lastId % MAX_TRX_COUNT)*trxLen;
				if (offset == firstOffset)
					break;
				continue;
			}
			break;
		case TF_VOUCHER:
			if (strcmp (PRC_VOUCHER_PNA, qc->sqlTrx.ProcessCode) != 0)
			{
				lastId -= 1;
				offset = (lastId % MAX_TRX_COUNT)*trxLen;
				if (offset == firstOffset)
					break;
				continue;
			}
			break;

		case TF_TOPUP:
			if (strcmp (PRC_TOPUP_PNA, qc->sqlTrx.ProcessCode) != 0)
			{
				lastId -= 1;
				offset = (lastId % MAX_TRX_COUNT)*trxLen;
				if (offset == firstOffset)
					break;
				continue;
			}
			break;
		case TF_CHARGE:
			if ((strcmp (PRC_VOUCHER_PNA, qc->sqlTrx.ProcessCode) != 0) &&
				(strcmp (PRC_TOPUP_PNA, qc->sqlTrx.ProcessCode) != 0))
			{
				lastId -= 1;
				offset = (lastId % MAX_TRX_COUNT)*trxLen;
				if (offset == firstOffset)
					break;
				continue;
			}
			break;
		default:
			{
				lastId -= 1;
				offset = (lastId % MAX_TRX_COUNT)*trxLen;
				if (offset == firstOffset)
					break;
				continue;
			}
			break;
		}

		TraceTxt("Counter: [%d]", counter);
		if ((strcmp(qc->sqlTrx.DateTime, qc->fromDt)  >=  0) && (strcmp(qc->sqlTrx.DateTime, qc->toDt) < 0))
		{
			qc->index += 1;
			if (qc->index == 1)
			{
				if (qc->qt == QT_SUMMARY)
					printTransactionsSummaryFirst(qc);
				else if(qc->qt == QT_MICRO)
					printTransactionsMicroFirst(qc);
				else
					printTransactionsDetailFirst(qc);
			}


			if (memcmp(lastDateTime, qc->sqlTrx.DateTime, 6) != 0)
			{
				qc->dateChanged = 1;
				memcpy (lastDateTime, qc->sqlTrx.DateTime, 6);
			}
			else
			{
				qc->dateChanged = 0;
			}
			TraceTxt("~~~~ret [%d]~~~~",ret);
			if (qc->qt == QT_SUMMARY)
				printTransactionsSummaryMiddle(qc);
			else if(qc->qt == QT_DAILY)
				printTransactionsDetailMiddle(qc);
			else
				printTransactionsDetailMicro(qc);

			ret += 1;

		} // if ((strcmp(sqlTrx.DateTime, qc->fromDt)  >=  0) && (strcmp(sqlTrx.DateTime, qc->toDt) < 0))

		lastId -= 1;
		offset = (lastId % MAX_TRX_COUNT)*trxLen;
		if (offset == firstOffset)
			break;

	} // while (lastId >= 0)

	TraceTxt("$$$$$$$$$ count[%d] $$$$$$$$$", ret);

	if (ret > 0)
	{
		TraceTxt("ret [%d]", ret);
		if (qc->qt == QT_SUMMARY)
			printTransactionsSummaryLast(qc);
		else if(qc->qt == QT_DAILY)
			printTransactionsDetailLast(qc);
		else if(qc->qt == QT_MICRO)
		{
			TraceTxt("QT_MICRO");
			printTransactionsMicroLast(qc);
		}
		else
			printTransactionsSummaryLast(qc);


	}

	return ret;
}
int pubGetTotalTransactions(QueryComponents *qc)
{
	int ret = 0;
	int lastId = setting.sqlTrxId-1;
	int trxLen = sizeof(SqlTrx);
	int firstOffset = (lastId % MAX_TRX_COUNT)*trxLen;
	int offset = firstOffset;
	int counter = 0;

	while (lastId >= 0)
	{
		SqlTrx sqlTrx;
		int result = 0;

		memset (&sqlTrx, 0x00, sizeof(SqlTrx));

		counter += 1;
		TraceTxt("********** counter[%d]lastId[%d]offset[%d]MAX_TRX_COUNT[%d] **********", counter, lastId, offset, MAX_TRX_COUNT);
		if (counter > MAX_TRX_COUNT)
			break;

		result = fileRead(FILE_TRANSACTIONS, (unsigned char *)&sqlTrx, offset, &trxLen);
		TraceTxt("********** lastId[%d]offset[%d]fileRead[%d]fromDt[%s]toDt[%s] **********qc->qt[%d]qc->whereClause[%s]",
				lastId, offset, result, qc->fromDt, qc->toDt, qc->qt, qc->whereClause);
		if ((result != SDK_FILE_OK) || (sqlTrx.id <= 0))
			break;
		TraceTrx(sqlTrx);

		if (strcmp(sqlTrx.DateTime, qc->fromDt) < 0)
			break;

		if (strcmp(sqlTrx.ResponseCode, qc->whereClause) != 0)
		{
			lastId -= 1;
			offset = (lastId % MAX_TRX_COUNT)*trxLen;
			if (offset == firstOffset)
				break;
			continue;
		}
		if ((strcmp(sqlTrx.DateTime, qc->fromDt)  >=  0) && (strcmp(sqlTrx.DateTime, qc->toDt) < 0))
		{
			char buf[16] = { 0 };
			long long price = 0;
			char prc[6+1] = { 0 };
			char prcCredit[6 + 1];
			long long priceCredit = { 0 };

			memset (prc, 0x00, sizeof(prc));
			memset (buf, 0x00, sizeof(buf));
			pubRemoveLeadingZero(sqlTrx.Amount, buf);
			price = convertToLongLong(buf);

			if (strcmp(sqlTrx.ProcessCode, PRC_PURCHASE_PNA) == 0)
			{
				qc->trxTotal.purchaseCount += 1;
				qc->trxTotal.purchaseSum += price;
				ret += 1;
			}
			else if (strcmp(sqlTrx.ProcessCode, PRC_REFAHI_PURCHASE_PNA) == 0)
			{
				qc->trxTotal.purchaseCount += 1;
				qc->trxTotal.purchaseSum += price;
				ret += 1;

				memset(prcCredit, 0x00, sizeof(prcCredit));
				memset(buf, 0x00, sizeof(buf));
				pubRemoveLeadingZero(sqlTrx.PaymentId, buf);
				priceCredit = convertToLongLong(buf);

				qc->trxTotal.faraCount += 1;
				qc->trxTotal.faraSum += priceCredit;
				ret += 1;
			}
			else if (strcmp(sqlTrx.ProcessCode, PRC_BILL_PAYMENT_PNA) == 0)
			{
				qc->trxTotal.billPaymentCount += 1;
				qc->trxTotal.billPaymentSum += price;
				ret += 1;
			}
			else if (strcmp(sqlTrx.ProcessCode, PRC_VOUCHER_PNA) == 0)
			{
				qc->trxTotal.voucherCount += 1;
				qc->trxTotal.voucherSum += price;
				ret += 1;
			}
			else if (strcmp(sqlTrx.ProcessCode, PRC_TOPUP_PNA) == 0)
			{
				qc->trxTotal.topupCount += 1;
				qc->trxTotal.topupSum += price;
				ret += 1;
			}

		} // if ((strcmp(sqlTrx.DateTime, qc->fromDt)  >=  0) && (strcmp(sqlTrx.DateTime, qc->toDt) < 0))


		lastId -= 1;
		offset = (lastId % MAX_TRX_COUNT)*trxLen;
		if (offset == firstOffset)
			break;

	} // while (lastId >= 0)

	TraceTxt("$$$$$$$$$ count[%d] $$$$$$$$$", ret);

	if (ret > 0)
	{
		int res = pubShowTransactionsTotal(qc);
		if (res == KEY_VALUE_ENTER)
			printTransactionsTotal(qc);
	}

	return ret;
}
int pubGetTotalTransactionsMicro(QueryComponents *qc)
{
	int ret = 0;
	int lastId = setting.sqlTrxId-1;
	int trxLen = sizeof(SqlTrx);
	int firstOffset = (lastId % MAX_TRX_COUNT)*trxLen;
	int offset = firstOffset;
	int counter = 0;

	while (lastId >= 0)
	{
		SqlTrx sqlTrx;
		int result = 0;

		memset (&sqlTrx, 0x00, sizeof(SqlTrx));

		counter += 1;
		TraceTxt("********** counter[%d]lastId[%d]offset[%d]MAX_TRX_COUNT[%d] **********", counter, lastId, offset, MAX_TRX_COUNT);
		if (counter > MAX_TRX_COUNT)
			break;

		result = fileRead(FILE_TRANSACTIONS, (unsigned char *)&sqlTrx, offset, &trxLen);
		TraceTxt("********** lastId[%d]offset[%d]fileRead[%d]fromDt[%s]toDt[%s] **********qc->qt[%d]qc->whereClause[%s]",
				lastId, offset, result, qc->fromDt, qc->toDt, qc->qt, qc->whereClause);
		if ((result != SDK_FILE_OK) || (sqlTrx.id <= 0))
			break;
		TraceTrx(sqlTrx);

		if (strcmp(sqlTrx.DateTime, qc->fromDt) < 0)
			break;

		if (strcmp(sqlTrx.ResponseCode, qc->whereClause) != 0)
		{
			lastId -= 1;
			offset = (lastId % MAX_TRX_COUNT)*trxLen;
			if (offset == firstOffset)
				break;
			continue;
		}
		if ((strcmp(sqlTrx.DateTime, qc->fromDt)  >=  0) && (strcmp(sqlTrx.DateTime, qc->toDt) < 0))
		{
			char buf[16] = { 0 };
			long long price = 0;
			char prc[6+1] = { 0 };
			char prcCredit[6 + 1];
			long long priceCredit = { 0 };

			memset (prc, 0x00, sizeof(prc));
			memset (buf, 0x00, sizeof(buf));
			pubRemoveLeadingZero(sqlTrx.Amount, buf);
			price = convertToLongLong(buf);

			if (strcmp(sqlTrx.ProcessCode, PRC_PURCHASE_PNA) == 0)
			{
				qc->trxTotal.purchaseCount += 1;
				qc->trxTotal.purchaseSum += price;
				ret += 1;
			}
			else if (strcmp(sqlTrx.ProcessCode, PRC_REFAHI_PURCHASE_PNA) == 0)
			{
				qc->trxTotal.purchaseCount += 1;
				qc->trxTotal.purchaseSum += price;
				ret += 1;

				memset(prcCredit, 0x00, sizeof(prcCredit));
				memset(buf, 0x00, sizeof(buf));
				pubRemoveLeadingZero(sqlTrx.PaymentId, buf);
				priceCredit = convertToLongLong(buf);

				qc->trxTotal.faraCount += 1;
				qc->trxTotal.faraSum += priceCredit;
				ret += 1;
			}
			else if (strcmp(sqlTrx.ProcessCode, PRC_BILL_PAYMENT_PNA) == 0)
			{
				qc->trxTotal.billPaymentCount += 1;
				qc->trxTotal.billPaymentSum += price;
				ret += 1;
			}
			else if (strcmp(sqlTrx.ProcessCode, PRC_VOUCHER_PNA) == 0)
			{
				qc->trxTotal.voucherCount += 1;
				qc->trxTotal.voucherSum += price;
				ret += 1;
			}
			else if (strcmp(sqlTrx.ProcessCode, PRC_TOPUP_PNA) == 0)
			{
				qc->trxTotal.topupCount += 1;
				qc->trxTotal.topupSum += price;
				ret += 1;
			}

		} // if ((strcmp(sqlTrx.DateTime, qc->fromDt)  >=  0) && (strcmp(sqlTrx.DateTime, qc->toDt) < 0))


		lastId -= 1;
		offset = (lastId % MAX_TRX_COUNT)*trxLen;
		if (offset == firstOffset)
			break;

	}
// while (lastId >= 0)



	TraceTxt("$$$$$$$$$ count[%d] $$$$$$$$$", ret);

	if (ret > 0)
	{
		pubGetTransactions(qc);

		//int res = pubShowTransactionsTotal(qc);
		//if (res == KEY_VALUE_ENTER)
		//{

			//printTransactionsMicroFirst(qc);
		//	pubGetTransactions(qc);
			//printTransactionsDetailMicro(qc);
			//printTransactionsMicroLast(qc);

		//}

	}

	return ret;
}

static void trxToString(SqlTrx trx, char *data)
{
	sprintf(data,
			"[[%d]], trx.ProcessCode:%s, trx.STAN:%s, trx.DateTime:%s[%lld], trx.Amount:%s, trx.MaskedPan:%s, trx.ResponseCode:%s, trx.RRN:%s, "
					"trx.BillId:%s, trx.PaymentId:%s, trx.CellphonNumber:%s, trx.companyId:%ld, trx.companyName:%s, trx.Status:%d",
			trx.id, trx.ProcessCode, trx.STAN, trx.DateTime, trx.RawTime, trx.Amount, trx.MaskedPan, trx.ResponseCode, 
			trx.RRN, trx.BillId, trx.PaymentId, trx.CellphonNumber, trx.companyId, trx.companyName, trx.Status);
}
void pubDebugPrintTrx(const char *file, const char *func, const int line, SqlTrx trx)
{
	char trxLog[1024] = { 0 };
	trxToString(trx, trxLog);
	pubDebugPrint(file, func, line, trxLog);
}

static void updateTransaction(void)
{
	int result = 0;
	TraceTxt("^^^");
	result = pubSaveTempTrx();
	TraceTxt("############### updateTransaction::pubSaveTempTrx [%d] ###############", result);
}
static void printTransactionStatus(const char *file, const char *func, const int line, TransactionStatus transactionStatus, TransactionStatus nextTransactionStatus)
{
	char message[128] = { 0 };

	pubDebugPrint(file, func, line, "&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&");
	switch (transactionStatus)
	{
	case TS_START:
		strcpy(message, "TransactionStatus is [TS_START]");
		break;
	case TS_BUILD_REQUEST:
		strcpy(message, "TransactionStatus is [TS_BUILD_REQUEST]");
		break;
	case TS_REQUEST_SEND:
		strcpy(message, "TransactionStatus is [TS_REQUEST_SEND]");
		break;
	case TS_REQUEST_RECIEVE:
		strcpy(message, "TransactionStatus is [TS_REQUEST_RECIEVE]");
		break;
	case TS_REQUEST_HAVE_RESPONSE:
		strcpy(message, "TransactionStatus is [TS_REQUEST_HAVE_RESPONSE]");
		break;
	case TS_REQUEST_SUCCEED:
		strcpy(message, "TransactionStatus is [TS_REQUEST_SUCCEED]");
		break;
	case TS_REQUEST_SUCCEED_PRINT:
		strcpy(message, "TransactionStatus is [TS_REQUEST_SUCCEED_PRINT]");
		break;
	case TS_REQUEST_SUCCEED_FINALIZED:
		strcpy(message, "TransactionStatus is [TS_REQUEST_SUCCEED_FINALIZED]");
		break;

	case TS_REQUEST_FAILED:
		strcpy(message, "TransactionStatus is [TS_REQUEST_FAILED]");
		break;
	case TS_REQUEST_FAILED_PRINT:
		strcpy(message, "TransactionStatus is [TS_REQUEST_FAILED_PRINT]");
		break;
	case TS_REQUEST_FAILED_FINALIZED:
		strcpy(message, "TransactionStatus is [TS_REQUEST_FAILED_FINALIZED]");
		break;

	case TS_REQUEST_HAVE_NO_RESPONSE:
		strcpy(message, "TransactionStatus is [TS_REQUEST_HAVE_NO_RESPONSE]");
		break;
	case TS_REQUEST_REVERSE_PRINT_72H:
		strcpy(message, "TransactionStatus is [TS_REQUEST_REVERSE_PRINT_72H]");
		break;
	case TS_REQUEST_REVERSE_FINALIZED:
		strcpy(message, "TransactionStatus is [TS_REQUEST_REVERSE_FINALIZED]");
		break;

	default:
		break;
	}
	switch (nextTransactionStatus)
	{
	case TS_START:
		strcat(message, " => nextTransactionStatus is [TS_START]");
		break;
	case TS_BUILD_REQUEST:
		strcat(message, " => nextTransactionStatus is [TS_BUILD_REQUEST]");
		break;
	case TS_REQUEST_SEND:
		strcat(message, " => nextTransactionStatus is [TS_REQUEST_SEND]");
		break;
	case TS_REQUEST_RECIEVE:
		strcat(message, " => nextTransactionStatus is [TS_REQUEST_RECIEVE]");
		break;
	case TS_REQUEST_HAVE_RESPONSE:
		strcat(message, " => nextTransactionStatus is [TS_REQUEST_HAVE_RESPONSE]");
		break;
	case TS_REQUEST_SUCCEED:
		strcat(message, " => nextTransactionStatus is [TS_REQUEST_SUCCEED]");
		break;
	case TS_REQUEST_SUCCEED_PRINT:
		strcat(message, " => nextTransactionStatus is [TS_REQUEST_SUCCEED_PRINT]");
		break;
	case TS_REQUEST_SUCCEED_FINALIZED:
		strcat(message, " => nextTransactionStatus is [TS_REQUEST_SUCCEED_FINALIZED]");
		break;

	case TS_REQUEST_FAILED:
		strcat(message, " => nextTransactionStatus is [TS_REQUEST_FAILED]");
		break;
	case TS_REQUEST_FAILED_PRINT:
		strcat(message, " => nextTransactionStatus is [TS_REQUEST_FAILED_PRINT]");
		break;
	case TS_REQUEST_FAILED_FINALIZED:
		strcat(message, " => nextTransactionStatus is [TS_REQUEST_FAILED_FINALIZED]");
		break;

	case TS_REQUEST_HAVE_NO_RESPONSE:
		strcat(message, " => nextTransactionStatus is [TS_REQUEST_HAVE_NO_RESPONSE]");
		break;
	case TS_REQUEST_REVERSE_PRINT_72H:
		strcat(message, " => nextTransactionStatus is [TS_REQUEST_REVERSE_PRINT_72H]");
		break;
	case TS_REQUEST_REVERSE_FINALIZED:
		strcat(message, " => nextTransactionStatus is [TS_REQUEST_REVERSE_FINALIZED]");
		break;

	default:
		break;
	}
	pubDebugPrint(file, func, line, "&&& [%s]&&&", message);
	pubDebugPrint(file, func, line, "&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&");
}
void pubUpdateTransactionStatus(const char *file, const char *func, const int line, TransactionStatus transactionStatus, int receive, int response)
{
	TraceTxt("transactionStatus [%d]", transactionStatus);
	switch (transactionStatus)
	{
	case TS_START:
		currentTransaction.sqlTrx.Status = TS_BUILD_REQUEST;
		updateTransaction();
		break;

	case TS_BUILD_REQUEST:
		currentTransaction.sqlTrx.Status = TS_REQUEST_SEND;
		updateTransaction();
		break;
	case TS_REQUEST_SEND:
		currentTransaction.sqlTrx.Status = TS_REQUEST_RECIEVE;
		updateTransaction();
		break;
	case TS_REQUEST_RECIEVE:
		if (receive <= 0)
			currentTransaction.sqlTrx.Status = TS_REQUEST_HAVE_NO_RESPONSE;
		else
			currentTransaction.sqlTrx.Status = TS_REQUEST_HAVE_RESPONSE;
		updateTransaction();
		break;


	case TS_REQUEST_HAVE_RESPONSE:
		if (response == 0)
			currentTransaction.sqlTrx.Status = TS_REQUEST_SUCCEED;
		else if (response > 0)
			currentTransaction.sqlTrx.Status = TS_REQUEST_FAILED;
		else
			currentTransaction.sqlTrx.Status = TS_REQUEST_HAVE_NO_RESPONSE;
		updateTransaction();
		break;

	case TS_REQUEST_SUCCEED:
		currentTransaction.sqlTrx.Status = TS_REQUEST_SUCCEED_PRINT;
		updateTransaction();
		break;
	case TS_REQUEST_SUCCEED_PRINT:
		currentTransaction.sqlTrx.Status = TS_REQUEST_SUCCEED_FINALIZED;
		updateTransaction();
		break;

	case TS_REQUEST_FAILED:
		currentTransaction.sqlTrx.Status = TS_REQUEST_FAILED_PRINT;
		updateTransaction();
		break;
	case TS_REQUEST_FAILED_PRINT:
		currentTransaction.sqlTrx.Status = TS_REQUEST_FAILED_FINALIZED;
		updateTransaction();
		break;

	case TS_REQUEST_HAVE_NO_RESPONSE:
		currentTransaction.sqlTrx.Status = TS_REQUEST_REVERSE_PRINT_72H;
		updateTransaction();
		break;
	case TS_REQUEST_REVERSE_PRINT_72H:
		currentTransaction.sqlTrx.Status = TS_REQUEST_REVERSE_FINALIZED;
		updateTransaction();
		break;

	default:
		break;
	}
	printTransactionStatus(file, func, line, transactionStatus, currentTransaction.sqlTrx.Status);

}
//=================================================================================================
int pubGetKcv(int keyIndex, unsigned char *kcv)
{
	int result = 0;
	u32 keyGroup = 0;
	unsigned char buffer[8];
	PedAccountData accData = { 0 };

	BUFCLR(buffer);
	switch (keyIndex)
	{
		case TMK_INDEX:
			// result = pedGetKcv(PED_KEY_TDES_TMK, TMK_INDEX, kcv);
			result = sdkPedEncryptAccountData(keyGroup, PED_KEY_TDES_TMK, TMK_INDEX, PED_ACCOUNTALG_TDES_ENC_ECB, 0, 0, buffer, 8, &accData);
			break;
		case TPK_INDEX:
			// result = pedGetKcv(PED_KEY_TDES_TPK, TMK_INDEX, kcv);
			result = sdkPedEncryptAccountData(keyGroup, PED_KEY_TDES_TPK, TPK_INDEX, PED_ACCOUNTALG_TDES_ENC_ECB, 0, 0, buffer, 8, &accData);
			break;
		case TAK_INDEX:
			// result = pedGetKcv(PED_KEY_TAK, TMK_INDEX, kcv);
			result = sdkPedEncryptAccountData(keyGroup, PED_KEY_TAK, TAK_INDEX, PED_ACCOUNTALG_TDES_ENC_ECB, 0, 0, buffer, 8, &accData);
			break;
		case TDK_INDEX:
			// result = pedGetKcv(PED_KEY_TDK, TMK_INDEX, kcv);
			result = sdkPedEncryptAccountData(keyGroup, PED_KEY_TDK, TDK_INDEX, PED_ACCOUNTALG_TDES_ENC_ECB, 0, 0, buffer, 8, &accData);
			break;
		default:
			result = SDK_ERR;
			break;
	}
	TraceTxt("[%d] = sdkPedEncryptAccountData()", result);
	if (result == SDK_PED_OK)
	{
		memcpy (kcv, accData.mAccountBlockData, 4);
		TraceExt (kcv, 4, "[KCV]");
	}
	return result;
}
//=================================================================================================
#define MULKEYNUM       			11
#define SDK_MAX_STR_LEN         	127
#define SDK_KEY_BUF_SIZE        	128
#define SDK_SYMBOL_SIZE        		37

#define MODE_NONE                   0x00
#define MODE_CODE_D                 0x01
#define MODE_T9                     0x02
#define MODE_BIG_LET                0x03
#define MODE_SMA_LET                0x04
#define MODE_NUMBER                 0x05
#define MODE_SYMBOL                 0x06
#define MODE_STROKE                 0x07
#define MODE_HAND                   0x08
#define MODE_FARSI                  0x09
#define MODE_TEL_LET                0x10
#define MODE_RUSSIAN                0x11
#define MODE_GEORGIA                0x12

#define DISP_RIGHT					LV_ALIGN_TOP_RIGHT
#define DISP_LEFT					LV_ALIGN_TOP_LEFT
#define DISP_MEDIACY				LV_ALIGN_CENTER

#define SDK_SACAN_OK           		1
#define SDK_ERR_DEV_TRIGGERED		-19

//#define STR_CURSOR                  "_"

#define psdkMmiDisp  s32 (*sdkMmiDispCallFun)(u8 *pStrDisp, const u32 uiMode, const s32 siDispRow, void *pVar)

u32 timer_init = 0;
const u8 sdkLettersKeyPad[MULKEYNUM][SDK_SYMBOL_SIZE] =
    {
        {"1QZqz"},
        {"2ABCabc"},
        {"3DEFdef"},
        {"4GHIghi"},
        {"5JKLjkl"},
        {"6MNOmno"},
        {"7PRSprs"},
        {"8TUVtuv"},
        {"9WXYwxy"},
		{"0.,~!@#$^&*()_+|=-<>?:{}[];/"},
        // {"0.,~!@#$%^&*()_+|\\=-`<>?\":{}[];\'/"},
    };

#define SDK_MAX_LINE_CHAR           20
#define LINE_STR_MAX        		30
typedef struct
{
    u16 MaxAddr;
    u16 MinAddr;
} SDK_KEY_ADDR;
typedef struct
{
    u8 Num;
    u8 Index;
    u8 String[10][10];
    SDK_KEY_ADDR FstIndex[10];
} SDK_KEY_PINYINGROUP;
typedef struct
{
    u8 Update;
    u16 CurrentAddr;
    u16 NextAddr;
    u16 PreAddr;
    u8 col;
    u8 Chinese[32 + 1];
} SDK_KEY_DISPBUF;
typedef struct
{
    SDK_KEY_PINYINGROUP MmiPinYinGroup;
    SDK_KEY_DISPBUF MmiDispBuf;
    u8 MmiCurrentMode;
    u8 MmiKeyBuf[SDK_KEY_BUF_SIZE + 1];
    u8 MmiKeyLen;
    u8 MmiCurrentRow;
    u8 MmiIsInput;
    u8 MmiIsLetterEnd;
    u8 MmiLastKey;
    u8 MmiKeyTimes;

} SDK_KEY_SCANMEMBER;
typedef struct
{
    u8 Contents[SDK_MAX_STR_LEN + 1 + 1];
    u8 RowNo;
    u8 MaxLen;
    u8 MinLen;
    u32 Mask;
    SDK_KEY_SCANMEMBER ScanMem;
    u32 uiFistMode;
    psdkMmiDisp;
    void *pVar;
} SDK_KEY_SCANFMT;
typedef struct
{
    u8 integer[12];
    u8 decimal[3];
    u8 isPoint;
} SDK_KEY_INPUT_AMOUNT;
typedef struct
{
    u8 *Point;
    u8 Len;
} SDK_KEY_HZMEMERY;


static void sdkMmiClearKey(SDK_KEY_SCANMEMBER *pScanMem)
{
    memset(pScanMem->MmiKeyBuf, 0, sizeof(pScanMem->MmiKeyBuf));
    pScanMem->MmiKeyLen = 0;
}
u8 sdkMmiCountLineChar_L(u8 *pStr)
{
    u8 i = 0, len = 0;

    while (1)
    {
        if (pStr[i] == 0)
        {
            len = i;
            break;
        }

        if (pStr[i] > 0x80)
        {
            i += 2;

            if (i > SDK_MAX_LINE_CHAR)
            {
                len = i - 2;
                break;
            }
        }
        else
        {
            i++;

            if (i > SDK_MAX_LINE_CHAR)
            {
                len = i - 1;
                break;
            }
        }
    }

    return len;
}
u8 sdkMmiCountLineChar_R(u8 *pStr, u8 *pEnd)
{
    u8 i = 0, len = 0;
    s16 length = 0;

    length = pEnd - pStr;

    if (length <= SDK_MAX_LINE_CHAR)
    {
        if (pEnd < pStr)
        {
            len = 0;
        }
        else
        {
            len = pEnd - pStr;
        }
        return len;
    }

    while (1)
    {
        if (pStr[i] > 0x80)
        {
            i += 2;

            if (i == (length - SDK_MAX_LINE_CHAR))
            {
                len = SDK_MAX_LINE_CHAR;
                break;
            }

            if (i > (length - SDK_MAX_LINE_CHAR))
            {
                len = SDK_MAX_LINE_CHAR - 1;
                break;
            }
        }
        else
        {

            i++;

            if (i == (length - SDK_MAX_LINE_CHAR))
            {
                len = SDK_MAX_LINE_CHAR;
                break;
            }
        }
    }

    return len;
}
u8 sdkMmiCountLine(u8 *buf, u8 *dispbuf, int align, SDK_KEY_SCANMEMBER ScanMem)
{
    u8 *p, *pEnd, len, MmiLineNum;

    MmiLineNum = 1;

    if (strlen((const char *) buf) <= SDK_MAX_LINE_CHAR)
    {
        MmiLineNum = 1;

        if (dispbuf != NULL)
        {
            memcpy(dispbuf, buf, strlen((const char *) buf));
        }
    }
    else
    {
        if (align == DISP_RIGHT)
        {
            p = buf + strlen((const char *) buf);

            while (1)
            {
                len = sdkMmiCountLineChar_R(buf, p);
                p -= len;

                if ((MmiLineNum == ScanMem.MmiCurrentRow) && (dispbuf != NULL))
                {
                    memcpy(dispbuf, p, len);
                }

                if (p <= buf)
                {
                    break;
                }
                MmiLineNum++;
            }
        }
        else
        {
            p = buf;
            pEnd = buf + strlen((const char *) buf);

            while (1)
            {
                len = sdkMmiCountLineChar_L(p);

                if ((MmiLineNum == ScanMem.MmiCurrentRow) && (dispbuf != NULL))
                {
                    memcpy(dispbuf, p, len);
                }
                p += len;

                if (p >= pEnd)
                {
                    break;
                }
                MmiLineNum++;
            }
        }
    }
    return MmiLineNum;
}
u8 sdkMmiChangeLine(s16 flag, SDK_KEY_SCANFMT *pScan)
{
    int align;
    u8 MmiLineNum;
    SDK_KEY_SCANMEMBER *pScanMem = &pScan->ScanMem;

    if ((pScan->Mask & SDK_MMI_LEFT) == SDK_MMI_LEFT)
    {
        align = DISP_MEDIACY;
    }
    else
    {
        align = DISP_RIGHT;
    }
    MmiLineNum = sdkMmiCountLine(pScan->Contents, 0, align, *pScanMem);

    if (flag < 0)
    {
        if (align == DISP_RIGHT)
        {
            if (pScanMem->MmiCurrentRow >= MmiLineNum)
            {
                pScanMem->MmiCurrentRow = MmiLineNum;
                return FALSE;
            }
            else
            {
                pScanMem->MmiCurrentRow++;
                return TRUE;
            }
        }
        else
        {
            if (pScanMem->MmiCurrentRow <= 1)
            {
                pScanMem->MmiCurrentRow = 1;
                return FALSE;
            }
            else
            {
                pScanMem->MmiCurrentRow--;
                return TRUE;
            }
        }
    }
    else if (flag > 0)
    {
        if (align == DISP_RIGHT)
        {
            if (pScanMem->MmiCurrentRow <= 1)
            {
                pScanMem->MmiCurrentRow = 1;
                return FALSE;
            }
            else
            {
                pScanMem->MmiCurrentRow--;
                return TRUE;
            }
        }
        else
        {
            if (pScanMem->MmiCurrentRow >= MmiLineNum)
            {
                pScanMem->MmiCurrentRow = MmiLineNum;
                return FALSE;
            }
            else
            {
                pScanMem->MmiCurrentRow++;
                return TRUE;
            }
        }
    }
    else
    {
        sdkMmiCountLine(pScan->Contents, 0, align, *pScanMem);

        if (!(align == DISP_RIGHT))
        {
            pScanMem->MmiCurrentRow = MmiLineNum;
        }
        else
        {
            pScanMem->MmiCurrentRow = 1;
        }
        return TRUE;
    }
}
void sdkMmiGetFormatAmout(SDK_KEY_INPUT_AMOUNT *pInamout, char *asciiAmount, char *dispAmount)
{
    s32 len = 0;

    if (NULL != asciiAmount)
    {
        memset(asciiAmount, '0', 12);
        len = strlen((const char *) pInamout->integer);
        if (len > 0)
        {
            memcpy(asciiAmount + 10 - len, pInamout->integer, len);
        }

        if ((pInamout->decimal[0] >= '0') && (pInamout->decimal[0] <= '9'))
        {
            asciiAmount[10] = pInamout->decimal[0];
        }

        if ((pInamout->decimal[1] >= '0') && (pInamout->decimal[1] <= '9'))
        {
            asciiAmount[11] = pInamout->decimal[1];
        }
    }

    if (NULL != dispAmount)
    {
        strcpy(dispAmount, (char*)pInamout->integer);
        if (pInamout->isPoint == 1)
        {
            if (strlen(dispAmount) == 0)
            {
                strcat(dispAmount, "0.");
            }
            else
            {
                strcat(dispAmount, ".");
            }
        }
        strcat(dispAmount, (char*)pInamout->decimal);
    }
}
static int coverNumber2Farsi(char *in, int inLen, char *out, int outLen)
{
    int i = 0, j = 0;
    char tab[10][4] = {"٠","١","٢","٣","٤","٥","٦","٧","٨","٩"};

    if(outLen < inLen*2)
    {
        return -1;
    }

    for(i=0; i<inLen; i++)
    {
        if('0' <= in[i] && in[i] <= '9')
        {
            snprintf(out+j, outLen-j, "%s", tab[in[i] - '0']);
            j += strlen(tab[in[i] - '0']);
        }
        else
        {
            out[j] = in[i];
            j++;
        }
    }

    return 0;
}
static lv_obj_t *pwdLabel = NULL;

static int prevTextLen = 0;

void pubShowText(int row, char *text, int textLen, int align, u32 mask)
{
	char dispText[64] = { 0 };
	int x0 = 31;
	int y0 = 133;
	int width = 262;
	int height = 41;
	// char dispTextR[64] = { 0 };
	
	TraceTxt("text (%d) is [%s]", textLen, text);
	
	if ((mask & SDK_MMI_WIFIPASS) == SDK_MMI_WIFIPASS)
	{
		int i = 0;
		
		if (textLen < prevTextLen) 
		{
			for (i = 0; i < textLen; i++)
			{
				dispText[i] = '*';
			}
		}
		else 
		{
			for (i = 0; i < textLen - 1; i++)
			{
				dispText[i] = '*';
			}
			if (textLen > 0)
			{
				dispText[textLen - 1] = text[textLen - 1];
			}
		}
		
		prevTextLen = textLen;
	}
	
	if (pwdLabel == NULL)
		pwdLabel = scrDrawRect(10, row*ROW_HEIGHT, 300, ROW_HEIGHT+5, FONT_L, getMenuColor(), FORE_COLOR, dispText);
	else
		scrUpdateRectText(pwdLabel, FORE_COLOR, dispText);
}

void sdkMmiDisplayScanfEx(SDK_KEY_SCANFMT *pScan, char *appendStr)
{
    u8 len, i, j;
    int align;
    u8 temp[128] = {0};
    char disbuf[128] = {0};
    char farsiBuf[256 + 1] = {0};

    len = strlen((const char *) pScan->Contents);
    memset(disbuf, 0, sizeof(disbuf));

//    TraceTxt("******** sdkMmiDisplayScanfEx::len[%d] ********", len);

    if ((pScan->Mask & SDK_MMI_LEFT) == SDK_MMI_LEFT)
    {
        align = DISP_MEDIACY;
    }
    else
    {
        align = DISP_MEDIACY; // Important
//        TraceTxt("******** sdkMmiDisplayScanfEx::align[SDK_DISP_CDISP] ********", len);
    }

    if ((pScan->Mask & SDK_MMI_POINT) == SDK_MMI_POINT)
    {
        align = DISP_MEDIACY;
    }

    if ((pScan->Mask & SDK_MMI_SCAN) == SDK_MMI_SCAN)
    {
        align = DISP_MEDIACY;
    }

    if ((pScan->Mask & SDK_MMI_POINT) == SDK_MMI_POINT)
    {
        if (strlen((const char *) pScan->Contents) == 0)
        {
            memcpy(temp, "0.00", 4);
        }

        if (strlen((const char *) pScan->Contents) == 1)
        {
            temp[0] = '0';
            temp[1] = '.';
            temp[2] = '0';
            temp[3] = pScan->Contents[0];
        }
        else if (strlen((const char *) pScan->Contents) == 2)
        {
            temp[0] = '0';
            temp[1] = '.';
            temp[2] = pScan->Contents[0];
            temp[3] = pScan->Contents[1];
        }
        else if (strlen((const char *) pScan->Contents) > 2)
        {
            for (i = 0; i < (strlen((const char *) pScan->Contents) - 2); i++)
            {
                temp[i] = pScan->Contents[i];
            }

            temp[i] = '.';
            i++;
            temp[i] = pScan->Contents[i - 1];
            i++;
            temp[i] = pScan->Contents[i - 1];
        }

        sdkMmiCountLine(temp, (unsigned char *)disbuf, align, pScan->ScanMem);
        strcat(disbuf, appendStr);
//        scrClearLines(pScan->RowNo, pScan->RowNo);
		scrPrintTransparent(pScan->RowNo, 0, disbuf, align, FONT_M, FORE_COLOR);
        scrBrushScreen();
        return;
    }
    else if ((pScan->Mask & SDK_MMI_TIME) == SDK_MMI_TIME)
    {

        memcpy(disbuf, "__:__:__", 19);
        j = 0;

        for (i = 0; i < len; i++)
        {
            if (i == 4 || i == 6 || i == 8 || i == 10 || i == 12)
            {
                j++;
            }
            disbuf[j] = pScan->Contents[i];
            j++;
        }

        align = DISP_MEDIACY;
    }
    else if ((pScan->Mask & SDK_MMI_PWD) == SDK_MMI_PWD)
    {
    	int x0 = 31;
    	int y0 = 133;
    	int width = 262;
    	int height = 41;


        if (pScan->ScanMem.MmiCurrentMode == MODE_BIG_LET || pScan->ScanMem.MmiCurrentMode == MODE_SMA_LET)
        {
            if (len <= SDK_MAX_LINE_CHAR)
            {
                memset(disbuf, '*', len - 1);
                disbuf[len - 1] = pScan->Contents[len - 1];
            }
            else
            {
                memset(disbuf, '*', SDK_MAX_LINE_CHAR - 1);
                disbuf[SDK_MAX_LINE_CHAR - 1] = pScan->Contents[len - 1];
            }
        }
        else
        {
            if (len <= SDK_MAX_LINE_CHAR)
            {
                memset(disbuf, '*', len);
            }
            else
            {
                memset(disbuf, '*', SDK_MAX_LINE_CHAR);
            }
        }
        strcat(disbuf, appendStr);

		pwdLabel = scrDrawRect(10, pScan->RowNo*ROW_HEIGHT, 300, ROW_HEIGHT+5, FONT_L, getMenuColor(), FORE_COLOR, disbuf);

    }
    else
    {
        if((pScan->Mask & SDK_MMI_FARSI) == SDK_MMI_FARSI)
        {
            coverNumber2Farsi((char *)pScan->Contents, strlen((const char*)pScan->Contents), farsiBuf, sizeof(farsiBuf));
        }
        else
        {
        	strcpy (farsiBuf, (const char *)pScan->Contents);
        }

        // ToDo MMI
        CLRBUF(disbuf);
        strcpy (disbuf, farsiBuf);
        strcat (disbuf, appendStr);
//        sprintf(disbuf, "%s%s", farsiBuf, appendStr);
//        TraceTxt("******** sdkMmiDisplayScanfEx::disbuf[%s] ********", disbuf);


        pubShowText(pScan->RowNo, disbuf, strlen(disbuf), align, pScan->Mask);

        return;
    }

}


void sdkMmiDisplayScanf(SDK_KEY_SCANFMT *pScan)
{
    sdkMmiDisplayScanfEx(pScan, (char*)""); // STR_CURSOR);
}
void sdkMmiScanfINIT(SDK_KEY_SCANFMT *pScan)
{
    int align = DISP_MEDIACY; // ToDo
//    u8 disp = 0;
    u8 len;
    SDK_KEY_SCANMEMBER *pScanMem = &pScan->ScanMem;


    if (pScan->Mask == 0)
    {
        pScan->Mask = SDK_MMI_NUMBER;
    }
    else if (pScan->RowNo == 0)
    {
        pScan->RowNo = 3;
    }
    else if (pScan->MaxLen == 0)
    {
        pScan->MaxLen = SDK_MAX_STR_LEN;
    }
    else if (pScan->MaxLen < pScan->MinLen)
    {
        pScan->MinLen = 0;
    }
    else if (((pScan->Mask & SDK_MMI_MULTTASK) == SDK_MMI_MULTTASK)
             || ((pScan->Mask & SDK_MMI_POINT) == SDK_MMI_POINT)
             || ((pScan->Mask & SDK_MMI_SCAN) == SDK_MMI_SCAN)
             || ((pScan->Mask & SDK_MMI_PWD) == SDK_MMI_PWD)
             || ((pScan->Mask & SDK_MMI_TIME) == SDK_MMI_TIME))
    {
        pScan->Mask = pScan->Mask & (~SDK_MMI_HEX);

        if ((pScan->Mask & SDK_MMI_PWD) != SDK_MMI_PWD)
        {
            pScan->Mask = pScan->Mask & (~SDK_MMI_LETTER);
        }
        pScan->Mask = pScan->Mask & (~SDK_MMI_HZ);
        pScan->Mask = pScan->Mask & (~SDK_MMI_SYMBOL);
    }
    else if ((pScan->Mask & SDK_MMI_HEX) == SDK_MMI_HEX)
    {
        pScan->Mask = pScan->Mask | SDK_MMI_LETTER;
        pScan->Mask = pScan->Mask | SDK_MMI_NUMBER;
        pScan->Mask = pScan->Mask & (~SDK_MMI_HZ);
        pScan->Mask = pScan->Mask & (~SDK_MMI_SYMBOL);
    }
    else if ((pScan->Mask & SDK_MMI_POINT) == SDK_MMI_POINT)
    {
        pScan->Mask = pScan->Mask & (~SDK_MMI_LEFT);
    }
    else if ((pScan->Mask & SDK_MMI_SCAN) == SDK_MMI_SCAN)
    {
        pScan->Mask = pScan->Mask & (~SDK_MMI_LEFT);
    }
    else if ((pScan->Mask & SDK_MMI_LEFT) == SDK_MMI_LEFT)
    {
        align = DISP_MEDIACY;
    }
    else
    {
        align = DISP_RIGHT;
    }

    if ((pScan->Mask & SDK_MMI_TIME) == SDK_MMI_TIME)
    {
        align = DISP_MEDIACY;
    }
    if ((pScan->Mask & SDK_MMI_POINT) == SDK_MMI_POINT)
    {
        align = DISP_MEDIACY;
    }
    else if ((pScan->Mask & SDK_MMI_SCAN) == SDK_MMI_SCAN)
    {
        align = DISP_MEDIACY;
    }
    else if ((pScan->Mask & SDK_MMI_DISP) == SDK_MMI_DISP)
    {
//        disp
    	align = DISP_MEDIACY;
    }
    else
    {
//        disp
    	align = DISP_MEDIACY;
    }


    // TraceTxt("@@@@@@@@@@@@ sdkMmiScanfINIT @@@@@@@@@@@@");

//    scrClearLine(pScan->RowNo-1);
//    scrClearRect(0, 110, 40, 30, TITLE_COLOR);
//
//    if ((pScan->Mask & SDK_MMI_NUMBER) == SDK_MMI_NUMBER)
//    {
//        pScanMem->MmiCurrentMode = MODE_NUMBER;
//
//        if (((pScan->Mask & SDK_MMI_HZ) == SDK_MMI_HZ) || ((pScan->Mask & SDK_MMI_LETTER) == SDK_MMI_LETTER)
//            || ((pScan->Mask & SDK_MMI_HEX) == SDK_MMI_HEX) || ((pScan->Mask & SDK_MMI_SYMBOL) == SDK_MMI_SYMBOL))
//        {
//        	pubLcdPrint(pScan->RowNo-1, 0, "123", DISP_LINE_LEFT, TITLE_COLOR, scrGetForeColor());
//        }
//    }
//    else if ((pScan->Mask & SDK_MMI_LETTER) == SDK_MMI_LETTER)
//	{
    	pScanMem->MmiCurrentMode = MODE_BIG_LET;
//    	pubLcdPrint(pScan->RowNo-1, 0, "ABC", DISP_LINE_LEFT, TITLE_COLOR, scrGetForeColor());
//	}
//	else
//	{
//		pScanMem->MmiCurrentMode = MODE_SMA_LET;
//		pubLcdPrint(pScan->RowNo-1, 0, "abc", DISP_LINE_LEFT, TITLE_COLOR, scrGetForeColor());
//	}

    kbFlush();
    sdkMmiClearKey(pScanMem);
    pScanMem->MmiIsInput = 0;
    pScanMem->MmiIsLetterEnd = 0;
    pScanMem->MmiCurrentRow = 1;

    if ((pScan->Contents[0] & 0x80) == 0x80)
    {
		scrPrintTransparent(pScan->RowNo, 0, (char*)&pScan->Contents[1], DISP_MEDIACY, FONT_M, FORE_COLOR);

        memset(pScan->Contents, 0, sizeof(pScan->Contents));
    }
    else
    {
        len = pScan->Contents[0];
        memcpy(pScan->Contents, &pScan->Contents[1], len);
        pScan->Contents[len] = 0;

        if (pScanMem->MmiCurrentMode == MODE_T9)
        {
            memcpy(pScanMem->MmiKeyBuf, pScan->Contents, strlen((const char *) pScan->Contents));
        }
        sdkMmiCountLine(pScan->Contents, 0, align, *pScanMem);
        sdkMmiChangeLine(0, pScan);

        if (strlen((const char *) pScan->Contents) == 0)
        {
            if ((pScan->Mask & SDK_MMI_TIME) == SDK_MMI_TIME)
            {
				scrPrintTransparent(pScan->RowNo, 0, (char*)"%2d:%2d:%2d", DISP_MEDIACY, FONT_M, FORE_COLOR);
            }
            else if (((pScan->Mask & SDK_MMI_POINT) == SDK_MMI_POINT))
            {
				scrPrintTransparent(pScan->RowNo, 0, (char*)"0.00_", DISP_MEDIACY, FONT_M, FORE_COLOR);
                return;
            }
            else if ((pScan->Mask & SDK_MMI_SCAN) == SDK_MMI_SCAN)
            {
				scrPrintTransparent(pScan->RowNo, 0, (char*)"", DISP_MEDIACY, FONT_M, FORE_COLOR);
                return;
            }
            else
            {
				scrPrintTransparent(pScan->RowNo, 0, (char*)"", DISP_MEDIACY, FONT_M, FORE_COLOR);
            }
        }
        else
        {
            sdkMmiDisplayScanf(pScan);
            return;
        }
    }
    scrBrushScreen();
}
void sdkMmiDelLastChar(u8 *str)
{
    u16 len, i;

    len = strlen((const char *) str);
    i = 0;

    if (len > 0)
    {
        while (1)
        {
            if (str[i] > 0x80)
            {
                i += 2;

                if (i >= len)
                {
                    str[len - 1] = 0;
                    str[len - 2] = 0;
                    return;
                }
            }
            else
            {
                i++;

                if (i >= len)
                {
                    str[len - 1] = 0;
                    return;
                }
            }
        }
    }
    else
    {
        return;
    }
}
u8 sdkMmiDelete(SDK_KEY_SCANFMT *pScan)
{
    u8 len = strlen((const char *) pScan->Contents);

    pScan->ScanMem.MmiLastKey = 0;
    pScan->ScanMem.MmiKeyTimes = 0;
    pScan->ScanMem.MmiIsLetterEnd = 0;

    if (len > 0)
    {
        if (len > 1)
        {
            sdkMmiDelLastChar(pScan->Contents);
        }
        else
        {
            pScan->Contents[0] = 0;
        }

        if (pScan->ScanMem.MmiCurrentMode == MODE_T9)
        {
            memset(pScan->ScanMem.MmiKeyBuf, 0, sizeof(pScan->ScanMem.MmiKeyBuf));
            memcpy(pScan->ScanMem.MmiKeyBuf, pScan->Contents, strlen((const char *) pScan->Contents));
        }
        pScan->ScanMem.MmiIsLetterEnd = 0;
        return TRUE;
    }
    else
    {
        return FALSE;
    }
}
int sdkKeyEqual(u32 sdkKey1, u32 sdkKey2)
{
    return (sdkKey1 == sdkKey2);
}
u8 sdkMmiChangeMode(SDK_KEY_SCANFMT *pScan)
{
    SDK_KEY_SCANMEMBER *pScanMem = &pScan->ScanMem;

    u8 aa[] = { MODE_BIG_LET }; // {MODE_NUMBER, MODE_BIG_LET, MODE_SMA_LET};
    u8 bb[] = { SDK_MMI_LETTER }; // {SDK_MMI_NUMBER, SDK_MMI_LETTER, SDK_MMI_LETTER};
    u8 num = 0;
    u8 i, j;


    sdkMmiClearKey(pScanMem);

    num = sizeof(aa);
    for (j = 0; j < num; j++)
    {
        if (aa[j] == pScanMem->MmiCurrentMode)
            break;
    }

    if (j >= num)
    {
        pScanMem->MmiCurrentMode = MODE_BIG_LET;
        return TRUE;
    }

    for (i = 0; i < num - 1; i++)
    {
        j++;
        if (j >= num) j = 0;
        if ((pScan->Mask & bb[j]) == bb[j])
        {
            break;
        }
    }


    if (i >= num - 1)
    {
        return TRUE;
    }

//    scrClearLine(pScan->RowNo-1);
//    screenClearLine(SDK_DISP_BOTTOM_LINE);
//	int x0 = 31;
//	int y0 = 133;
//	int width = 262;
//	int height = 41;
//    scrClearRect(0, 110, 40, 30, TITLE_COLOR);
//    redrawWiFiPass();

//    TraceTxt("@@@@@@@@@@@@ sdkMmiChangeMode @@@@@@@@@@@@");

//    switch (aa[j])
//    {
//        case MODE_BIG_LET:
//            pScanMem->MmiCurrentMode = MODE_BIG_LET;
//            pubLcdPrint(pScan->RowNo-1, 0, "ABC", DISP_LINE_LEFT, TITLE_COLOR, scrGetForeColor());
//            break;
//
//        case MODE_SMA_LET:
//            pScanMem->MmiCurrentMode = MODE_SMA_LET;
//            pubLcdPrint(pScan->RowNo-1, 0, "abc", DISP_LINE_LEFT, TITLE_COLOR, scrGetForeColor());
//            break;
//
//        case MODE_NUMBER:
//            pScanMem->MmiCurrentMode = MODE_NUMBER;
//            pubLcdPrint(pScan->RowNo-1, 0, "123", DISP_LINE_LEFT, TITLE_COLOR, scrGetForeColor());
//            break;
//
//    }

    return FALSE;
}
s32 sdkMmiHandleInputAmount(s32 key, SDK_KEY_INPUT_AMOUNT *pInamout)
{
    s32 len = 0;

    if (key == KEY_VALUE_CLEAR)
    {
        len = strlen((const char *) pInamout->decimal);
        if (len > 0)
        {
            pInamout->decimal[len - 1] = 0;
            return SDK_SACAN_OK;
        }
        if (pInamout->isPoint == 1)
        {
            pInamout->isPoint = 0;
            return SDK_SCAN_OK;
        }

        len = strlen((const char *) pInamout->integer);
        if (len > 0)
        {
            pInamout->integer[len - 1] = 0;
        }
    }
    else if ((key >= '0') && (key <= '9'))
    {

        if (pInamout->isPoint == 0)
        {
            len = strlen((const char *) pInamout->integer);

            if (pInamout->integer[0] == '0')
            {
                pInamout->integer[len - 1] = key;
            }
            else
            {
                if (len < 10)
                {
                    pInamout->integer[len] = key;
                }
            }
        }
        else
        {
            len = strlen((const char *) pInamout->decimal);
            if (len < 2)
            {
                pInamout->decimal[len] = key;
            }
        }
    }
    else if (key == KEY_VALUE_DOWN || sdkKeyEqual(KEY_VALUE_DOWN, KEY_VALUE_FUNCTION))
    {
        pInamout->isPoint = 1;
    }
    else
    {
        return SDK_ERR;
    }
    return SDK_SACAN_OK;
}

static void sdkSysGetSysKeyPad(u8 KeyTab[MULKEYNUM][SDK_SYMBOL_SIZE], u8 Bigif)
{
    u8 i;
    for (i = 0; i < MULKEYNUM; i++)
    {
//        if (Bigif == 0)
//        {
            strcpy((char *) KeyTab[i], (char *) sdkLettersKeyPad[i]);
//        }
//        else if (Bigif == 1)
//        {
//
//            strcpy((char *) KeyTab[i], (char *) sdkGMinLetterKeyPad[i]);
//        }
//        else if (Bigif == 2)
//        {
//            strcpy((char *) KeyTab[i], (char *) sdkTelLetterKeyPad[i]);
//        }

    }

}
static u8 sdkMmiKeyConver(u8 keyvalue, u8 *newkey, u8 bigif, SDK_KEY_SCANFMT *pScan)
{
    u8 temp = 0;
    u8 rlt = 0;
    u8 offset = 0;
    u8 key = 0;
    u8 keytab[MULKEYNUM][SDK_SYMBOL_SIZE];

    memset(keytab, 0, sizeof(keytab));

    key = keyvalue;
    sdkSysGetSysKeyPad(keytab, bigif);

    if (key == '0')
    {
        key = 0x3a;
    }

    if (((key == pScan->ScanMem.MmiLastKey))
        && (sysGetTicks()-timer_init <= 700))
    {
        offset = (pScan->ScanMem.MmiKeyTimes % strlen((const char *) keytab[key - 0x31]));
        temp = keytab[key - 0x31][offset];
        timer_init = sysGetTicks();
        pScan->ScanMem.MmiKeyTimes++;
        rlt = 1;
    }
    else
    {
        pScan->ScanMem.MmiLastKey = key;
        temp = keytab[key - 0x31][0];
        timer_init = sysGetTicks();
        pScan->ScanMem.MmiKeyTimes = 1;
        rlt = 0;
    }
    *newkey = temp;
    return rlt;
}
static u8 sdkMmiGetLetterKey(const u8 key, u8 *keybuf, u8 *keynum, u8 flag, u8 maxlen, u8 bigif, u8 beep, SDK_KEY_SCANFMT *pScan)
{
    u8 i, m;
    u8 rlt = FALSE;

    if ((key < '0') || (key > '9'))
    {
        if (key == KEY_VALUE_CLEAR)
        {
            if ((*keynum == 0) && (beep == 1))
            {

            }
            else if (*keynum > 0)
            {
                if (beep == 1)
                {
					if (setting.SoundVolume > 0)
    					sysBeep();
                }

                if (flag == 0)
                {
                    sdkMmiClearKey(&pScan->ScanMem);
                }
                else
                {
                    (*keynum)--;
                    keybuf[*keynum] = 0;
                }
                pScan->ScanMem.MmiLastKey = 0;
                pScan->ScanMem.MmiKeyTimes = 0;
                pScan->ScanMem.MmiIsLetterEnd = 0;
            }
        }
        else if ((key != KEY_VALUE_ENTER) && (key != KEY_VALUE_ESC) && (beep == 1))
        {

        }

//        else if (sdkKeyEqual(KEY_VALUE_DOWN, key))
//        {
//            keybuf[*keynum] = '.';
//            (*keynum)++;
//            rlt = true;
//        }
    }
    else
    {
        if ((*keynum) > maxlen)
        {
            if (beep == 1)
            {
				if (setting.SoundVolume > 0)
    				sysBeep();
            }
        }
        else
        {
            if (beep == 1)
            {
				if (setting.SoundVolume > 0)
    				sysBeep();
            }
            m = sdkMmiKeyConver(key, &i, bigif, pScan);

            if (m == 0)
            {
                keybuf[*keynum] = i;
                (*keynum)++;
                rlt = TRUE;
            }
            else if (*keynum != 0)
            {
                keybuf[(*keynum) - 1] = i;
            }
        }
    }

    if (*keynum == 0)
    {
        memset(keybuf, 0, SDK_KEY_BUF_SIZE);
        pScan->ScanMem.MmiLastKey = 0;
        pScan->ScanMem.MmiKeyTimes = 0;
        pScan->ScanMem.MmiIsLetterEnd = 0;
    }
    return rlt;
}
void sdkMmiLetter(u8 key, SDK_KEY_SCANFMT *pScan, u8 bigif)
{
    SDK_KEY_SCANMEMBER *pScanMem = &pScan->ScanMem;

    memset(pScanMem->MmiKeyBuf, 0, SDK_KEY_BUF_SIZE);
    memcpy(pScanMem->MmiKeyBuf, pScan->Contents, strlen((const char *) pScan->Contents));
    pScanMem->MmiKeyLen = strlen((const char *) pScan->Contents);

    sdkMmiGetLetterKey(key, pScanMem->MmiKeyBuf, &pScanMem->MmiKeyLen, 0, pScan->MaxLen, bigif, 0, pScan);

    if (strlen((const char *) pScanMem->MmiKeyBuf) <= pScan->MaxLen)
    {
        strcpy((char *) pScan->Contents, (char *) pScanMem->MmiKeyBuf);
    }
    else
    {
        pScanMem->MmiIsLetterEnd = 1;
    }
    sdkMmiChangeLine(0, pScan);
    sdkMmiDisplayScanf(pScan);
}
static s32 sdkConverScanf(const u32 overtime, SDK_KEY_SCANFMT *pScan)
{
    int key;
    u16 tempflag;
    u32 timerID = 1;
    int funcKeyReplaceAlpha = FALSE;
//    bool showInputTip = FALSE;
    u32 lastShowInputTipTimeId = 0;
    SDK_KEY_INPUT_AMOUNT inputAmount;
    char asciiAmount[16] = {0};
    char dispAmount[16] = {0};
    s32 ret = SDK_SACAN_OK;
    int hasShowMultiLine = FALSE;

	int tpx = 0;
	int tpy = 0;
	int tpRes = tpOpen();

//    TraceText("/>**** sdkConverScanf#1");
    if (NULL == pScan)
    {
		//tpClose();
        return SDK_ERR;
    }

    sdkMmiScanfINIT(pScan);

    sysTimerSet(timerID, overtime);

    memset(&inputAmount, 0x00, sizeof(SDK_KEY_INPUT_AMOUNT));
//    TraceTxt("/>**** sdkConverScanf#2");
    while (1)
    {
        tempflag = 0;
//        TraceTxt("/>**** while#2");

        key = pubKeyGet(FALSE); // ToDo for Beep

		
		//if (key < 0)
		//{
			/*
			TraceTxt("/> key [%02X][%d]", key, key);
			tpRes = tpRead(&tpx, &tpy);
			TraceTxt("/> tpRes [%d]", tpRes);
			if (SDK_TP_OK == tpRes)
			{
				int y = 187;
				int x1 = 0;
				int x2 = 170;
				int width = 155;
				int height = 50;

				TraceTxt ("tpx[%d] tpy[%d]", tpx, tpy);
				if (tpx > x1 && tpx < x1+width && tpy > y && tpy < y+height)
				{
					TraceTxt("tpRead::KEY_VALUE_ESC");
					key = KEY_VALUE_ESC;
				}
				else if (tpx > x2 && tpx < x2+width && tpy > y && tpy < y+height)
				{
					TraceTxt("tpRead::KEY_VALUE_ENTER");
					key = KEY_VALUE_ENTER;
				}

			} 
			// SDK_TP_OK == tpRes
			*/

		int tpx = 0, tpy = 0;
		int tpRes = tpRead(&tpx, &tpy);
		if (SDK_TP_OK == tpRes)
		{
			TraceTxt("tpx[%d] tpy[%d]", tpx, tpy);

			// بررسی لمس دکمه انصراف (دکمه سمت چپ)
			if (tpx >= 0 && tpx < LV_HOR_RES / 2 && tpy > 187)
			{
				TraceTxt("tpRead::KEY_VALUE_ESC");
				key = KEY_VALUE_ESC;
			}
			// بررسی لمس دکمه تایید (دکمه سمت راست)
			else if (tpx >= LV_HOR_RES / 2 && tpx <= LV_HOR_RES && tpy > 187)
			{
				TraceTxt("tpRead::KEY_VALUE_ENTER");
				key = KEY_VALUE_ENTER;
			}
		}

		//} // if (key <= 0)

        if (key == KEY_VALUE_POWER)
        {
            sysPowerOff();
            // TraceTxt("/>**** sdkConverScanf#POWER");
        }

        if (key == KEY_VALUE_CLEAR)
        {
            key = KEY_VALUE_CLEAR;
            // TraceTxt("/>**** sdkConverScanf#CLEAR");
        }

        if (key > 0)
        {
            tempflag = 1;
        }


        if (sysGetTicks() - lastShowInputTipTimeId >= 1000)
        {
        	// TraceTxt("/>**** sdkConverScanf#20");
            lastShowInputTipTimeId = sysGetTicks();
            // showInputTip = (bool) !showInputTip;
            if ((pScan->Mask & SDK_MMI_SCAN) == SDK_MMI_SCAN)
            {
//            	LCD_DISP_LINE_EX lineEx;

                sdkMmiGetFormatAmout(&inputAmount, NULL, dispAmount);
                //strcat(dispAmount, showInputTip ? "_" : " ");
//                lineEx.wordcolour = RGB565_RED;
//                lineEx.rowcolour = sdkDispGetBackground();
//                lineEx.supportForbidRepeatRefresh = TRUE;
//                sdkScreenClearLines(pScan->RowNo, pScan->RowNo);
//                sdkDispFillRowRamEx(pScan->RowNo, 0, dispAmount, SDK_DISP_CDISP, &lineEx);
                scrPrintTransparent(pScan->RowNo, 0, dispAmount, DISP_MEDIACY, FONT_M, FORE_COLOR);
            }
            else
            {
                if (strlen((const char *) pScan->Contents) + 1 > LINE_STR_MAX)
                {
                    hasShowMultiLine = TRUE;
                }
                else
                {

                    if (hasShowMultiLine)
                    {
//                        scrClearLine(pScan->RowNo + 1);
                    }
                    hasShowMultiLine = FALSE;
                }
//                sdkMmiDisplayScanfEx(pScan, showInputTip ? "_" : " ");
                //// TraceTxt("/>**** sdkConverScanf#22");
            }
        }

        if (overtime != 0)
        {
            if (sysTimerCheck(timerID) <= 0)
            {
				tpClose();
                sdkMmiClearKey(&pScan->ScanMem);
                memset(pScan->Contents, 0, sizeof(pScan->Contents));
                // TraceTxt("/>**** sdkConverScanf#TIMEOUT");
                return SDK_TIME_OUT;
            }
        }


        if (key == KEY_VALUE_ESC)
        {
			tpClose();
            sdkMmiClearKey(&pScan->ScanMem);
            memset(pScan->Contents, 0, sizeof(pScan->Contents));
            // TraceTxt("/>**** sdkConverScanf#ESC");
            return key;
        }

        if (tempflag > 0)
        {
//            timerID = sdkSysGetTicks();
            // TraceTxt("/>**** sdkConverScanf#30");

            if ((pScan->Mask & SDK_MMI_SCAN) == SDK_MMI_SCAN)
            {
            	// TraceTxt("/>**** sdkConverScanf#300");
                if (key == KEY_VALUE_ENTER)
                {
					tpClose();
                	// TraceTxt("/>**** sdkConverScanf#301");
                    sdkMmiGetFormatAmout(&inputAmount, asciiAmount, NULL);
                    if (sdkatoi(asciiAmount) == 0)
                    {
                    	// TraceTxt("/>**** sdkConverScanf#3000");
                        sysBeepErr();
                        continue;
                    }
                    return KEY_VALUE_ENTER;
                }
                ret = sdkMmiHandleInputAmount(key, &inputAmount);
                if (ret == SDK_SACAN_OK)
                {
                	// TraceTxt("/>**** sdkConverScanf#302");
                    sdkMmiGetFormatAmout(&inputAmount, asciiAmount, dispAmount);
                    strcpy((char*)pScan->Contents, asciiAmount);

                    strcat(dispAmount, " ");

//                    lineEx.wordcolour = RGB565_RED;
//                    lineEx.rowcolour = sdkDispGetBackground();
//                    lineEx.supportForbidRepeatRefresh = TRUE;
//                    sdkScreenClearLines(pScan->RowNo, pScan->RowNo);
//                    sdkDispFillRowRamEx(pScan->RowNo, 0, dispAmount, SDK_DISP_CDISP, &lineEx);
					scrPrintTransparent(pScan->RowNo, 0, dispAmount, DISP_MEDIACY, FONT_M, FORE_COLOR);
                }
                else
                {
                	// TraceTxt("/>**** sdkConverScanf#303");
                	sysBeepErr();
                }
                continue;
            }


            if ((key == KEY_VALUE_FUNCTION) && (!pScan->ScanMem.MmiIsInput))
            {
            	// TraceTxt("/>**** sdkConverScanf#40");
                funcKeyReplaceAlpha = TRUE;
            }


            if (((key == KEY_VALUE_FUNCTION) && (!pScan->ScanMem.MmiIsInput)) || funcKeyReplaceAlpha)
            {
            	TraceTxt("/>**** sdkConverScanf#41");
                funcKeyReplaceAlpha = FALSE;
                pScan->ScanMem.MmiIsInput = 0;
                sdkMmiChangeMode(pScan);
                sdkMmiChangeLine(0, pScan);
                sdkMmiDisplayScanf(pScan);
                continue;
            }
            funcKeyReplaceAlpha = FALSE;


            if (key == KEY_VALUE_FUNCTION)
            {
            	// TraceTxt("/>**** sdkConverScanf#42");
                if (((pScan->Mask & SDK_MMI_MULTTASK) == SDK_MMI_MULTTASK) && ((key == KEY_VALUE_FUNCTION)))
                {
                    if (key == KEY_VALUE_FUNCTION)
                    {
						tpClose();
                        return KEY_VALUE_FUNCTION;
                    }
                }
            }


            if ((key == KEY_VALUE_CLEAR || key == KEY_VALUE_CLEAR) && (!pScan->ScanMem.MmiIsInput))
            {
            	// TraceTxt("/>**** sdkConverScanf#43");
                sdkMmiDelete(pScan);
                sdkMmiChangeLine(0, pScan);
                sdkMmiDisplayScanf(pScan);
                continue;
            }


            if ((key == KEY_VALUE_ENTER) && (!pScan->ScanMem.MmiIsInput))
            {
            	// TraceTxt("/>**** sdkConverScanf#44");
                if (strlen((const char *) pScan->Contents) >= pScan->MinLen)
                {
					tpClose();
                    return KEY_VALUE_ENTER;
                }
                else if ((strlen((const char *) pScan->Contents) == 0) && (pScan->Mask & SDK_MMI_NOINPUT_QUIT))
                {
					tpClose();
                    return KEY_VALUE_ENTER;
                }
                sysBeepErr();
                continue;
            }


            if (strlen((const char *) pScan->Contents) >= pScan->MaxLen)
            {
            	// TraceTxt("/>**** sdkConverScanf#45");
                if (pScan->MaxLen == 1 && pScan->MinLen == 1 &&
                    pScan->ScanMem.MmiCurrentMode == MODE_NUMBER)
                {
                    if (key >= KEY_VALUE_0 && key <= KEY_VALUE_9)
                    {
                        sdkMmiDelete(pScan);
                        pScan->Contents[strlen((const char *) pScan->Contents)] = key;
                        sdkMmiChangeLine(0, pScan);
                        sdkMmiDisplayScanf(pScan);
                        continue;
                    }
                }

                if (!(((pScan->ScanMem.MmiCurrentMode == MODE_BIG_LET) || (pScan->ScanMem.MmiCurrentMode == MODE_SMA_LET))
                      && (!pScan->ScanMem.MmiIsLetterEnd)))
                {
                	sysBeepErr();
                    continue;
                }
            }


            if ((strlen((const char *) pScan->Contents) + 1 >= pScan->MaxLen)
                && (pScan->ScanMem.MmiCurrentMode == MODE_T9))
            {
            	// TraceTxt("/>**** sdkConverScanf#46");
            	sysBeepErr();
                continue;
            }


            if ((strlen((const char *) pScan->Contents) == 0) && (key == '0'))
            {
            	// TraceTxt("/>**** sdkConverScanf#47");
                if ((pScan->Mask & SDK_MMI_POINT) == SDK_MMI_POINT)
                {
                	sysBeepErr();
                    continue;
                }
            }


//            if (pScan->ScanMem.MmiCurrentMode == MODE_T9)
//            {
//            	// TraceTxt("/>**** sdkConverScanf#48");
//                sdkMmiT9(key, pScan);
//                continue;
//            }
//            else
//            if (pScan->ScanMem.MmiCurrentMode == MODE_SYMBOL)
//            {
//            	// TraceTxt("/>**** sdkConverScanf#49");
//                sdkMmiSymbol(key, pScan);
//                continue;
//            }
//            else
            if ((pScan->ScanMem.MmiCurrentMode == MODE_BIG_LET) ||
                	(pScan->ScanMem.MmiCurrentMode == MODE_SMA_LET) ||
    				(pScan->ScanMem.MmiCurrentMode == MODE_NUMBER) )

            {
            	u8 _bigif = 0;
            	if (pScan->ScanMem.MmiCurrentMode == MODE_BIG_LET)
            		_bigif = 0;
            	else if (pScan->ScanMem.MmiCurrentMode == MODE_SMA_LET)
            		_bigif = 1;
            	else if (pScan->ScanMem.MmiCurrentMode == MODE_NUMBER)
            		_bigif = 2;
            	// TraceTxt("/>**** sdkConverScanf#50");
                if ((pScan->Mask & SDK_MMI_HEX) == SDK_MMI_HEX)
                {

                    if (((key >= '4') && (key <= '9')) || (key == '1') || (key == '0'))
                    {
                        if (strlen((const char *) pScan->Contents) >= pScan->MaxLen)
                        {
                            pScan->ScanMem.MmiIsLetterEnd = 1;
                        }
                        else
                        {
                            pScan->Contents[strlen((const char *) pScan->Contents)] = key;
                            sdkMmiChangeLine(0, pScan);
                            sdkMmiDisplayScanf(pScan);
                        }
                        continue;
                    }
                }

                sdkMmiLetter(key, pScan, _bigif);
            }
            else if (pScan->ScanMem.MmiCurrentMode == MODE_NUMBER)
            {
            	// TraceTxt("/>**** sdkConverScanf#51");
                if (sdkKeyEqual(key, KEY_VALUE_DOWN) && !(pScan->Mask & SDK_MMI_POINT))
                {
//                    pScan->Contents[strlen((s8 *) pScan->Contents)] = '.';
//                    sdkMmiDisplayScanf(pScan);
                    continue;
                }
                if (key < '0' || key > '9')
                {
                    continue;
                }
                // TraceTxt("/>**** sdkConverScanf#510");
                pScan->Contents[strlen((const char *) pScan->Contents)] = key;

                if ((pScan->Mask & SDK_MMI_PRICE)==SDK_MMI_PRICE)
                {
                	char temp[128] = { 0 };
                	pubRemoveLeadingZero((const char *)pScan->Contents, temp);
                	memset (pScan->Contents, 0x00, sizeof(pScan->Contents));
                	strcpy ((char *)pScan->Contents, temp);
                } // SDK_MMI_PRICE

                else if ((pScan->Mask & SDK_MMI_PDATE)==SDK_MMI_PDATE)
				{
					char temp[128] = { 0 };
					strcpy (temp, (const char *)pScan->Contents);
					if (strlen(temp) == 4)
					{
						if (strcmp (temp, "1300") < 0)
						{
							memset (pScan->Contents, 0x00, sizeof(pScan->Contents));
							memcpy (pScan->Contents, temp, 3);
						}
					}
					else if (strlen(temp) == 6)
					{
						if (strcmp (temp+4, "00") == 0)
						{
							memset (pScan->Contents, 0x00, sizeof(pScan->Contents));
							memcpy (pScan->Contents, temp, 5);
						}
					}
					else if (strlen(temp) == 8)
					{
						if (strcmp (temp+6, "00") == 0)
						{
							memset (pScan->Contents, 0x00, sizeof(pScan->Contents));
							memcpy (pScan->Contents, temp, 7);
						}
					}

				} // SDK_MMI_PDATE

                else if ((pScan->Mask & SDK_MMI_PTIME)==SDK_MMI_PTIME)
				{
					char temp[128] = { 0 };
					strcpy (temp, (const char *)pScan->Contents);
					if (strlen(temp) == 2)
					{
						if (strcmp (temp, "23") > 0)
						{
							memset (pScan->Contents, 0x00, sizeof(pScan->Contents));
							memcpy (pScan->Contents, temp, 1);
						}
					}
					else if (strlen(temp) == 4)
					{
						if (strcmp (temp+2, "59") > 0)
						{
							memset (pScan->Contents, 0x00, sizeof(pScan->Contents));
							memcpy (pScan->Contents, temp, 3);
						}
					}
					else if (strlen(temp) == 6)
					{
						if (strcmp (temp+4, "59") > 0)
						{
							memset (pScan->Contents, 0x00, sizeof(pScan->Contents));
							memcpy (pScan->Contents, temp, 5);
						}
					}

				} // SDK_MMI_PDATE

                sdkMmiDisplayScanf(pScan);
                continue;
            }
            else
            {
            	// TraceTxt("/>**** sdkConverScanf#52");
                if ((key >= '0' && key <= '9') || (sdkKeyEqual(key, KEY_VALUE_DOWN) && !(pScan->Mask & SDK_MMI_POINT)))
                {
//                    if (sdkKeyEqual(key, KEY_DOWN))
//                    {
//                        pScan->Contents[strlen((const char *) pScan->Contents)] = '.';
//                    }
//                    else
                    {
                        pScan->Contents[strlen((const char *) pScan->Contents)] = key;
                    }

                    sdkMmiDisplayScanf(pScan);
                    continue;
                }
                else
                {
                    continue;
                }
            }


        }
        sysSleep(10);
    }
	tpClose();
	return SDK_SACAN_OK;

}
int sdkKbGetScanf(const s32 siOvertime, u8 *pheOut, const s32 siMinLen, const s32 siMaxLen, const u32 uiMode, const s32 siDispRow)
{
	
    SDK_KEY_SCANFMT *pScan;
    s32 rslt = 0;
	char buffer[128] = { 0 };
	lv_color_t foreColor;
	

    TraceTxt("/>>>>> sdkKbGetScanf#1");
    if (pheOut == NULL || siMinLen > SDK_MAX_STR_LEN || siMaxLen > SDK_MAX_STR_LEN ||
        siMinLen > siMaxLen) //  || (siDispRow > SDK_DISP_BOTTOM_LINE))
    {
        return SDK_PARA_ERR;
    }
    TraceTxt("/>>>>> sdkKbGetScanf#2");
	pScan = (SDK_KEY_SCANFMT *) sdkSysGetMem(sizeof(SDK_KEY_SCANFMT));
    if (pScan == NULL)
    {
        return SDK_ERR;
    }
    TraceTxt("/>>>>> sdkKbGetScanf#3 ==> [%d]", pheOut[0]);
    memset(pScan, 0, sizeof(SDK_KEY_SCANFMT));
    if (pheOut[0] > siMaxLen)
    {
        sdkSysFreeMem(pScan);
        return SDK_PARA_ERR;
    }
    TraceTxt("/>>>>> sdkKbGetScanf#4");
    pScan->Contents[0] = pheOut[0];
    memcpy(&pScan->Contents[1], &pheOut[1], pheOut[0]);
    TraceTxt("/>>>>> sdkKbGetScanf#5");
    pScan->MinLen = (u8) siMinLen;
    pScan->MaxLen = (u8) siMaxLen;
    pScan->Mask = uiMode;
    pScan->RowNo = siDispRow;
    TraceTxt("/>>>>> sdkKbGetScanf#6");

	
	if (pheOut[0] > 0)
	{
		foreColor = FORE_COLOR;
		memcpy(buffer, &pheOut[1], pheOut[0]);
	}
	else
	{
		foreColor = GRAY_COLOR;
		getUiMessage(40, buffer);
	}

	if (pwdLabel == NULL)	
		pwdLabel = scrDrawRect(10, siDispRow*ROW_HEIGHT, 300, ROW_HEIGHT+5, FONT_L, getMenuColor(), foreColor, buffer);
	else
		scrUpdateRectText(pwdLabel, foreColor, buffer);


    rslt = sdkConverScanf(siOvertime, pScan);
    TraceTxt("/>>>>> sdkKbGetScanf#7");
    if (rslt == SDK_ERR_DEV_TRIGGERED)
    {
        sdkSysFreeMem(pScan);
        return rslt;
    }
    TraceTxt("/>>>>> sdkKbGetScanf#8");
    if (rslt == KEY_VALUE_ENTER)
    {
        pheOut[0] = strlen((const char *) pScan->Contents);
        memcpy(&pheOut[1], pScan->Contents, pheOut[0]);
        pheOut[pheOut[0] + 1] = 0;

    }
    TraceTxt("/>>>>> sdkKbGetScanf#9");
    sdkSysFreeMem(pScan);
    TraceTxt("/>>>>> sdkKbGetScanf#10");
    return rslt;
}
int pubGetWiFiPassword(int row, int minLen, int maxLen, int timeout, unsigned char *data)
{
	int result = 0;
	result = sdkKbGetScanf(timeout, data, minLen, maxLen, SDK_MMI_NUMBER|SDK_MMI_LETTER|SDK_MMI_SYMBOL|SDK_MMI_WIFIPASS, EDIT_ROW);
	pwdLabel = NULL;
	return result;
}
//=================================================================================================
#define ICCARD_SLOT	0
#define PSAM_SLOT	1
//=================================================================================================
int detectSmartCard(void)
{
	int result = 0;
	u32 times = 50;

	if (sdkIccOpen(ICCARD_SLOT) != SDK_ICC_OK)
	{
		result = -110;
		return result;
	}

	while (times--)
	{
		s32 key = 0;
		IccAtr atr = {0};
		u8 asciiAtr[64 + 1] = {0};

		TraceTxt("detectSmartCard::waiting ...");

		key = pubKeyGet(FALSE);
		if (key == KEY_VALUE_ESC)
		{
			result = -111;
			break;
		}

		result = sdkIccPowerOn(ICCARD_SLOT, &atr);
		if (result != SDK_ICC_OK)
		{
			sdkSysSleep(500);
			continue;
		}

		break;
	}

	TraceTxt("==> result[%d] times[%d]", result, times);

	if (times <= 0)
		result = -112;

	return result;
}
int closeSmartCard(void)
{
	int result = 0;
	result = sdkIccPowerOff(ICCARD_SLOT);
	TraceTxt("closeSmartCard::sdkIccPowerOff [%d]", result);
	result = sdkIccClose(ICCARD_SLOT);
	TraceTxt("closeSmartCard::sdkIccClose [%d]", result);
	return result;
}
static int smartCardActionA(char *cpin, unsigned char *encryptedFactoryKey, unsigned char *encryptedMasterKey, unsigned char *encryptedKcv)
{
	int result = 0;
	ApduSend apduSend;
	ApduResp apduResp;
	unsigned short hexPin;
	unsigned char temp[8];
	int checkFactory = 0;
	int checkMaster = 0;


	///////////// SELECT APP /////////////
	memset (&apduSend, 0x00, sizeof(ApduSend));
	memset (&apduResp, 0x00, sizeof(ApduResp));
	memcpy(apduSend.mCommand, "\x00\xA4\x04\x00", 4); // CLA,INS,P1,P2
	apduSend.mLc = 0x08;
	memcpy(apduSend.mDataIn, "\x00\x00\x50\x4E\x41\x4B\x43\x53", 8); // CommandData
	apduSend.mLe = 0xFF;
	result = sdkIccExchangeApdu(ICCARD_SLOT, &apduSend, &apduResp);
	TraceTxt("SELECT ==========>>>>>>> iccExchangeAPDU[%d]:[%02X-%02X]", result, apduResp.mSWA, apduResp.mSWB);
	if ((apduResp.mSWA == 0x90) && (apduResp.mSWB == 0x00))
	{
		unsigned char availableData[4] = { 0 };
		memset(availableData, 0x00, sizeof(availableData));
		memcpy (availableData, apduResp.mDataOut, apduResp.mLenOut);
		TraceExt(availableData, apduResp.mLenOut, "Available Data [%d] : ", apduResp.mLenOut);
	}
	else
	{
		return -110;
	}


	///////////// CHECK PIN /////////////
	hexPin = F_STR_ATOI(cpin, 10);
	memcpy (temp, (unsigned char*)(&hexPin), 2);
	memset (&apduSend, 0x00, sizeof(ApduSend));
	memset (&apduResp, 0x00, sizeof(ApduResp));
	memcpy(apduSend.mCommand, "\x5C\x20\x00\x00", 4); // CLA,INS,P1,P2
	apduSend.mLc = 0x02;
	apduSend.mDataIn[0] = temp[1];
	apduSend.mDataIn[1] = temp[0];
	result = sdkIccExchangeApdu(ICCARD_SLOT, &apduSend, &apduResp);
	TraceTxt("PIN ==========>>>>>>> iccExchangeAPDU[%d]PIN[%02X-%02X]:[%02X-%02X]",
			result, apduSend.mDataIn[0], apduSend.mDataIn[1], apduResp.mSWA, apduResp.mSWB);
	if ((apduResp.mSWA == 0x90) && (apduResp.mSWB == 0x00))
	{
		// PIN is Correct
	}
	else
	{
		return -111;
	}


	///////////// READ ENCRYPTED FACTORY Part1 /////////////
	memset (&apduSend, 0x00, sizeof(ApduSend));
	memset (&apduResp, 0x00, sizeof(ApduResp));
	memcpy(apduSend.mCommand, "\x5C\xBD\x00\x00", 4); // CLA,INS,P1,P2
	apduSend.mLc = 0x00;
	apduSend.mLe = 0x80;
	result = sdkIccExchangeApdu(ICCARD_SLOT, &apduSend, &apduResp);
	TraceTxt("PIN ==========>>>>>>> iccExchangeAPDU[%d]PIN[%02X-%02X]:[%02X-%02X]",
			result, apduSend.mDataIn[0], apduSend.mDataIn[1], apduResp.mSWA, apduResp.mSWB);
	if ((apduResp.mSWA == 0x90) && (apduResp.mSWB == 0x00))
	{
		int i = 0;
		memcpy (encryptedFactoryKey, apduResp.mDataOut, 128);
		TraceExt(encryptedFactoryKey, 128, "encryptedFactoryKey");
		for (i = 0; i < 128; ++i) {
		  checkFactory |= encryptedFactoryKey[i];
		}
	}
	else
	{
		return -112;
	}



	///////////// READ ENCRYPTED MASTER Part1 /////////////
	memset (&apduSend, 0x00, sizeof(ApduSend));
	memset (&apduResp, 0x00, sizeof(ApduResp));
	memcpy(apduSend.mCommand, "\x5C\xBD\x01\x00", 4); // CLA,INS,P1,P2
	apduSend.mLc = 0x00;
	apduSend.mLe = 0x80;
	result = sdkIccExchangeApdu(ICCARD_SLOT, &apduSend, &apduResp);
	TraceTxt("PIN ==========>>>>>>> iccExchangeAPDU[%d]PIN[%02X-%02X]:[%02X-%02X]",
			result, apduSend.mDataIn[0], apduSend.mDataIn[1], apduResp.mSWA, apduResp.mSWB);
	if ((apduResp.mSWA == 0x90) && (apduResp.mSWB == 0x00))
	{
		int i = 0;
		memcpy (encryptedMasterKey, apduResp.mDataOut, 128);
		TraceExt(encryptedMasterKey, 128, "encryptedMasterKey");
		for (i = 0; i < 128; ++i) {
		  checkMaster |= encryptedMasterKey[i];
		}
	}
	else
	{
		return -113;
	}

	///////////// READ ENCRYPTED FACTORY Part2 /////////////
	memset (&apduSend, 0x00, sizeof(ApduSend));
	memset (&apduResp, 0x00, sizeof(ApduResp));
	memcpy(apduSend.mCommand, "\x5C\xBD\x03\x00", 4); // CLA,INS,P1,P2
	apduSend.mLc = 0x00;
	apduSend.mLe = 0x80;
	result = sdkIccExchangeApdu(ICCARD_SLOT, &apduSend, &apduResp);
	TraceTxt("PIN ==========>>>>>>> iccExchangeAPDU[%d]PIN[%02X-%02X]:[%02X-%02X]",
			result, apduSend.mDataIn[0], apduSend.mDataIn[1], apduResp.mSWA, apduResp.mSWB);
	if ((apduResp.mSWA == 0x90) && (apduResp.mSWB == 0x00))
	{
		int i = 0;
		memcpy (encryptedFactoryKey+128, apduResp.mDataOut, 128);
		TraceExt(encryptedFactoryKey, 128, "encryptedFactoryKey");
		for (i = 128; i < 256; ++i) {
		  checkFactory |= encryptedFactoryKey[i];
		}
	}
	else
	{
		return -114;
	}



	///////////// READ ENCRYPTED MASTER Part2 /////////////
	memset (&apduSend, 0x00, sizeof(ApduSend));
	memset (&apduResp, 0x00, sizeof(ApduResp));
	memcpy(apduSend.mCommand, "\x5C\xBD\x04\x00", 4); // CLA,INS,P1,P2
	apduSend.mLc = 0x00;
	apduSend.mLe = 0x80;
	result = sdkIccExchangeApdu(ICCARD_SLOT, &apduSend, &apduResp);
	TraceTxt("PIN ==========>>>>>>> iccExchangeAPDU[%d]PIN[%02X-%02X]:[%02X-%02X]",
			result, apduSend.mDataIn[0], apduSend.mDataIn[1], apduResp.mSWA, apduResp.mSWB);
	if ((apduResp.mSWA == 0x90) && (apduResp.mSWB == 0x00))
	{
		int i = 0;
		memcpy (encryptedMasterKey+128, apduResp.mDataOut, 128);
		TraceExt(encryptedMasterKey, 128, "encryptedMasterKey");
		for (i = 128; i < 256; ++i) {
		  checkMaster |= encryptedMasterKey[i];
		}
	}
	else
	{
		return -115;
	}

	///////////// READ ENCRYPTED KCV /////////////
	memset (&apduSend, 0x00, sizeof(ApduSend));
	memset (&apduResp, 0x00, sizeof(ApduResp));
	memcpy(apduSend.mCommand, "\x5C\xBD\x02\x00", 4); // CLA,INS,P1,P2
	apduSend.mLc = 0x00;
	apduSend.mLe = 0x80;
	result = sdkIccExchangeApdu(ICCARD_SLOT, &apduSend, &apduResp);
	TraceTxt("PIN ==========>>>>>>> iccExchangeAPDU[%d]PIN[%02X-%02X]:[%02X-%02X]",
			result, apduSend.mDataIn[0], apduSend.mDataIn[1], apduResp.mSWA, apduResp.mSWB);
	if ((apduResp.mSWA == 0x90) && (apduResp.mSWB == 0x00))
	{
//		int i = 0;
		memcpy (encryptedKcv, apduResp.mDataOut, 128);
		TraceExt(encryptedKcv, 128, "encryptedKcv");
	}
	else
	{
		return -116;
	}


	if ((checkFactory == 0) || (checkMaster == 0))
		result = -114;
	else
		result = 0;


	return result;
}
static int smartCardActionB(char *cpin, unsigned char *encryptedFactoryKey, unsigned char *encryptedMasterKey)
{
	int result = 0;
	ApduSend apduSend;
	ApduResp apduResp;
	unsigned short hexPin;
	unsigned char temp[8];
	int checkFactory = 0;
	int checkMaster = 0;


	///////////// SELECT APP /////////////
	memset (&apduSend, 0x00, sizeof(ApduSend));
	memset (&apduResp, 0x00, sizeof(ApduResp));
	memcpy(apduSend.mCommand, "\x00\xA4\x04\x00", 4); // CLA,INS,P1,P2
	apduSend.mLc = 0x08;
	memcpy(apduSend.mDataIn, "\x6E\x00\x50\x4E\x41\x4B\x43\x53", 8); // CommandData
	apduSend.mLe = 0xFF;
	result = sdkIccExchangeApdu(ICCARD_SLOT, &apduSend, &apduResp);
	TraceTxt("SELECT ==========>>>>>>> iccExchangeAPDU[%d]:[%02X-%02X]", result, apduResp.mSWA, apduResp.mSWB);
	if ((apduResp.mSWA == 0x90) && (apduResp.mSWB == 0x00))
	{
		unsigned char availableData[4] = { 0 };
		memset(availableData, 0x00, sizeof(availableData));
		memcpy (availableData, apduResp.mDataOut, apduResp.mLenOut);
		TraceExt(availableData, apduResp.mLenOut, "Available Data [%d] : ", apduResp.mLenOut);
	}
	else
	{
		return -110;
	}


	///////////// CHECK PIN /////////////
	hexPin = F_STR_ATOI(cpin, 10);
	memcpy (temp, (unsigned char*)(&hexPin), 2);
	memset (&apduSend, 0x00, sizeof(ApduSend));
	memset (&apduResp, 0x00, sizeof(ApduResp));
	memcpy(apduSend.mCommand, "\x00\x20\x00\x00", 4); // CLA,INS,P1,P2
	apduSend.mLc = 0x02;
	apduSend.mDataIn[0] = temp[1];
	apduSend.mDataIn[1] = temp[0];
	result = sdkIccExchangeApdu(ICCARD_SLOT, &apduSend, &apduResp);
	TraceTxt("PIN ==========>>>>>>> iccExchangeAPDU[%d]PIN[%02X-%02X]:[%02X-%02X]",
			result, apduSend.mDataIn[0], apduSend.mDataIn[1], apduResp.mSWA, apduResp.mSWB);
	if ((apduResp.mSWA == 0x90) && (apduResp.mSWB == 0x00))
	{
		// PIN is Correct
	}
	else
	{
		return -111;
	}


	///////////// READ ENCRYPTED FACTORY /////////////
	memset (&apduSend, 0x00, sizeof(ApduSend));
	memset (&apduResp, 0x00, sizeof(ApduResp));
	memcpy(apduSend.mCommand, "\x00\xBD\x00\x00", 4); // CLA,INS,P1,P2
	apduSend.mLc = 0x00;
	apduSend.mLe = 0x80;
	result = sdkIccExchangeApdu(ICCARD_SLOT, &apduSend, &apduResp);
	TraceTxt("PIN ==========>>>>>>> iccExchangeAPDU[%d]PIN[%02X-%02X]:[%02X-%02X]",
			result, apduSend.mDataIn[0], apduSend.mDataIn[1], apduResp.mSWA, apduResp.mSWB);
	if ((apduResp.mSWA == 0x90) && (apduResp.mSWB == 0x00))
	{
		int i = 0;
		memcpy (encryptedFactoryKey, apduResp.mDataOut, 128);
		TraceExt(encryptedFactoryKey, 128, "encryptedFactoryKey");
		for (i = 0; i < 128; ++i) {
		  checkFactory |= encryptedFactoryKey[i];
		}
	}
	else
	{
		return -112;
	}



	///////////// READ ENCRYPTED MASTER /////////////
	memset (&apduSend, 0x00, sizeof(ApduSend));
	memset (&apduResp, 0x00, sizeof(ApduResp));
	memcpy(apduSend.mCommand, "\x00\xBD\x01\x00", 4); // CLA,INS,P1,P2
	apduSend.mLc = 0x00;
	apduSend.mLe = 0x80;
	result = sdkIccExchangeApdu(ICCARD_SLOT, &apduSend, &apduResp);
	TraceTxt("PIN ==========>>>>>>> iccExchangeAPDU[%d]PIN[%02X-%02X]:[%02X-%02X]",
			result, apduSend.mDataIn[0], apduSend.mDataIn[1], apduResp.mSWA, apduResp.mSWB);
	if ((apduResp.mSWA == 0x90) && (apduResp.mSWB == 0x00))
	{
		int i = 0;
		memcpy (encryptedMasterKey, apduResp.mDataOut, 128);
		TraceExt(encryptedMasterKey, 128, "encryptedMasterKey");
		for (i = 0; i < 128; ++i) {
		  checkMaster |= encryptedMasterKey[i];
		}
	}
	else
	{
		return -113;
	}


	if ((checkFactory == 0) || (checkMaster == 0))
		result = -114;
	else
		result = 0;


	return result;
}
int smartCardAction(char *pin, unsigned char *encryptedFactoryKey, unsigned char *encryptedMasterKey, unsigned char *encryptedKcv)
{
	int result = smartCardActionA(pin, encryptedFactoryKey, encryptedMasterKey, encryptedKcv);
	TraceTxt("&&&&&&&&&&&&&&& rsaSmartCardAction::FirstTry[%d] &&&&&&&&&&&&&&&", result);
	if (result != 0)
	{
		result = smartCardActionB(pin, encryptedFactoryKey, encryptedMasterKey);
	}
	TraceTxt("&&&&&&&&&&&&&&& rsaSmartCardAction::SecondTry[%d] &&&&&&&&&&&&&&&", result);
	return result;
}
int extractKeys(unsigned char *encryptedFactoryKey, unsigned char *encryptedMasterKey, unsigned char *encryptedKcv)
{
	int result = 0;
// 	char rsa_module[512+1] = { 0 }; // n
// 	char rsa_private_exp[512+1] = { 0 }; // d
// 	char rsa_public_exp[8+1] = { 0 }; // e
// 	unsigned char data[256] = { 0 };
// 	size_t dataLen;
// 	RSA *rsa = RSA_new();
// 	BIGNUM *n = BN_new();
// 	BIGNUM *e = BN_new();
// 	BIGNUM *d = BN_new();

// 	unsigned char factoryKey[16] = { 0x00 };
// 	int factoryLen = 0;
// 	unsigned char masterKey[16] = { 0x00 };
// 	int masterLen = 0;
// //	unsigned char kcvKey[16] = { 0x00 };
// 	unsigned char kcvCalculated[8] = { 0x00 };


// 	memset (kcvCalculated, 0x00, sizeof(kcvCalculated));


// 	memset (data, 0x00, sizeof(data));
// 	dataLen = sdkBase64Decode(PNA_RSA_MODULES, data);
// 	sdkBcdToAsc((u8*)rsa_module, data, dataLen);
// 	BN_hex2bn(&n, rsa_module);


// 	memset (data, 0x00, sizeof(data));
// 	dataLen = sdkBase64Decode(PNA_RSA_PRIVATE_EXP, data);
// 	sdkBcdToAsc((u8*)rsa_private_exp, data, dataLen);
// 	BN_hex2bn(&d, rsa_private_exp);


// 	memset (data, 0x00, sizeof(data));
// 	dataLen = sdkBase64Decode(PNA_RSA_PUBLIC_EXP, data);
// 	sdkBcdToAsc((u8*)rsa_public_exp, data, dataLen);
// 	BN_hex2bn(&e, rsa_public_exp);

// 	/*
// 	 * The n, e and d parameters can be obtained by calling RSA_get0_key().
// 	 * If they have not been set yet, then *n, *e and *d will be set to NULL.
// 	 */
// 	RSA_set0_key(rsa, n, e, d);

// 	TraceTxt("Going to decrypt ...");

// 	factoryLen = RSA_private_decrypt(256, encryptedFactoryKey, factoryKey, rsa, RSA_PKCS1_PADDING);
// 	TraceExt(factoryKey, factoryLen, "factoryKey[%d]", factoryLen);

// 	masterLen = RSA_private_decrypt(256, encryptedMasterKey, masterKey, rsa, RSA_PKCS1_PADDING);
// 	TraceExt(masterKey, masterLen, "masterKey[%d]", masterLen);



// 	TraceTxt("Going to Inject ...");

// 	if ((factoryLen <= 0) || (masterLen <= 0))
// 		return -1;

// 	result = factoryKeyInject(factoryKey, factoryLen);
// 	if (result < 0)
// 		return -2;

// 	result = encryptedMasterKeyInject(masterKey, masterLen);
// 	if (result < 0)
// 		return -3;

// 	result = logonMacKeyInject(masterKey, masterLen);
// 	if (result < 0)
// 		return -4;


// 	getKcv(PED_KEY_TDES_TMK, TMK_INDEX, kcvCalculated);
// 	if (memcmp (encryptedKcv, kcvCalculated, 3) != 0)
// 	{
// 		return -5;
// 	}


	return result;
}
//=================================================================================================
static int getBillType(char *billId, int len, char *organizationName)
{
	int result = -4;
	char n = billId[len - 2];
	TraceTxt ("************************** n[%c][%d][%02X] *****************************", n, n, n);	
	if (n == '0')
	{
		getUiMessage(331, organizationName); //  Public Services | Pasargad Life Insurance
		result = 0;
	} 
	else if (n == '1') 
	{
		getUiMessage(110, organizationName); // Water
		result = 1;
	} 
	else if (n == '2') 
	{
		getUiMessage(111, organizationName); // Electricity
		result = 2;
	}
	else if (n == '3') 
	{
		getUiMessage(112, organizationName); // Gas
		result = 3;
	} 
	else if (n == '4') 
	{
		getUiMessage(113, organizationName); // Telephone
		result = 4;
	} 
	else if (n == '5') 
	{
		getUiMessage(114, organizationName); // Cellphone
		result = 5;
	} 
	else if ((n == '6') || (n == '7')) 
	{
		getUiMessage(115, organizationName); // Municipality
		result = 6;
	} 
	else if (n == '8') 
	{
		getUiMessage(329, organizationName); // Taxation
		result = 8;
	} 
	else if (n == '9') 
	{
		getUiMessage(330, organizationName); // Driving Policy
		result = 9;
	}
	else
	{
		getUiMessage(118, organizationName); // Invalid Bill
		return -4;
	}
	return result;
}
static int checkDigitBillPayment(char* input) 
{
	int len = strlen(input);
	int chkDigit = 0;
	int i = 0;
	int j = 2;
	int sum = 0;
	for (i = len - 2; i >= 0; i--) 
	{
		if (j == 8)
			j = 2;
		sum += (input[i] - '0') * j;
		j++;
	}
	if (11 - (sum % 11) > 9)
		chkDigit = 0;
	else
		chkDigit = 11 - (sum % 11);

	return chkDigit != (input[len - 1] - '0');
}
//-------------------------------------------------------------------------------------------------
int pubCheckBillId(char* billId, char *billType) 
{
	char billIdPadded[13 + 1] = { 0 };
	int d = strlen(billId);
	int result = -3;

	if ((d < 6) || (d > 13))
		return -1;


	pubPadLeft(billId, d, 13, billIdPadded, '0');

	if (checkDigitBillPayment(billIdPadded))
		return -2;

	result = getBillType(billId, d, billType);
	TraceTxt("<===== getBillType::result[%d] =====>", result);

	return result;
}
int pubCheckPaymentId(char *paymentId, char *billId, char *amount)
{
	int result = 0;
	char chkpaymentId1[13 + 1] = { 0 };
	char chkpaymentId2[(13 * 2) + 1] = { 0 };
	char temp[12 + 1] = { 0 };
	int d = strlen(paymentId);

	if ((d < 6) || (d > 13))
		return -5;

	memcpy(chkpaymentId1, paymentId, d-1);
	if (checkDigitBillPayment(chkpaymentId1))
		return -6;

	strcpy(chkpaymentId2, billId);
	strcat(chkpaymentId2, paymentId);
	if (checkDigitBillPayment(chkpaymentId2))
		return -7;
	
	memcpy(amount, paymentId, d-5);
	strcat(amount, "000");
	
	return SDK_OK;
}
//=================================================================================================
int asc2Int(char *s)
{
	if(s == NULL) return 0;
	else return my_atoi(s);
}
int convertToInt(char *inData, int fixLen)
{
	int Res = 0;
	int i = 0, len = 0;
	int s = 1;
	len = strlen(inData);
	if (fixLen > 0)
		len = fixLen;
	if (len <= 0)
		return -1;
	for (i = len - 1; i >= 0; i--)
	{
		switch (inData[i])
		{
		case '0':
			Res += (0 * s);
			break;
		case '1':
			Res += (1 * s);
			break;
		case '2':
			Res += (2 * s);
			break;
		case '3':
			Res += (3 * s);
			break;
		case '4':
			Res += (4 * s);
			break;
		case '5':
			Res += (5 * s);
			break;
		case '6':
			Res += (6 * s);
			break;
		case '7':
			Res += (7 * s);
			break;
		case '8':
			Res += (8 * s);
			break;
		case '9':
			Res += (9 * s);
			break;
		default:
			Res += (0 * s);
			break;
		}
		s *= 10;
	}
	return(Res);
}
long convertToLong(char *inData, int fixLen)
{
	long Res = 0; 
	int i = 0, len = 0;
	long s = 1;
	len = strlen(inData);
	if (fixLen > 0)
		len = fixLen;
	for (i = len - 1; i >= 0; i--)
	{
		switch (inData[i])
		{
		case '0':
			Res += (0 * s);
			break;
		case '1':
			Res += (1 * s);
			break;
		case '2':
			Res += (2 * s);
			break;
		case '3':
			Res += (3 * s);
			break;
		case '4':
			Res += (4 * s);
			break;
		case '5':
			Res += (5 * s);
			break;
		case '6':
			Res += (6 * s);
			break;
		case '7':
			Res += (7 * s);
			break;
		case '8':
			Res += (8 * s);
			break;
		case '9':
			Res += (9 * s);
			break;
		default:
			Res += (0 * s);
			break;
		}
		s *= 10;
	}
	return(Res);
}
double convertToDouble(char *inData, int fixLen)
{
	double Res = 0; 
	int i = 0, len = 0;
	double s = 1;
	len = strlen(inData);
	if (fixLen > 0)
		len = fixLen;
	for (i = len - 1; i >= 0; i--)
	{
		switch (inData[i])
		{
		case '0':
			Res += (0 * s);
			break;
		case '1':
			Res += (1 * s);
			break;
		case '2':
			Res += (2 * s);
			break;
		case '3':
			Res += (3 * s);
			break;
		case '4':
			Res += (4 * s);
			break;
		case '5':
			Res += (5 * s);
			break;
		case '6':
			Res += (6 * s);
			break;
		case '7':
			Res += (7 * s);
			break;
		case '8':
			Res += (8 * s);
			break;
		case '9':
			Res += (9 * s);
			break;
		default:
			Res += (0 * s);
			break;
		}
		s *= 10;
	}
	return(Res);
}
long long convertToLongLong(char* instr)
{
	long long retval = 0;
	for (; *instr; instr++)
	{
		retval = 10 * retval + (*instr - '0');
		//TraceTxt("<===== convertToLongLong::retval[%lld] =====>", retval);
	}
	return retval;
}
//=================================================================================================
int pubExtractTrack(char *track2Data, int track2Len)
{
	int result = 0;

	pubPadRight(track2Data, track2Len, 37, currentTransaction.Track2, '0');
	currentTransaction.Track2[16] = 'D';
	strcat (currentTransaction.Track2, "F");
	memcpy (currentTransaction.sqlTrx.MaskedPan, currentTransaction.Track2, 16);
	memcpy (currentTransaction.sqlTrx.MaskedPan+6, "******", 6);

	return result;
}
char *pubGetAppVersion(char *appVersion)
{
	strcpy (appVersion, PNA_APP_VERSION);
	return appVersion;
}


int isSpace(char c)
{
    if (c == '\t' || c == '\n' || c == ' ')
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

int my_atoi(const char *str)
{
    int s = 0;
    bool falg = false;

    while (*str == ' ')
    {
        str++;
    }
    if (*str == '-' || *str == '+')
    {
        if (*str == '-')
            falg = true;
        str++;
    }
    while (*str >= '0' && *str <= '9')
    {
        s = s * 10 + *str - '0';
        str++;
        if (s < 0)
        {
            s = 2147483647;
            break;
        }
    }
    return s * (falg ? -1 : 1);
}

long my_atol(const char *nptr)
{
    int c;
    long total;
    int sign;

    while (isSpace((int)(unsigned char)*nptr))
        ++nptr;

    c = (int)(unsigned char)*nptr++;
    sign = c;
    if (c == '-' || c == '+')
        c = (int)(unsigned char)*nptr++;

    total = 0;

    while (isDigit(c))
    {
        total = 10 * total + (c - '0');
        c = (int)(unsigned char)*nptr++;
    }

    if (sign == '-')
        return -total;
    else
        return total;
}

long long my_atoll(const char *nptr)
{
    int c;
    long long total = 0;
    int sign;

    while (isspace((unsigned char)*nptr))
        ++nptr;

    c = (unsigned char)*nptr++;
    sign = c;
    if (c == '-' || c == '+')
        c = (unsigned char)*nptr++;

    while (isdigit(c)) {
        total = 10 * total + (c - '0');
        c = (unsigned char)*nptr++;
    }

    return (sign == '-') ? -total : total;
}

