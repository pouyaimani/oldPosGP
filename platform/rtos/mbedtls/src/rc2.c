#include "rc2.h"

/* Table based on value of PI, defined in RFC 2268 */
static const unsigned char pitable[256] = {
    0xd9, 0x78, 0xf9, 0xc4, 0x19, 0xdd, 0xb5, 0xed,
    0x28, 0xe9, 0xfd, 0x79, 0x4a, 0xa0, 0xd8, 0x9d,
    0xc6, 0x7e, 0x37, 0x83, 0x2b, 0x76, 0x53, 0x8e,
    0x62, 0x4c, 0x64, 0x88, 0x44, 0x8b, 0xfb, 0xa2,
    0x17, 0x9a, 0x59, 0xf5, 0x87, 0xb3, 0x4f, 0x13,
    0x61, 0x45, 0x6d, 0x8d, 0x09, 0x81, 0x7d, 0x32,
    0xbd, 0x8f, 0x40, 0xeb, 0x86, 0xb7, 0x7b, 0x0b,
    0xf0, 0x95, 0x21, 0x22, 0x5c, 0x6b, 0x4e, 0x82,
    0x54, 0xd6, 0x65, 0x93, 0xce, 0x60, 0xb2, 0x1c,
    0x73, 0x56, 0xc0, 0x14, 0xa7, 0x8c, 0xf1, 0xdc,
    0x12, 0x75, 0xca, 0x1f, 0x3b, 0xbe, 0xe4, 0xd1,
    0x42, 0x3d, 0xd4, 0x30, 0xa3, 0x3c, 0xb6, 0x26,
    0x6f, 0xbf, 0x0e, 0xda, 0x46, 0x69, 0x07, 0x57,
    0x27, 0xf2, 0x1d, 0x9b, 0xbc, 0x94, 0x43, 0x03,
    0xf8, 0x11, 0xc7, 0xf6, 0x90, 0xef, 0x3e, 0xe7,
    0x06, 0xc3, 0xd5, 0x2f, 0xc8, 0x66, 0x1e, 0xd7,
    0x08, 0xe8, 0xea, 0xde, 0x80, 0x52, 0xee, 0xf7,
    0x84, 0xaa, 0x72, 0xac, 0x35, 0x4d, 0x6a, 0x2a,
    0x96, 0x1a, 0xd2, 0x71, 0x5a, 0x15, 0x49, 0x74,
    0x4b, 0x9f, 0xd0, 0x5e, 0x04, 0x18, 0xa4, 0xec,
    0xc2, 0xe0, 0x41, 0x6e, 0x0f, 0x51, 0xcb, 0xcc,
    0x24, 0x91, 0xaf, 0x50, 0xa1, 0xf4, 0x70, 0x39,
    0x99, 0x7c, 0x3a, 0x85, 0x23, 0xb8, 0xb4, 0x7a,
    0xfc, 0x02, 0x36, 0x5b, 0x25, 0x55, 0x97, 0x31,
    0x2d, 0x5d, 0xfa, 0x98, 0xe3, 0x8a, 0x92, 0xae,
    0x05, 0xdf, 0x29, 0x10, 0x67, 0x6c, 0xba, 0xc9,
    0xd3, 0x00, 0xe6, 0xcf, 0xe1, 0x9e, 0xa8, 0x2c,
    0x63, 0x16, 0x01, 0x3f, 0x58, 0xe2, 0x89, 0xa9,
    0x0d, 0x38, 0x34, 0x1b, 0xab, 0x33, 0xff, 0xb0,
    0xbb, 0x48, 0x0c, 0x5f, 0xb9, 0xb1, 0xcd, 0x2e,
    0xc5, 0xf3, 0xdb, 0x47, 0xe5, 0xa5, 0x9c, 0x77,
    0x0a, 0xa6, 0x20, 0x68, 0xfe, 0x7f, 0xc1, 0xad
};

/* This routine performs a left circular arithmetic shift of <x> by <y> value */
static unsigned short rotlfixed16(unsigned short x, unsigned short y)
{
    return (x << y) | (x >> (sizeof(y) * 8 - y));
}


