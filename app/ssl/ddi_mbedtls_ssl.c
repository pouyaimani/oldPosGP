// #include "devglobal.h"
#include "ddi_mbedtls_ssl.h"


#define DDI_MBEDTLS_ENABLE
#ifdef DDI_MBEDTLS_ENABLE

#define MBEDTLS_DEBUG   TRACE_DBG
/*
typedef struct _TrenditSSL 
{
    uint8_t network_type; //WIFI����GPRS
    int32_t socket_id;    //WIFI��GPRS�����׽��ַ��ص�����
    char* host_name;
    mbedtls_entropy_context entropy;
    mbedtls_ctr_drbg_context ctr_drbg;
    mbedtls_ssl_config conf;
    mbedtls_ssl_context ssl;
    mbedtls_rsa_context rsa;
    mbedtls_dhm_context dhm;
    mbedtls_aes_context aes;
    mbedtls_x509_crt cacert;    //CA֤��
    mbedtls_x509_crt own_cert; //�ͻ���֤��
    mbedtls_pk_context pk_key; //�ͻ���˽Կ
    s32 m_ssl_handshake_status;
}TrenditSSL;
*/
static s32 g_mbedtls_fd = -1;
#define MBEDTLS_SEED_FILE_NAME "/mtd0/seedfile"

void dump_hex_buffer(const u8 *head, const u8 *wbuf, s32 wlen)
{
    int i = 0;
    int count = 16;
    int dump_buffer_len = count * 4 + 1;
    char *dump_buffer = k_malloc(dump_buffer_len);

    TRACE_DBG("dump %s %d bytes ==>", head, wlen);
    memset(dump_buffer, 0, dump_buffer_len);
    while (i < wlen) 
    {
        sprintf(dump_buffer + (i % count) * 4, "%02x  ", wbuf[i]);
        i++;
        if(i % count == 0)
        {
            TRACE_DBG("%s \r\n", dump_buffer);
            memset(dump_buffer, 0, dump_buffer_len);
        }
    }
    if(i % count != 0)
    {
        TRACE_DBG("%s \r\n", dump_buffer);
    }
    TRACE_DBG("dump %s %d bytes <==", head, wlen);
    k_free(dump_buffer);

    return;
}

