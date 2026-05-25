#include "pkcs12_parser.h"

#include "pkcs12.h"
#include "platform.h"
#include "oid.h"
#include "des.h"
#include "pem.h"
#include "rc2.h"

#include "sdkGlobal.h"
#define MEM_TLS_MALLOC(x)        sdkSysGetMem(x)
#define MEM_TLS_FREE(x)          sdkSysFreeMem(x)

#define dev_debug_printf sdkLogPrintf

typedef enum {
    NID_PKCS7 = 0,
    NID_PKCS7_DATA,
    NID_PKCS7_SIGNED,
    NID_PKCS7_ENVELOPED,
    NID_PKCS7_SIGNED_ENVELOPED,
    NID_PKCS7_DIGEST,
    NID_PKCS7_ENCRYPTED,
    NID_PKCS12_SHROUDED_KEYBAG,
    NID_SAFE_CONTENT_BAG,
    NID_FRIENDLY_NAME,
    NID_LOCAL_KEY_ID,
    NID_PKCS12_CERT_BAG,
    NID_X509_CERTIFICATE,
} OID_TYPE;

typedef struct asn1_object_st {
    const char *sn, *ln;
    int nid;
    int length;
    const unsigned char *data;  /* data remains const after init */
    int flags;                  /* Should we free this one */
} asn1_object_st;

/* Serialized OID's */
static const unsigned char so[7947] = {
    0x2A,0x86,0x48,0x86,0xF7,0x0D,0x01,0x07,       /* [    0] OBJ_pkcs7 */
    0x2A,0x86,0x48,0x86,0xF7,0x0D,0x01,0x07,0x01,  /* [    8] OBJ_pkcs7_data */
    0x2A,0x86,0x48,0x86,0xF7,0x0D,0x01,0x07,0x02,  /* [   17] OBJ_pkcs7_signed */
    0x2A,0x86,0x48,0x86,0xF7,0x0D,0x01,0x07,0x03,  /* [   26] OBJ_pkcs7_enveloped */
    0x2A,0x86,0x48,0x86,0xF7,0x0D,0x01,0x07,0x04,  /* [   35] OBJ_pkcs7_signedAndEnveloped */
    0x2A,0x86,0x48,0x86,0xF7,0x0D,0x01,0x07,0x05,  /* [   44] OBJ_pkcs7_digest */
    0x2A,0x86,0x48,0x86,0xF7,0x0D,0x01,0x07,0x06,  /* [   53] OBJ_pkcs7_encrypted */
    0x2A,0x86,0x48,0x86,0xF7,0x0D,0x01,0x0C,0x0A,0x01,0x02,  /* [  62] OBJ_pkcs8ShroudedKeyBag */
    0x2A,0x86,0x48,0x86,0xF7,0x0D,0x01,0x0C,0x0A,0x01,0x06,  /* [  73] OBJ_safeContentsBag */
    0x2A,0x86,0x48,0x86,0xF7,0x0D,0x01,0x09,0x14,  /* [  84] OBJ_friendlyName */
    0x2A,0x86,0x48,0x86,0xF7,0x0D,0x01,0x09,0x15,  /* [  93] OBJ_localKeyID */
    0x2A,0x86,0x48,0x86,0xF7,0x0D,0x01,0x0C,0x0A,0x01,0x03,  /* [  102] OBJ_certBag */
    0x2A,0x86,0x48,0x86,0xF7,0x0D,0x01,0x09,0x16,0x01,  /* [  113] OBJ_x509Certificate */
};

#define NUM_NID     (13)
static const asn1_object_st nid_objs[NUM_NID] = {
    {"pkcs7", "pkcs7", NID_PKCS7, 8, &so[0]},
    {"pkcs7-data", "pkcs7-data", NID_PKCS7_DATA, 9, &so[8]},
    {"pkcs7-signedData", "pkcs7-signedData", NID_PKCS7_SIGNED, 9, &so[17]},
    {"pkcs7-envelopedData", "pkcs7-envelopedData", NID_PKCS7_ENVELOPED, 9, &so[26]},
    {"pkcs7-signedAndEnvelopedData", "pkcs7-signedAndEnvelopedData", NID_PKCS7_SIGNED_ENVELOPED, 9, &so[35]},
    {"pkcs7-digestData", "pkcs7-digestData", NID_PKCS7_DIGEST, 9, &so[44]},
    {"pkcs7-encryptedData", "pkcs7-encryptedData", NID_PKCS7_ENCRYPTED, 9, &so[53]},
    {"pkcs-12-pkcs-8ShroudedKeyBag", "pkcs-12-pkcs-8ShroudedKeyBag", NID_PKCS12_SHROUDED_KEYBAG, 11, &so[62]},
    {"safeContentsBag", "safeContentsBag", NID_SAFE_CONTENT_BAG, 11, &so[73]},
    {"friendlyName", "friendlyName", NID_FRIENDLY_NAME, 9, &so[84]},
    {"localKeyID", "localKeyID", NID_LOCAL_KEY_ID, 9, &so[93]},
    {"certBag", "certBag", NID_PKCS12_CERT_BAG, 11, &so[102]},
    {"x509Certificate", "x509Certificate", NID_X509_CERTIFICATE, 10, &so[113]},
};

void mbedtls_pkcs12_auth_init(pkcs12_auth_context *ctx)
{
    if (ctx)
        memset(ctx, 0, sizeof(pkcs12_auth_context));
}

void mbedtls_pkcs12_auth_free(pkcs12_auth_context *ctx)
{
    if (!ctx)
        return;

    if (ctx->ca)
    {
        mbedtls_x509_crt_free(ctx->ca);
        mbedtls_free(ctx->ca);
    }
    if (ctx->cert)
    {
        mbedtls_x509_crt_free(ctx->cert);
        mbedtls_free(ctx->cert);
    }
    
    if (ctx->key)
    {
        mbedtls_rsa_free(&ctx->key->rsa);
        mbedtls_free(ctx->key);
    }
    memset(ctx, 0, sizeof(pkcs12_auth_context));
}

static int mbedtls_obj2nid(const unsigned char * raw)
{
    int i;
    int type = -1;

    if (!raw)
        return -1;

    for (i = 0; i < NUM_NID; i++)
    {
        if (0 == memcmp(raw, nid_objs[i].data, nid_objs[i].length))
        {
            type = nid_objs[i].nid;
        }
    }

    return type;
}

int mbedtls_pkcs12_init(mbedtls_pkcs12_context *pkcs12)
{
    if (pkcs12)
    {
        memset(pkcs12, 0, sizeof(mbedtls_pkcs12_context));
    }
}

static int x509_crt_obtain_name(char *oid, const mbedtls_x509_crt *crt, mbedtls_x509_buf *item)
{
    const mbedtls_x509_name *name;
    const mbedtls_x509_sequence *cur;

    if (!crt || !item)
        return -1;

    for (name = &crt->subject; name != NULL; name = name->next)
    {
        if (MBEDTLS_OID_CMP(oid, &name->oid) == 0)
        {
            item->p = name->val.p;
            item->len = name->val.len;
            item->tag = name->val.tag;
            return 0;
        }
    }
    return -1;
}

int mbedtls_pkcs12_free(mbedtls_pkcs12_context *pkcs12)
{
    mbedtls_content_info *cur, *next;

    if (!pkcs12)
        return -1;

    cur = pkcs12->authsafes.content;
    while (cur)
    {
        next = cur->next;
        mbedtls_free(cur);
        cur = next;
    }
}

