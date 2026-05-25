#ifndef _DDI_INNERKEY_H_
#define _DDI_INNERKEY_H_


#include "ddi_common.h"


#define PCIKEY_ALG_DES      (0X0)
#define PCIKEY_ALG_SM4      (0X1)


#define INNERKEY_IOCTL_INITIAL     0
#define INNERKEY_IOCTL_MACX919     1
#define INNERKEY_IOCTL_MACX9_9     2  //X9.9算法。

typedef enum _WKARITH
{
	WKTYPE_TMKENCRYPTED_WITHCHECKVLAUE = 0,
	WKTYPE_TMKENCRYPTED_NOCHECKVALUE   = 1,
	WKTYPE_PLAIN
	
}WKARITH;

typedef struct _macencrymod
{
	u32 m_keytype;
	u32 m_index;
	u8  *m_buf;
	u32 m_len;
}macencrymod_t;

/*内置密钥控制命令*/
typedef struct __str_INJECTCERT
{
    u8 *m_data;         //数据
    u16 m_filelen;      //文件总长度
    u16 m_len;          //数据长度
    u16 m_offset;       //当前偏移地址
    u8 m_type;          //类型
    u8 m_rfu[1];        //保留
}str_injectcert_t;

typedef struct __INNERKEY_CRYPTOGRAPHY
{
    u8 *m_datain;
    u8 *m_dataout;      
    u8 *m_key;          //根据不同加密定,可以是对于RSA,如果key==NULL,则根据m_type类型采用固定密钥
    u16 m_datainlen;
    u16 m_dataoutlen;   
    u16 m_keylen;
    u8  m_mod;          //bit7: 0:解密   1:加密
                        //bit6~4: 0:普通
                        //        其他保留          
                        //bit3~0: 0:SM4   1: DES   2:RSA公钥  3:RSA私钥
    u8  m_group;        //分组号
    u8  m_type;         //类型,如TMK、TPK、TAK等，
    u8  m_index;        //索引号
    u8  m_rfu[2];       //保留
}INNERKEY_CRYPTOGRAPHY_t;


typedef enum
{                                                                              
                        
     INNERKEY_ARITHTYPE_3DES  = 0,          //3DES                      
     INNERKEY_ARITHTYPE_SM4  = 1,           //SM4
     
}DDI_INNERKEY_ARITHTYPE;

typedef struct _INNERKEY_VERITYSIGNATURE
{
    u8 *m_filename;
    u32 m_addr;
    u32 m_len;
    u8  m_mod;
    u8  m_type;
    u8  m_ruf[2];
}INNERKEY_VERITYSIGNATURE_t;

typedef struct __INNERKEY_RSA_SAVE
{
    u32 m_filelen;      //文件总长度
    u32 m_fileoffset;   //文件偏移
    u8 *m_data;         //数据内容
    u8 *m_param;        //参数
    u8 *m_sn;           //机身号
    u16 m_datalen;      //数据长度
    u16 m_crc;          //CRC校验值
    u8 m_type;          //RSA类型,b7: 表示公钥/私钥， 0->私钥             1->公钥
                        //        b4~b0:类型,取值范围(0~31),0->嘉联 1->拉卡拉  
    u8 m_index;         //RSA索引
    U8 m_snlen;         //sn数据长度
    u8 m_paramlen;      //参数长度
}INNERKEY_RSA_SAVE_t;

typedef struct __INNERKEY_RSA_ENCRYPT
{
    u8 *m_in;           //输入数据
    u8 *m_out;          //输出数据
    u16 m_inlen;        //输入数据长度
    u16 m_outlen;    //输出数据的buf长度,返回输出长度
    u8 m_type;          //RSA类型, 0:私钥，1:公钥
    u8 m_index;         //RSA索引
    u8 m_arith;         //算法类型:0: 加密        1:解密 
    u8 m_rfu[1];        //预留,32位对齐
}INNERKEY_RSA_ENCRYPT_t;

