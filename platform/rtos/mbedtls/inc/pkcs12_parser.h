#ifndef MBEDTLS_PKCS12_PARSER_H
#define MBEDTLS_PKCS12_PARSER_H

#include "md.h"
#include "cipher.h"
#include "x509_crl.h"
#include "x509_crt.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct content_info {
    int type;   /* DATA / encrypted / enveloped */
    mbedtls_asn1_buf raw;
    struct content_info *next;
} mbedtls_content_info;

typedef struct {
    int contentnum;
    int contenttype;    // data or signedData
    mbedtls_asn1_buf raw;
    mbedtls_asn1_buf data;
    mbedtls_content_info *content;
} pkcs12_authsafes;

typedef struct {
    mbedtls_md_type_t md_alg;
    mbedtls_asn1_buf raw;
    mbedtls_asn1_buf digest;
    mbedtls_asn1_buf salt;
    int iterations;
} pkcs12_macdata;

typedef struct {
    mbedtls_asn1_buf raw;
    pkcs12_authsafes authsafes;
    pkcs12_macdata signdata;
} mbedtls_pkcs12_context;

typedef struct
{
    mbedtls_rsa_context rsa;
//    mbedtls_pk_context pk;
} pkcs12_evp_context;

typedef struct {
    pkcs12_evp_context *key;
    mbedtls_x509_crt *cert;
    mbedtls_x509_crt *ca;
} pkcs12_auth_context;

typedef struct x509_der_cert_list {
    mbedtls_x509_buf raw;
    struct x509_der_cert_list  *next;
} x509_der_cert_list;

extern int mbedtls_pkcs12_init(mbedtls_pkcs12_context *pkcs12);

extern int mbedtls_pkcs12_free(mbedtls_pkcs12_context *pkcs12);

extern void mbedtls_pkcs12_update_rawdata(mbedtls_pkcs12_context *pkcs12, const unsigned char *der, const unsigned int len);

extern int mbedtls_pkcs12_parse_der(mbedtls_pkcs12_context *pkcs12,
                                    const unsigned char *psw,
                                    pkcs12_evp_context **key,
                                    mbedtls_x509_crt **cert,
                                    mbedtls_x509_crt **ca);

extern int mebdtls_pkcs12_simple(const unsigned char *der, const unsigned int len, const unsigned char *psw);

#ifdef __cplusplus
}
#endif

#endif /* MBEDTLS_PKCS12_PARSER_H */
