

#ifndef _DLLEMVB_H_
#define _DLLEMVB_H_




//#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#pragma pack(push)
#pragma pack(4)



#include "../../dllemv/inc/dllemv.h" 

#include "../src/avl.h"
#include "../src/dllemvbtagbaselib.h"
#include "../src/dllemvbavloperate.h"

#define DATAAUTHENSUPPORT
#define PAYPASS_FUNC_SUPPORT
#define PAYWAVE_FUNC_SUPPORT
#define CONTACT_EMV
#define EXPRESSPAY_FUNC_SUPPORT
#define PUREPAY_FUNC_SUPPORT

#define SUPPORT_DUALINTERFACE
#undef SUPPORT_DUALINTERFACE
#ifndef EMVB_DEBUG
#define EMVB_DEBUG
#endif








typedef struct _EMVBERRORID   
{
    
    unsigned int Step;
    unsigned char Status;
	unsigned char L1;
	unsigned char L2;
	unsigned char L3;
	unsigned char SW12[2];
	unsigned char MsgOnError;
    
	
}EMVBERRORID;


#define DEKTAGTYPE_TAG  0
#define DEKTAGTYPE_TAGANDLEN 1
#define DEKTAGTYPE_TAGANDDATA  2



#define EMVB_DATAAUTH_ONLINEPIN               1
#define EMVB_DATAAUTH_OFFLINEPLAINTEXTPIN     2
#define EMVB_DATAAUTH_OFFLINEENCPIN           3
#define EMVB_DATAAUTH_INPUTPINSTATUS          4
#define EMVB_DATAAUTH_VERIFYIDCARD            5
#define EMVB_NEEDREFER                        6



#define EMVB_ERRID_L1_OK            0
#define EMVB_ERRID_L1_TIMEOUTERR    1
#define EMVB_ERRID_L1_TRANSERR     2
#define EMVB_ERRID_L1_PROTOERR     3


#define EMVB_ERRID_L2_SUCCESS         0
#define EMVB_ERRID_L2_CARDDATAMISSING 1
#define EMVB_ERRID_L2_CAMFAILED       2
#define EMVB_ERRID_L2_STATUSBYTES     3
#define EMVB_ERRID_L2_PARSINGERROR    4
#define EMVB_ERRID_L2_MAXLIMITEXCEEDED 5
#define EMVB_ERRID_L2_CARDDATAERR     6
#define EMVB_ERRID_L2_MAGNOTSUP       7
#define EMVB_ERRID_L2_NOPPSE          8
#define EMVB_ERRID_L2_PPSEFAULT       9
#define EMVB_ERRID_L2_EMPTYCANLIST    10
#define EMVB_ERRID_L2_IDSREADERR      11
#define EMVB_ERRID_L2_IDSWRITEERR     12
#define EMVB_ERRID_L2_IDSDATAERR      13
#define EMVB_ERRID_L2_IDSNOMATCHAC    14
#define EMVB_ERRID_L2_TERMINALDATAERR 15



#define EMVB_ERRID_L3_OK               0x00
#define EMVB_ERRID_L3_TIMEOUT          0x01
#define EMVB_ERRID_L3_STOP             0x02
#define EMVB_ERRID_L3_AMOUNTNOTPRESENT 0x03
#define EMVB_ERRID_L3_CARDMAGINSERT    0x04



//........Analyse.c
#define TAA_OFFLINE 0x40
#define TAA_ONLINE  0x80
#define TAA_DENIAL  0x00
#define TAA_TRYANOTERINTERFACE 0x01
#define TAA_DEFERRED_ONLINE 0x08    //sxl?2023


#define PROCESS_NEWTRANS           0
#define PROCESS_ONLINERESPONSE     1



typedef struct _EMVEntryPoint
{
	LISTAPPDATA *AppListCandidate;
	unsigned char AppListCandidatenum;
	unsigned char SelectedAppNo;
	
}EMVEntryPoint;