/* This routine performs a right circular arithmetic shift of <x> by <y> value */
static unsigned short rotrfixed16(unsigned short x, unsigned short y)
{
    return (x >> y) | (x << (sizeof(y) * 8 - y));
}

static void xorwords(unsigned int *r, const unsigned int *a, unsigned int n)
{
    unsigned int i;

    for (i = 0; i < n; i++) r[i] ^= a[i];
}

static void xorbuf(void *buf, const void *mask, unsigned int count)
{
    unsigned int i;
    unsigned char *b = (unsigned char *)buf;
    const unsigned char *m = (const unsigned char*)mask;

    if (((unsigned int)buf | (unsigned int)mask | count) % sizeof(unsigned int) == 0)
        xorwords((unsigned int *)buf, (const unsigned int *)mask, count / sizeof(unsigned int));
    else
        for (i = 0; i < count; i++) b[i] ^= m[i];
}

int mbedtls_rc2_set_iv(mbedtls_rc2_context *rc2, const unsigned char *iv)
{
    if (rc2 == (void *)0)
        return -1;

    if (iv)
        memcpy(rc2->reg, iv, RC2_BLOCK_SIZE);
    else
        memcpy(rc2->reg, 0, RC2_BLOCK_SIZE);

    return 0;
}

int mbedtls_rc2_set_key(
    mbedtls_rc2_context *rc2,
    const unsigned char *key,
    unsigned int length,
    const unsigned char *iv,
    unsigned int bits)
{
    int i;
    unsigned int T8, TM;
    unsigned char *L = (void *)0;

    if (rc2 == (void *)0 || key == (void *)0) {
        return -1;
    }

    if (length == 0 || length > 128 || bits == 0 || bits > 1024) {
        return -2;
    }

    rc2->keylen = length;
    rc2->bits = bits;

    L = (unsigned char *)rc2->key;
    memcpy(L, key, length);

    /* compute effective key length in bytes (T8) */
    T8 = (bits + 7) >> 3;

    /* TM mask has 8 - (8*T8 - T1) least significant bits set */
    TM = 0xff >> (8 * T8 - bits);

    /* key expansion */
    for (i = length; i < RC2_MAX_KEY_SIZE; i++) {
        L[i] = pitable[(L[i - 1] + L[i - length]) & 255];
    }

    L[RC2_MAX_KEY_SIZE - T8] = pitable[L[RC2_MAX_KEY_SIZE - T8] & TM];

    for (i = RC2_MAX_KEY_SIZE - T8 - 1; i >= 0; i--) {
        L[i] = pitable[L[i + 1] ^ L[i + T8]];
    }

    /* store key into 16-bit word format */
    for (i = 0; i < RC2_MAX_KEY_SIZE / 2; i++) {
        rc2->key[i] = (unsigned short)L[2 * i] + ((unsigned short)L[2 * i + 1] << 8);
    }

    return mbedtls_rc2_set_iv(rc2, iv);
}

int mbedtls_rc2_cbc_encrypt(
    mbedtls_rc2_context *rc2,
    unsigned char *out,
    const unsigned char *in,
    unsigned int sz)
{
    return 0;
}

int mbedtls_rc2_cbc_decrypt(
    mbedtls_rc2_context *rc2,
    unsigned char *out,
    const unsigned char *in,
    unsigned int sz)
{

    int ret;
    unsigned int blocks = (sz / RC2_BLOCK_SIZE);

    if (rc2 == (void *)0 || out == (void *)0 || in == (void *)0) {
        return -1;
    }

    if (sz == 0) {
        return 0;
    }

    while (blocks--)
    {
        memcpy(rc2->tmp, in, RC2_BLOCK_SIZE);
        ret = mbedtls_rc2_ecb_decrypt(rc2, out, (unsigned char *)rc2->tmp, RC2_BLOCK_SIZE);
        if (ret != 0) {
            return ret;
        }
        xorbuf(out, (unsigned char *)rc2->reg, RC2_BLOCK_SIZE);
        /* store iv for next call */
        memcpy(rc2->reg, rc2->tmp, RC2_BLOCK_SIZE);

        out += RC2_BLOCK_SIZE;
        in += RC2_BLOCK_SIZE;
    }

    return 0;
}