typedef struct __INNERKEY_RSA_SIGN
{
    u8 *m_hash;           //输入数据
    u8 *m_digest;          //输出数据
    u16 m_hashlen;        //输入数据长度
    u16 m_digestlen;     //输出数据的buf长度
    u8 m_type;          //RSA类型, 0:私钥，1:公钥
    u8 m_index;         //RSA索引
    u8 m_arith;         //算法类型:    
                        //bit0:   0: 签名    1:验签 
                        //bit7~4: 表示签名算法，0:表示SHA256 ,  1: 表示SHA1，其他保留
    u8 m_rfu[1];        //预留,32位对齐
}INNERKEY_RSA_SIGN_t;

typedef struct __INNERKEY_FILECALC
{
    u8 *m_filename;     //文件名
    u32 m_offset;       //文件偏移
    u32 m_len;          //文件长度,为0:自动获取文件长度
    u8  *m_dest;        //输出数据buf
    u16 m_destlen;      //输出数据长度
    u8  m_calctype;     //计算类型(0->MD5,1->SHA1,2->SHA256等)
    u8  m_calcmode;     //计算模式(保留)
}INNERKEY_FILECALC_t;
typedef enum _INNERKEY_FILECALCTYPE
{
    FILECALETYPE_MD5 = 0,
    FILECALETYPE_SHA1 = 1,
    FILECALETYPE_SHA256 = 2,
}INNERKEY_FILECALCTYPE_t;

typedef struct __INNERKEY_SAVE_BASE64
{
    u8 *m_data;         //base64数据内容
    u8 *m_psw;          //密码数据(字符串)
    u16 m_datalen;      //数据长度
    u16 m_pswlen;       //密码长度
    u8 m_prefixtype;    //前缀类型(0:没有前缀，1:有head/end)
    u8 m_type;          //RSA类型,b7: 表示公钥/私钥， 0->私钥             1->公钥
                        //        b4~b0:类型,取值范围(0~31),0->嘉联 1->拉卡拉  
    u8 m_index;         //RSA索引
    u8 m_rfu[5];        //保留，传0
}INNERKEY_SAVE_BASE64_t;

typedef struct __INNERKEY_INJECTKEY
{
    //密钥信息
    u8 *m_cipher;           //密文
    u8 *m_checkval;         //Checkvalue
    u16 m_cipherlen;        //密文长度
    u8 m_checkvallen;       //Checkvalue长度
    u8 m_keygroup;          //组类别
    u8 m_keytype;           //密钥类型：FIX、TMK、WK...
    u8 m_keyindex;          //密钥索引
    u8 m_arithmod;         //算法方式:0:使用指定传输密钥加密
                            //         1:采用指定传输密钥作为分量1加密
                            //         其他保留
    u8 m_arithtype;         //算法类型：0：DES(3DES)，1:SM4
    //传输密钥信息
    u8 *m_transparam;       //传输密钥分量
    u8 m_transparamlen;     //传输密钥分量长度
    u8 m_transgroup;        //传输密钥组类别
    u8 m_transtype;         //传输密钥类型:FIX、TMK、WK...
    u8 m_transindex;        //传输密钥索引号
    u8 m_rfu[4];            //保留备用，默认清0
}INNERKEY_INJECTKEY_t;