typedef struct _TRADEPARAMETER
{
    
    
    CAPK_STRUCT *CAPK;
	//WAVE_DEFAULT_STRUCT *DefaultPar;
	//WAVE_STXN_STRUCT *StxnPar;
    LISTAPPDATA *SelectedApp;
	LISTAPPDATA *AppListCandidate;
	unsigned char AppListCandidatenum;
    PAYPASSPREPROCEFLAG *gPaypassProceFlag;
    
	unsigned char bPrintReceipt:1;
	unsigned char bErrSDATL:1;
	unsigned char bErrAuthData:1;
	unsigned char bCombineDDA:1;
	unsigned char bCombineDDAFail:1;
	unsigned char bDDOLHasNoUnpredictNum:1;
	unsigned char bCDOL1HasNoUnpredictNum:1;
	unsigned char bCDOL2HasNoUnpredictNum:1;

	unsigned char VLPIndicator:1;
	unsigned char bCardConfirmVLP:1;
    unsigned char bAbleOnline:1;
	unsigned char bReversal:1;
	unsigned char bAdvice:1;
	unsigned char IfNeedRefer:1;
	unsigned char PaywaveCANAI:1;
    unsigned char PaywaveIUP:1;

	
    unsigned char PaywaveIUPperformed:1;
	unsigned char startdealiup:1;
    unsigned char canceldealiup:1;
	unsigned char HaveInputAmount:1;
	unsigned char BlkChkCardInBalckList:1;
	unsigned char IssuerScriptRequired:1;
	
	unsigned short AuthDataLen;
    unsigned char AuthData[2048+300];  //SM Ëã·¨µÄÊ±ºòÕâÀï¿ÉÄÜÈ±×ÊÔ´,Ê¹ÓÃAuthData
	unsigned char TransResult;
	unsigned char qPBOCOrMSD;
    unsigned char TransType;
	unsigned char SelectedAppNo;
	#ifdef EMV_LEVEL2TEST
	unsigned char EmvNowTask;
	#endif
	unsigned char MSDCVN17Support;
    unsigned char paywavetrackdataup;
	unsigned char paywavepdolfddaelement;
	unsigned char paywavecvntype;
	unsigned char PaywaveDRRI; // 1: Decline; 2: GoOnline; 
	unsigned char PINLen;
    unsigned char PIN[12];
	unsigned char onlinetradestatus;
	unsigned char TransResultBak;
	unsigned char ContactlessTermEFLEF;
    unsigned char ContactlessCVMRLEF;
	unsigned char PaypassOndevCTLEF;
	unsigned char SelectSuccessoutmsg;
	unsigned char PaypassSelectedPOSCIIID;
	unsigned char gSelectedaidindex;
	unsigned char ODAstaus;
	unsigned char ODASMstaus;
	unsigned char PaypassnUN;
	unsigned char cvmonlinepinreq;
	unsigned char GenerateACRetDataLen;
	unsigned char GenerateACRetData[255];
	unsigned char bretforminit;
	DISPSEQLISTDATA DispSeqListData;
	unsigned char appblockflag;
	unsigned char ReadLogFlag;
	unsigned char BlkChkCardNoSend;
	unsigned char AppType;
	unsigned char PaywaveAPLimitIndex;
	unsigned char DDATCForOnline;
	unsigned char VisaAPFlag;
	unsigned char VisaAPrandomdata[8];
	unsigned char VisaAPDDAFail;
	unsigned char VisaAPdoubledipflag;
	unsigned char paypassMissingPDOLDataFlag;
	unsigned char paypassgetdataflag;
	unsigned char paypassgetdatatag[4];
	unsigned char paypassidsrunflag;
	unsigned char rrpresponse;
	unsigned char DisabelDET;
	unsigned char paypassgacresponsetype;
	unsigned char IDSStatusInTorn;
	unsigned char DSSummary1LenInTorn;
	unsigned char DSSummary1InTorn[16];
	unsigned char IssuerResponseErrFlag;
	unsigned char Transactionlog[2048+2048+2048+512];
	unsigned int  Transactionloglen;
	unsigned char ifcmdsaved;
	//unsigned char ;
	unsigned char clrtornlog;
	unsigned char VisaVcasTransRslt[2+1];
	unsigned char paypassautomationtestflag;
    unsigned char expressGPOContainMobileCVM;
    unsigned char expressATC[2];
    unsigned char transrestartflag;           
    unsigned char ZeroAmountIndicator;        
    unsigned char StatusCheckIndicator;       
    unsigned char DiscoverDataStorageEnabled;
    unsigned char DiscoverDataUpdateRequired;
    unsigned char DiscoverDataStorWriteResults;
    unsigned char DiscoverExtendedLoggingEnabled;
    unsigned char DiscoverTearingRecoveryEnabled;
    unsigned char ResumeTransFlag;
    unsigned char DiscoverDSD_Hash[20];
    unsigned short DiscoverDSD_ContentLen;
    unsigned char DiscoverDSD_Content[2048]; 
    unsigned char ConfirmCodeVerif;
    unsigned char UsageCtrlChecksSkip;
    unsigned char DeferAuthorSupport;    
    unsigned char UnableGoOnline;
    unsigned char ExtSelectSupport;
    unsigned char ExtSelectionLen;
    unsigned char ExtSelection[16];
    unsigned char DiscoverCmpCardFeatureVerlen;
    unsigned char DiscoverCmpCardFeatureVer;
    unsigned char DiscoverCmpCardFeatureDesLen;
    unsigned char DiscoverCmpCardFeatureDes[252];
    unsigned short DiscoverCDADataLen;
    unsigned char DiscoverCDAData[512];
    unsigned char ClsTimeoutIndicator;
    unsigned char CurProcessIndicator;
    unsigned char DiscardLenErrAid;
    unsigned char CCIDExistInGPIO;
    unsigned char OfflineCAMSelected;
    unsigned char CVMValue;
    unsigned char CommProblem;
    unsigned char CompletionID;
    unsigned char ScriptResultAvailable;
    unsigned char NumValidOfAIDs;
    unsigned char MIRProtocolId;
    unsigned char Read_AFL_Num;
    unsigned char AFL_RecordNum;
    unsigned char SDADInTransacton;
    unsigned char ACInPerformTransResp;
    unsigned char IPKExpireDate[2];
}TRADEPARAMETER;



