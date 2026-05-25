

#ifndef  _SDKEMVMISC_H_
#define _SDKEMVMISC_H_




extern OUTPARAMETERSET gOutParameterSet;
extern USERINTERFACEREQDATA gUserInterfaceReqData;
extern USERINTERFACEREQDATA gUserInterfaceOnRestart;
extern ERRORID gERRID;



extern unsigned char sdkEmvMiscCheckCardInBlackList(unsigned char withpanseq);
extern void sdkEmvMiscSendOutParamOneTime(unsigned int step);



extern unsigned char DiscoverDPas_SaveTearLog(unsigned char p1type);
extern unsigned char DiscoverDPas_ReadTearLogPDOLData(unsigned char *pdoldata, unsigned short *pdoldatalen, unsigned char *p1type);
extern unsigned char DiscoverDPas_DeleteTearLog(void);
extern void DiscoverDPas_OperatorSpecProcessBeforeGPO(uintptr_t AppUnionStructaddr);
extern void DiscoverDPas_OperatorSpecExtendLog(uintptr_t AppUnionStructaddr);
extern void DiscoverDPas_OperatorSpecPostComplete(uintptr_t AppUnionStructaddr);
extern void sdkEmvMiscGetOutParameterSet(OUTPARAMETERSET *outparameterset);
extern void paypassb_SendUserInterfaceRequestData(unsigned int step);
extern void paypassb_SendOutParamSet(unsigned int step);
extern void paypassb_SendDisData(void);
extern void paypassb_SendEndApplicationDataRecord(void);
extern unsigned long long Paypassb_user_gettime_us(void);
extern void sdkEmvMiscGetUIRequestOnRestart(USERINTERFACEREQDATA *uirequestonrestart);
extern void sdkEmvMiscGetUIRequestOnOut(USERINTERFACEREQDATA *uirequestonout);
extern unsigned char SdkIccCheckIfMIRResumeTrans(void);




#endif