static void trendit_ssl_debug( void *ctx, int level,
                      const char *file, int line,
                      const char *str )
{
    TRACE_DBG("%s:%d: size(%d) %s\r\n", file, line, strlen(str), str );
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
    ret = ddi_arith_getrand(output,len);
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

    mbedtls_rsa_init(rsa);    //, MBEDTLS_RSA_PKCS_V15, 0 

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

    mbedtls_rsa_init(rsa);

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
static s32 trendit_ssl_querrytimer(u32 Time, u32 Delay)
{
    u32 curtime;//��ǰϵͳʱ��
    u32 passtime;
    ddi_misc_get_tick(&curtime);
    passtime = curtime - Time;
    
    if(passtime >= Delay)
    {
        return 1;//�Ѿ���ȥָ��ʱ��
    }
    else
    {
        return 0;//������ʱ��û��Delay��ô��   
    }
}

static int32_t trendit_ssl_wrap_recv( void *ctx, unsigned char *buf, size_t len )
{
    TrenditSSL* thiz = (TrenditSSL *)ctx;
    s32 ret;
    u32 timetick;

    do{
        //TRACE_DBG("%s try to receive:%d bytes", __func__, len);
        if(MBEDTLS_NETWORK_TYPE_GPRS == thiz->network_type)
        {
            ret = dev_wireless_socket_recv(thiz->socket_id, buf, len);
        }
        else if(MBEDTLS_NETWORK_TYPE_WIFI == thiz->network_type)
        {
            ret = dev_wifi_socket_recv(thiz->socket_id, buf, len);
        }

        if(0 == ret)
        {
            ret = MBEDTLS_ERR_SSL_WANT_READ;
        }
    }while(0);
    
    return ret;
}

static int32_t trendit_ssl_wrap_recv_timeout(void* ctx, unsigned char *buf, size_t len, uint32_t timeout)
{
    TrenditSSL* thiz = (TrenditSSL *)ctx;
    size_t has_receive = 0;
    s32 ret;
    u32 timetick;

    TRACE_DBG("%s try to receive:%d bytes, timeout:%d", __func__, len, timeout);
    ddi_misc_get_tick(&timetick);
    while(has_receive < len) 
    {
        ddi_watchdog_feed();
        #if 0
        //�����ǰ���첽���֣���Ҫ�ж��Ƿ��ֶ�ȡ��
        if(trendit_ssl_get_handshake_method() == HANDSHAKE_METHOD_ASYNC 
            && mbedtls_handshake_get_result(NULL, 0) == MBEDTLS_HANDSHAKE_STATUS_HANDSHAKEING
            && !mbedtls_handshake_get_switch())
        {
            TRACE_DBG("stop handshake");
            return DDI_ERR;
        }
        #endif

        if(MBEDTLS_NETWORK_TYPE_GPRS == thiz->network_type)
        {
            ret = dev_wireless_socket_recv(thiz->socket_id, buf + has_receive, len - has_receive);
        }
        else if(MBEDTLS_NETWORK_TYPE_WIFI == thiz->network_type)
        {
            ret = dev_wifi_socket_recv(thiz->socket_id, buf + has_receive, len - has_receive);
        }
        
        if(ret > 0)
        {
            TRACE_DBG("%s ddi_gprs_socket_recv returns:%d", __func__, ret);
        }
        
        if(ret == DDI_EWOULD_BLOCK || ret == 0)
        {
            if(dev_user_querrytimer(timetick, timeout))
            {
                TRACE_DBG("%s timeout:%d", __func__, timeout);
                return MBEDTLS_ERR_SSL_TIMEOUT;
            }

            ddi_misc_msleep(10);
            continue;
        }
        else if(ret == DDI_EINVAL)
        {
            ret = -1;
            TRACE_DBG("%s unkown network type:%d", __func__, thiz->network_type);
        }

        if(ret < 0 && has_receive > 0)
        {
            break;
        }
        else if(ret < 0)
        {        
            TRACE_DBG("%s error returns %d, has receive %d of %d bytes\r\n", __func__, ret, has_receive, len);
            return ret;
        }
        

        has_receive += ret;
    }
    TRACE_DBG("%s success, has receive %d of %d bytes\r\n", __func__, has_receive, len);
    
    if(has_receive > 0)
    {
        //dump_hex_buffer("ssl recv", buf, has_receive);
    }
    return has_receive;
}

static int32_t trendit_ssl_wrap_send(void* ctx, unsigned char *buf, size_t len)
{
    TrenditSSL* thiz = (TrenditSSL *)ctx;
    s32 has_send = 0;
    s32 ret;
    u32 timetick;

    TRACE_DBG("%s start send %d bytes\r\n", __func__, len);

    while(has_send < len) 
    {
        #if 0
        //�����ǰ���첽���֣���Ҫ�ж��Ƿ��ֶ�ȡ��
        if(trendit_ssl_get_handshake_method() == HANDSHAKE_METHOD_ASYNC 
            && mbedtls_handshake_get_result(NULL, 0) == MBEDTLS_HANDSHAKE_STATUS_HANDSHAKEING
            && !mbedtls_handshake_get_switch())
        {
            TRACE_DBG("stop handshake");
            return DDI_ERR;
        }
        #endif

        if(MBEDTLS_NETWORK_TYPE_GPRS == thiz->network_type)
        {
            ret = dev_wireless_socket_send(thiz->socket_id, buf, len);
        }
        else if(MBEDTLS_NETWORK_TYPE_WIFI == thiz->network_type)
        {
            ret = dev_wifi_socket_send(thiz->socket_id, buf, len);
        }
        
        if(ret == 0)
        {            
            ddi_misc_msleep(100);
            continue;
        }
        else if(ret < 0)
        {
            TRACE_DBG("%s error returns %d, but send %d of %d bytes \r\n", __func__, ret, has_send, len);
            return -1;
        }
        TRACE_DBG("%s has send %d of %d bytes\r\n", __func__, has_send, len);
        has_send += ret;
    }
    
    TRACE_DBG("%s success, has send %d of %d bytes\r\n", __func__, has_send, len);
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
    //����CA֤��
    TRACE_DBG( "Loading CA root certificate ..." );
    ret = mbedtls_x509_crt_parse( &thiz->cacert, (const unsigned char *) cert,
                          cert_len );
    if( ret != 0 )
    {
        TRACE_DBG( "Loading the CA root certificate failed %d\r\n", ret);
        
        return ret;
    }
    
    TRACE_DBG( "Loaing the CA root certificate ok \r\n");
    
    return ret;
}

int32_t trendit_set_client_private_key(TrenditSSL* thiz, u8* pk, u32 pk_len)
{
    int32_t ret;
    
    //����ͻ���
    TRACE_DBG("Loading the client key...\r\n");
    
    ret = mbedtls_pk_parse_key(&thiz->pk_key, pk, pk_len, NULL, 0, NULL, NULL);
    
    if(ret != 0)
    {
        TRACE_DBG("Loading the client key failed\r\n");
        
        return ret;
    }
    TRACE_DBG("Loading the client key ok\r\n");

    return ret;
}

int32_t trendit_ssl_set_client_cert(TrenditSSL* thiz, u8* cert, u32 cert_len)
{
    int32_t ret;
    //����ͻ���֤��
    TRACE_DBG( "Loading the client certificate ...\r\n" );
    ret = mbedtls_x509_crt_parse( &thiz->own_cert, (const unsigned char *) cert,
                          cert_len );
    if( ret != 0 )
    {
        TRACE_DBG( "Loading the client certificate failed %x\r\n");
        
        return ret;
    }
    TRACE_DBG( "Loaing the client certificate ok \r\n", ret );

    return ret;
}


TrenditSSL* trendit_ssl_create( int32_t socket_id)
{
    int32_t ret;
    TrenditSSL* thiz = NULL;
    if(socket_id < 0)
    {
        TRACE_DBG("trendit_ssl_create invalid socket_id:%d\r\n", socket_id);
        return NULL;
    }
    thiz = k_malloc(sizeof(TrenditSSL));
    if(thiz == NULL)
    {
        TRACE_DBG("trendit_ssl_create alloc TrenditSSL failed, OOM!");
        return NULL;
    }

    mbedtls_ssl_init( &thiz->ssl );
    mbedtls_ssl_config_init( &thiz->conf );
    mbedtls_rsa_init( &thiz->rsa);
    mbedtls_dhm_init( &thiz->dhm );
    mbedtls_aes_init( &thiz->aes );
    mbedtls_pk_init( &thiz->pk_key );
    mbedtls_x509_crt_init( &thiz->cacert );
    mbedtls_x509_crt_init( &thiz->own_cert );
    mbedtls_ctr_drbg_init( &thiz->ctr_drbg );
    mbedtls_entropy_init( &thiz->entropy );
    thiz->host_name = NULL;


    if(psa_crypto_init() != PSA_SUCCESS)
    {
        //sxl?2023
        dev_debug_printf_USB("psa_crypto_init init fail \n");
        
        k_free(thiz);
        thiz = NULL;
        return thiz;
    }
    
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

    if(thiz != NULL)
    {
        thiz->m_ssl_handshake_status = DDI_HANDSHAKE_STATUS_IDLE;
    }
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
            TRACE_DBG("trendit_ssl_create alloc host name failed, OOM!");
            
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
    
    if(thiz == NULL)
    {
        return -1;
    }

    //sxl?2023
    dev_debug_printf_USB("conf->f_vrfy3 = %d %d",thiz->conf.f_vrfy != NULL, thiz->ssl.f_vrfy != NULL);
    //����
    TRACE_DBG( "Performing the SSL/TLS handshake...\r\n" );
    //trendit_ssl_set_handshake_method(HANDSHAKE_METHOD_SYNC);
    while( ( ret = mbedtls_ssl_handshake( &thiz->ssl ) ) != 0 )
    {
        if( ret != MBEDTLS_ERR_SSL_WANT_READ && ret != MBEDTLS_ERR_SSL_WANT_WRITE )
        {
            //mbedtls_strerror( ret, fail_msg, fail_msg_len);
            TRACE_DBG( "Performing the SSL/TLS handshake failed %d(%x): %s\r\n", ret, ret, fail_msg );
            break;
        }
    }    
    //��ȡ���ֽ��
    flags = mbedtls_ssl_get_verify_result( &thiz->ssl );
    TRACE_DBG( "Get SSL/TLS handshake result...:%x", flags);
    dev_debug_printf_USB("Get SSL/TLS handshake result...:%x %d\n", flags, ret);
    if(flags != 0 )
    {
        if(flags == 0x8)
        {
            strcpy(fail_msg, "֤�����������ǩ��֤��");
        }
        else if(flags == 0x10000)
        {
            strcpy(fail_msg, "֤�鹫Կ̫�̻�������ߴ���");
        }
        else if(flags == 0x1)
        {
            strcpy(fail_msg, "֤���ѹ���");
        }
        else
        {
            mbedtls_x509_crt_verify_info( fail_msg, fail_msg_len, "  ! ", flags );
            TRACE_DBG( "SSL/TLS handshake failed %d(%x): %s\n", flags, flags, fail_msg );
            //sxl?2023
            dev_debug_printf_USB("SSL/TLS handshake failed %d(%x): %s\n", flags, flags, fail_msg);
            strcpy(fail_msg, "����ʧ��");
        }
        
        return -1;
    }

    if(ret == 0)
    {
        TRACE_DBG( "SSL/TLS handshake successfull, now you can write and read \n" );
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
            TRACE_DBG( " %s: failed returned %d\r\n", __func__, ret ); 
            return -1;
        }
    }
    return ret;
}


                     
//sxl?2024
static void my_debug(void *ctx, int level,
                     const char *file, int line,
                     const char *str)
{
    
    ((void) level);
    if(file != NULL && str != NULL && strlen(str) < 128)
    {
        dev_debug_printf_USB("%s:%04d: %s", file, line, str);
    }
    
}


