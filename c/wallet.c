#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "utils.h"
#include "wallet.h"
#include <secp256k1.h>

static secp256k1_context *ctx;

int init_wallet(const char *filename) {
    ctx = secp256k1_context_create(SECP256K1_CONTEXT_SIGN);
    // Jika file ada, baca kunci privat; jika tidak, generate baru dan simpan
    FILE *f = fopen(filename, "rb+");
    uint8_t priv[32], pub[33];
    if (f) {
        fread(priv,1,32,f);
    } else {
        f = fopen(filename, "wb");
        getrandom(priv,32,0);
        fwrite(priv,1,32,f);
    }
    fclose(f);
    generate_keypair(priv,pub);
    char addr[40];
    derive_address(pub, addr);
    printf("Wallet address: %s\n", addr);
    return 0;
}

void generate_keypair(uint8_t *priv, uint8_t *pub) {
    secp256k1_pubkey pk;
    secp256k1_ec_pubkey_create(ctx, &pk, priv);
    size_t outlen=33;
    secp256k1_ec_pubkey_serialize(ctx, pub, &outlen, &pk, SECP256K1_EC_COMPRESSED);
}

void derive_address(const uint8_t *pub, char *out_addr) {
    uint8_t sha[32], ripe[20], data[21], checksum[4];
    sha256(pub,33,sha);
    ripemd160(sha,32,ripe);
    data[0]=0x00;
    memcpy(data+1,ripe,20);
    sha256(data,21,sha);
    sha256(sha,32,sha);
    memcpy(checksum,sha,4);
    uint8_t addr_bin[25];
    memcpy(addr_bin,data,21);
    memcpy(addr_bin+21,checksum,4);
    base58_encode(addr_bin,25,out_addr,40);
}

int sign_data(const uint8_t *data, size_t len, const uint8_t *priv, uint8_t *sig) {
    secp256k1_ecdsa_signature signature;
    uint8_t hash[32];
    sha256(data,len,hash);
    if(!secp256k1_ecdsa_sign(ctx,&signature,hash,priv,NULL,NULL)) return 0;
    size_t siglen=64;
    secp256k1_ecdsa_signature_serialize_compact(ctx,sig,&signature);
    return 1;
}
