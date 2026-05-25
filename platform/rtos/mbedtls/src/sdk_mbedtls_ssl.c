#include "sdkGlobal.h"
#include "sdk_mbedtls_ssl.h"

#define sdk_mbedtls_ENABLE
#ifdef sdk_mbedtls_ENABLE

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

static s32 g_mbedtls_fd = -1;
#define MBEDTLS_SEED_FILE_NAME "/mtd0/seedfile"

void dump_hex_buffer(const u8 *head, const u8 *wbuf, s32 wlen)
{
    int i = 0;
    int count = 16;
    int dump_buffer_len = count * 4 + 1;
    char *dump_buffer = k_malloc(dump_buffer_len);

    if(dump_buffer == NULL)
    {
        LOG_E("malloc %d Bytes error\r\n", dump_buffer_len);
        return;
    }
    MBEDTLS_DEBUG("dump %s %d bytes ==>", head, wlen);
    memset(dump_buffer, 0, dump_buffer_len);
    while (i < wlen) 
    {
        sprintf(dump_buffer + (i % count) * 4, "%02x  ", wbuf[i]);
        i++;
        if(i % count == 0)
        {
            MBEDTLS_DEBUG("%s \r\n", dump_buffer);
            memset(dump_buffer, 0, dump_buffer_len);
        }
    }
    if(i % count != 0)
    {
        MBEDTLS_DEBUG("%s \r\n", dump_buffer);
    }
    MBEDTLS_DEBUG("dump %s %d bytes <==", head, wlen);
    k_free(dump_buffer);

    return;
}

static void trendit_ssl_debug( void *ctx, int level,
                      const char *file, int line,
                      const char *str )
{
    MBEDTLS_DEBUG("%s(%d): %s", file+66, line, str );
}

static mbedtls_md_type_t trans_digst_alg(u8 digst_alg)
{
    if(digst_alg == DDI_HASHTYPE_1)
    {
        return MBEDTLS_MD_SHA1;
    }
    else if(digst_alg == DDI_HASHTYPE_256)
    {
        return MBEDTLS_MD_SHA256;
    }
    else
    {
        return MBEDTLS_MD_NONE;
    }
}

static int get_modulus_len(u8* key)
{
    u8 keyBitTag = *(key + 1);
    switch(keyBitTag)
    {
    case 0x08:
        return 256;
    case 0x04:
        return 128;
    case 0x02:
        return 64;
    default:
        return 256;
    }
}

static u8 get_pk_bit(u32 modulusLen)
{
    switch(modulusLen)
    {
    case 256:
        return 0x08;
    case 128:
        return 0x04;
    case 64:
        return 0x02;
    default:
        return 0x08;
    }
}

static int get_randoms( void *rng_state, unsigned char *output, size_t len )
{
    s32 ret;
    if( rng_state != NULL )
        rng_state  = NULL;
    if(output == NULL || len <= 0)
    {
            return DDI_ERR;
    }
    ret = sdkSysGetRandom(output,len);
    return ret == len ? 0 : -1;
}

#define  HANDSHAKE_METHOD_SYNC         0
#define  HANDSHAKE_METHOD_ASYNC        1

static s32 g_handshake_method = 0;

static void trendit_ssl_set_handshake_method(s32 handshake_method)
{

    g_handshake_method = handshake_method;
}

static s32  trendit_ssl_get_handshake_method()
{

    return g_handshake_method;
}


static s32 mbedtls_pk_context_init(mbedtls_rsa_context *rsa, u8 *PK)
{
    u8 rsa_e[3];

    u32 modulusLen;

    modulusLen = get_modulus_len(PK);

    mbedtls_rsa_init(rsa, MBEDTLS_RSA_PKCS_V15, 0 );

    memcpy(rsa_e,"\x01\x00\x01",3);
    mbedtls_mpi_read_binary(&rsa->E, rsa_e, 3);
    mbedtls_mpi_read_binary(&rsa->N, &PK[4], modulusLen);
    rsa->len = mbedtls_mpi_size(&rsa->N);

    if(mbedtls_rsa_check_pubkey(rsa) != 0)
    {
        mbedtls_rsa_free(rsa);
        return DDI_ERR;
    }
    return 0;
}
static s32 mbedtls_sk_context_init(mbedtls_rsa_context *rsa, u8 *SK)
{
    u8 rsa_e[3];
    u32 offset;
    u32 modulusLen;

    modulusLen = get_modulus_len(SK);

    mbedtls_rsa_init(rsa, MBEDTLS_RSA_PKCS_V15, 0 );

    memcpy(rsa_e,"\x01\x00\x01",3);
    mbedtls_mpi_read_binary(&rsa->E, rsa_e, 3);

    offset = 4;
    mbedtls_mpi_read_binary(&rsa->N,&SK[offset],modulusLen);
    rsa->len = mbedtls_mpi_size(&rsa->N);
    offset += modulusLen;
    mbedtls_mpi_read_binary(&rsa->D,&SK[offset],modulusLen);
    offset += modulusLen;
    mbedtls_mpi_read_binary(&rsa->P,&SK[offset],modulusLen>>1);
    offset += (modulusLen>>1);
    mbedtls_mpi_read_binary(&rsa->Q,&SK[offset],modulusLen>>1);
    offset += (modulusLen>>1);
    mbedtls_mpi_read_binary(&rsa->DP,&SK[offset],modulusLen>>1);
    offset += (modulusLen>>1);
    mbedtls_mpi_read_binary(&rsa->DQ,&SK[offset],modulusLen>>1);
    offset += (modulusLen>>1);
    mbedtls_mpi_read_binary(&rsa->QP,&SK[offset],modulusLen>>1);
    offset += (modulusLen>>1);
    if(mbedtls_rsa_complete(rsa) != 0)
    {
        mbedtls_rsa_free(rsa);
        return DDI_ERR;
    }

    if(mbedtls_rsa_check_privkey(rsa) != 0)
    {
        mbedtls_rsa_free(rsa);
        return DDI_ERR;
    }
    return 0;
}

