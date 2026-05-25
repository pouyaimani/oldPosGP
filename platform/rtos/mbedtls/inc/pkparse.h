

#ifndef MBEDTLS_PKPARSE_H
#define MBEDTLS_PKPARSE_H

#include "pk.h"

int mbedtls_pk_parse_key( mbedtls_pk_context *ctx,
                  const unsigned char *key, size_t keylen,
                  const unsigned char *pwd, size_t pwdlen );








#endif