typedef struct _TRADERESARTPARAMETER
{
    
    unsigned char transrestartflag;
    
}TRADERESARTPARAMETER;


typedef void (*EMVBCORE_qPBOCIccIsoCommand)(APDU_SEND *ApduSend,APDU_RESP *apdu_r);
typedef unsigned char (*EMVBCORE_InputCreditPwd)(unsigned char pintype,unsigned char *ASCCreditPwd);
typedef void (*EMVBCORE_RandomNum)(unsigned char *RandomNum,unsigned int RandomNumLen);
typedef unsigned char (*core_termipkrevokecheck)(unsigned char *buf);
typedef int (*core_check_MatchTermAID)(unsigned char KernelID,unsigned char* aid,unsigned char aidLen,TERMAPP *Applist,unsigned char apptype);
typedef void (*core_ReadTermAID)(TERMAPP *Applist,unsigned char *TermApplistNum);
typedef void (*core_GetPANfromTrack2Equ)(unsigned char type);
typedef unsigned char (*core_sendverifysmmac)(unsigned char *veifydata,unsigned int veifydatalen);
typedef void (*core_paypassdelay)(unsigned char noresponse);
typedef unsigned char (*core_paypasssendDEK)(uintptr_t AppUnionStructaddr,unsigned int step,APDU_SEND *apdu_s);
typedef unsigned long long (*core_user_gettimetick)(void);
typedef void (*core_getrandombytes)(unsigned char *randomdata,unsigned int randomdatalen);
typedef void (*core_arith_des)(short encrypt,unsigned char *input,unsigned char *deskey);
typedef void (*core_arith_aes)(short encrypt,unsigned char *input,unsigned char *deskey, unsigned char aeskeylen);
typedef void (*core_emv_arith_hash)(unsigned char *data,unsigned int datalen,unsigned char *hashvalue,unsigned char type);
typedef int (*core_emv_arith_rsarecover)(unsigned char *m, unsigned int mLen, unsigned char *e, unsigned int eLen,unsigned char *input,unsigned char *output);
typedef int (*core_emv_arith_sm2veritysignature)(const char *pPkeyX, const char *pPkeyY, const char *pSignR, const char *pSignS,const char *sm3result);
typedef int (*core_emv_arith_sm3)(unsigned char *pInput, unsigned int ilen, unsigned char *pOutput);
typedef unsigned char (*core_DiscoverSaveTearLog)(unsigned char p1type);
typedef unsigned char (*core_DiscoverReadTearLogPdolData)(unsigned char *pdoldata, unsigned short *pdoldatalen, unsigned char *p1type);
typedef unsigned char (*core_DiscoverDeleteTearLog)(void);