//#define     DDI_INNERKEY_CTL_VER                (0) //获取内置密钥设备版本
//#define     DDI_INNERKEY_CTL_TKEY_INJECT        (1) //将临时密钥保存到指定密钥区
//#define     DDI_INNERKEY_CTL_TKEY_ENCRYPT       (2) //临时密钥加密
#define     DDI_INNERKEY_CTL_TKEY_DECRYPT       (3) //临时密钥解密
#define     DDI_INNERKEY_CTL_HKEY_ENCRYPT       (4) //双倍长区8字节加密
#define     DDI_INNERKEY_CTL_HKEY_DECRYPT       (5) //双倍长区8字节解密
#define     DDI_INNERKEY_CTL_KEY_CHECK          (6) //检测是否存在密钥
#define     DDI_INNERKEY_CTL_KEY_TAK_ENCRYPT_TAK    (7) //使用工作密钥加密工作密钥
#define     DDI_INNERKEY_CTL_INJECTCERT         (8)
#define     DDI_INNERKEY_CTL_GETCERT            (9)
#define     DDI_INNERKEY_CTL_CRYPTOGRAPHY       (10) //加解密
#define     DDI_INNERKEY_CTL_REQ_SECURE_DATA    (11) //请求解触发安全数据
#define     DDI_INNERKEY_CTL_SET_SECURE_DATA    (12) //设置解触发安全数据
#define     DDI_INNERKEY_CTL_VERITYSIGNATURE    (13) //增加校验文件签名
#define     DDI_INNERKEY_SAVE_RSAKEY            (14) //保存RSA密钥
#define     DDI_INNERKEY_CTL_RSAENCRYPT         (15) //使用RSAKEY加密，解密
#define     DDI_INNERKEY_CTL_RSASIGN            (16) //使用RSAKEY签名、验签
#define     DDI_INNERKEY_CTL_FILECALC           (17) //文件的数学计算(MD5,SHA1,SHA256,CRC等)
#define     DDI_INNERKEY_GET_RSAPARAM           (18) //获取RSA私钥参数
#define     DDI_INNERKEY_SAVE_BASE64KEY         (19) //解析并保存BASE64密钥,
#define     DDI_INNERKEY_CTL_INJECTKEY          (20) //注入KEY

//=====================================================
//对外函数声明
extern s32 ddi_innerkey_open (void);
extern s32 ddi_innerkey_close(void);
extern s32 ddi_innerkey_delete(u32 nKeygroupindex,u32 nKeytype,u32 nIndex);
extern s32 ddi_innerkey_inject (u32 nKeygroupindex,u32 nKeytype,u32 nIndex, const u8* lpKeyData, u32 lpKeyDatalen,u32 ArithType);
extern s32 ddi_innerkey_encrypt(u32 nKeygroupindex,u32 nKeytype,u32 nIndex, u8* lpKeyData, u32 lpKeyDatalen,u32 ArithType);
extern s32 ddi_innerkey_decrypt(u32 nKeygroupindex,u32 nKeytype,u32 nIndex, u8* lpKeyData, u32 lpKeyDatalen,u32 ArithType);
extern s32 ddi_innerkey_ioctl(u32 nCmd, u32 lParam, u32 wParam);
extern s32 ddi_innerkey_getHW21SNinfo(u8 *randfact,u32 randfactlen,u8 *HW21SNinfo,u32 *HW21SNinfolen);

extern void ddi_DES(u8 *key,u8 keylen,u8 *dat,u32 datalen,u8 mode);
//=================================================
typedef s32 (*core_ddi_innerkey_open) (void);
typedef s32 (*core_ddi_innerkey_close)(void);
typedef s32 (*core_ddi_innerkey_inject )(u32 nKeygroupindex,u32 nKeytype,u32 nIndex, const u8* lpKeyData, u32 lpKeyDatalen,u32 ArithType);
typedef s32 (*core_ddi_innerkey_delete )(u32 nKeygroupindex,u32 nKeytype,u32 nIndex);
typedef s32 (*core_ddi_innerkey_encrypt)(u32 nKeygroupindex,u32 nKeytype,u32 nIndex, u8* lpKeyData, u32 lpKeyDatalen,u32 ArithType);
typedef s32 (*core_ddi_innerkey_decrypt)(u32 nKeygroupindex,u32 nKeytype,u32 nIndex, u8* lpKeyData, u32 lpKeyDatalen,u32 ArithType);
typedef s32 (*core_ddi_innerkey_getHW21SNinfo)(u8 *randfact,u32 randfactlen,u8 *HW21SNinfo,u32 *HW21SNinfolen);
typedef s32 (*core_ddi_innerkey_ioctl)(u32 nCmd, u32 lParam, u32 wParam);

#endif



