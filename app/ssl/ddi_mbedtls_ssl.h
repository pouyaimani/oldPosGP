#ifndef __DDI_MBEDTLS_SSL_H__
#define __DDI_MBEDTLS_SSL_H__


#include "mbedtls/net_sockets.h"
#include "mbedtls/bignum.h"
#include "mbedtls/sha1.h"
#include "mbedtls/sha256.h"
#include "mbedtls/rsa.h"
#include "mbedtls/des.h"
#include "mbedtls/memory_buffer_alloc.h"
#include "mbedtls/x509_crt.h"
#include "mbedtls/entropy.h"
#include "mbedtls/ctr_drbg.h"
#include "mbedtls/ssl.h"
#include "mbedtls/error.h"
#include "mbedtls/rsa.h"


typedef struct _TrenditSSL 
{
    uint8_t network_type; //WIFI或者GPRS
    int32_t socket_id;    //WIFI和GPRS创建套接字返回的索引
    char* host_name;
    mbedtls_entropy_context entropy;
    mbedtls_ctr_drbg_context ctr_drbg;
    mbedtls_ssl_config conf;
    mbedtls_ssl_context ssl;
    mbedtls_rsa_context rsa;
    mbedtls_dhm_context dhm;
    mbedtls_aes_context aes;
    mbedtls_x509_crt cacert;    //CA证书
    mbedtls_x509_crt own_cert; //客户端证书
    mbedtls_pk_context pk_key; //客户端私钥
    s32 m_ssl_handshake_status;
}TrenditSSL;




#define DDI_HANDSHAKE_STATUS_IDLE            0
#define DDI_HANDSHAKE_STATUS_HANDSHAKEING    1
#define DDI_HANDSHAKE_STATUS_SUCCESS         2
#define DDI_HANDSHAKE_STATUS_FAIL            3

#define MBEDTLS_NETWORK_TYPE_GPRS (0)
#define MBEDTLS_NETWORK_TYPE_WIFI (1)
#define MBEDTLS_NETWORK_TYPE_BT   (2)
#define MBEDTLS_NETWORK_TYPE_UNKOWN (2)

#define DDI_MBEDTLS_CTL_RSA_GEN_KEY               0  //生成rsa密钥
#define DDI_MBEDTLS_CTL_HANDSHAKE_ASYNC           1  //握手异步
#define DDI_MBEDTLS_CTL_GET_HANDSHAKE_RESULT      2  //获取握手结果
#define DDI_MBEDTLS_CTL_SUPPORT_HANDSHAKE_ASYNC   3  //是否支持异步握手

typedef struct _TRENDIT_CERT_INFO{    
    u8 PK[512];    
    u32 PKLen;    
    s8 subject[128];    
    s8 issuer[128];    
    s8 serial[32];
}TRENDIT_CERT_INFO;

typedef struct _str_rsa_gen_key_config{
    u8  *m_pers;      //个性化字符串
    u32 m_pers_len;   //个性化字符串长度
    u32 m_nbits;      //模位数长度
    s32 m_exponent;   //公开指数
}str_rsa_gen_key_config;

typedef struct _str_rsa_gen_key_result{
    u8 *N;              /*!<  The public modulus. */
    u8 *E;              /*!<  The public exponent. */
    u8 *D;              /*!<  The private exponent. */
    u8 *P;              /*!<  The first prime factor. */
    u8 *Q;              /*!<  The second prime factor. */
    u8 *DP;             /*!<  <code>D % (P - 1)</code>. */
    u8 *DQ;             /*!<  <code>D % (Q - 1)</code>. */
    u8 *QP;             /*!<  <code>1 / (Q % P)</code>. */
}str_rsa_gen_key_result;

typedef struct _str_mbedtls_handshake_result
{
    u8 *m_error_info;
    u32 m_error_info_len;
}str_mbedtls_handshake_result;

#define DDI_HASHTYPE_1     0
#define DDI_HASHTYPE_256   1

/**
 * 打开SSL连接。
 * 参数：
 * network_type: 网络类型，区分GPRS和WIFI。
 * socket_id：连接ID，GPRS和WIFI创建Socket时的返回值。
 * 
 * 返回值：成功返回0，否则 < 0。
 */
s32 ddi_mbedtls_ssl_open(s32 socket_id);

/**
 * 设置证书的Common Name，不需要时可以为NULL。
 * 参数：
 * host_name: 证书的Common Name。
 * 返回值：成功返回0，否则 < 0。
 */
s32 ddi_mbedtls_ssl_set_host_name(const char* host_name);

/**
 * 设置CA证书。
 * 参数：
 * cert：证书内容(PEM格式)。
 * cert_len: 证书长度。
 *
 * 返回值：成功返回0，否则 < 0。
 */
s32 ddi_mbedtls_ssl_set_ca_cert(u8* cert, u32 cert_len);

/**
 * 设置客户端私钥，不需要双向认证时可以不用调用。
 * 参数：
 * pk：私钥内容(PEM格式)。
 * pk_len: 私钥长度。
 *
 * 返回值：成功返回0，否则 < 0。
 */
s32 ddi_mbedtls_ssl_set_client_private_key(u8* pk, u32 pk_len);