void mbedtls_pkcs12_update_rawdata(mbedtls_pkcs12_context *pkcs12, const unsigned char *der, const unsigned int len)
{
    if (pkcs12)
    {
        pkcs12->raw.p = (unsigned char*)der;
        pkcs12->raw.len = len;
        if (pkcs12->raw.p) pkcs12->raw.tag = pkcs12->raw.p[0];
    }
}

static int mbedtls_parse_safe_content(pkcs12_authsafes *authsafes)
{
    int ret, version, seqlen, sublen;
    size_t len, offset;
    unsigned char *p, *last;
    unsigned char *end;
    mbedtls_asn1_buf asn1buf;
    mbedtls_content_info *content;

    if (!authsafes || !authsafes->raw.p || 0 >= authsafes->raw.len)
        return -1;

    p = authsafes->raw.p;
    end = p + authsafes->raw.len;

    if ((ret = mbedtls_asn1_get_tag(&p, end, &len, MBEDTLS_ASN1_OID)) != 0)
    {
        return(MBEDTLS_ERR_PK_KEY_INVALID_FORMAT + ret);
    }
    authsafes->contenttype = mbedtls_obj2nid(p);

    p += len;
    if ((ret = mbedtls_asn1_get_tag(&p, end, &authsafes->data.len,
        MBEDTLS_ASN1_CONSTRUCTED | MBEDTLS_ASN1_CONTEXT_SPECIFIC)) != 0)
    {
        return(MBEDTLS_ERR_PK_KEY_INVALID_FORMAT + ret);
    }

    if (NID_PKCS7_DATA == authsafes->contenttype)
    {
        if ((ret = mbedtls_asn1_get_tag(&p, end, &authsafes->data.len, MBEDTLS_ASN1_OCTET_STRING)) != 0)
        {
            return(MBEDTLS_ERR_PK_KEY_INVALID_FORMAT + ret);
        }
    }

    authsafes->data.p = p;
    end = p + authsafes->data.len;

    if ((ret = mbedtls_asn1_get_tag(&p, end, &len,
        MBEDTLS_ASN1_CONSTRUCTED | MBEDTLS_ASN1_SEQUENCE)) != 0)
    {
        return(MBEDTLS_ERR_PK_KEY_INVALID_FORMAT + ret);
    }
    seqlen = len;

    while (p < end)
    {
        if ((ret = mbedtls_asn1_get_tag(&p, end, &len,
            MBEDTLS_ASN1_CONSTRUCTED | MBEDTLS_ASN1_SEQUENCE)) != 0)
        {
            return(MBEDTLS_ERR_PK_KEY_INVALID_FORMAT + ret);
        }

        if (len >= seqlen)
        {
            break;
        }

        last = p + len;
        if ((ret = mbedtls_asn1_get_tag(&p, end, &len, MBEDTLS_ASN1_OID)) != 0)
        {
            return(MBEDTLS_ERR_PK_KEY_INVALID_FORMAT + ret);
        }

        content = (mbedtls_content_info *)MEM_TLS_MALLOC(sizeof(mbedtls_content_info));
        if (!content)
        {
            break;
        }
        memset(content, 0, sizeof(mbedtls_content_info));
        content->type = mbedtls_obj2nid(p);

        content->raw.p = p + len;
        content->raw.len = last - p - len;

        content->next = authsafes->content;
        authsafes->content = content;
        authsafes->contentnum += 1;

        p = last;
    }

    return ret;
}

static int mbedtls_parse_mac_data(pkcs12_macdata *macdata)
{
    int ret, iterations;
    size_t len, offset;
    unsigned char *p, *last;
    unsigned char *end;
    mbedtls_asn1_buf asn1buf;

    if (!macdata || !macdata->raw.p || 0 >= macdata->raw.len)
        return -1;

    p = macdata->raw.p;
    end = p + macdata->raw.len;

    if ((ret = mbedtls_asn1_get_tag(&p, end, &len,
        MBEDTLS_ASN1_CONSTRUCTED | MBEDTLS_ASN1_SEQUENCE)) != 0)
    {
        return(MBEDTLS_ERR_PK_KEY_INVALID_FORMAT + ret);
    }
    macdata->salt.p = p + len;
    macdata->salt.len = end - macdata->salt.p;

    if ((ret = mbedtls_asn1_get_tag(&p, end, &len,
        MBEDTLS_ASN1_CONSTRUCTED | MBEDTLS_ASN1_SEQUENCE)) != 0)
    {
        return(MBEDTLS_ERR_PK_KEY_INVALID_FORMAT + ret);
    }

    if ((ret = mbedtls_asn1_get_tag(&p, end, &len, MBEDTLS_ASN1_OID)) != 0)
    {
        return(MBEDTLS_ERR_PK_KEY_INVALID_FORMAT + ret);
    }

    asn1buf.p = p;
    asn1buf.len = len;
    if ((ret = mbedtls_oid_get_md_alg(&asn1buf, &macdata->md_alg)) != 0)
    {
        return(MBEDTLS_ERR_PK_KEY_INVALID_FORMAT + ret);
    }

    p += len;
    if (MBEDTLS_ASN1_NULL == p[0] && (ret = mbedtls_asn1_get_tag(&p, end, &len, MBEDTLS_ASN1_NULL)) != 0)
    {
        return(MBEDTLS_ERR_PK_KEY_INVALID_FORMAT + ret);
    }

    if ((ret = mbedtls_asn1_get_tag(&p, end, &len,
        MBEDTLS_ASN1_OCTET_STRING)) != 0)
    {
        return(MBEDTLS_ERR_PK_KEY_INVALID_FORMAT + ret);
    }
    macdata->digest.p = p;
    macdata->digest.len = len;

    if ((ret = mbedtls_asn1_get_tag(&macdata->salt.p, end, &macdata->salt.len, MBEDTLS_ASN1_OCTET_STRING)) != 0)
    {
        return(MBEDTLS_ERR_PK_KEY_INVALID_FORMAT + ret);
    }

    macdata->iterations = 1;
    p = macdata->salt.p + macdata->salt.len;
    if ((p < end) && (ret = mbedtls_asn1_get_int(&p, end, &iterations)) == 0)
    {
        macdata->iterations = iterations;
    }

    return ret;
}

static int mbedtls_d2i_pkcs12(mbedtls_pkcs12_context *pkcs12)
{
    int ret, version;
    size_t len, offset;
    unsigned char *p, *last;
    unsigned char *end;
    mbedtls_asn1_buf asn1buf;

    if (!pkcs12 || !pkcs12->raw.p || 0 >= pkcs12->raw.len)
        return -1;

    p = pkcs12->raw.p;
    end = p + pkcs12->raw.len;

    if ((ret = mbedtls_asn1_get_tag(&p, end, &len,
        MBEDTLS_ASN1_CONSTRUCTED | MBEDTLS_ASN1_SEQUENCE)) != 0)
    {
        return(MBEDTLS_ERR_PK_KEY_INVALID_FORMAT + ret);
    }

    end = p + len;

    if ((ret = mbedtls_asn1_get_int(&p, end, &version)) != 0)
        return(MBEDTLS_ERR_PK_KEY_INVALID_FORMAT + ret);

    if (version != 3)
        return(MBEDTLS_ERR_PK_KEY_INVALID_VERSION + ret);

    if ((ret = mbedtls_asn1_get_tag(&p, end, &pkcs12->authsafes.raw.len,
        MBEDTLS_ASN1_CONSTRUCTED | MBEDTLS_ASN1_SEQUENCE)) != 0)
    {
        return(MBEDTLS_ERR_PK_KEY_INVALID_FORMAT + ret);
    }
    pkcs12->authsafes.raw.p = p;
    ret = mbedtls_parse_safe_content(&pkcs12->authsafes);

    p += pkcs12->authsafes.raw.len;
    if (p < end)
    {
        if ((ret = mbedtls_asn1_get_tag(&p, end, &len,
            MBEDTLS_ASN1_CONSTRUCTED | MBEDTLS_ASN1_SEQUENCE)) != 0)
        {
            return(MBEDTLS_ERR_PK_KEY_INVALID_FORMAT + ret);
        }

        pkcs12->signdata.raw.p = p;
        pkcs12->signdata.raw.len = len;
        ret = mbedtls_parse_mac_data(&pkcs12->signdata);
    }
}

