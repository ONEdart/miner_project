#ifndef WALLET_H
#define WALLET_H

#include <stdint.h>

int init_wallet(const char *filename);
void generate_keypair(uint8_t *priv, uint8_t *pub);
void derive_address(const uint8_t *pub, char *out_addr);
int sign_data(const uint8_t *data, size_t len, const uint8_t *priv, uint8_t *sig);

#endif // WALLET_H