int32_t trendit_ssl_configure(TrenditSSL* thiz, char* err_buf, uint32_t err_buf_len)
{
    s32 ret;
    const char *pers = "trendit";
    mbedtls_x509_crt zero_cert;
    mbedtls_x509_crt_init( &zero_cert );

    //sxl?2023
    dev_debug_printf_USB("conf->f_vrfy1 = %d %d",thiz->conf.f_vrfy != NULL, thiz->ssl.f_vrfy != NULL);
        
    do {
        //���������
        TRACE_DBG( "Seeding the random number generator...\r\n" );
        ret = mbedtls_ctr_drbg_seed( &thiz->ctr_drbg, mbedtls_entropy_func, &thiz->entropy,
                                   (const unsigned char *) pers,
                                   strlen( pers ));
        if(ret != 0 )
        {
            TRACE_DBG( "generator random failed,  mbedtls_ctr_drbg_seed returned %d\n", ret );
            break;
        }
        TRACE_DBG( "generator random ok\r\n" );

        
        
        
        //����SSL/TLSѡ��
        TRACE_DBG( "Setting up the SSL/TLS structure...\r\n" );
        //sxl?2023
        mbedtls_ssl_conf_max_version(&thiz->conf, MBEDTLS_SSL_MAJOR_VERSION_3, MBEDTLS_SSL_MINOR_VERSION_4);
        mbedtls_ssl_conf_min_version(&thiz->conf, MBEDTLS_SSL_MAJOR_VERSION_3, MBEDTLS_SSL_MINOR_VERSION_3);
        ret = mbedtls_ssl_config_defaults( &thiz->conf,
                    MBEDTLS_SSL_IS_CLIENT,
                    MBEDTLS_SSL_TRANSPORT_STREAM,
                    MBEDTLS_SSL_PRESET_DEFAULT );
        if( ret != 0 )
        {
            TRACE_DBG( "Setting up the SSL/TLS structure failed returned %d\r\n", ret );
            break;
        }
        //sxl?2023
        //mbedtls_ssl_conf_cert_profile( &(thiz->conf), &mbedtls_x509_crt_amazon_suite );
        
        //�Ƿ����ù�CA֤��
        if(memcmp(&thiz->cacert, &zero_cert, sizeof(mbedtls_x509_crt)) == 0)
        {
            TRACE_DBG("Set no check...\r\n");
            mbedtls_ssl_conf_authmode( &thiz->conf, MBEDTLS_SSL_VERIFY_NONE );
        }
        else
        {
            TRACE_DBG("Set one way check...\r\n");
            mbedtls_ssl_conf_authmode( &thiz->conf, MBEDTLS_SSL_VERIFY_OPTIONAL );
        }

        if(memcmp(&thiz->own_cert, &zero_cert, sizeof(mbedtls_x509_crt)) != 0)
        {
            mbedtls_ssl_conf_authmode( &thiz->conf, MBEDTLS_SSL_VERIFY_REQUIRED  );
            //����˫����֤
            TRACE_DBG("Set two way check...\r\n");
            ret = mbedtls_ssl_conf_own_cert( &thiz->conf, &thiz->own_cert, &thiz->pk_key);
            if(ret != 0) 
            {
                TRACE_DBG("Set two way check failed return %d\r\n", ret);
            }
            TRACE_DBG("Set two way check ok\r\n");
        } 

        //����Ҫ��֤ͨ��������
        mbedtls_ssl_conf_read_timeout( &thiz->conf, 60000 );
        mbedtls_ssl_conf_ca_chain( &thiz->conf, &thiz->cacert, NULL );
        mbedtls_ssl_conf_rng( &thiz->conf, mbedtls_ctr_drbg_random, &thiz->ctr_drbg );
        //mbedtls_ssl_conf_dbg( &thiz->conf, trendit_ssl_debug, thiz);
        //mbedtls_debug_set_threshold(6); //sxl?2023

        //sxl?2024
        mbedtls_ssl_conf_dbg(&thiz->conf, my_debug, NULL);
        mbedtls_debug_set_threshold(1);
        

        
        //sxl?2023
        dev_debug_printf_USB("conf->f_vrfy = %d %d",thiz->conf.f_vrfy != NULL, thiz->ssl.f_vrfy != NULL);
        ret = mbedtls_ssl_setup( &thiz->ssl, &thiz->conf );
        //sxl?2023
        dev_debug_printf_USB("conf->f_vrfy2 = %d %d",thiz->conf.f_vrfy != NULL, thiz->ssl.f_vrfy != NULL);
        if( ret != 0 )
        {
            TRACE_DBG( " mbedtls_ssl_setup failed returned %d\r\n", ret );
            break;
        }
        if(thiz->host_name != NULL) {
            ret = mbedtls_ssl_set_hostname( &thiz->ssl, thiz->host_name ) ;
            if( ret != 0 )
            {
                TRACE_DBG( "mbedtls_ssl_set_hostname failed returned %d\r\n", ret );
                break;
            }
        }

        //sxl?2023
        //#if defined(MBEDTLS_SSL_PROTO_TLS1_3)
        mbedtls_ssl_conf_tls13_key_exchange_modes(&thiz->conf, MBEDTLS_SSL_TLS1_3_KEY_EXCHANGE_MODE_ALL);
        //#endif /* MBEDTLS_SSL_PROTO_TLS1_3 */

        mbedtls_ssl_set_bio( &thiz->ssl, thiz, trendit_ssl_wrap_send, trendit_ssl_wrap_recv, NULL);
        TRACE_DBG( "Setting up the SSL/TLS structure ok\r\n" );
    } while(0);

    if(ret != 0) 
    {
        //mbedtls_strerror( ret, err_buf, err_buf_len);
        TRACE_DBG( "%s %s\r\n", __func__, err_buf );
    }

    return ret;

}
int32_t trendit_ssl_read(TrenditSSL* thiz, unsigned char *buf, uint32_t len) 
{    
    int ret;
    //sxl?2023
    thiz->ssl.in_msgtype = 0;
    dev_debug_printf_USB("ssl->in_msgtype = %d %d %d\n", thiz->ssl.in_msgtype, thiz->ssl.state, MBEDTLS_SSL_HANDSHAKE_OVER);
    
    do
    {
        ret = mbedtls_ssl_read( &thiz->ssl, buf, len );  
        if( ret == MBEDTLS_ERR_SSL_WANT_READ || ret == MBEDTLS_ERR_SSL_WANT_WRITE ||
            ret == MBEDTLS_ERR_SSL_UNEXPECTED_MESSAGE)
            continue;
        //sxl?2023
        dev_debug_printf_USB("ssl->in_msgtype = %d %d %d %d\n", ret, thiz->ssl.in_msgtype, thiz->ssl.state, MBEDTLS_SSL_HANDSHAKE_OVER);
        
        if( ret == MBEDTLS_ERR_SSL_PEER_CLOSE_NOTIFY )
        {
            TRACE_DBG( "%s: failed returned MBEDTLS_ERR_SSL_PEER_CLOSE_NOTIFY \r\n", __func__ );
            mbedtls_ssl_close_notify( &thiz->ssl );
            
            return -1;
        }
        if( ret < 0 )
        {
            TRACE_DBG( "%s: failed returned %x\r\n", __func__, ret);
            //sxl?2023
            dev_debug_printf_USB("%s: failed returned %x\r\n", __func__, ret);
            return ret;
        } 
        len = ret;
        //TRACE_DBG( "%s: %d bytes read\r\n", __func__, len );
        break;
    }while( 1 );
    
    return ret;
}