static int mbedtls_pkcs12_mac_calc_ex(
    mbedtls_pkcs12_context *pkcs12,
    const unsigned char *input,
    const unsigned int inputlen,
    const unsigned char *psw,
    const unsigned int pswlen,
    unsigned char *output,
    unsigned int outputlen
)
{

    return 0;
}

static int mbedtls_pkcs12_mac_calc(
    mbedtls_pkcs12_context *pkcs12,
    const unsigned char *input,
    const unsigned int inputlen,
    const unsigned char *psw,
    const unsigned int pswlen,
    unsigned char *output,
    unsigned int outputlen
)
{
    int ret, klen;
    int idx = 0;
    int id = 3;
    unsigned int i;
    unsigned char unicode_psw[256];
    unsigned char key[64];
    mbedtls_md_context_t md_ctx;
    const mbedtls_md_info_t *md_info;

    ret = mbedtls_pkcs12_mac_calc_ex(pkcs12, input, inputlen, psw, pswlen, output, outputlen);

    if ((pswlen * 2 + 2) > (int)sizeof(unicode_psw)) {
        mbedtls_printf("PKCS12 max unicode size too small\n");
        return MBEDTLS_ERR_PKCS12_FEATURE_UNAVAILABLE;
    }

    for (i = 0; i < pswlen; i++)
    {
        unicode_psw[idx++] = 0x00;
        unicode_psw[idx++] = (unsigned char)psw[i];
    }

    unicode_psw[idx++] = 0x00;
    unicode_psw[idx++] = 0x00;

    mbedtls_md_init(&md_ctx);

    md_info = mbedtls_md_info_from_type(pkcs12->signdata.md_alg);
    mbedtls_md_setup(&md_ctx, md_info, 1);

    klen = mbedtls_md_get_size(md_info);

    // wc_PKCS12_PBKDF_ex
    ret = mbedtls_pkcs12_derivation(key,
                                    klen,
                                    unicode_psw,
                                    idx,
                                    pkcs12->signdata.salt.p,
                                    pkcs12->signdata.salt.len,
                                    pkcs12->signdata.md_alg,
                                    id,
                                    pkcs12->signdata.iterations);
    if (0 != ret)
    {
        goto safe_exit;
    }

    if ((ret = mbedtls_md_hmac_starts(&md_ctx, key, klen)) != 0)
        goto safe_exit;

    if ((ret = mbedtls_md_hmac_update(&md_ctx, pkcs12->authsafes.data.p, pkcs12->authsafes.data.len)) != 0)
        goto safe_exit;

    if ((ret = mbedtls_md_hmac_finish(&md_ctx, output)) != 0)
        goto safe_exit;

    if ((ret = mbedtls_md_hmac_reset(&md_ctx)) != 0)
        goto safe_exit;

    ret = mbedtls_pkcs5_pbkdf2_hmac(&md_ctx, unicode_psw,
        idx, pkcs12->signdata.salt.p, pkcs12->signdata.salt.len,
        pkcs12->signdata.iterations,
        klen, key);

safe_exit:

    mbedtls_md_free(&md_ctx);

    return ret;
}

static int mbedtls_pkcs12_verify(
    mbedtls_pkcs12_context *pkcs12,
    const char *input,
    const unsigned int inputlen,
    const char *psw,
    const unsigned int pswlen)
{
    int ret;
    unsigned char digest[256];

    if (256 < pkcs12->signdata.digest.len)
    {
        return MBEDTLS_ERR_PKCS12_BAD_INPUT_DATA;;
    }

    memset(digest, 0, sizeof(digest));
    if (0 != (ret = mbedtls_pkcs12_mac_calc(pkcs12,
                                            input,
                                            inputlen,
                                            psw, pswlen,
                                            digest,
                                            sizeof(digest))))
    {
        return ret;
    }

    return (memcmp(digest, pkcs12->signdata.digest.p, pkcs12->signdata.digest.len));
}

static int mbedtls_pkcs12_decrypt()
{
    int ret = 0;


    return ret;
}

static int mebdtls_check_algo(int first, int second, int* id, int* version, int* blockSz)
{
    *id = -1;
    *version = 5;   /* default */
    if (blockSz) *blockSz = 8; /* default */

    if (first == 1) {
        switch (second)
        {
        case 1: // PBE_SHA1_RC4_128
            *id = 1;
            *version = 12;
            return 0;

        case 3: // PBE_SHA1_DES3
            *id = 3;
            *version = 12;
            if (blockSz) *blockSz = 8;
            return 0;
        case 2: // PBE_SHA1_DES
            *id = 2;
            *version = 12;
            if (blockSz) *blockSz = 8;
            return 0;

        case 6: // PBE_SHA1_40RC2_CBC
            *id = 6;
            *version = 12;
            if (blockSz) *blockSz = 8;
            return 0;

        default:
            return -2;
        }
    }

    if (first != 5)
        return -1;  /* VERSION ERROR */

    if (second == 13) {
        *version = 6;
        return 0;
    }
}

static int mbedtls_pkcs12_key_crypto(
    const char* psw, int pswlen, unsigned char *salt,
    int saltlen, int iterations, int id, unsigned char *input,
    int length, int version, unsigned char *cbc_iv, int enc, int shaOid)
{
    int ret = 0;
    int derivedlen = 0;
    mbedtls_md_type_t md_alg = MBEDTLS_MD_NONE;
    int idx = 0;
    unsigned int i;
    unsigned char unicode_psw[256];
    unsigned char key[64];
    mbedtls_md_context_t md_ctx;
    mbedtls_md_info_t *md_info;
    mbedtls_rc2_context rc_ctx;
    // AES
    unsigned char *des3_iv;
    mbedtls_des3_context des3_ctx;
    

    switch (id)
    {
    case 6:
        md_alg = MBEDTLS_MD_SHA1;
        derivedlen = 5;
        break;

    case 3:
        if (shaOid == 653)
        {
            md_alg = MBEDTLS_MD_SHA256;
            derivedlen = 5;
        }
        else
        {
            md_alg = MBEDTLS_MD_SHA1;
            derivedlen = 32;
        }
        break;

    default:
        break;
    }

    if (12 == version)
    {
        if ((pswlen * 2 + 2) > (int)sizeof(unicode_psw)) {
            mbedtls_printf("PKCS12 max unicode size too small\n");
            return MBEDTLS_ERR_PKCS12_FEATURE_UNAVAILABLE;
        }

        for (i = 0; i < pswlen; i++)
        {
            unicode_psw[idx++] = 0x00;
            unicode_psw[idx++] = (unsigned char)psw[i];
        }

        unicode_psw[idx++] = 0x00;
        unicode_psw[idx++] = 0x00;

        // wc_PKCS12_PBKDF_ex
        ret = mbedtls_pkcs12_derivation(key,
            derivedlen,
            unicode_psw,
            idx,
            salt,
            saltlen,
            md_alg,
            1,
            iterations);

        if (1 != id)
        {
            ret = mbedtls_pkcs12_derivation(cbc_iv,
                8,
                unicode_psw,
                idx,
                salt,
                saltlen,
                md_alg,
                2,
                iterations);
        }
    }

    if (0 != ret)
    {
        return ret;
    }
    
    switch (id)
    {
    case 3: // PBE_SHA1_DES3
        des3_iv = key + 24;
        mbedtls_des3_init(&des3_ctx);
        if (version == 6 || version == 12)
            des3_iv = cbc_iv;
        if (enc)
        {

        }
        else
        {
            mbedtls_des3_set3key_dec(&des3_ctx, key);
            ret = mbedtls_des3_crypt_cbc(&des3_ctx, MBEDTLS_DES_DECRYPT, length, des3_iv, input, input);
        }
        mbedtls_des3_free(&des3_ctx);
        break;

    case 6: // PBE_SHA1_40RC2_CBC
        ret = mbedtls_rc2_set_key(&rc_ctx, key, derivedlen, cbc_iv, 40);
        mbedtls_rc2_cbc_decrypt(&rc_ctx, input, input, length);
        break;

    }

    return ret;
}