static int32_t trendit_ssl_wrap_recv( void *ctx, unsigned char *buf, size_t len )
{
    TrenditSSL* thiz = (TrenditSSL *)ctx;
    s32 ret;
    u32 timetick = sdkSysGetTicks();

    do{
        //MBEDTLS_DEBUG("%s try to receive:%d bytes", __func__, len);
        if(MBEDTLS_NETWORK_TYPE_GPRS == thiz->network_type)
        {
            ret = ddi_gprs_socket_recv(thiz->socket_id, buf, len);
        }
        else if(MBEDTLS_NETWORK_TYPE_WIFI == thiz->network_type)
        {
            ret = ddi_wifi_socket_recv(thiz->socket_id, buf, len);
        }

        if(0 == ret)
        {
            ret = MBEDTLS_ERR_SSL_WANT_READ;
            
        }
        else
        {
            LOG_D("trendit_ssl_wrap_recv %d bytes %dms\r\n", ret, sdkSysGetTicks() - timetick);
        }
        ddi_watchdog_feed();
        //MBEDTLS_DEBUG("******ret=%d", ret);
    }while(0);
    
    return ret;
}

static int32_t trendit_ssl_wrap_send(void* ctx, const unsigned char *buf, size_t len)
{
    TrenditSSL* thiz = (TrenditSSL *)ctx;
    s32 has_send = 0;
    s32 ret;
    u32 timetick = sdkSysGetTicks();

    MBEDTLS_DEBUG("%s start send %d bytes\r\n", __func__, len);
    while(has_send < len) 
    {
        if(MBEDTLS_NETWORK_TYPE_GPRS == thiz->network_type)
        {
            ret = ddi_gprs_socket_send(thiz->socket_id, buf, len);
        }
        else if(MBEDTLS_NETWORK_TYPE_WIFI == thiz->network_type)
        {
            ret = ddi_wifi_socket_send(thiz->socket_id, buf, len);
        }
        
        if(ret == 0)
        {
            MBEDTLS_DEBUG("msleep 100ms and continue\r\n");
            ddi_misc_msleep(100);
            continue;
        }
        else if(ret < 0)
        {
            MBEDTLS_DEBUG("%s error returns %d, but send %d of %d bytes \r\n", __func__, ret, has_send, len);
            return -1;
        }
        MBEDTLS_DEBUG("%s has send %d of %d bytes\r\n", __func__, has_send, len);
        has_send += ret;
        ddi_watchdog_feed();
    }

    MBEDTLS_DEBUG("%s success, has send %d of %d bytes time:%dms  -%s\r\n", __func__, has_send, len, sdkSysGetTicks() - timetick, (MBEDTLS_NETWORK_TYPE_GPRS == thiz->network_type)?"GPRS":"WIFI");
    if(has_send > 0)
    {
        //dump_hex_buffer("ssl send", buf, has_send);
    }
    return has_send;

}

void trendit_ssl_destroy(TrenditSSL *thiz)
{
    if(thiz != NULL) 
    {
        mbedtls_x509_crt_free( &thiz->cacert );
        mbedtls_x509_crt_free( &thiz->own_cert);
        mbedtls_ssl_free( &thiz->ssl );
        mbedtls_ssl_config_free( &thiz->conf );
        mbedtls_ctr_drbg_free( &thiz->ctr_drbg );
        mbedtls_entropy_free( &thiz->entropy );
        mbedtls_rsa_free( &thiz->rsa );
        mbedtls_dhm_free( &thiz->dhm );
        mbedtls_aes_free( &thiz->aes );
        mbedtls_pk_free(&thiz->pk_key);
        thiz->socket_id = -1;
        if(thiz->host_name!=NULL)
        {
            k_free(thiz->host_name);
        }
        k_free(thiz);
    }
}

int32_t trendit_ssl_set_ca_cert(TrenditSSL* thiz, u8* cert, u32 cert_len)
{
    int32_t ret;
    //导入CA证书
    MBEDTLS_DEBUG( "Loading CA root certificate ..." );
    ret = mbedtls_x509_crt_parse( &thiz->cacert, (const unsigned char *) cert,
                          cert_len );
    if( ret != 0 )
    {
        MBEDTLS_DEBUG( "Loading the CA root certificate failed %d\r\n", ret);
        
        return ret;
    }
    
    MBEDTLS_DEBUG( "Loaing the CA root certificate ok \r\n");
    
    return ret;
}

int32_t trendit_set_client_private_key(TrenditSSL* thiz, u8* pk, u32 pk_len)
{
    int32_t ret;
    
    //导入客户端
    MBEDTLS_DEBUG("Loading the client key...\r\n");
    
    ret = mbedtls_pk_parse_key(&thiz->pk_key, pk, pk_len, NULL, 0);
    
    if(ret != 0)
    {
        MBEDTLS_DEBUG("Loading the client key failed\r\n");
        
        return ret;
    }
    MBEDTLS_DEBUG("Loading the client key ok\r\n");

    return ret;
}

