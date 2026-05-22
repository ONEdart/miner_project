#include <stdio.h>
#include <string.h>
#include "wallet.h"

int main() {
    uint8_t priv[32], pub[33], sig[64];
    char addr[40]={0};
    getrandom(priv,32,0);
    generate_keypair(priv,pub);
    derive_address(pub,addr);
    printf("Generated address: %s\n",addr);
    const char *msg = "hello";
    if(sign_data((uint8_t*)msg,strlen(msg),priv,sig)) {
        printf("Signing succeeded\n");
        return 0;
    } else {
        printf("Signing failed\n");
        return 1;
    }
}
