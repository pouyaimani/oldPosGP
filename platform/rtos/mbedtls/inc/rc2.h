#ifndef MBEDTLS_RC_H
#define MBEDTLS_RC_H

#ifdef __cplusplus
extern "C" {
#endif

enum
{
    RC2_MAX_KEY_SIZE = 128, /* max effective key size, octets */
    RC2_BLOCK_SIZE = 8
};

/* RC2 encryption and decryption */
typedef struct mbedtls_rc2_context {
    unsigned short key[RC2_MAX_KEY_SIZE / 2];
    unsigned int   reg[RC2_BLOCK_SIZE / sizeof(unsigned int)];    /* for CBC mode */
    unsigned int   tmp[RC2_BLOCK_SIZE / sizeof(unsigned int)];    /* same         */
    unsigned int   keylen;      /* key length, octets */
    unsigned int   bits;        /* effective key length, bits */
} mbedtls_rc2_context;

extern int mbedtls_rc2_set_key(mbedtls_rc2_context *rc2, 
                               const unsigned char *key,
                               unsigned int length,
                               const unsigned char *iv,
                               unsigned int bits);

extern int mbedtls_rc2_set_iv(mbedtls_rc2_context *rc2,
                              const unsigned char *iv);

/* RC2-ECB */
extern int mbedtls_rc2_ecb_encrypt(mbedtls_rc2_context *rc2,
                                   unsigned char *out,
                                   const unsigned char *in, 
                                   unsigned int sz);

extern int mbedtls_rc2_ecb_decrypt(mbedtls_rc2_context *rc2,
                                   unsigned char *out,
                                   const unsigned char *in,
                                   unsigned int sz);

/* RC2-CBC */
extern int mbedtls_rc2_cbc_encrypt(mbedtls_rc2_context *rc2,
                                   unsigned char *out,
                                   const unsigned char *in,
                                   unsigned int sz);

extern int mbedtls_rc2_cbc_decrypt(mbedtls_rc2_context *rc2,
                                   unsigned char *out,
                                   const unsigned char *in,
                                   unsigned int sz);

#ifdef __cplusplus
    } /* extern "C" */
#endif

#endif MBEDTLS_RC_H