int32_t trendit_ssl_set_client_cert(TrenditSSL* thiz, u8* cert, u32 cert_len)
{
    int32_t ret;
    //导入客户端证书
    MBEDTLS_DEBUG( "Loading the client certificate ...\r\n" );
    ret = mbedtls_x509_crt_parse( &thiz->own_cert, (const unsigned char *) cert,
                          cert_len );
    if( ret != 0 )
    {
        MBEDTLS_DEBUG( "Loading the client certificate failed %x\r\n");
        
        return ret;
    }
    MBEDTLS_DEBUG( "Loaing the client certificate ok \r\n", ret );

    return ret;
}


TrenditSSL* trendit_ssl_create( int32_t socket_id)
{
    int32_t ret;
    TrenditSSL* thiz = NULL;
    if(socket_id < 0)
    {
        MBEDTLS_DEBUG("trendit_ssl_create invalid socket_id:%d\r\n", socket_id);
        return NULL;
    }
    thiz = k_malloc(sizeof(TrenditSSL));
    if(thiz == NULL)
    {
        MBEDTLS_DEBUG("trendit_ssl_create alloc TrenditSSL failed, OOM!");
        return NULL;
    }

    mbedtls_ssl_init( &thiz->ssl );
    mbedtls_ssl_config_init( &thiz->conf );
    mbedtls_rsa_init( &thiz->rsa, MBEDTLS_RSA_PKCS_V15, MBEDTLS_MD_SHA256 );
    mbedtls_dhm_init( &thiz->dhm );
    mbedtls_aes_init( &thiz->aes );
    mbedtls_pk_init( &thiz->pk_key );
    mbedtls_x509_crt_init( &thiz->cacert );
    mbedtls_x509_crt_init( &thiz->own_cert );
    mbedtls_ctr_drbg_init( &thiz->ctr_drbg );
    mbedtls_entropy_init( &thiz->entropy );
    thiz->host_name = NULL;

    if((socket_id & WIFI_ID_MASK) == WIFI_ID_MASK)
    {
        thiz->network_type = MBEDTLS_NETWORK_TYPE_WIFI;
        thiz->socket_id = socket_id;
    }
    else if((socket_id & BT_ID_MASK) == BT_ID_MASK)
    {
        thiz->network_type = MBEDTLS_NETWORK_TYPE_BT;
        thiz->socket_id = socket_id;
    }
    else if((socket_id & WIRELESS_ID_MASK) == WIRELESS_ID_MASK)
    {
        thiz->network_type = MBEDTLS_NETWORK_TYPE_GPRS;
        thiz->socket_id = socket_id;
    }
    else
    {
        k_free(thiz);
        thiz = NULL;
    }

    // LOG_D("socket_id:0x%x, network_type:%d\r\n", socket_id, thiz->network_type);
    thiz->m_ssl_handshake_status = DDI_HANDSHAKE_STATUS_IDLE;
    return thiz;
}


s32 trendit_ssl_set_host_name(TrenditSSL* thiz, const char* host_name)
{
    if(thiz == NULL)
    {
        return -1;
    }
    if(thiz->host_name != NULL)
    {
        k_free(thiz->host_name);
    }
    thiz->host_name = NULL;
    if(host_name != NULL)
    {
        thiz->host_name = k_malloc(strlen(host_name) + 1);
        if(thiz->host_name == NULL)
        {
            MBEDTLS_DEBUG("trendit_ssl_create alloc host name failed, OOM!");
            
            return -1;
        }
        else
        {
            memcpy(thiz->host_name, host_name, strlen(host_name) + 1);
        }
    }
    return 0;
}

int32_t trendit_ssl_handshake(TrenditSSL* thiz, u8* fail_msg, u32 fail_msg_len)
{    
    int32_t ret = -1;
    uint32_t flags = -1;
    u32 timerkeyid = 0;
    
    if(thiz == NULL)
    {
        return -1;
    }
    //握手
    MBEDTLS_DEBUG( "Performing the SSL/TLS handshake...\r\n" );
    //trendit_ssl_set_handshake_method(HANDSHAKE_METHOD_SYNC);
    timerkeyid = sdkSysGetTicks(); 
    
    while( ( ret = mbedtls_ssl_handshake( &thiz->ssl ) ) != 0 )
    {
        if( ret != MBEDTLS_ERR_SSL_WANT_READ && ret != MBEDTLS_ERR_SSL_WANT_WRITE )
        {
            mbedtls_strerror( ret, fail_msg, fail_msg_len);
            MBEDTLS_DEBUG( "Performing the SSL/TLS handshake failed %d(%x): %s\r\n", ret, ret, fail_msg );
            break;
        }
        
        if(sdkSysIsTimerEnd(timerkeyid, 15000))
        {
            MBEDTLS_DEBUG("SSL handshanke time out!!!\r\n");
            break;
        }
        ddi_watchdog_feed();
    }   
    LOG_D("mbedtls_ssl_handshake done:%dms\r\n", sdkSysGetTicks() - timerkeyid); 
    
    //获取握手结果
    flags = mbedtls_ssl_get_verify_result( &thiz->ssl );
    
    MBEDTLS_DEBUG( "Get SSL/TLS handshake result...:%x\r\n", flags);
    if(flags != 0 )
    {
        if(flags == 0x8)
        {
            strcpy(fail_msg, "证书链错误或自签名证书");
        }
        else if(flags == 0x10000)
        {
            strcpy(fail_msg, "证书公钥太短或加密曲线错误");
        }
        else if(flags == 0x1)
        {
            strcpy(fail_msg, "证书已过期");
        }
        else
        {
            mbedtls_x509_crt_verify_info( fail_msg, fail_msg_len, "  ! ", flags );
            MBEDTLS_DEBUG( "SSL/TLS handshake failed %d(%x): %s\n", flags, flags, fail_msg );
            strcpy(fail_msg, "握手失败");
        }
        
        return -1;
    }

    if(ret == 0)
    {
        MBEDTLS_DEBUG( "SSL/TLS handshake successfull, now you can write and read \n" );
    }
    return ret;
}

