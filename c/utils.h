#ifndef UTILS_H
#define UTILS_H

#include <stdint.h>

// Endianness helpers
uint32_t hton32(uint32_t x);
uint32_t ntoh32(uint32_t x);

// SHA-256 & RIPEMD-160 wrappers
void sha256(const void *data, size_t len, uint8_t *out32);
void ripemd160(const void *data, size_t len, uint8_t *out20);

// Base58Check encoding
int base58_encode(const uint8_t *in, size_t in_len, char *out, size_t out_len);

// Logging
void log_info(const char *fmt, ...);

#endif // UTILS_H
