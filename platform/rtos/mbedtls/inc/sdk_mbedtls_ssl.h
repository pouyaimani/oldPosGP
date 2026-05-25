#ifndef __SDK_MBEDTLS_SSL_H__
#define __SDK_MBEDTLS_SSL_H__


#include "net_sockets.h"
#include "havege.h"
#include "bignum.h"
#include "sha1.h"
#include "sha256.h"
#include "rsa.h"
#include "des.h"
#include "memory_buffer_alloc.h"
#include "x509_crt.h"
#include "entropy.h"
#include "ctr_drbg.h"
#include "ssl.h"
#include "error.h"
#include "platform.h"
#include "debug.h"

#define WIFI_ID_MASK                           0x0D000000
#define WIRELESS_ID_MASK                       0x08000000
#define BT_ID_MASK                             0x0c000000

#define MBEDTLS_DEBUG  sdkLogPrintf

#define k_malloc sdkSysGetMem
#define k_free sdkSysFreeMem

#define MEM_TLS_MALLOC(x)        k_malloc(x)
#define MEM_TLS_FREE(x)          k_free(x)

/**
 * 打开SSL连接。
 * 参数：
 * network_type: 网络类型，区分GPRS和WIFI。
 * socket_id：连接ID，GPRS和WIFI创建Socket时的返回值。
 * 
 * 返回值：成功返回0，否则 < 0。
 */
s32 sdk_mbedtls_ssl_open(s32 socket_id);

/**
 * 设置证书的Common Name，不需要时可以为NULL。
 * 参数：
 * host_name: 证书的Common Name。
 * 返回值：成功返回0，否则 < 0。
 */
s32 sdk_mbedtls_ssl_set_host_name(const char* host_name);

/**
 * 设置CA证书。
 * 参数：
 * cert：证书内容(PEM格式)。
 * cert_len: 证书长度。
 *
 * 返回值：成功返回0，否则 < 0。
 */
s32 sdk_mbedtls_ssl_set_ca_cert(u8* cert, u32 cert_len);

/**
 * 设置客户端私钥，不需要双向认证时可以不用调用。
 * 参数：
 * pk：私钥内容(PEM格式)。
 * pk_len: 私钥长度。
 *
 * 返回值：成功返回0，否则 < 0。
 */
s32 sdk_mbedtls_ssl_set_client_private_key(u8* pk, u32 pk_len);

/**
 * 设置客户端证书，不需要双向认证时可以不用调用。
 * 参数：
 * cert：证书内容(PEM格式)。
 * cert_len: 证书长度。
 * 
 * 返回值：成功返回0，否则 < 0。
 */
s32 sdk_mbedtls_ssl_set_client_cert(u8* cert, u32 cert_len);

/**
 * SSL握手。
 * 参数：
 * fail_msg: 握手失败信息。
 * fail_msg_len：握手失败信息buffer长度。
 * 
 * 返回值：成功返回0，否则 < 0。
 */
s32 sdk_mbedtls_ssl_handshake(u8* fail_msg, u32 fail_msg_len);

/**
 * SSL发送。
 * 参数：
 * buf: 发送内容buffer。
 * buf_size：发送内容长度。
 * 
 * 返回值：成功返回实际发送长度，否则 < 0。
 */
s32 sdk_mbedtls_ssl_send(const u8* buf, u32 buf_size);

/**
 * SSL接收。
 * 参数：
 * buf: 接收内容buffer。
 * buf_size：接收buffer长度。
 * 
 * 返回值：成功返回实际接收长度，否则 < 0。
 */
s32 sdk_mbedtls_ssl_recv(unsigned char* buf, u32 buf_size);

/**
 * 提取出证书信息到SDK_CERT_INFO格式
 *
 * Cert: 证书数据
 * CertLen: 证书数据长度
 * cert_info:证书信息
 */
s32 sdk_mbedtls_maths_rsaparsepk(const u8 *cert, u32 certLen,struct _TRENDIT_CERT_INFO *cert_info);

/**
 * 验证证书链
 *
 * Certs: 证书数据数组
 * CertsNum: 证书个数，第0个要求是根证书。 
 */
s32 sdk_mbedtls_maths_rsaverify_certchain(u8 **certs, u32 certs_num);
/**
 *   公钥验签
 *   Digst_alg: 摘要算法
 *   Hash: hash
 *   Sig: 签名数据
 *   pk：公钥
 */
s32 sdk_mbedtls_maths_rsapkverify(u8 digst_alg, const unsigned char *hash, unsigned char *sig, u8 *pk);
/**
 *   私钥验签
 *   Digst_alg: 摘要算法
 *   Hash: hash
 *   Sig: 签名数据
 *   SK：私钥
 */
s32 sdk_mbedtls_maths_rsaskverify(u8 digst_alg, const unsigned char *hash, unsigned char *sig, u8 *sk);
/**
 *   公钥签名
 *   Digst_alg: 摘要算法
 *   Hash: hash
 *   PK：公钥
 */
s32 sdk_mbedtls_pk_sign(u8 digst_alg, const unsigned char *hash, unsigned char *sig, u8 *pk);
/**
 *   私钥签名
 *   Digst_alg: 摘要算法
 *   Hash: hash
 *   PK：私钥
 */
s32 sdk_mbedtls_sk_sign(u8 digst_alg, const unsigned char *hash, unsigned char *sig, u8 *sk);

/**
 * 关闭SSL连接。
 *
 * 返回值：成功返回0，否则 < 0。
 */
s32 sdk_mbedtls_ssl_close(void);

#endif