int32_t trendit_ssl_write(TrenditSSL* thiz, const unsigned char *buf, uint32_t len )
{
    int32_t ret;
    while( ( ret = mbedtls_ssl_write( &thiz->ssl, buf, (size_t)len ) ) <= 0 )
    {
        if( ret != MBEDTLS_ERR_SSL_WANT_READ && ret != MBEDTLS_ERR_SSL_WANT_WRITE )
        {
            MBEDTLS_DEBUG( " %s: failed returned %d\r\n", __func__, ret ); 
            return -1;
        }
    }
    return ret;
}

int32_t trendit_ssl_configure(TrenditSSL* thiz, char* err_buf, uint32_t err_buf_len)
{
    s32 ret;
    const char *pers = "trendit";
    mbedtls_x509_crt zero_cert;
    mbedtls_x509_crt_init( &zero_cert );

    do {
        //产生随机数
        MBEDTLS_DEBUG( "Seeding the random number generator...\r\n" );
        ret = mbedtls_ctr_drbg_seed( &thiz->ctr_drbg, mbedtls_entropy_func, &thiz->entropy,
                                   (const unsigned char *) pers,
                                   strlen( pers ));
        if(ret != 0 )
        {
            MBEDTLS_DEBUG( "generator random failed,  mbedtls_ctr_drbg_seed returned %d\n", ret );
            break;
        }
        
        MBEDTLS_DEBUG( "generator random ok\r\n" );
                    
        //配置SSL/TLS选项
        MBEDTLS_DEBUG( "Setting up the SSL/TLS structure...\r\n" );
        
        mbedtls_ssl_conf_max_version(&thiz->conf, MBEDTLS_SSL_MINOR_VERSION_3, MBEDTLS_SSL_MINOR_VERSION_3);
        
        mbedtls_ssl_conf_min_version(&thiz->conf, MBEDTLS_SSL_MINOR_VERSION_3, MBEDTLS_SSL_MINOR_VERSION_3);
        
        ret = mbedtls_ssl_config_defaults( &thiz->conf,
                    MBEDTLS_SSL_IS_CLIENT,
                    MBEDTLS_SSL_TRANSPORT_STREAM,
                    MBEDTLS_SSL_PRESET_DEFAULT );
        if( ret != 0 )
        {
            MBEDTLS_DEBUG( "Setting up the SSL/TLS structure failed returned %d\r\n", ret );
            break;
        }
        
        //是否设置过CA证书
        if(memcmp(&thiz->cacert, &zero_cert, sizeof(mbedtls_x509_crt)) == 0)
        {
            MBEDTLS_DEBUG("Set no check...\r\n");
            mbedtls_ssl_conf_authmode( &thiz->conf, MBEDTLS_SSL_VERIFY_NONE );
        }
        else
        {
            MBEDTLS_DEBUG("Set one way check...\r\n");
            mbedtls_ssl_conf_authmode( &thiz->conf, MBEDTLS_SSL_VERIFY_OPTIONAL );
        }
        
        if(memcmp(&thiz->own_cert, &zero_cert, sizeof(mbedtls_x509_crt)) != 0)
        {
            mbedtls_ssl_conf_authmode( &thiz->conf, MBEDTLS_SSL_VERIFY_REQUIRED  );
            //设置双向认证
            MBEDTLS_DEBUG("Set two way check...\r\n");
            ret = mbedtls_ssl_conf_own_cert( &thiz->conf, &thiz->own_cert, &thiz->pk_key);
            if(ret != 0) 
            {
                MBEDTLS_DEBUG("Set two way check failed return %d\r\n", ret);
            }
            MBEDTLS_DEBUG("Set two way check ok\r\n");
        } 
        //必须要认证通过才能用
        mbedtls_ssl_conf_read_timeout( &thiz->conf, 60000 );
        mbedtls_ssl_conf_ca_chain( &thiz->conf, &thiz->cacert, NULL );
        mbedtls_ssl_conf_rng( &thiz->conf, mbedtls_ctr_drbg_random, &thiz->ctr_drbg );
        mbedtls_ssl_conf_dbg( &thiz->conf, trendit_ssl_debug, thiz);
        mbedtls_debug_set_threshold(0);
        
        ret = mbedtls_ssl_setup( &thiz->ssl, &thiz->conf );
        
        if( ret != 0 )
        {
            MBEDTLS_DEBUG( " mbedtls_ssl_setup failed returned %d\r\n", ret );
            break;
        }
        if(thiz->host_name != NULL) {
            
            ret = mbedtls_ssl_set_hostname( &thiz->ssl, thiz->host_name ) ;
            
            if( ret != 0 )
            {
                MBEDTLS_DEBUG( "mbedtls_ssl_set_hostname failed returned %d\r\n", ret );
                break;
            }
        }
        mbedtls_ssl_set_bio( &thiz->ssl, thiz, trendit_ssl_wrap_send, trendit_ssl_wrap_recv, NULL);
        MBEDTLS_DEBUG( "Setting up the SSL/TLS structure ok\r\n" );
    } while(0);

    if(ret != 0) 
    {
        mbedtls_strerror( ret, err_buf, err_buf_len);
        MBEDTLS_DEBUG( "%s %s\r\n", __func__, err_buf );
    }

    return ret;

}
int32_t trendit_ssl_read(TrenditSSL* thiz, unsigned char *buf, uint32_t len) 
{    
    int ret;
    do
    {
        ret = mbedtls_ssl_read( &thiz->ssl, buf, len );  
        if( ret == MBEDTLS_ERR_SSL_WANT_READ || ret == MBEDTLS_ERR_SSL_WANT_WRITE )
        {
            //continue;
			ret = 0; //应用获取到<0，则直接退出read，修改为0
            break;
        }
 
        if( ret == MBEDTLS_ERR_SSL_PEER_CLOSE_NOTIFY )
        {
            MBEDTLS_DEBUG( "%s: failed returned MBEDTLS_ERR_SSL_PEER_CLOSE_NOTIFY \r\n", __func__ );
            mbedtls_ssl_close_notify( &thiz->ssl );
            
            return -1;
        }
        if( ret < 0 )
        {
            return ret;
        } 
        len = ret;

        break;
    }while( 0 ); //while(1);
    
    return ret;
}

