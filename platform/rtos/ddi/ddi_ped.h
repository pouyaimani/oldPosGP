

#ifndef DDI_PED_H_
#define DDI_PED_H_


#include "ddi_common.h"




#define PED_TLK           0x01      //TLK
#define PED_AES_TMK       0x02      //AES Master  Key
#define PED_TDES_TMK      0x03      //TDES Master Key
#define PED_AES_TPK       0x04      //AES PIN Key
#define PED_TDES_TPK      0x05      //TDES PIN Key
#define PED_TAK           0x06      //MAC Key
#define PED_TDK           0x07      //DES Key
#define PED_TDES_TIK      0x10      //TDES DUKPT Key
#define PED_AES_TIK       0x20      //AES DUKPT Key




#define PED_RET_ERR_START  (-200)






typedef enum{
    
    PEDKCVCHECKMODE_PLAINTEXT = 0,     //明文密钥
    PEDKCVCHECKMODE_TDES_ENCRYPTZERO = 0x01,  //用TDES对8个字节0加密取几个字节
    PEDKCVCHECKMODE_AES_ENCRYPTZERO = 0x20,   //用TDES对8个字节0加密取几个字节
    
}E_PEDKCVCHECKMODE;



typedef enum{

    
    PED_PINBLOCKALG_ISO9564FORMAT_0 = 0,
    PED_PINBLOCKALG_ISO9564FORMAT_1,
    PED_PINBLOCKALG_ISO9564FORMAT_2,
    PED_PINBLOCKALG_ISO9564FORMAT_3,
    PED_PINBLOCKALG_ISO9564FORMAT_4,
    PED_PINBLOCKALG_ISO9564FORMAT_MAX
    
}E_PED_PINBLOCKALG;


// KeyType defines the cryptographic key type being derived 
typedef enum _AesDukptKeyType 
{
    AESDUKPT_KEYTYPE_2TDEA,
    AESDUKPT_KEYTYPE_3TDEA,
    AESDUKPT_KEYTYPE_AES128,
    AESDUKPT_KEYTYPE_AES192,
    AESDUKPT_KEYTYPE_AES256
    
}AesDukptKeyType;

// KeyUsage defines the possible key usages that can be derived 
typedef enum _AesDukptKeyUsage 
{
    
    AESDUKPT_USAGE_Key_Encryption_Key, 
    AESDUKPT_USAGE_PIN_Encryption, 
    AESDUKPT_USAGE_Message_Authentication_generation, 
    AESDUKPT_USAGE_Message_Authentication_verification, 
    AESDUKPT_USAGE_Message_Authentication_both_ways, 
    AESDUKPT_USAGE_Data_Encryption_encrypt, 
    AESDUKPT_USAGE_Data_Encryption_decrypt, 
    AESDUKPT_USAGE_Data_Encryption_both_ways, 
    AESDUKPT_USAGE_Key_Derivation, 
    AESDUKPT_USAGE_Key_Derivation_Initial_Key
    
}AesDukptKeyUsage;



typedef enum _TdesDukptKeyUsage
{

    TDESDUKPT_USAGE_PIN_Encryption,
    TDESDUKPT_USAGE_Message_Authentication_both_ways,
    TDESDUKPT_USAGE_Message_Authentication_verification,
    TDESDUKPT_USAGE_Data_Encryption_encrypt,
    
}TdesDukptKeyUsage;





typedef struct{
    
    u8 m_keygroupidx;      /*密钥组号*/
	u8 m_srckeytype;       /*发散该密钥的源密钥的密钥类型，不得低于dstkeytype所在的密钥级别*/
    u8 m_srckeyindex;      /*源密钥索引号*/
    u8 m_dstkeytype;       /*目的密钥类*/
    u8 m_dstkeyindex;      /*目的密钥索引号*/
    u32 m_dstkeylen;       /*目的密钥数据长度*/
    u8 m_dstkeyvalue[256]; /*目的密钥内容*/
    
}ST_PED_KEY_INFO;



typedef struct{
    
    u8 m_checkMode;        /*校验模式*/
    u32 m_checkdatalen;    /*校验数据长度*/
    u8 m_checkdata[256];   /*校验数据缓冲区*/
    
}ST_PED_KCV_INFO;



typedef struct{
    
    u32 m_pinblockdatalen;  /*pinblock数据长度*/
    u8 m_pinblockdata[512]; /*pinblock数据缓冲区*/
    u8 m_ksnlen;            /*ksn len*/
    u8 m_ksn[32];           /*ksn数据缓冲区(HEX格式KSN)*/
    
}ST_PED_PINBLOCKDATA;