typedef struct{

    TRADEPARAMETER *EMVTradeParam;
    unsigned char IPKModul[2048];
	unsigned char IPKModulLen;
    unsigned char ICCPKModul[248];
    unsigned char ICCPKModulLen;
	unsigned char *paypassccctimes;
	unsigned int  *paypassccctimer;
	EMVBERRORID *EmvErrID;
	OUTPARAMETERSET *pOutParameterSet;
	USERINTERFACEREQDATA *pUserInterfaceReqData;
    
	ERRORID              *pErrorID;
	PHONEMESSAGETABLEINFO *pphonemsgtable;
	EMVBCORE_qPBOCIccIsoCommand EMVB_qPBOCIccIsoCommand;
	EMVBCORE_InputCreditPwd EMVB_InputCreditPwd;
	EMVBCORE_RandomNum EMVB_RandomNum;
	core_senduserinterfacerequestdata senduserinterfacerequestdata;
	core_sendoutparamset sendoutparamset;
	core_sendDisData sendDisData;
	core_sendendapplicationdatarecord sendendapplicationdatarecord;
	core_promptremovecardsoundled promptremovecardsoundled;
	core_checkifcardintornlog checkifcardintornlog;
	core_RECOVERAC       RECOVERAC;
	core_freetornlogtempdata freetornlogtempdata;
	core_deletetornlog   deletetornlog;
	core_copytornrecorddata copytornrecorddata;
	core_addtornlog      addtornlog;
	core_termipkrevokecheck termipkrevokecheck;
	core_check_MatchTermAID check_MatchTermAID;
	core_ReadTermAID ReadTermAID;
	core_GetPANfromTrack2Equ CheckPANfromTrack2Equ;
	core_sendverifysmmac     sendverifysmmac;
	int (*InputPWD)(unsigned char ucPINTryCount, unsigned char ucIccEncryptWay, unsigned char *pheCreditPwd);
	int (*DispPromptData)(unsigned char ePromptType);
	int (*VerifyCardNo)(const unsigned char *pasPAN);
	core_emv_arith_hash emv_arith_hash;
	core_emv_arith_rsarecover emv_arith_rsarecover;
	core_emv_arith_sm2veritysignature emv_arith_sm2veritysignature;
	core_emv_arith_sm3 emv_arith_sm3;
	core_paypassdelay    paypassdelay;
	core_paypasssendDEK  paypasssendDEK;
    core_user_gettimetick user_gettimetick;
    core_arith_des      arith_des;
	core_arith_aes      arith_aes;//sxl?2017
	TornTransactionLogRecord *torntemprecord;
	core_retrivesavedtornrecord retrivesavedtornrecord;

    
    core_sendout paypass_sendout;
    core_DiscoverSaveTearLog discover_savetearlog;
    core_DiscoverReadTearLogPdolData discover_readtearlogpdoldata;
    core_DiscoverDeleteTearLog discover_deletetearlog;
    core_discoversendoutparamonetime sendoutparamonetime;
    core_discoveroperatorspecprocess_beforegpo discover_operatorspecprocess_beforegpo;
    core_discoveroperatorspecextendlog discover_operatorspecextendlog;
    core_discoveroperatorspecpostcomplete discover_operatorspecpostcomplete;
    core_checkifcardinblacklist checkifcardinblacklist;
    core_expressapplyDRL express_applyDRL;
    USERINTERFACEREQDATA *pUserInterfaceOnRestart;
    
}EMVBAppUnionStruct;


typedef struct{
	unsigned char method;
	unsigned char condition;
}ATTRIBUTE CVR;


typedef struct{
	CVR CVRList[120];
	unsigned char CVRListLen;
	unsigned char CVM_X[6];
	unsigned char CVM_Y[6];
}ATTRIBUTE CVMSTRCUT;