static TrenditSSL* g_trendit_ssl = NULL;

TrenditSSL *tls_api_instance(void)
{
    return g_trendit_ssl;
}

static int create_file_if_no_exist(const u8 *pasFile)
{
    int ret;
    if(ddi_file_getlength(pasFile) > 0)
    {
        return 0;
    }

    ret = ddi_file_create(pasFile, 2048, 0x00);
    return ret;
}

static s8 *g_ssl_nv_seed_buff = NULL;
static s32 g_ssl_nv_seed_buff_size = 0;
int ssl_wrapper_nv_seed_read_func( unsigned char *buf, size_t buf_len )
{
    s32 ret = DDI_ERR;
    
    do{
        if(g_ssl_nv_seed_buff)
        {
            ret = buf_len>g_ssl_nv_seed_buff_size?g_ssl_nv_seed_buff_size:buf_len;
            memcpy(buf, g_ssl_nv_seed_buff, ret);
        }
    }while(0);
    
    return ret;
}

int ssl_wrapper_nv_seed_write_func( unsigned char *buf, size_t buf_len )
{
    s32 ret = DDI_ERR;
    
    do{
        if(g_ssl_nv_seed_buff)
        {
            if(g_ssl_nv_seed_buff_size < buf_len)
            {
                k_free(g_ssl_nv_seed_buff);
                g_ssl_nv_seed_buff = NULL;

                g_ssl_nv_seed_buff = (u8 *)k_malloc(buf_len);
             }
        }
        else
        {
            g_ssl_nv_seed_buff = (u8 *)k_malloc(buf_len);
        }

        if(!g_ssl_nv_seed_buff)
        {
            ret = DDI_EOVERFLOW;
            g_ssl_nv_seed_buff_size = 0;
            break;
        }

        memcpy(g_ssl_nv_seed_buff, buf, buf_len);
        g_ssl_nv_seed_buff_size = buf_len;
        ret = buf_len;
    }while(0);

    MBEDTLS_DEBUG("ret:%d, buf_len:%d\r\n", ret, buf_len);
    return ret;
}


static int mbedtls_snprintf_func( char * str_buff, size_t buf_size, const char * fmt, ... )
{
    char *printStr = NULL;
  
    va_list varg;
    va_start(varg, fmt);    
    printStr = (char *) k_malloc(1024);
    vsprintf(&printStr[strlen((const char *)printStr)], fmt, varg);
    va_end(varg);
    //Trace("mbedtls_print", "%s \n", printStr);
    k_free(printStr);
    return( 0 );
}

void trendit_get_date_time(struct tm *date_time)
{
    u8 rtc[6] = {0};
    char yy[3] = {0};
    char mm[3] = {0};
    char dd[3] = {0};
    char HH[3] = {0};
    char MM[3] = {0};
    char SS[3] = {0};

    sdkSysGetRtcTime(rtc);

    snprintf(yy, sizeof(yy), "%x", rtc[0]);
    snprintf(mm, sizeof(mm), "%x", rtc[1]);
    snprintf(dd, sizeof(dd), "%x", rtc[2]);
    snprintf(HH, sizeof(HH), "%x", rtc[3]);
    snprintf(MM, sizeof(MM), "%x", rtc[4]);
    snprintf(SS, sizeof(SS), "%x", rtc[5]);

    date_time->tm_year = my_atoi(yy) + 2000 - 1900;  // 2018-1900
    date_time->tm_mon = my_atoi(mm) -1;      // 0~11
    date_time->tm_mday = my_atoi(dd);              // 1~31
    
    date_time->tm_hour = my_atoi(HH);             // 0~23
    date_time->tm_min = my_atoi(MM);                // 0~59
    date_time->tm_sec = my_atoi(SS);                // 0~59
}

static mbedtls_time_t mbedtls_time_func( mbedtls_time_t* timer )
{
    struct tm uDataTime;     
    mbedtls_time_t resultTime;

    trendit_get_date_time(&uDataTime);
    // LOG_D("%d/%d/%d %d:%d:%d\r\n", uDataTime.tm_year, uDataTime.tm_mon, uDataTime.tm_mday, uDataTime.tm_hour, uDataTime.tm_min, uDataTime.tm_sec);
    resultTime = mktime(&uDataTime) - 8*60*60;
    
    return resultTime;
}