static TrenditSSL* g_trendit_ssl = NULL;    //sxl?2023放到应用里时要初始化

TrenditSSL *tls_api_instance(void)
{
    return g_trendit_ssl;
}

static int create_file_if_no_exist(const u8 *pasFile)
{
    int fileHandle;
    int ret;
    if(ddi_file_getlength(pasFile) > 0)
    {
        return 0;
    }
    if((fileHandle = vfs_open(pasFile, "w")) < 0)
    {
        return fileHandle;
    }
    ret = vfs_close(fileHandle);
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

    TRACE_DBG("ret:%d, buf_len:%d", ret, buf_len);
    return ret;
}


static int mbedtls_snprintf_func( char * str_buff, int buf_size, const char * fmt, ... )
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

static mbedtls_time_t mbedtls_time_func( mbedtls_time_t* timer )
{
    struct tm uDataTime;     
    mbedtls_time_t resultTime;  
    struct DATE Dt;
    struct TIME Tm;  
  
    //ddi_rtc_gettime(&uSystemTime);

    dev_get_time(&Dt, &Tm);
    
    uDataTime.tm_year = Dt.year - 1900;  // 2018-1900
    uDataTime.tm_mon = Dt.mon -1;      // 0~11
    uDataTime.tm_mday = Dt.day;              // 1~31
    
    uDataTime.tm_hour = Tm.hour;             // 0~23
    uDataTime.tm_min = Tm.min;                // 0~59
    uDataTime.tm_sec = Tm.sec;                // 0~59
    resultTime = mktime(&uDataTime) - 8*60*60;
    
    return resultTime;
}