static int mbedtls_pkcs12_content_decrypt(
    unsigned char *input,
    unsigned int *inputlen,
    const char *psw, int pswlen)
{
    unsigned int inOutIdx = 0, seqEnd, oid, shaOid = 0;
    int    ret = 0, first, second, length = 0, version, saltSz, id;
    int    iterations = 0, keySz = 0;
    unsigned char salt[64];
    unsigned char cbc_iv[64];

    unsigned char tag;
    unsigned char *p, *end, *tmp;
    unsigned int len;
    OID_TYPE nid;
    mbedtls_asn1_buf alg;
    mbedtls_asn1_buf params;
    mbedtls_asn1_buf asn1salt;
    mbedtls_md_type_t md_alg;
    int blocksize;
    int ext_type;

    p = input;
    end = p + *inputlen;

    tmp = p;
    ret = mbedtls_asn1_get_alg(&tmp, end, &alg, &params);
    //ret = mbedtls_oid_get_md_alg(&alg, &md_alg);

    first = alg.p[alg.len - 2];
    second = alg.p[alg.len - 1];

    ret = mebdtls_check_algo(first, second, &id, &version, &blocksize);

    if ((ret = mbedtls_asn1_get_tag(&p, end, &len,
        MBEDTLS_ASN1_CONSTRUCTED | MBEDTLS_ASN1_SEQUENCE)) != 0)
    {
        return(MBEDTLS_ERR_PK_KEY_INVALID_FORMAT + ret);
    }

    if ((ret = mbedtls_asn1_get_tag(&p, end, &len, MBEDTLS_ASN1_OID)) != 0)
    {
        return(MBEDTLS_ERR_PK_KEY_INVALID_FORMAT + ret);
    }
    p += len;

    if ((ret = mbedtls_asn1_get_tag(&p, end, &len,
        MBEDTLS_ASN1_CONSTRUCTED | MBEDTLS_ASN1_SEQUENCE)) != 0)
    {
        return(MBEDTLS_ERR_PK_KEY_INVALID_FORMAT + ret);
    }

    if ((ret = mbedtls_asn1_get_tag(&p, end, &len, MBEDTLS_ASN1_OCTET_STRING)) != 0)
    {
        return(MBEDTLS_ERR_PK_KEY_INVALID_FORMAT + ret);
    }
    asn1salt.p = p;
    asn1salt.len = len;

    p += len;
    if ((ret = mbedtls_asn1_get_int(&p, end, &iterations)) != 0)
    {
        return -1;
    }

    if (MBEDTLS_ASN1_CONTEXT_SPECIFIC != *p && MBEDTLS_ASN1_OCTET_STRING != *p)
    {
        return(MBEDTLS_ERR_PK_KEY_INVALID_FORMAT + ret);
    }

    if ((ret = mbedtls_asn1_get_tag(&p, end, &len, *p)) != 0)
    {
        return(MBEDTLS_ERR_PK_KEY_INVALID_FORMAT + ret);
    }

    ret = mbedtls_pkcs12_key_crypto(
        psw, pswlen, asn1salt.p, asn1salt.len, iterations, id,
        p, len, version, cbc_iv, 0, 0);
    if (0 == ret)
    {
        *inputlen = len;
        memmove(input, p, len);
    }

    return ret;
}


/* Remove PKCS8 header, place inOutIdx at beginning of traditional,
 * return traditional length on success, negative on error */
int mbedtls_pkcs8_to_traditional_inline_ex(const unsigned char *input, unsigned int *inidx, unsigned int *inputlen, unsigned int *algid)
{
    unsigned int idx;
    int    len, version, length;
    int    ret;
    unsigned char tag;
    unsigned char *p, *end, *tmp;
    mbedtls_asn1_buf asn1alg;
    mbedtls_asn1_buf asn1params;

    if (input == NULL || !inputlen || inidx == NULL)
        return -1;

    //idx = *inidx;
    

    p = (unsigned char*)input;
    end = (unsigned char*)input + *inputlen;

    if ((ret = mbedtls_asn1_get_tag(&p, end, &len,
        MBEDTLS_ASN1_CONSTRUCTED | MBEDTLS_ASN1_SEQUENCE)) != 0)
    {
        return(MBEDTLS_ERR_PK_KEY_INVALID_FORMAT + ret);
    }

    if ((ret = mbedtls_asn1_get_int(&p, end, &version)) != 0)
    {
        return(MBEDTLS_ERR_PK_KEY_INVALID_FORMAT + ret);
    }

    tmp = p;
    ret = mbedtls_asn1_get_alg(&tmp, end, &asn1alg, &asn1params);

    if ((ret = mbedtls_asn1_get_tag(&p, end, &len,
        MBEDTLS_ASN1_CONSTRUCTED | MBEDTLS_ASN1_SEQUENCE)) != 0)
    {
        return(MBEDTLS_ERR_PK_KEY_INVALID_FORMAT + ret);
    }
    

    //*inidx = idx;

    return length = 0;
}

/* Remove PKCS8 header, move beginning of traditional to beginning of input */
static int mbedtls_pkcs8_to_traditional_ex(const unsigned char *input, unsigned int *inputlen, unsigned int *inOutIdx)
{
    unsigned int oid;

    return mbedtls_pkcs8_to_traditional_inline_ex(input, inOutIdx, inputlen, &oid);
}

/* Remove Encrypted PKCS8 header, move beginning of traditional to beginning
   of input */
int mbedtls_pkcs8_to_traditional_encrypt(
    unsigned char *input, 
    unsigned int *inputlen, 
    const char *psw,
    int pswsz,
    unsigned int *algid)
{
    int len, ret, length;
    unsigned char *p, *end;
    unsigned int offset = 0;

    p = input;
    end = p + *inputlen;

    if ((ret = mbedtls_asn1_get_tag(&p, end, &len,
        MBEDTLS_ASN1_CONSTRUCTED | MBEDTLS_ASN1_SEQUENCE)) != 0)
    {
        return(MBEDTLS_ERR_PK_KEY_INVALID_FORMAT + ret);
    }
    
    ret = mbedtls_pkcs12_content_decrypt(p, &len, psw, pswsz);
    if (0 == ret)
    {
        memmove(input, p, len);
        *inputlen = len;
        ret = mbedtls_pkcs8_to_traditional_ex(input, &len, &offset);
    }

    return ret;
}