static void *mbedtls_self_calloc_func(size_t nmemb, size_t size)
{
    void *p = NULL;
    p = MEM_TLS_MALLOC(nmemb * size);
    if(p != NULL)
    {
        memset(p, 0x00, nmemb * size);
    }
    return p;
}

static void mbedtls_self_free_func(void *ap)
{
    MEM_TLS_FREE(ap);
}

void mbedtls_init(void)
{
      static u8 filesetflag = 0;
      
      if(g_mbedtls_fd >= 0)
      {
          return;
      }
      
      g_mbedtls_fd = 0;
    
     if(filesetflag == 0)
     {
          filesetflag = 1;
    
          //默认先创建mbedtls读写需要使用的文件
          if(create_file_if_no_exist(MBEDTLS_SEED_FILE_NAME) < 0 && ddi_file_create(MBEDTLS_SEED_FILE_NAME, 2048, 0x00) < 0)
          {
              MBEDTLS_DEBUG("create mbedtls file fail\r\n");
          }           
    
          //设置mbedtls读写种子回调函数
          mbedtls_platform_set_nv_seed(ssl_wrapper_nv_seed_write_func, ssl_wrapper_nv_seed_read_func);
          //设置snprinf
          mbedtls_platform_set_snprintf(mbedtls_snprintf_func);
          //设置平台时间函数
          mbedtls_platform_set_time(mbedtls_time_func);        

          mbedtls_platform_set_printf(sdkLogPrintf);

          mbedtls_platform_set_calloc_free(mbedtls_self_calloc_func, mbedtls_self_free_func);
     }

}

s32 sdk_mbedtls_ssl_open(s32 socket_id)
{
    if(g_trendit_ssl != NULL)
    {
        MBEDTLS_DEBUG("g_trendit_ssl already opened!");
        return DDI_EIO;
    }

    mbedtls_init();
    g_trendit_ssl = trendit_ssl_create(socket_id);
    if(g_trendit_ssl == NULL)
    {
        return DDI_EIO;
    }
    return DDI_OK;
}

s32 sdk_mbedtls_ssl_set_host_name(const char* host_name)
{
    int32_t ret;
    TrenditSSL* thiz = g_trendit_ssl;
    
    if(thiz == NULL)
    {
        return DDI_EIO;
    }
    
    ret = trendit_ssl_set_host_name(thiz, host_name);

    if(ret != 0)
    {
        return DDI_ERR;
    }
    
    return DDI_OK;
}


s32 sdk_mbedtls_ssl_set_ca_cert(u8* cert, u32 cert_len)
{
    int32_t ret;
    TrenditSSL* thiz = g_trendit_ssl;
    
    if(thiz == NULL)
    {
        return DDI_EIO;
    }

    ret = trendit_ssl_set_ca_cert(thiz, cert, cert_len);

    if(ret != 0)
    {
        return DDI_ERR;
    }
    return DDI_OK;
}

s32 sdk_mbedtls_ssl_set_client_private_key(u8* pk, u32 pk_len)
{
    int32_t ret;
    TrenditSSL* thiz = g_trendit_ssl;
    
    if(thiz == NULL)
    {
        return DDI_EIO;
    }

    ret = trendit_set_client_private_key(thiz, pk, pk_len);

    if(ret != 0)
    {
        return DDI_ERR;
    }
    return DDI_OK;
}

s32 sdk_mbedtls_ssl_set_client_cert(u8* cert, u32 cert_len)
{
    int32_t ret;
    TrenditSSL* thiz = g_trendit_ssl;
    
    if(thiz == NULL)
    {
        return DDI_EIO;
    }

    ret = trendit_ssl_set_client_cert(thiz, cert, cert_len);

    if(ret != 0)
    {
        return DDI_ERR;
    }
    return DDI_OK;
}

s32 sdk_mbedtls_ssl_handshake(u8* fail_msg, u32 fail_msg_len)
{
    int32_t ret;
    TrenditSSL* thiz = g_trendit_ssl;
    
    if(thiz == NULL)
    {
        return DDI_EIO;
    }
    
    ret = trendit_ssl_configure(thiz, fail_msg, fail_msg_len);
    
    if(ret != 0)
    {
        return DDI_ERR;
    }
    
    
    ret = trendit_ssl_handshake(thiz, fail_msg, fail_msg_len);
    
    if(ret != 0)
    {
        return DDI_ERR;
    }
    
    return DDI_OK;
}

s32 sdk_mbedtls_ssl_send(const u8* buf, u32 buf_size)
{
    int32_t ret;
    TrenditSSL* thiz = g_trendit_ssl;
    
    if(thiz == NULL)
    {
        return DDI_EIO;
    }

    ret = trendit_ssl_write(thiz, buf, buf_size);
    
    return ret;
}

s32 sdk_mbedtls_ssl_recv(unsigned char* buf, u32 buf_size)
{
    int32_t ret;
    TrenditSSL* thiz = g_trendit_ssl;
    
    if(thiz == NULL)
    {
        MBEDTLS_DEBUG("sdk_mbedtls_ssl_recv return!!!");
        return DDI_EIO;
    }

    ret = trendit_ssl_read(thiz, buf, buf_size);

    return ret;
}