typedef struct{
    
    u32 m_macdatalen;       /*macblock数据长度*/
    u8 m_macblockdata[256]; /*macblock数据缓冲区*/
    u8 m_ksnlen;            /*ksn len*/
    u8 m_ksn[32];           /*ksn数据缓冲区(HEX格式KSN)*/
    
}ST_PED_MACDATA;



typedef struct{
    
    u32 m_accountdatalen;       /*macblock数据长度*/
    u8 m_accountblockdata[256]; /*macblock数据缓冲区*/
    u8 m_ksnlen;                /*ksn len*/
    u8 m_ksn[32];               /*ksn数据缓冲区(HEX格式KSN)*/
    
}ST_PED_ACCOUNTDATA;



extern s32 ddi_ped_writekey(ST_PED_KEY_INFO *keyinfoin, ST_PED_KCV_INFO *kcvinfoin);
extern s32 ddi_ped_writeTIK(u8 ksnlenin, u8 *ksnin,ST_PED_KEY_INFO *keyinfoin, ST_PED_KCV_INFO *kcvinfoin);
extern s32 ddi_ped_entercardholderpininputmode(u8 keygroupindex, u8 pinkeytype, u8 pinkeyindex,u8 mode, u8 bypassenable, u8 minpinlen, u8 maxpinlen, u32 timeoutms);
extern s32 ddi_ped_exitcardholderpininputmode(void);
extern s32 ddi_ped_getpinblock(u8 keygroupidx,u8 pinkeytype, u8 pinkeyindex,u8 mode, u8 derivekeytype,u32 datainlen, u8 *datain, ST_PED_PINBLOCKDATA *pinblockdataout);
extern s32 ddi_ped_getmac(u8 keygroupidx,u8 mackeytype, u8 mackeyindex,u8 mode, u8 derivekeytype, u8 derivekeyusage, u32 datainlen, u8 *datain, ST_PED_MACDATA *macdataout);
extern s32 ddi_ped_encryptaccountdata(u8 keygroupidx,u8 tdkkeytype, u8 tdkkeyindex,u8 mode, u8 derivekeytype, u8 derivekeyusage, u32 datainlen, u8 *datain, ST_PED_ACCOUNTDATA *accountdataout);
extern s32 ddi_ped_regentdesdukptkey(u8 keygroupidx, u8 tdesdukptkeyindex ,u8 mode, u32 datainlen, u8 *datain);
extern s32 ddi_ped_regenaesdukptkey(u8 keygroupidx, u8 aesdukptkeyindex ,u8 mode, u32 datainlen, u8 *datain);
extern s32 ddi_ped_getkeykcv(u8 keygroupidx, u8 keytype, u8 keyindex, ST_PED_KCV_INFO *kcvinfoout);







typedef s32 (*core_ddi_ped_writekey)(ST_PED_KEY_INFO *keyinfoin, ST_PED_KCV_INFO *kcvinfoin);
typedef s32 (*core_ddi_ped_writeTIK)(u8 ksnlenin, u8 *ksnin,ST_PED_KEY_INFO *keyinfoin, ST_PED_KCV_INFO *kcvinfoin);
typedef s32 (*core_ddi_ped_entercardholderpininputmode)(u8 keygroupindex, u8 pinkeytype, u8 pinkeyindex,u8 mode, u8 bypassenable, u8 minpinlen, u8 maxpinlen, u32 timeoutms);
typedef s32 (*core_ddi_ped_exitcardholderpininputmode)(void);
typedef s32 (*core_ddi_ped_getpinblock)(u8 keygroupidx,u8 pinkeytype, u8 pinkeyindex,u8 mode, u8 derivekeytype,u32 datainlen, u8 *datain, ST_PED_PINBLOCKDATA *pinblockdataout);
typedef s32 (*core_ddi_ped_getmac)(u8 keygroupidx,u8 mackeytype, u8 mackeyindex,u8 mode, u8 derivekeytype, u8 derivekeyusage, u32 datainlen, u8 *datain, ST_PED_MACDATA *macdataout);
typedef s32 (*core_ddi_ped_encryptaccountdata)(u8 keygroupidx,u8 tdkkeytype, u8 tdkkeyindex,u8 mode, u8 derivekeytype, u8 derivekeyusage, u32 datainlen, u8 *datain, ST_PED_ACCOUNTDATA *accountdataout);
typedef s32 (*core_ddi_ped_regentdesdukptkey)(u8 keygroupidx, u8 tdesdukptkeyindex ,u8 mode, u32 datainlen, u8 *datain);
typedef s32 (*core_ddi_ped_regenaesdukptkey)(u8 keygroupidx, u8 aesdukptkeyindex ,u8 mode, u32 datainlen, u8 *datain);
typedef s32 (*core_ddi_ped_getkeykcv)(u8 keygroupidx, u8 keytype, u8 keyindex, ST_PED_KCV_INFO *kcvinfoout);



#endif