static int mbedtls_pkcs12_parse(
    mbedtls_pkcs12_context *pkcs12,
    const char *psw,
    unsigned char **pkey,
    unsigned int *keylen,
    unsigned char **cert,
    unsigned int *certlen,
    x509_der_cert_list **ca)
{
    int ret, num;
    unsigned char *p, *end, *last;
    unsigned int len, offset;
    mbedtls_content_info *content;
    x509_der_cert_list *certlist = NULL; 
    x509_der_cert_list *taillist = NULL;
    x509_der_cert_list *node = NULL, *tmpnode;

    OID_TYPE nid;

    if (pkey) *pkey = (void *)0;
    if (cert) *cert = (void *)0;
    if (ca)   *ca = (void *)0;

    if (pkcs12 == NULL || psw == NULL || pkey == NULL || cert == NULL) {
        mbedtls_printf("bad argument value\n");
        return MBEDTLS_ERR_PKCS12_BAD_INPUT_DATA;
    }

    if (pkcs12->signdata.raw.p)
    {
        ret = mbedtls_pkcs12_verify(pkcs12,
            pkcs12->signdata.raw.p,
            pkcs12->signdata.raw.len,
            psw,
            strlen(psw));
        if (0 != ret)
        {
            mbedtls_printf("verify pkcs12 mac failed\n");
            return ret;
        }
    }

    if (!pkcs12->authsafes.raw.p)
    {
        mbedtls_printf("No PKCS12 safes to parse\n");
        return ret;
    }

    content = pkcs12->authsafes.content;
    for (int i = 0; i < pkcs12->authsafes.contentnum; i++)
    {
        p = content->raw.p;
        end = content->raw.p + content->raw.len;

        if (NID_PKCS7_ENCRYPTED == content->type)
        {
            //mbedtls_printf("Decrypting PKCS12 Content Info Container\n");

            if ((ret = mbedtls_asn1_get_tag(&p, end, &len,
                MBEDTLS_ASN1_CONSTRUCTED | MBEDTLS_ASN1_CONTEXT_SPECIFIC)) != 0)
            {
                return(MBEDTLS_ERR_PK_KEY_INVALID_FORMAT + ret);
            }

            if ((ret = mbedtls_asn1_get_tag(&p, end, &len,
                MBEDTLS_ASN1_CONSTRUCTED | MBEDTLS_ASN1_SEQUENCE)) != 0)
            {
                return(MBEDTLS_ERR_PK_KEY_INVALID_FORMAT + ret);
            }

            if ((ret = mbedtls_asn1_get_int(&p, end, &num)) != 0)
            {
                return -1;
            }
            if (0 != num)
            {
                mbedtls_printf("Expecting 0 for Integer with Encrypted PKCS12");
            }

            if ((ret = mbedtls_asn1_get_tag(&p, end, &len,
                MBEDTLS_ASN1_CONSTRUCTED | MBEDTLS_ASN1_SEQUENCE)) != 0)
            {
                return(MBEDTLS_ERR_PK_KEY_INVALID_FORMAT + ret);
            }

            if ((ret = mbedtls_asn1_get_tag(&p, end, &len, MBEDTLS_ASN1_OID)) != 0)
            {
                mbedtls_printf("Not PKCS12 DATA object or get object parse error");
                return(MBEDTLS_ERR_PK_KEY_INVALID_FORMAT + ret);
            }
            last = p + len;
            offset = end - last;
            p += len;

            if ((ret = mbedtls_asn1_get_tag(&p, end, &len,
                MBEDTLS_ASN1_CONSTRUCTED | MBEDTLS_ASN1_SEQUENCE)) != 0)
            {
                return(MBEDTLS_ERR_PK_KEY_INVALID_FORMAT + ret);
            }

            if ((ret = mbedtls_asn1_get_tag(&p, end, &len, MBEDTLS_ASN1_OID)) != 0)
            {
                return(MBEDTLS_ERR_PK_KEY_INVALID_FORMAT + ret);
            }
            
            if (NID_PKCS7_DATA == mbedtls_obj2nid(p))
            {
                return(MBEDTLS_ERR_PK_KEY_INVALID_FORMAT + ret);
            }

            p += len;
            len = end - p;

            ret = mbedtls_pkcs12_content_decrypt(last, &offset, psw, strlen(psw));
            if (0 != ret)
            {
                return -1;
            }
            p = last;
            end = p + offset;
        }
        else
        {
            if ((ret = mbedtls_asn1_get_tag(&p, end, &len,
                MBEDTLS_ASN1_CONSTRUCTED | MBEDTLS_ASN1_CONTEXT_SPECIFIC)) != 0)
            {
                return(MBEDTLS_ERR_PK_KEY_INVALID_FORMAT + ret);
            }

            if ((ret = mbedtls_asn1_get_tag(&p, end, &len,
                MBEDTLS_ASN1_OCTET_STRING)) != 0)
            {
                return(MBEDTLS_ERR_PK_KEY_INVALID_FORMAT + ret);
            }
        }

        if ((ret = mbedtls_asn1_get_tag(&p, end, &len,
            MBEDTLS_ASN1_CONSTRUCTED | MBEDTLS_ASN1_SEQUENCE)) != 0)
        {
            return(MBEDTLS_ERR_PK_KEY_INVALID_FORMAT + ret);
        }
        while (p < end)
        {
            if ((ret = mbedtls_asn1_get_tag(&p, end, &len,
                MBEDTLS_ASN1_CONSTRUCTED | MBEDTLS_ASN1_SEQUENCE)) != 0)
            {
                return(MBEDTLS_ERR_PK_KEY_INVALID_FORMAT + ret);
            }

            if ((ret = mbedtls_asn1_get_tag(&p, end, &len, MBEDTLS_ASN1_OID)) != 0)
            {
                return(MBEDTLS_ERR_PK_KEY_INVALID_FORMAT + ret);
            }
            nid = mbedtls_obj2nid(p);
            p += len;

            switch (nid)
            {
            case NID_PKCS12_SHROUDED_KEYBAG:
                if ((ret = mbedtls_asn1_get_tag(&p, end, &len,
                    MBEDTLS_ASN1_CONSTRUCTED | MBEDTLS_ASN1_CONTEXT_SPECIFIC)) != 0)
                {
                    return(MBEDTLS_ERR_PK_KEY_INVALID_FORMAT + ret);
                }
                int algoid;
                ret = mbedtls_pkcs8_to_traditional_encrypt(p, &len, psw, strlen(psw), &algoid);
                if (0 == ret)
                {
                    *pkey = p;
                    *keylen = len;
                }
                break;

            case NID_PKCS12_CERT_BAG:
                if ((ret = mbedtls_asn1_get_tag(&p, end, &len,
                    MBEDTLS_ASN1_CONSTRUCTED | MBEDTLS_ASN1_CONTEXT_SPECIFIC)) != 0)
                {
                    return(MBEDTLS_ERR_PK_KEY_INVALID_FORMAT + ret);
                }
                if ((ret = mbedtls_asn1_get_tag(&p, end, &len,
                    MBEDTLS_ASN1_CONSTRUCTED | MBEDTLS_ASN1_SEQUENCE)) != 0)
                {
                    return(MBEDTLS_ERR_PK_KEY_INVALID_FORMAT + ret);
                }
                if ((ret = mbedtls_asn1_get_tag(&p, end, &len, MBEDTLS_ASN1_OID)) != 0)
                {
                    return(MBEDTLS_ERR_PK_KEY_INVALID_FORMAT + ret);
                }
                nid = mbedtls_obj2nid(p);
                p += len;
                if (NID_X509_CERTIFICATE != nid)
                {
                    //
                }
                else
                {
                    //mbedtls_printf("PKCS12 cert bag type 1\r\n");
                    if ((ret = mbedtls_asn1_get_tag(&p, end, &len,
                        MBEDTLS_ASN1_CONSTRUCTED | MBEDTLS_ASN1_CONTEXT_SPECIFIC)) != 0)
                    {
                        return(MBEDTLS_ERR_PK_KEY_INVALID_FORMAT + ret);
                    }
                    if ((ret = mbedtls_asn1_get_tag(&p, end, &len,
                        MBEDTLS_ASN1_OCTET_STRING)) != 0)
                    {
                        return(MBEDTLS_ERR_PK_KEY_INVALID_FORMAT + ret);
                    }

                    node = (x509_der_cert_list*)MEM_TLS_MALLOC(sizeof(x509_der_cert_list));
                    if (!node)
                    {
                        return -2;
                    }
                    
                    memset(node, 0, sizeof(x509_der_cert_list));
                    node->raw.p = p;
                    node->raw.len = len;

                    if (certlist)
                    {
                        taillist->next = node;
                        taillist = node;
                    }
                    else
                    {
                        certlist = node;
                        taillist = node;
                    }
                #if 0     
                    if (cert)
                    {
                        *cert = MEM_TLS_MALLOC(sizeof(mbedtls_x509_crt));
                        if (!*cert)
                        {
                            return -2;
                        }
                        memset(*cert, 0, sizeof(mbedtls_x509_crt));
                        ret = mbedtls_x509_crt_parse_der_nocopy(*cert, p, len);
                    }
                #endif      
                    p += len;
                }
                break;
            }

            /* Attribute, unknown bag or unsupported */
            if (p < end)
            {
                p = end; /* skip for now */
            }
        }

        content = content->next;
    }

    if (ca)
    {
        *ca = certlist;
    }
    else
    {
        node = certlist;
        if (node)
        {
            tmpnode = node->next;
            mbedtls_free(node);
            node = tmpnode;
        }
        node = NULL;
    }

    return ret;
}