s32 sdk_mbedtls_maths_rsaverify_certchain(u8 **certs, u32 certsNum)
{
    mbedtls_x509_crt rootcrt;
    mbedtls_x509_crt verifyCert;
    uint32_t flags;
    u32 i;
    s32 verifyResult;

    /* Start of chain  */
    mbedtls_x509_crt_init( &verifyCert);

    mbedtls_x509_crt_parse(&verifyCert, (const unsigned char *)certs[certsNum -1], strlen(certs[certsNum -1]) + 1);

    /* Add the intermediate to the chain  */
    for(i = 1; i < certsNum -1; i++)
    {
        mbedtls_x509_crt_parse(&verifyCert, (const unsigned char *)certs[i], strlen(certs[i]) + 1);
    }

    /* Add the root to the chain */
    mbedtls_x509_crt_parse(&verifyCert, (const unsigned char *)certs[0], strlen(certs[0]) + 1);

    /* Parse the root cert */
    mbedtls_x509_crt_init( &rootcrt);
    mbedtls_x509_crt_parse(&rootcrt, (const unsigned char *)certs[0], strlen(certs[0]) + 1);

    /* Verify the chain against the root */
    verifyResult = mbedtls_x509_crt_verify(&verifyCert, &rootcrt, NULL, NULL, &flags, NULL, NULL);

    mbedtls_x509_crt_free( &rootcrt  );
    mbedtls_x509_crt_free( &verifyCert );
    return verifyResult == 0 ? DDI_OK : DDI_ERR;
}

s32 sdk_mbedtls_maths_rsaparsepk(const u8 *cert, u32 certLen,struct _TRENDIT_CERT_INFO *certInfo)
{
    mbedtls_x509_crt crt;
    mbedtls_rsa_context *rsa = NULL;
    s32 ret = DDI_OK;
    mbedtls_x509_crt_init( &crt);
    if(mbedtls_x509_crt_parse(&crt, cert, certLen)!= 0)
    {
        ret = DDI_ERR;
        goto cleanup;
    }
    rsa = mbedtls_pk_rsa(crt.pk);
    if(NULL == rsa)
    {
        ret = DDI_ERR;
        goto cleanup;
    }

    memset(certInfo, 0x00, sizeof(TRENDIT_CERT_INFO));

    certInfo->PKLen = mbedtls_mpi_size(&rsa->N);

    *(certInfo->PK + 1) = get_pk_bit(certInfo->PKLen);
    if(mbedtls_mpi_write_binary(&rsa->N, certInfo->PK + 4, certInfo->PKLen)!= 0)
    {
        ret = DDI_ERR;
        goto cleanup;
    }

    mbedtls_x509_dn_gets(certInfo->subject, sizeof(certInfo->subject), &crt.subject);
    mbedtls_x509_dn_gets(certInfo->issuer, sizeof(certInfo->issuer), &crt.issuer);
    mbedtls_x509_serial_gets(certInfo->serial, sizeof(certInfo->serial), &crt.serial);

cleanup:
    mbedtls_x509_crt_free( &crt );
    return ret;
}

s32 sdk_mbedtls_maths_rsapkverify(u8 digst_alg, const unsigned char *hash, unsigned char *sig, u8 *PK)
{
    s32 ret;
    mbedtls_rsa_context rsa;
    mbedtls_md_type_t md_type;
    if((md_type = trans_digst_alg(digst_alg)) == MBEDTLS_MD_NONE)
    {
        MBEDTLS_DEBUG("digst_alg = %d is err ...\n", digst_alg);
        return DDI_ERR;
    }
    if((ret = mbedtls_pk_context_init(&rsa, PK)) != 0)
    {
        MBEDTLS_DEBUG("mbedtls_pk_context_init err ret = %d ...\n", ret);
        return DDI_ERR;
    }

    if((ret = mbedtls_rsa_pkcs1_verify( &rsa, get_randoms, NULL,
                                        MBEDTLS_RSA_PUBLIC, md_type, 0,
                                        hash, sig )) != 0)
    {
        MBEDTLS_DEBUG("mbedtls_rsa_pkcs1_verify err ret = %d \n", ret);
        ret = DDI_ERR;
    }
    else
    {
        ret = DDI_OK;
    }
    mbedtls_rsa_free( &rsa );
    return ret;

}

s32 sdk_mbedtls_maths_rsaskverify(u8 digst_alg, const unsigned char *hash, unsigned char *sig, u8 *SK)
{
    s32 ret;
    mbedtls_rsa_context rsa;
    mbedtls_md_type_t md_type;
    if((md_type = trans_digst_alg(digst_alg)) == MBEDTLS_MD_NONE)
    {
        return DDI_ERR;
    }
    if(mbedtls_sk_context_init(&rsa, SK) != 0)
    {
        return DDI_ERR;
    }

    if(mbedtls_rsa_pkcs1_verify( &rsa, get_randoms, NULL,
                                 MBEDTLS_RSA_PRIVATE, md_type, 0,
                                 hash, sig ) != 0)
    {
        ret = DDI_ERR;
    }
    else
    {
        ret = DDI_OK;
    }
    mbedtls_rsa_free( &rsa );
    return ret;

}

s32 sdk_mbedtls_pk_sign(u8 digst_alg, const unsigned char *hash, unsigned char *sig, u8 *pk)
{
    s32 ret;
    mbedtls_rsa_context rsa;
    mbedtls_md_type_t md_type;    
    if((md_type = trans_digst_alg(digst_alg)) == MBEDTLS_MD_NONE)
    {
        return DDI_ERR;
    }
    if(mbedtls_pk_context_init(&rsa, pk) != 0)
    {
        return DDI_ERR;
    }
    
    if(mbedtls_rsa_pkcs1_sign( &rsa, get_randoms, NULL,
                                MBEDTLS_RSA_PUBLIC, md_type, 0,
                                hash, sig ) != 0)
    {
        ret = DDI_ERR;
    }
    else
    {
        ret = DDI_OK;
    }
    mbedtls_rsa_free( &rsa );
    return ret;
}