/**
 * 设置客户端证书，不需要双向认证时可以不用调用。
 * 参数：
 * cert：证书内容(PEM格式)。
 * cert_len: 证书长度。
 * 
 * 返回值：成功返回0，否则 < 0。
 */
s32 ddi_mbedtls_ssl_set_client_cert(u8* cert, u32 cert_len);

/**
 * SSL握手。
 * 参数：
 * fail_msg: 握手失败信息。
 * fail_msg_len：握手失败信息buffer长度。
 * 
 * 返回值：成功返回0，否则 < 0。
 */
s32 ddi_mbedtls_ssl_handshake(u8* fail_msg, u32 fail_msg_len);

/**
 * SSL发送。
 * 参数：
 * buf: 发送内容buffer。
 * buf_size：发送内容长度。
 * 
 * 返回值：成功返回实际发送长度，否则 < 0。
 */
s32 ddi_mbedtls_ssl_send(const u8* buf, u32 buf_size);

/**
 * SSL接收。
 * 参数：
 * buf: 接收内容buffer。
 * buf_size：接收buffer长度。
 * 
 * 返回值：成功返回实际接收长度，否则 < 0。
 */
s32 ddi_mbedtls_ssl_recv(unsigned char* buf, u32 buf_size);

/**
 * 提取出证书信息到SDK_CERT_INFO格式
 *
 * Cert: 证书数据
 * CertLen: 证书数据长度
 * cert_info:证书信息
 */
s32 ddi_mbedtls_maths_rsaparsepk(const u8 *cert, u32 certLen,struct _TRENDIT_CERT_INFO *cert_info);

/**
 * 验证证书链
 *
 * Certs: 证书数据数组
 * CertsNum: 证书个数，第0个要求是根证书。 
 */
s32 ddi_mbedtls_maths_rsaverify_certchain(u8 **certs, u32 certs_num);
/**
 *   公钥验签
 *   Digst_alg: 摘要算法
 *   Hash: hash
 *   Sig: 签名数据
 *   pk：公钥
 */
s32 ddi_mbedtls_maths_rsapkverify(u8 digst_alg, const unsigned char *hash, unsigned char *sig, u8 *pk);
/**
 *   私钥验签
 *   Digst_alg: 摘要算法
 *   Hash: hash
 *   Sig: 签名数据
 *   SK：私钥
 */
s32 ddi_mbedtls_maths_rsaskverify(u8 digst_alg, const unsigned char *hash, unsigned char *sig, u8 *sk);
/**
 *   公钥签名
 *   Digst_alg: 摘要算法
 *   Hash: hash
 *   PK：公钥
 */
s32 ddi_mbedtls_pk_sign(u8 digst_alg, const unsigned char *hash, unsigned char *sig, u8 *pk);
/**
 *   私钥签名
 *   Digst_alg: 摘要算法
 *   Hash: hash
 *   PK：私钥
 */
s32 ddi_mbedtls_sk_sign(u8 digst_alg, const unsigned char *hash, unsigned char *sig, u8 *sk);

s32 ddi_mbedtls_ioctl(u32 nCmd, u32 lParam, u32 wParam);
/**
 * 关闭SSL连接。
 *
 * 返回值：成功返回0，否则 < 0。
 */
s32 ddi_mbedtls_ssl_close(void);


typedef s32 (*core_ddi_mbedtls_ssl_open)(s32 socket_id);
typedef s32 (*core_ddi_mbedtls_ssl_close)(void);
typedef s32 (*core_ddi_mbedtls_ssl_set_ca_cert)(u8* cert, u32 cert_len);
typedef s32 (*core_ddi_mbedtls_ssl_set_client_private_key)(u8* pk, u32 pk_len);
typedef s32 (*core_ddi_mbedtls_ssl_set_client_cert)(u8* cert, u32 cert_len);
typedef s32 (*core_ddi_mbedtls_ssl_handshake)(u8* fail_msg, u32 fail_msg_len);
typedef s32 (*core_ddi_mbedtls_ssl_send)(const u8* buf, u32 buf_size);
typedef s32 (*core_ddi_mbedtls_ssl_recv)(unsigned char* buf, u32 buf_size);
typedef s32 (*core_ddi_mbedtls_ssl_set_host_name)(const char* host_name);
typedef s32 (*core_ddi_mbedtls_ioctl)(u32 nCmd, u32 lParam, u32 wParam);
typedef s32 (*core_ddi_mbedtls_verify_certchain)(u8 **certs, u32 certsNum);         
typedef s32 (*core_ddi_mbedtls_parse_cert_info)(const  u8 *cert, u32 certLen, TRENDIT_CERT_INFO *certInfo);    
typedef s32 (*core_ddi_mbedtls_pk_verify_sign)(u8 digst_alg, const unsigned char *hash, unsigned char *sig, u8 *PK);
typedef s32 (*core_ddi_mbedtls_sk_verify_sign)(u8 digst_alg, const unsigned char *hash, unsigned char *sig, u8 *SK);
typedef s32 (*core_ddi_mbedtls_pk_sign)(u8 digst_alg, const unsigned char *hash, unsigned char *sig, u8 *PK);
typedef s32 (*core_ddi_mbedtls_sk_sign)(u8 digst_alg, const unsigned char *hash, unsigned char *sig, u8 *SK);








#endif