#if 1
int mbedtls_rsa_parse_der(mbedtls_rsa_context *rsa_ctx, unsigned char *data, unsigned int len)
{
    int ret;
    mbedtls_pk_context pk_ctx;
    mbedtls_rsa_context *rsa_dup;
    mbedtls_pk_info_t *pk_info;

    mbedtls_pk_init(&pk_ctx);
    pk_info = (mbedtls_pk_info_t *)mbedtls_pk_info_from_type(MBEDTLS_PK_RSA);
    ret = mbedtls_pk_setup(&pk_ctx, pk_info);
    ret = pk_parse_key_pkcs1_der(mbedtls_pk_rsa(pk_ctx), data, len);

    if (mbedtls_pk_get_type(&pk_ctx) == MBEDTLS_PK_RSA)
    {
        rsa_dup = mbedtls_pk_rsa(pk_ctx);
        mbedtls_rsa_copy(rsa_ctx, rsa_dup);
    }

    mbedtls_pk_free(&pk_ctx);

    return ret;
}

#endif

int mbedtls_pkcs12_parse_der(
    mbedtls_pkcs12_context *pkcs12,
    const unsigned char *psw,
    pkcs12_evp_context **key,
    mbedtls_x509_crt **cert,
    mbedtls_x509_crt **ca)
{
    int ret, len, version;
    unsigned cert_raw_len;
    unsigned char *pk = NULL;
    unsigned int pklen = 0;
    unsigned char *certraw = NULL;
    unsigned int certlen = 0;
    unsigned char *p, *end, *last;
    mbedtls_x509_crt *x509crt;
    x509_der_cert_list *certlist = NULL;
    x509_der_cert_list *certnode = NULL;
    x509_der_cert_list *cert2tmp = NULL;
    mbedtls_pk_info_t *pk_info;
    mbedtls_pk_context pk_ctx;

    ret = mbedtls_d2i_pkcs12(pkcs12);

    if (!ca)
    {
        ret = mbedtls_pkcs12_parse(pkcs12, psw, &pk, &pklen, &certraw, &certlen, NULL);
    }
    else
    {
        ret = mbedtls_pkcs12_parse(pkcs12, psw, &pk, &pklen, &certraw, &certlen, &certlist);
    }

    if (0 > ret)
    {
        return ret;
    }

    /* Decode cert and place in X509 stack struct */
    if (NULL != certlist)
    {
        *ca = (mbedtls_x509_crt *)MEM_TLS_MALLOC(sizeof(mbedtls_x509_crt));
        if (NULL == *ca)
        {
            goto SAFE_EXIT;
        }
        memset(*ca, 0, sizeof(mbedtls_x509_crt));
        certnode = certlist;

        x509crt = *ca;
        while (certnode)
        {
            if (!x509crt && !(x509crt = (mbedtls_x509_crt *)MEM_TLS_MALLOC(sizeof(mbedtls_x509_crt))))
            {
                break;
            }
            memset(x509crt, 0, sizeof(mbedtls_x509_crt));
            ret = mbedtls_x509_crt_parse_der_nocopy(x509crt, certnode->raw.p, certnode->raw.len);
            certnode = certnode->next;
            x509crt = x509crt->next;
        }
    }

    if (NULL != pk)
    {
        if (!(*key = (pkcs12_evp_context *)MEM_TLS_MALLOC(sizeof(pkcs12_evp_context))))
        {
            goto SAFE_EXIT;
        }
        memset(*key, 0, sizeof(pkcs12_evp_context));

        mbedtls_rsa_init(&(*key)->rsa, 0, 1);

        p = pk;
        end = pk + pklen;
        if ((ret = mbedtls_asn1_get_tag(&p, end, &len,
            MBEDTLS_ASN1_CONSTRUCTED | MBEDTLS_ASN1_SEQUENCE)) != 0)
        {
            return(MBEDTLS_ERR_PK_KEY_INVALID_FORMAT + ret);
        }
        if ((ret = mbedtls_asn1_get_int(&p, end, &version)) != 0)
        {
            return(MBEDTLS_ERR_PK_KEY_INVALID_FORMAT + ret);
        }
        if ((ret = mbedtls_asn1_get_tag(&p, end, &len,
            MBEDTLS_ASN1_CONSTRUCTED | MBEDTLS_ASN1_SEQUENCE)) != 0)
        {
            return(MBEDTLS_ERR_PK_KEY_INVALID_FORMAT + ret);
        }
        p += len;
        if ((ret = mbedtls_asn1_get_tag(&p, end, &len, MBEDTLS_ASN1_OCTET_STRING)) != 0)
        {
            return(MBEDTLS_ERR_PK_KEY_INVALID_FORMAT + ret);
        }
        len = end - p;
        ret = mbedtls_rsa_parse_der(&(*key)->rsa, p, len);

    }

SAFE_EXIT:

    certnode = certlist;
    while (certnode)
    {
        cert2tmp = certnode->next;
        mbedtls_free(certnode);
        certnode = cert2tmp;
    }
    certlist = NULL;

    return ret;
}

