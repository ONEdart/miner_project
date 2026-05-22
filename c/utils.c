#include "utils.h"
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <openssl/ripemd.h>
#include <openssl/sha.h>
#include <arpa/inet.h>

uint32_t hton32(uint32_t x) { return htonl(x); }
uint32_t ntoh32(uint32_t x) { return ntohl(x); }

void sha256(const void *data, size_t len, uint8_t *out32) {
    SHA256_CTX ctx;
    SHA256_Init(&ctx);
    SHA256_Update(&ctx, data, len);
    SHA256_Final(out32, &ctx);
}

void ripemd160(const void *data, size_t len, uint8_t *out20) {
    RIPEMD160_CTX ctx;
    RIPEMD160_Init(&ctx);
    RIPEMD160_Update(&ctx, data, len);
    RIPEMD160_Final(out20, &ctx);
}

static const char *B58="123456789ABCDEFGHJKLMNPQRSTUVWXYZabcdefghijkmnopqrstuvwxyz";
int base58_encode(const uint8_t *in, size_t in_len, char *out, size_t out_len) {
    // implementasi Base58Check sederhana...
    return 0;
}

void log_info(const char *fmt, ...) {
    va_list ap;
    va_start(ap,fmt);
    vprintf(fmt,ap);
    va_end(ap);
    printf("\n");
}
