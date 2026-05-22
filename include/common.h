#ifndef COMMON_H
#define COMMON_H

#include <stdint.h>

#pragma pack(push,1)
typedef struct {
    uint32_t version;
    uint8_t  prev_hash[32];
    uint8_t  merkle_root[32];
    uint32_t timestamp;
    uint32_t bits;
    uint32_t nonce;
} BlockHeader;
#pragma pack(pop)

extern void sha256_block(uint8_t *block, uint32_t *digest);
extern void mining_loop(uint8_t *header, uint32_t *target, uint32_t *out_nonce);

#endif // COMMON_H