const char sk_prefix[] = "-----BEGIN PRIVATE KEY-----";       //前缀
const char sk_posetfix[] = "-----END PRIVATE KEY-----";       //后缀
int mebdtls_pkcs12_base64_parse(char prefixflg, unsigned char *data, int datalen, mbedtls_pem_context *pem)
{
    int ret;
    int len;
    char *pPrivateKeyPswd=NULL;
    unsigned char *tmp;
    unsigned int offset;

    len = datalen+strlen(sk_prefix)+2+strlen(sk_posetfix)+1;
    tmp = (unsigned char*)MEM_TLS_MALLOC(len);
    if(tmp == NULL)
    {
        dev_debug_printf("%s(%d):malloc(len=%d) err!\r\n", __FUNCTION__, __LINE__, len);
        return -1;
    }
    memset(tmp, 0, len);
    if(prefixflg == 0)
    {
        //没有head和end，补充
        //前缀
        memcpy(tmp, sk_prefix, strlen(sk_prefix));
        offset = strlen(sk_prefix);
        memcpy(&tmp[offset], "\r\n", 2);
        offset += 2;
        //BASE64内容
        memcpy(&tmp[offset], data, datalen);
        offset += datalen;
        //后缀
        memcpy(&tmp[offset], sk_posetfix, strlen(sk_posetfix));
        offset += strlen(sk_posetfix);
    }
    else
    {
        //有前缀后缀
        offset = 0;
        //BASE64内容
        memcpy(&tmp[offset], data, datalen);
        offset += datalen;
    }
    
//dev_debug_printf("%s(%d):len=%d\r\n", __FUNCTION__, __LINE__, offset);
//dev_debug_printformat(NULL, tmp, offset);
    //base64解析
    ret = mbedtls_pem_read_buffer(pem,sk_prefix,sk_posetfix,
            (const unsigned char *)tmp, (const unsigned char *)pPrivateKeyPswd, 0, &len);
    MEM_TLS_FREE(tmp);
    if(ret)
    {
        dev_debug_printf("%s(%d):base64 parse err!\r\n", __FUNCTION__, __LINE__, ret);
        return ret;
    }
    return 0;
}
                          