typedef struct
{
	unsigned char MobileVerLen;             //�ƶ�֧���汾�ų���
	unsigned char MobileVer;                //�ƶ�֧���汾��
	unsigned char MobileVerbexit;           //�ƶ�֧���汾�Ŵ��ڱ�־
	unsigned char BCInfoFileEF04Len;        //���п���Ϣ�ļ�(EF04)��¼������
	unsigned char BCInfoFileEF04;           //���п���Ϣ�ļ�(EF04)��¼��
	unsigned char BCInfoFileEF04bexit;      //���п���Ϣ�ļ�(EF04)��¼�����ڱ�־
	unsigned char MobileCardInfoRecord[108];//����Ϣ��¼����
	unsigned char MobileProcessKey[8];      //�ƶ�֧���Ĺ�����Կ
	unsigned char MobileCardSeq[10];        //�ƶ�֧����Ƭ���к�
	unsigned char MobileCardName[20];       //�ƶ�֧��������
	unsigned char MobileCardNo[10];         //�ƶ�֧������
	unsigned char Mobile2Equ[20];           //�ƶ�֧�����ŵ���Ч����
	unsigned char Mobile3Equ[54];           //�ƶ�֧�����ŵ���Ч����
	unsigned char MobileExpiredData[2];     //�ƶ�֧����Ч��
	unsigned char MobileGetTrackTime[8];    //�ƶ�֧���õ��ŵ����ݵ�ʱ��
    EMVBCORE_qPBOCIccIsoCommand EMVB_qPBOCIccIsoCommand;
}ATTRIBUTE MOBILECARDDATA;



#define DISCOVER_NORMALGPO     0
#define DISCOVER_DATAGPO       1
#define DISCOVER_RESUMEGPO     2



typedef enum _DISCOVERCONTAINERTYPE
{
    
    DISCOVERCONTAINER_Unallocated = 0,
    DISCOVERCONTAINER_Issuer,
    DISCOVERCONTAINER_Transient,
    DISCOVERCONTAINER_Operator
    
    
}DISCOVERCONTAINERTYPE;


typedef struct
{
    
    unsigned char ContainerID[4];
    unsigned char Record;
    unsigned char Type;
    unsigned char WriteCounter[2];
    unsigned char IntegrityCode[2];
    
    
}ATTRIBUTE DISCOVERDIRENTRY;




#include "../src/dllemvbcom.h"  

#ifndef EMV_LEVEL2TEST
extern EMVBAppUnionStruct *GlbEMVBApp_UnionStruct;
#endif
extern TRADEPARAMETER *gEMVTradeParam;
extern EMVEntryPoint *gEmvEntryPoint;