s32 sdk_mbedtls_sk_sign(u8 digst_alg, const unsigned char *hash, unsigned char *sig, u8 *sk)
{
    s32 ret;
    mbedtls_rsa_context rsa;
    mbedtls_md_type_t md_type;    
    if((md_type = trans_digst_alg(digst_alg)) == MBEDTLS_MD_NONE)
    {
        return DDI_ERR;
    }
    if(mbedtls_sk_context_init(&rsa, sk) != 0)
    {
        MBEDTLS_DEBUG("\n");
        return DDI_ERR;
    }
    
    if((ret = mbedtls_rsa_pkcs1_sign( &rsa, get_randoms, NULL,
                                MBEDTLS_RSA_PRIVATE, md_type, 0,
                                hash, sig )) != 0)
    {
        MBEDTLS_DEBUG("sign err ret = %d \n", ret);
        ret = DDI_ERR;
    }
    else
    {
        ret = DDI_OK;
    }
    mbedtls_rsa_free( &rsa );
    return ret;
}

static void write_mbedtls_mpi_to_buf(const mbedtls_mpi *x, u8 *buf)
{
    u8      buf_tmp[1024] = {0};
    size_t  olen = 0;

    mbedtls_mpi_write_string(x, 16, buf_tmp, sizeof(buf_tmp), &olen);
    MBEDTLS_DEBUG("buf=%s", buf_tmp);
    if(NULL != buf)
    {
        memcpy(buf, buf_tmp, olen);
    }
}

/**
 * @brief      生成rsa密钥
 * @param[in]  rsa_gen_key_config 生成配置
 * @param[out] rsa_gen_key_result 密钥结构体
 * @retval     DDI_OK:成功 
 其他:失败
*/
s32 sdk_mbedtls_rsa_gen_key(str_rsa_gen_key_config *rsa_gen_key_config, str_rsa_gen_key_result *rsa_gen_key_result)
{
    return DDI_ERR;
}

s32 sdk_mbedtls_ioctl(u32 nCmd, u32 lParam, u32 wParam)
{
    s32 ret = DDI_ERR;
    return ret;
}

s32 sdk_mbedtls_ssl_close(void)
{
    if(g_mbedtls_fd < 0)
    {
        return DDI_OK;
    }
    
    trendit_ssl_destroy(g_trendit_ssl);

    if(g_ssl_nv_seed_buff)
    {
        k_free(g_ssl_nv_seed_buff);
        g_ssl_nv_seed_buff = NULL;
    }
    g_trendit_ssl = NULL;
    g_mbedtls_fd = -1;
    
    return DDI_OK;
}

#else /* sdk_mbedtls_SSL_ENABLE */

void mbedtls_init(void)
{
}

s32 sdk_mbedtls_ssl_open(s32 socket_id)
{
    return DDI_ENODEV;
}

s32 sdk_mbedtls_ssl_set_host_name(const char* host_name)
{
    return DDI_ENODEV;
}

s32 sdk_mbedtls_ssl_set_ca_cert(u8* cert, u32 cert_len)
{
    return DDI_ENODEV;
}

s32 sdk_mbedtls_ssl_set_client_private_key(u8* pk, u32 pk_len)
{
    return DDI_ENODEV;
}

s32 sdk_mbedtls_ssl_set_client_cert(u8* cert, u32 cert_len)
{
    return DDI_ENODEV;
}

s32 sdk_mbedtls_ssl_handshake(u8* fail_msg, u32 fail_msg_len)
{
    return DDI_ENODEV;
}

s32 sdk_mbedtls_ssl_send(const unsigned char* buf, u32 buf_size)
{
    return DDI_ENODEV;
}

s32 sdk_mbedtls_ssl_recv(unsigned char* buf, u32 buf_size)
{
    return DDI_ENODEV;
}

s32 sdk_mbedtls_maths_rsaparsepk(const u8 *cert, u32 certLen,struct _TRENDIT_CERT_INFO *cert_info)
{
    return DDI_ENODEV;
}


s32 sdk_mbedtls_maths_rsaverify_certchain(u8 **certs, u32 certs_num)
{
    return DDI_ENODEV;
}

s32 sdk_mbedtls_maths_rsapkverify(u8 digst_alg, const unsigned char *hash, unsigned char *sig, u8 *pk)
{
    return DDI_ENODEV;
}

s32 sdk_mbedtls_maths_rsaskverify(u8 digst_alg, const unsigned char *hash, unsigned char *sig, u8 *sk)
{
    return DDI_ENODEV;
}

s32 sdk_mbedtls_pk_sign(u8 digst_alg, const unsigned char *hash, unsigned char *sig, u8 *pk)
{
    return DDI_ERR;
}

s32 sdk_mbedtls_sk_sign(u8 digst_alg, const unsigned char *hash, unsigned char *sig, u8 *sk)
{
    return DDI_ERR;
}


s32 sdk_mbedtls_ioctl(u32 nCmd, u32 lParam, u32 wParam)
{
    MBEDTLS_DEBUG("111:%x", nCmd);
    return DDI_ENODEV;
}

s32 sdk_mbedtls_ssl_close(void)
{
    return DDI_ENODEV;
}

#endif /* sdk_mbedtls_SSL_ENABLE */ 