static void *mbedtls_self_calloc_func(size_t nmemb, size_t size)
{
    void *p = NULL;
    p = MEM_TLS_MALLOC(nmemb * size);
    memset(p, 0x00, nmemb * size);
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
    
          //Ĭ���ȴ���mbedtls��д��Ҫʹ�õ��ļ�
          if(create_file_if_no_exist(MBEDTLS_SEED_FILE_NAME) < 0 && ddi_file_create(MBEDTLS_SEED_FILE_NAME, 2048, 0x00) < 0)
          {
              MBEDTLS_DEBUG("create mbedtls file fail\r\n");
          }           
    
          //����mbedtls��д���ӻص�����
          mbedtls_platform_set_nv_seed(ssl_wrapper_nv_seed_write_func, ssl_wrapper_nv_seed_read_func);
          //����snprinf
          mbedtls_platform_set_snprintf(mbedtls_snprintf_func);
          //����ƽ̨ʱ�亯��
          mbedtls_platform_set_time(mbedtls_time_func);        
          //sxl?2023
          //mbedtls_platform_set_printf(dev_debug_printf_special);

          mbedtls_platform_set_calloc_free(mbedtls_self_calloc_func, mbedtls_self_free_func);
     }

}

s32 ddi_mbedtls_ssl_open(s32 socket_id)
{
    if(g_trendit_ssl != NULL)
    {
        TRACE_DBG("g_trendit_ssl already opened!");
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

s32 ddi_mbedtls_ssl_set_host_name(const char* host_name)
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


s32 ddi_mbedtls_ssl_set_ca_cert(u8* cert, u32 cert_len)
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

s32 ddi_mbedtls_ssl_set_client_private_key(u8* pk, u32 pk_len)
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

s32 ddi_mbedtls_ssl_set_client_cert(u8* cert, u32 cert_len)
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

s32 ddi_mbedtls_ssl_handshake(u8* fail_msg, u32 fail_msg_len)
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

s32 ddi_mbedtls_ssl_send(const u8* buf, u32 buf_size)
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

s32 ddi_mbedtls_ssl_recv(unsigned char* buf, u32 buf_size)
{
    int32_t ret;
    TrenditSSL* thiz = g_trendit_ssl;
    
    if(thiz == NULL)
    {
        return DDI_EIO;
    }

    ret = trendit_ssl_read(thiz, buf, buf_size);

    return ret;
}

s32 ddi_mbedtls_maths_rsaverify_certchain(u8 **certs, u32 certsNum)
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

s32 ddi_mbedtls_maths_rsaparsepk(const u8 *cert, u32 certLen,struct _TRENDIT_CERT_INFO *certInfo)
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

s32 ddi_mbedtls_maths_rsapkverify(u8 digst_alg, const unsigned char *hash, unsigned char *sig, u8 *PK)
{
    s32 ret;
    mbedtls_rsa_context rsa;
    mbedtls_md_type_t md_type;
    if((md_type = trans_digst_alg(digst_alg)) == MBEDTLS_MD_NONE)
    {
        TRACE_DBG("digst_alg = %d is err ...\n", digst_alg);
        return DDI_ERR;
    }
    if((ret = mbedtls_pk_context_init(&rsa, PK)) != 0)
    {
        TRACE_DBG("mbedtls_pk_context_init err ret = %d ...\n", ret);
        return DDI_ERR;
    }

    if((ret = mbedtls_rsa_pkcs1_verify( &rsa, md_type, 0,
                                        hash, sig )) != 0)
    {
        TRACE_DBG("mbedtls_rsa_pkcs1_verify err ret = %d \n", ret);
        ret = DDI_ERR;
    }
    else
    {
        ret = DDI_OK;
    }
    mbedtls_rsa_free( &rsa );
    return ret;

}

s32 ddi_mbedtls_maths_rsaskverify(u8 digst_alg, const unsigned char *hash, unsigned char *sig, u8 *SK)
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

    if(mbedtls_rsa_pkcs1_verify( &rsa, md_type, 0,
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

s32 ddi_mbedtls_pk_sign(u8 digst_alg, const unsigned char *hash, unsigned char *sig, u8 *pk)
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
                                md_type, 0,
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

s32 ddi_mbedtls_sk_sign(u8 digst_alg, const unsigned char *hash, unsigned char *sig, u8 *sk)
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
        TRACE_DBG("\n");
        return DDI_ERR;
    }
    
    if((ret = mbedtls_rsa_pkcs1_sign( &rsa, get_randoms, NULL,
                                md_type, 0,
                                hash, sig )) != 0)
    {
        TRACE_DBG("sign err ret = %d \n", ret);
        ret = DDI_ERR;
    }
    else
    {
        ret = DDI_OK;
    }
    mbedtls_rsa_free( &rsa );
    return ret;
}
/**
 * @brief �����첽���֣�������Ϣ��mbedtls_task��
 * @param[out] result ������Ϣ�ṹ��,����Ҫ�ɴ�NULL
 * @retval DDI_OK-�ɹ� ����-ʧ��
 */
s32 ddi_mbedtls_ssl_handshake_async(str_mbedtls_handshake_result *result)
{
    s32 ret = DDI_ERR;
    TrenditSSL *thiz = g_trendit_ssl;
    s8 fail_msg[64] = {0};

    do{
        if(NULL == thiz)
        {
            ret = DDI_EIO;
            break;
        }

        if(DDI_HANDSHAKE_STATUS_HANDSHAKEING == thiz->m_ssl_handshake_status)
        {
            MBEDTLS_DEBUG("handshake busy");
            ret = DDI_EBUSY;
            break;
        }

        if(NULL != result)
        {
            ret = trendit_ssl_configure(thiz, result->m_error_info, result->m_error_info_len);
        }
        else
        {
            ret = trendit_ssl_configure(thiz, fail_msg, sizeof(fail_msg));
        }

        if(DDI_OK != ret)
        {
            TRACE_DBG("handshake configure fail:%d", ret);
            ret = DDI_ERR;
            break;
        }

        thiz->m_ssl_handshake_status = DDI_HANDSHAKE_STATUS_HANDSHAKEING;
    }while(0);

    return ret;
}
/**
 * @brief ��ȡ���ֽ��
 * @param[out] result ������Ϣ�ṹ��,����Ҫ�ɴ�NULL
 * @retval DDI_HANDSHAKE_STATUS_IDLE         ����
 *         DDI_HANDSHAKE_STATUS_HANDSHAKEING ������
 *         DDI_HANDSHAKE_STATUS_SUCCESS      �ɹ�
 *         DDI_HANDSHAKE_STATUS_FAIL         ʧ��
 */
s32 ddi_mbedtls_ssl_handshake_async_result(str_mbedtls_handshake_result *handshake_result)
{
    s8 error_info[64] = {0};
    s32 ret = DDI_ERR;
    TrenditSSL *thiz = g_trendit_ssl;
    uint32_t flags = 0;

    do{
        //Ӧ����T1�ϵ��߼�ûopen sslǰ���ȵ��ô˽ӿ�ȷ��ssl�Ƿ����
        if(!thiz || !(thiz->ssl.conf))
        {
            TRACE_ERR("param is null");
            ret = DDI_HANDSHAKE_STATUS_IDLE;
            break;
        }
        
        //ret = mbedtls_ssl_handshake_sync(&(thiz->ssl));
        ret = DDI_HANDSHAKE_STATUS_FAIL;    //sxl?2023
        if(ret < DDI_OK)
        {
            //mbedtls_strerror( ret, handshake_result->m_error_info, handshake_result->m_error_info_len);
            TRACE_ERR("handshake fail:%x, %s", ret, handshake_result->m_error_info);
            thiz->m_ssl_handshake_status = DDI_HANDSHAKE_STATUS_FAIL;
            ret = DDI_HANDSHAKE_STATUS_FAIL;
            break;
        }

        if(DDI_HANDSHAKE_STATUS_SUCCESS == ret)
        {
            TRACE_DBG("SSL/TLS handshake successfull, now you can write and read");
        }
        ddi_misc_msleep(100);
    }while(0);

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
 * @brief      ����rsa��Կ
 * @param[in]  rsa_gen_key_config ��������
 * @param[out] rsa_gen_key_result ��Կ�ṹ��
 * @retval     DDI_OK:�ɹ� 
 ����:ʧ��
*/
s32 ddi_mbedtls_rsa_gen_key(str_rsa_gen_key_config *rsa_gen_key_config, str_rsa_gen_key_result *rsa_gen_key_result)
{
#if 0
    s32 ret;
    mbedtls_rsa_context ctx_rsa;
    mbedtls_entropy_context entropy;
    mbedtls_ctr_drbg_context ctr_drbg;

    mbedtls_entropy_init(&entropy);
    mbedtls_ctr_drbg_init(&ctr_drbg);
    //rsa�ṹ���ʼ��
    mbedtls_rsa_init(&ctx_rsa, 
MBEDTLS_RSA_PKCS_V15, 0);
    MBEDTLS_DEBUG("seeding.....");
    ret = mbedtls_ctr_drbg_seed(&ctr_drbg,
                                mbedtls_entropy_func, 
                                &entropy, 
                                (const unsigned char *) rsa_gen_key_config->m_pers,
                                rsa_gen_key_config->m_pers_len);
    if(ret != 0)
    {
        MBEDTLS_DEBUG("ctr_drbg_seed fail, ret = %d", ret);
        goto exit;
    }
    MBEDTLS_DEBUG("generateing.....");
    //����RSA��Կ
    ret = mbedtls_rsa_gen_key(&ctx_rsa, 
                              get_randoms, 
                              &ctr_drbg, 
                              rsa_gen_key_config->m_nbits, 
                              rsa_gen_key_config->m_exponent);
    if(ret != 0)
    {
        MBEDTLS_DEBUG("rsa_gen_key fail, ret = %d", ret);
        goto exit;
    }
    MBEDTLS_DEBUG("converting.....");
    write_mbedtls_mpi_to_buf(&ctx_rsa.N, rsa_gen_key_result->N);
    write_mbedtls_mpi_to_buf(&ctx_rsa.E, rsa_gen_key_result->E);
    write_mbedtls_mpi_to_buf(&ctx_rsa.D, rsa_gen_key_result->D);
    write_mbedtls_mpi_to_buf(&ctx_rsa.P, rsa_gen_key_result->P);
    write_mbedtls_mpi_to_buf(&ctx_rsa.Q, rsa_gen_key_result->Q);
    write_mbedtls_mpi_to_buf(&ctx_rsa.DP, rsa_gen_key_result->DP);
    write_mbedtls_mpi_to_buf(&ctx_rsa.DQ, rsa_gen_key_result->DQ);
    write_mbedtls_mpi_to_buf(&ctx_rsa.QP, rsa_gen_key_result->QP);
    ret = DDI_OK;
exit:
    mbedtls_rsa_free(&ctx_rsa);
    mbedtls_ctr_drbg_free(&ctr_drbg);
    mbedtls_entropy_free(&entropy);
    return ret;
#endif
}

s32 ddi_mbedtls_ioctl(u32 nCmd, u32 lParam, u32 wParam)
{
    s32 ret = DDI_ERR;
    str_rsa_gen_key_config *rsa_gen_key_config;
    str_rsa_gen_key_result *rsa_gen_key_result;
    s32 vendor_id = common_get_wireless_vendor_id();

    TRACE_DBG("111:%x", nCmd);
    switch(nCmd)
    {
        case DDI_MBEDTLS_CTL_RSA_GEN_KEY:
            rsa_gen_key_config = (str_rsa_gen_key_config *)lParam;
            rsa_gen_key_result  = (str_rsa_gen_key_result *)wParam;
            if(NULL == rsa_gen_key_config || NULL == rsa_gen_key_result)
            {
                return DDI_EINVAL;
            }
            ret = ddi_mbedtls_rsa_gen_key(rsa_gen_key_config, rsa_gen_key_result);
            break;
        case DDI_MBEDTLS_CTL_HANDSHAKE_ASYNC:
            ret = ddi_mbedtls_ssl_handshake_async((str_mbedtls_handshake_result *)lParam);
            break;
        case DDI_MBEDTLS_CTL_GET_HANDSHAKE_RESULT:
            ret = ddi_mbedtls_ssl_handshake_async_result((str_mbedtls_handshake_result*)lParam);
            break;
        case DDI_MBEDTLS_CTL_SUPPORT_HANDSHAKE_ASYNC:         // mask by qiujihai  2022.02.10   �������룬�첽����ֻ֧�ֹ��ͨģ��
            if(WIRE_VENDER_FIBOCOM != vendor_id)
            {
                ret = DDI_ERR;
            }
            else
            {
                ret = DDI_OK;
            }
            break;

        case 0xff:
            ret = ddi_mbedtls_skpk_test();
            break;
            
        default:
            break;
    }
    return ret;
}
s32 ddi_mbedtls_ssl_close(void)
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


s32 ddi_mbedtls_skpk_test(void)
{
    int ret;
#if 0

    s32 olen = 0;
    uint8_t out[2048/8];

    mbedtls_rsa_context ctx;    //RSA��Կ�ṹ��
    mbedtls_entropy_context entropy;
    mbedtls_ctr_drbg_context ctr_drbg;
    const char *pers = "simple_rsa";
    const char *msg = "Hello, World!";

    do{
        //mbedtls_init();
        //����mbedtls��д���ӻص�����
        mbedtls_platform_set_nv_seed(mbedtls_nv_seed_read_func, mbedtls_nv_seed_write_func);
        //����snprinf
        mbedtls_platform_set_snprintf(mbedtls_snprintf_func);
        //����ƽ̨ʱ�亯��
        mbedtls_platform_set_time(mbedtls_time_func);        

        mbedtls_platform_set_printf(dev_debug_printf_special);
        
        mbedtls_entropy_init(&entropy);//��ʼ���ؽṹ��
        mbedtls_ctr_drbg_init(&ctr_drbg);//��ʼ��������ṹ��
        
        //rsa�ṹ���ʼ��
        mbedtls_rsa_init(&ctx, MBEDTLS_RSA_PKCS_V21, //��䷽��OAEP
                                MBEDTLS_MD_SHA256); //SHA256��ɢ���㷨
        
       /* mbedtls_entropy_add_source(&entropy, entropy_source, NULL,
                                   MBEDTLS_ENTROPY_MAX_GATHER,
                                   MBEDTLS_ENTROPY_SOURCE_STRONG);*/
        ret = mbedtls_ctr_drbg_seed(&ctr_drbg, mbedtls_entropy_func, &entropy, 
                                        (const uint8_t *) pers, strlen(pers));//���ݸ��Ի��ַ�����������
        if(0 != ret)
        {
            TRACE_DBG("seed failed:%d", ret);
            break;
        }
        
        TRACE_DBG("setup rng ... ok\n");

        TRACE_DBG("! RSA Generating large primes may take minutes! \n");
        //����RSA��Կ
        ret = mbedtls_rsa_gen_key(&ctx, mbedtls_ctr_drbg_random, //��������ɽӿ�
                                            &ctr_drbg, //������ṹ��
                                            2048, //ģ��λ����
                                            65537);//����ָ��0x01001
        if(0 != ret)
        {
            TRACE_DBG("seed failed:%d", ret);
            break;
        }
        
        TRACE_DBG("\n  1. RSA generate key ... ok\n");
        
        //RSA����
        ret = mbedtls_rsa_pkcs1_encrypt(&ctx, mbedtls_ctr_drbg_random, //��������ɽӿ�
                                &ctr_drbg,          //������ṹ��
                                MBEDTLS_RSA_PUBLIC, //��Կ����
                                strlen(msg),        //��Ϣ����
                                msg,                //������Ϣָ��
                                out);               //�������ָ��
        if(0 != ret)
        {
            TRACE_DBG("seed failed:%d", ret);
            break;
        }

        TRACE_DBG("2. RSA encryption ... ok:%02x %02x %02x", out[0], out[1], out[2]);
        //RSA����
        ret = mbedtls_rsa_pkcs1_decrypt(&ctx, mbedtls_ctr_drbg_random,//��������ɽӿ�
                                &ctr_drbg,          //������ṹ��
                                MBEDTLS_RSA_PRIVATE, //˽Կ����
                                &olen,           //�������
                                out,             //��������ָ��
                                out,             //�������ָ��
                                sizeof(out));    //�������������鳤��
        if(0 != ret)
        {
            TRACE_DBG("seed failed:%d", ret);
            break;
        }
        
        out[olen] = 0;
        TRACE_DBG("3. RSA decryption ... ok:%s", out);

        ret = memcmp(out, msg, olen);
        if(0 != ret)
        {
            TRACE_DBG("seed failed:%d", ret);
            break;
        }
        TRACE_DBG("4. RSA Compare results and plaintext ... ok");
    }while(0);

cleanup:
    mbedtls_ctr_drbg_free(&ctr_drbg);//�ͷ�������ṹ��
    mbedtls_entropy_free(&entropy); //�ͷ��ؽṹ��
    mbedtls_rsa_free(&ctx);         //�ͷ�rsa�ṹ��
#endif

    return ret;
}


const char ssl_sig_alg[] = "ssl_sig_alg";
const char ssl_states_str[] = "ssl_states_str";
const char named_group[] = "named_group";

const char *mbedtls_ssl_sig_alg_to_str(uint16_t in)
{
    return ssl_sig_alg;
}

const char *mbedtls_ssl_states_str(mbedtls_ssl_states in)
{
    return ssl_states_str;
}


const char *mbedtls_ssl_named_group_to_str(uint16_t in)
{
    return named_group;
}


#else /* DDI_MBEDTLS_SSL_ENABLE */

void mbedtls_init(void)
{
}

s32 ddi_mbedtls_ssl_open(s32 socket_id)
{
    return DDI_ENODEV;
}

s32 ddi_mbedtls_ssl_set_host_name(const char* host_name)
{
    return DDI_ENODEV;
}

s32 ddi_mbedtls_ssl_set_ca_cert(u8* cert, u32 cert_len)
{
    return DDI_ENODEV;
}

s32 ddi_mbedtls_ssl_set_client_private_key(u8* pk, u32 pk_len)
{
    return DDI_ENODEV;
}

s32 ddi_mbedtls_ssl_set_client_cert(u8* cert, u32 cert_len)
{
    return DDI_ENODEV;
}

s32 ddi_mbedtls_ssl_handshake(u8* fail_msg, u32 fail_msg_len)
{
    return DDI_ENODEV;
}

s32 ddi_mbedtls_ssl_send(const unsigned char* buf, u32 buf_size)
{
    return DDI_ENODEV;
}

s32 ddi_mbedtls_ssl_recv(unsigned char* buf, u32 buf_size)
{
    return DDI_ENODEV;
}

s32 ddi_mbedtls_maths_rsaparsepk(const u8 *cert, u32 certLen,struct _TRENDIT_CERT_INFO *cert_info)
{
    return DDI_ENODEV;
}


s32 ddi_mbedtls_maths_rsaverify_certchain(u8 **certs, u32 certs_num)
{
    return DDI_ENODEV;
}

s32 ddi_mbedtls_maths_rsapkverify(u8 digst_alg, const unsigned char *hash, unsigned char *sig, u8 *pk)
{
    return DDI_ENODEV;
}

s32 ddi_mbedtls_maths_rsaskverify(u8 digst_alg, const unsigned char *hash, unsigned char *sig, u8 *sk)
{
    return DDI_ENODEV;
}

s32 ddi_mbedtls_pk_sign(u8 digst_alg, const unsigned char *hash, unsigned char *sig, u8 *pk)
{
    return DDI_ERR;
}

s32 ddi_mbedtls_sk_sign(u8 digst_alg, const unsigned char *hash, unsigned char *sig, u8 *sk)
{
    return DDI_ERR;
}


s32 ddi_mbedtls_ioctl(u32 nCmd, u32 lParam, u32 wParam)
{
    TRACE_DBG("111:%x", nCmd);
    return DDI_ENODEV;
}

s32 ddi_mbedtls_ssl_close(void)
{
    return DDI_ENODEV;
}




#endif /* DDI_MBEDTLS_SSL_ENABLE */ 