extern unsigned char Emvb_ProcessRestrict(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char Paypassb_TermRiskManage(EMVBAppUnionStruct *tempApp_UnionStruct);




extern unsigned char Paywaveb_GetAppCandidate(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char contactless_ChooseApp(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char Paywaveb_FinalSelectedApp(EMVBAppUnionStruct *App_UnionStruct);
extern unsigned char Paywaveb_InitialApp(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char Paywaveb_ReadAppData(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char Paywaveb_ProcessRestrict(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char Paywaveb_DataAuth(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char Paywaveb_UnableGoOnlineDeal(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char Paywaveb_OnLineDeal(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char Paywaveb_CheckExpDate(EMVBAppUnionStruct *tempApp_UnionStruct);




extern void Paypassb_packoutsignal(EMVBAppUnionStruct *tempApp_UnionStruct,unsigned int step);
extern void Paypassb_SetErrPar(EMVBAppUnionStruct *tempApp_UnionStruct,unsigned int step);
extern unsigned char Paypassb_GetAppCandidate(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char Paypassb_ChooseApp(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char Paypassb_FinalSelectedApp(EMVBAppUnionStruct *App_UnionStruct);
extern void Paypassb_initEMVobjBeforeGPO(EMVBAppUnionStruct *App_UnionStruct,unsigned char aidindex);
extern unsigned char Paypassb_InitialApp(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char Paypassb_ReadAppData(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char Paypassb_MSCheckCVM(EMVBAppUnionStruct *tempApp_UnionStruct);
extern void Paypassb_checkavn(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char Paypassb_computecryptochecksum(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char Paypassb_DataAuth(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char Paypassb_preGenACBalanceRead(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char Paypassb_CardHolderVerf(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char Paypassb_TermiAnalys(EMVBAppUnionStruct *tempApp_UnionStruct,unsigned char TermAnaResult);
extern unsigned char Paypassb_GenACBalanceRead(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char Paypassb_TransProcess(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char Paypassb_OnLineDeal(EMVBAppUnionStruct *tempApp_UnionStruct);
extern void Paypassb_AddDataToList_T(unsigned char *tag,unsigned char *dsttag);


extern unsigned char qPBOCb_GetAppCandidate(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char qPBOCb_FinalSelectedApp(EMVBAppUnionStruct *App_UnionStruct);
extern unsigned char qPBOCb_PreTrans(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char qPBOCb_InitialApp(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char qPBOCb_ReadAppData(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char qPBOCb_CardHolderVerf(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char qPBOCb_DataAuth(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char MSDb_ConstraintParam(EMVBAppUnionStruct *tempApp_UnionStruct);




extern unsigned char EMVb_AppSelect(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char Emvb_ChooseApp(EMVBAppUnionStruct *App_UnionStruct);
extern unsigned char Emvb_ChooseContactApp(EMVBAppUnionStruct *App_UnionStruct,unsigned char *tempsmstempaid);
extern unsigned char Emvb_UserSelectResult(EMVBAppUnionStruct *App_UnionStruct);
extern unsigned char Emvb_RebuildApplist(EMVBAppUnionStruct *App_UnionStruct);
extern unsigned char Emvb_FinalSelectedApp(EMVBAppUnionStruct *App_UnionStruct);
extern unsigned char Emvb_InitialApp(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char Emvb_ReadAppData(EMVBAppUnionStruct *tempApp_UnionStruct,unsigned char cardtype);
extern unsigned char Emvb_DataAuth(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char Emvb_CardHolderVerf(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char Emvb_TermRiskManage(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char Emvb_TermiAnalys(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char Emvb_TransProcess(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char Emvb_UnableGoOnlineDeal(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char Emvb_OnLineDeal(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char Emvb_PreTransComplete(EMVBAppUnionStruct *tempApp_UnionStruct);


extern unsigned char Emvb_ReadEcData(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char Emvb_ReadEcResetThreshold(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char Emvb_StaticAuth(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char Emvb_ReadSelectRetData(SELECT_RET* selectRet,unsigned char* DataOut,unsigned short LenOut);


extern unsigned char emvb_InputCreditPwd(unsigned char pintype,unsigned char *ASCCreditPwd);
extern void EMVBcdAdd(unsigned char *Dest,unsigned char *Src,unsigned char Len);

extern unsigned char PaywaveAP_DataAuth(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char EMVStrPos(unsigned char *Src,unsigned char chr );
extern unsigned char Paypassb_TermActAnaly(EMVBAppUnionStruct *tempApp_UnionStruct);
extern void Emvb_CheckVer(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char Emvb_CheckExpDate(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char Emvb_CheckDataMissSDA(EMVBAppUnionStruct *tempApp_UnionStruct);
extern void Emvb_CheckAUC(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char Emv_CommandReadATC(APDU_SEND *apdu_s);
extern unsigned char Emv_CommandReadLOATC(APDU_SEND *apdu_s);
extern unsigned char Emvb_CheckVelocity(unsigned char bATCExist,unsigned char bLOATCExist);
extern unsigned char Emvb_CombineDDA_FirstHalf(EMVBAppUnionStruct *tempApp_UnionStruct);


//SM2
extern unsigned char SM_DataAuth(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char PaypassbAnalyCvmlist_cmpamount(unsigned char *CVMamount,unsigned char type);
extern unsigned char Emvb_Paywave_ScriptProcess(unsigned char tag,EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char Emvb_DOLProcessFunc(unsigned char type,unsigned char* DOL,unsigned short DOLLen,unsigned char* DOLData,unsigned short* DOLDataLen, EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char Emvb_ParseAndStoreCardResponse(EMVBAppUnionStruct *tempApp_UnionStruct,unsigned char *DataOut,unsigned short *DataOutIndex,unsigned char *parsebInTable,unsigned char readstep);
extern unsigned char Emvb_DOLProcess(unsigned char type, unsigned char * DOL,unsigned short DOLLen,unsigned char* DOLData,unsigned short* DOLDataLen,EMVBAppUnionStruct *tempApp_UnionStruct);
extern void PostReadReocrd(APDU_SEND *apdu_s,unsigned char sfi,unsigned char record_num);
extern void PostReadApp(unsigned short i,unsigned char nextflag,TERMAPP *temptermapp,APDU_SEND *apdu_s);
extern void Emvdes(unsigned char *input,unsigned char *output,unsigned char *deskey,int flag);
extern unsigned char Emvb_Ec_LessThanResetAmount(void);
extern unsigned char SM_SignatureVerf(EMVBAppUnionStruct *tempApp_UnionStruct,unsigned char* dgtsgnt, unsigned char* Datatbsign, unsigned short DatatbsignLen, unsigned char *pkdata, unsigned short pkdatalen);
extern unsigned char paypassb_SendDEKSignal(EMVBAppUnionStruct *tempApp_UnionStruct,unsigned int step,APDU_SEND *apdu_s);
extern unsigned char Paypassb_PDOLProcess(EMVBAppUnionStruct *tempApp_UnionStruct,APDU_SEND *apdu_s,unsigned char type);
extern unsigned char Paypassb_RRP(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char Paypassb_Getdata_BeforeReadRecord(EMVBAppUnionStruct *tempApp_UnionStruct,unsigned char readrecordparseerr);
extern unsigned char paypassb_idsprocess(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char paypassb_idsprocess_afterreadrecord(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char paypassb_ProcessRestrict(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char Paypassb_PreGENACPUTDATA(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char Paypassb_PostGENACPUTDATA(EMVBAppUnionStruct *tempApp_UnionStruct);
extern void paypassb_OWHF2(EMVBAppUnionStruct *tempApp_UnionStruct,unsigned char *inputPD,unsigned char *outputR);
extern void paypassb_OWHF2AES(EMVBAppUnionStruct *tempApp_UnionStruct,unsigned char *inputC,unsigned char *outputR);
extern void Paypassb_AddListToList_T_T(unsigned char *srctag,unsigned char *dsttag);
extern unsigned char paypassb_checktag_inlists(unsigned char *tag,unsigned char taglen);
extern void Paypassb_AddListToList_withtagdata(unsigned char *srctag,unsigned char *srcdata,unsigned int srcdatalen,unsigned char *dsttag,unsigned char type);
extern unsigned char Paypassb_ProcessRestrict(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char Emvb_DealpaywaveIssuerAuthenData(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char Emvb_DealPaywaveIssuScript(EMVBAppUnionStruct *tempApp_UnionStruct);
extern void ContactlessKernel_InitOutcomePar(EMVBAppUnionStruct *tempApp_UnionStruc);
extern void PurePay_packoutsignal(EMVBAppUnionStruct *tempApp_UnionStruct,unsigned int step);



extern unsigned char DiscoverDPas_FinalSelectedApp(EMVBAppUnionStruct *App_UnionStruct);
extern void DiscoverDPas_ExtSelectionProcessing(EMVBAppUnionStruct *App_UnionStruct);
extern unsigned char DiscoverDPas_ReadDataStorage(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char DiscoverDPas_InitialApp(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char DiscoverDPas_ReadAppData(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char DiscoverDPas_DataAuth(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char DisCoverDPas_CardHolderVerf(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char DiscoverDPas_ProcessRestrict(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char DiscoverDPas_TermActAnaly(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char DiscoverDPas_TermiAnalys(EMVBAppUnionStruct *tempApp_UnionStruct,unsigned char TermAnaResult);
extern unsigned char DisCoverDPas_TransProcess(EMVBAppUnionStruct *tempApp_UnionStruct);
extern void DisCoverDPas_packoutsignal(EMVBAppUnionStruct *tempApp_UnionStruct,unsigned int step);
extern unsigned char DiscoverDPas_PostCompletion(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char DiscoverDPas_IUPorUpdata_FinalSelect(EMVBAppUnionStruct *App_UnionStruct);
extern unsigned char DiscoverDPas_DealIssuScript(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char DiscoverDPas_DealWriteDataStorage(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char DiscoverDPas_ScriptProcess(unsigned char tag,EMVBAppUnionStruct *tempApp_UnionStruct);


//express pay
extern unsigned char ExpressPay_InitialApp(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char ExpressPay_ReadAppData(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char ExpressPay_DataAuth(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char ExpressPay_ProcessRestrict(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char ExpressPay_CardHolderVerf(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char ExpressPay_TermRiskManage(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char ExpressPay_TermActAnaly(EMVBAppUnionStruct *tempApp_UnionStruct);
extern void Express_MagstripeGenUN(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char ExpressPay_TermiAnalys(EMVBAppUnionStruct *tempApp_UnionStruct,unsigned char TermAnaResult);
extern void ExpressPay_packoutsignal(EMVBAppUnionStruct *tempApp_UnionStruct,unsigned int step);
extern unsigned char ExpressPay_ResponseErr_GAC(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char ExpressPay_TransProcess(EMVBAppUnionStruct *tempApp_UnionStruct) ;
extern unsigned char ExpressPay_DealTrackData(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char ExpressPay_Processing_17_2_1(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char ExpressPay_FinalSelectedApp(EMVBAppUnionStruct *App_UnionStruct);


//pure pay
extern unsigned char PurePay_InitialApp(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char PurePay_ReadAppData(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char PurePay_DataAuth(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char PurePay_ProcessRestrict(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char Pure_CardHolderVerf(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char PurePay_TermRiskManage(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char PurePay_TermActAnaly(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char PurePay_TermiAnalys(EMVBAppUnionStruct *tempApp_UnionStruct,unsigned char TermAnaResult);
extern unsigned char PurePay_GetCardBalance(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char PurePay_TransProcess(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char PurePay_FirstFinalOutcomeMessagesProcessing(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char PurePay_OnlineResponseProcessing(EMVBAppUnionStruct *App_UnionStruct);
extern unsigned char PurePay_OnlineAdditionalTapCheck(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char PurePay_IUPorUpdata_FinalSelect(EMVBAppUnionStruct *App_UnionStruct);
extern unsigned char PurePay_FinalSelectedApp(EMVBAppUnionStruct *App_UnionStruct);



//MIR
extern unsigned char MIR_FinalSelectedApp(EMVBAppUnionStruct *App_UnionStruct);
extern unsigned char  MIR_TPMinitialization(EMVBAppUnionStruct *App_UnionStruct);
extern unsigned char MIR_CheckTagIsInTaglist(unsigned char* taglistdata, unsigned short taglistdatalen, unsigned char *tag, unsigned char taglen);
extern unsigned char MIR_CheckIfTagListInTLVList(unsigned char *taglist, int taglistlen, unsigned char *tlvlist, int tlvlistlen);
extern unsigned char MIR_InitialApp(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char MIR_ReadAppData(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char MIR_CardHolderVerf(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char MIR_ProcessRestrict(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char MIR_TermActAnaly(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char MIR_TermiAnalys(EMVBAppUnionStruct *tempApp_UnionStruct,unsigned char TermAnaResult);
extern unsigned char MIR_TransProcess(EMVBAppUnionStruct *tempApp_UnionStruct) ;
extern void MIR_packoutsignal(EMVBAppUnionStruct *tempApp_UnionStruct,unsigned int step);
extern unsigned char MIR_Proto02_TransProcInit(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char MIR_Proto02_ReadAppData(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char MIR_Proto02_ProcessRestrict(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char MIR_Proto02_CardHolderVerf(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char MIR_Proto02_AppAuthen(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char MIR_Proto02_KerActionAnalysis(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char MIR_Proto02_PerformTransRecoveryInit(EMVBAppUnionStruct *tempApp_UnionStruct);
extern unsigned char MIR_Proto02_CompleteTransaction(EMVBAppUnionStruct *tempApp_UnionStruct, unsigned char lcdataflag);


#pragma pack(pop)


#include "../src/dllemvbcom.h"

#endif