int mbedtls_rc2_ecb_encrypt(
    mbedtls_rc2_context *rc2,
    unsigned char *out,
    const unsigned char *in,
    unsigned int sz)
{
    int i, j = 0;
    unsigned short r10, r32, r54, r76;
    unsigned short *key;

    if (rc2 == (void *)0 || out == (void *)0 || in == (void *)0) {
        return -1;
    }
    key = rc2->key;

    if (sz != RC2_BLOCK_SIZE) {
        return -21;
    }

    r10 = (in[1] << 8) | in[0]; /* R[0] */
    r32 = (in[3] << 8) | in[2]; /* R[1] */
    r54 = (in[5] << 8) | in[4]; /* R[2] */
    r76 = (in[7] << 8) | in[6]; /* R[3] */

    for (i = 0; i < 16; i++) {
        j = i * 4;

        /* mixing round */
        r10 = r10 + key[j] + (r76 & r54) + (~r76 & r32);
        r10 = rotlfixed16(r10, 1);

        r32 = r32 + key[j + 1] + (r10 & r76) + (~r10 & r54);
        r32 = rotlfixed16(r32, 2);

        r54 = r54 + key[j + 2] + (r32 & r10) + (~r32 & r76);
        r54 = rotlfixed16(r54, 3);

        r76 = r76 + key[j + 3] + (r54 & r32) + (~r54 & r10);
        r76 = rotlfixed16(r76, 5);

        /* mashing round on loop 5, 11 */
        if (i == 4 || i == 10) {
            r10 = r10 + key[r76 & 63];
            r32 = r32 + key[r10 & 63];
            r54 = r54 + key[r32 & 63];
            r76 = r76 + key[r54 & 63];
        }
    }

    out[0] = (unsigned char)r10;
    out[1] = (unsigned char)(r10 >> 8);
    out[2] = (unsigned char)r32;
    out[3] = (unsigned char)(r32 >> 8);
    out[4] = (unsigned char)r54;
    out[5] = (unsigned char)(r54 >> 8);
    out[6] = (unsigned char)r76;
    out[7] = (unsigned char)(r76 >> 8);

    return 0;
}

int mbedtls_rc2_ecb_decrypt(
    mbedtls_rc2_context *rc2,
    unsigned char *out,
    const unsigned char *in,
    unsigned int sz)
{
    int i, j = 63;
    unsigned short r0, r1, r2, r3;
    unsigned short *key;

    if (rc2 == (void *)0 || out == (void *)0 || in == (void *)0) {
        return -1;
    }
    key = rc2->key;

    if (sz != RC2_BLOCK_SIZE) {
        return -2;
    }

    r0 = (in[1] << 8) | in[0];
    r1 = (in[3] << 8) | in[2];
    r2 = (in[5] << 8) | in[4];
    r3 = (in[7] << 8) | in[6];

    for (i = 16; i > 0; i--) {
        j = 4 * i - 1;

        r3 = rotrfixed16(r3, 5);
        r3 = r3 - key[j] - (r2 & r1) - (~r2 & r0);

        r2 = rotrfixed16(r2, 3);
        r2 = r2 - key[j - 1] - (r1 & r0) - (~r1 & r3);

        r1 = rotrfixed16(r1, 2);
        r1 = r1 - key[j - 2] - (r0 & r3) - (~r0 & r2);

        r0 = rotrfixed16(r0, 1);
        r0 = r0 - key[j - 3] - (r3 & r2) - (~r3 & r1);

        if (i == 12 || i == 6) {
            r3 = r3 - key[r2 & 63];
            r2 = r2 - key[r1 & 63];
            r1 = r1 - key[r0 & 63];
            r0 = r0 - key[r3 & 63];
        }
    }

    out[0] = (unsigned char)r0;
    out[1] = (unsigned char)(r0 >> 8);
    out[2] = (unsigned char)r1;
    out[3] = (unsigned char)(r1 >> 8);
    out[4] = (unsigned char)r2;
    out[5] = (unsigned char)(r2 >> 8);
    out[6] = (unsigned char)r3;
    out[7] = (unsigned char)(r3 >> 8);

    return 0;
}