int mebdtls_pkcs12_sk_parse(char prefixflg, unsigned char *data, int datalen, const char *psw,
              unsigned char *sk, unsigned int *sklen, int skbuflen, unsigned char *param, unsigned int *paramlen, int parambuflen)
{
    int ret;
//    int len;
    mbedtls_pem_context pem;
    pkcs12_auth_context pkcs12_param;
    mbedtls_pkcs12_context pkcs12_ctx;
    mbedtls_x509_buf l_subject;
    int offset;
    int i;

    *sklen = 0;
    *paramlen = 0;
    memset((char*)&pem, 0,  sizeof(pem));
    ret = mebdtls_pkcs12_base64_parse(prefixflg, data, datalen, &pem);
    if(ret)
    {
        return ret;
    }
    if(NULL == pem.buf || 0 >= pem.buflen)
    {
        dev_debug_printf("%s(%d):MBEDTLS_ERR_PEM_BAD_INPUT_DATA err!\r\n", __FUNCTION__, __LINE__, ret);
        return MBEDTLS_ERR_PEM_BAD_INPUT_DATA;
    }
    mbedtls_pkcs12_auth_init(&pkcs12_param);
    mbedtls_pkcs12_init(&pkcs12_ctx);
    mbedtls_pkcs12_update_rawdata(&pkcs12_ctx, pem.buf, pem.buflen);
    ret = mbedtls_pkcs12_parse_der(&pkcs12_ctx, psw, &pkcs12_param.key, &pkcs12_param.cert, &pkcs12_param.ca);
    if(ret == 0)
    {
        do{
            //判断参数是否错误
            i = pkcs12_param.key->rsa.N.n;
            i += pkcs12_param.key->rsa.D.n;
            i += pkcs12_param.key->rsa.P.n;
            i += pkcs12_param.key->rsa.Q.n;
            i += pkcs12_param.key->rsa.DP.n;
            i += pkcs12_param.key->rsa.DQ.n;
            i += pkcs12_param.key->rsa.QP.n;
            i = 4+(i*4);
            if(i>skbuflen)
            {
                dev_debug_printf("%s(%d):Param(%d,%d) err!\r\n", __FUNCTION__, __LINE__, i, skbuflen);
                ret = -1;
                break;
            }
            i = pkcs12_param.key->rsa.len*8;
            sk[0] = i&0xff;
            sk[1] = (i>>8)&0xff;
            sk[2] = (i>>16)&0xff;
            sk[3] = (i>>24)&0xff;
            offset = 4;
            mbedtls_mpi_write_binary(&pkcs12_param.key->rsa.N, &sk[offset], pkcs12_param.key->rsa.N.n*4);
            offset += pkcs12_param.key->rsa.N.n*4;
            
            //mbedtls_mpi_write_binary(&key->rsa.E, &tmp[offset], key->rsa.E.n*4);
            //offset += key->rsa.E.n*4;
            
            
            mbedtls_mpi_write_binary(&pkcs12_param.key->rsa.D, &sk[offset], pkcs12_param.key->rsa.D.n*4);
            offset += pkcs12_param.key->rsa.D.n*4;
            
            mbedtls_mpi_write_binary(&pkcs12_param.key->rsa.P, &sk[offset], pkcs12_param.key->rsa.P.n*4);
            offset += pkcs12_param.key->rsa.P.n*4;
            
            mbedtls_mpi_write_binary(&pkcs12_param.key->rsa.Q, &sk[offset], pkcs12_param.key->rsa.Q.n*4);
            offset += pkcs12_param.key->rsa.Q.n*4;
            
            mbedtls_mpi_write_binary(&pkcs12_param.key->rsa.DP, &sk[offset], pkcs12_param.key->rsa.DP.n*4);
            offset += pkcs12_param.key->rsa.DP.n*4;
            
            mbedtls_mpi_write_binary(&pkcs12_param.key->rsa.DQ, &sk[offset], pkcs12_param.key->rsa.DQ.n*4);
            offset += pkcs12_param.key->rsa.DQ.n*4;
            
            mbedtls_mpi_write_binary(&pkcs12_param.key->rsa.QP, &sk[offset], pkcs12_param.key->rsa.QP.n*4);
            offset += pkcs12_param.key->rsa.QP.n*4;
            
            *sklen = offset;
            
            //mbedtls_x509_crt_info(tmp, 1024, "", ca);

            //memset(tmp, 0, sizeof(tmp));
            ret = x509_crt_obtain_name(MBEDTLS_OID_AT_CN, (const mbedtls_x509_crt*)pkcs12_param.ca, &l_subject);
            if(ret == 0)
            {
                if(l_subject.len > parambuflen)
                {
                    dev_debug_printf("%s(%d):Param(%d,%d) err!\r\n", __FUNCTION__, __LINE__, l_subject.len, parambuflen);
                    ret = -1;
                    break;
                }
                *paramlen = l_subject.len;
                memcpy(param, l_subject.p, *paramlen);
            }
        }while(0);
    }
    else
    {
        dev_debug_printf("%s(%d):pkcs12_parse_der(ret=%d) err!\r\n", __FUNCTION__, __LINE__, ret);
    }
    
    mbedtls_pkcs12_auth_free(&pkcs12_param);
    mbedtls_pkcs12_free(&pkcs12_ctx);
    mbedtls_pem_free(&pem);
    
//dev_debug_printf("%s(%d):sklen=%d\r\n", __FUNCTION__, __LINE__, *sklen);
//dev_debug_printformat(NULL, sk, *sklen);

//dev_debug_printf("cainfo: len=%d,tag=%d\r\n", *paramlen, l_subject.tag);
//dev_debug_printformat(NULL, param, *paramlen);
    return ret;
}
#if 0
int mebdtls_pkcs12_simple(const unsigned char *der, const unsigned int len, const unsigned char *psw)
{
    int ret;
    
    //pkcs12_evp_context *key;
    //mbedtls_x509_crt *cert;
    //mbedtls_x509_crt *ca;
    pkcs12_auth_context pkcs12_param;
    mbedtls_pkcs12_context pkcs12_ctx;
    unsigned char tmp[1024];
    int offset;
   // mbedtls_x509_crt *lp_ca;
   mbedtls_x509_buf l_subject;

    if (!der || 0 >= len)
        return MBEDTLS_ERR_PEM_BAD_INPUT_DATA;
    mbedtls_pkcs12_auth_init(&pkcs12_param);
    mbedtls_pkcs12_init(&pkcs12_ctx);
    mbedtls_pkcs12_update_rawdata(&pkcs12_ctx, der, len);
    ret = mbedtls_pkcs12_parse_der(&pkcs12_ctx, psw, &pkcs12_param.key, &pkcs12_param.cert, &pkcs12_param.ca);
    //mbedtls_rsa_export()
    if(ret == 0)
    {
        offset = pkcs12_param.key->rsa.len*8;
        tmp[0] = offset&0xff;
        tmp[1] = (offset>>8)&0xff;
        tmp[2] = (offset>>16)&0xff;
        tmp[3] = (offset>>24)&0xff;
        offset = 4;
        mbedtls_mpi_write_binary(&pkcs12_param.key->rsa.N, &tmp[offset], pkcs12_param.key->rsa.N.n*4);
        offset += pkcs12_param.key->rsa.N.n*4;
        
        //mbedtls_mpi_write_binary(&key->rsa.E, &tmp[offset], key->rsa.E.n*4);
        //offset += key->rsa.E.n*4;
        
        
        mbedtls_mpi_write_binary(&pkcs12_param.key->rsa.D, &tmp[offset], pkcs12_param.key->rsa.D.n*4);
        offset += pkcs12_param.key->rsa.D.n*4;
        
        mbedtls_mpi_write_binary(&pkcs12_param.key->rsa.P, &tmp[offset], pkcs12_param.key->rsa.P.n*4);
        offset += pkcs12_param.key->rsa.P.n*4;
        
        mbedtls_mpi_write_binary(&pkcs12_param.key->rsa.Q, &tmp[offset], pkcs12_param.key->rsa.Q.n*4);
        offset += pkcs12_param.key->rsa.Q.n*4;
        
        mbedtls_mpi_write_binary(&pkcs12_param.key->rsa.DP, &tmp[offset], pkcs12_param.key->rsa.DP.n*4);
        offset += pkcs12_param.key->rsa.DP.n*4;
        
        mbedtls_mpi_write_binary(&pkcs12_param.key->rsa.DQ, &tmp[offset], pkcs12_param.key->rsa.DQ.n*4);
        offset += pkcs12_param.key->rsa.DQ.n*4;
        
        mbedtls_mpi_write_binary(&pkcs12_param.key->rsa.QP, &tmp[offset], pkcs12_param.key->rsa.QP.n*4);
        offset += pkcs12_param.key->rsa.QP.n*4;
        
dev_debug_printf("%s(%d):offset=%d\r\n", __FUNCTION__, __LINE__, offset);
dev_debug_printformat(NULL, tmp, offset);
        //mbedtls_x509_crt_info(tmp, 1024, "", ca);

        memset(tmp, 0, sizeof(tmp));
        ret = x509_crt_obtain_name(MBEDTLS_OID_AT_CN, (const mbedtls_x509_crt*)pkcs12_param.ca, &l_subject);
        if(ret == 0)
        {
            offset = l_subject.len;
            memcpy(tmp, l_subject.p, offset);
dev_debug_printf("cainfo: len=%d,tag=%d\r\n", offset, l_subject.tag);
dev_debug_printformat(NULL, tmp, offset);
            
        }

#if 0
dev_debug_printf("%s(%d):rsa ver=%d,len=%d\r\n", __FUNCTION__, __LINE__, key->rsa.ver, key->rsa.len);
dev_debug_printf("%s(%d):N s=%d,n=%d\r\n", __FUNCTION__, __LINE__, key->rsa.N.s, key->rsa.N.n);
dev_debug_printformat(NULL, key->rsa.N.p, key->rsa.N.n);

dev_debug_printf("%s(%d):E s=%d,n=%d\r\n", __FUNCTION__, __LINE__, key->rsa.E.s, key->rsa.E.n);
dev_debug_printformat(NULL, key->rsa.E.p, key->rsa.E.n);

dev_debug_printf("%s(%d):D s=%d,n=%d\r\n", __FUNCTION__, __LINE__, key->rsa.D.s, key->rsa.D.n);
dev_debug_printformat(NULL, key->rsa.D.p, key->rsa.D.n);

dev_debug_printf("%s(%d):P s=%d,n=%d\r\n", __FUNCTION__, __LINE__, key->rsa.P.s, key->rsa.P.n);
dev_debug_printformat(NULL, key->rsa.P.p, key->rsa.P.n);

dev_debug_printf("%s(%d):Q s=%d,n=%d\r\n", __FUNCTION__, __LINE__, key->rsa.Q.s, key->rsa.Q.n);
dev_debug_printformat(NULL, key->rsa.Q.p, key->rsa.Q.n);

dev_debug_printf("%s(%d):DP s=%d,n=%d\r\n", __FUNCTION__, __LINE__, key->rsa.DP.s, key->rsa.DP.n);
dev_debug_printformat(NULL, key->rsa.DP.p, key->rsa.DP.n);

dev_debug_printf("%s(%d):DQ s=%d,n=%d\r\n", __FUNCTION__, __LINE__, key->rsa.DQ.s, key->rsa.DQ.n);
dev_debug_printformat(NULL, key->rsa.DQ.p, key->rsa.DQ.n);

dev_debug_printf("%s(%d):QP s=%d,n=%d\r\n", __FUNCTION__, __LINE__, key->rsa.QP.s, key->rsa.QP.n);
dev_debug_printformat(NULL, key->rsa.QP.p, key->rsa.QP.n);
#endif

    }

    mbedtls_pkcs12_auth_free(&pkcs12_param);
    mbedtls_pkcs12_free(&pkcs12_ctx);

    return ret;
}
int mebdtls_pkcs12_test(unsigned char *data, size_t datalen, const unsigned char *pwd, size_t pwdlen)
{
    int ret;
    int len;
    mbedtls_pem_context pem;
    char *pPrivateKeyPswd;

dev_debug_printf("%s(%d):sta\r\n", __FUNCTION__, __LINE__);
ddi_misc_get_mem_info(0, NULL);
ddi_misc_get_mem_info(1, NULL);

    do{
        ret = mbedtls_pem_read_buffer(&pem,
            sk_prefix, sk_posetfix,
            (const unsigned char *)data, (const unsigned char *)pPrivateKeyPswd, strlen(pPrivateKeyPswd), &len);
        //ret = mebdtls_pkcs12_simple(pem.buf, pem.buflen, (const unsigned char *)pwd);
        mbedtls_pem_free(&pem);
    }while(0);
ddi_misc_get_mem_info(0, NULL);
ddi_misc_get_mem_info(1, NULL);
dev_debug_printf("%s(%d):end\r\n", __FUNCTION__, __LINE__);
    
}
#endif


