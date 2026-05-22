#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include "common.h"
#include "utils.h"
#include "wallet.h"

extern void mining_loop(uint8_t *header, uint32_t *target, uint32_t *out_nonce);

int main(int argc, char **argv) {
    char *server = NULL, *wallet_file = NULL;
    for(int i=1;i<argc;i++){
        if(strcmp(argv[i],"--server")==0) server=argv[++i];
        else if(strcmp(argv[i],"--wallet")==0) wallet_file=argv[++i];
    }
    if(!server||!wallet_file){
        fprintf(stderr,"Usage: %s --server HOST:PORT --wallet FILE\n",argv[0]);
        return 1;
    }

    init_wallet(wallet_file);
    BlockHeader header;
    uint32_t target[8];
    uint32_t found_nonce;

    // Mulai thread Stratum
    pthread_t stratum_thread;
    pthread_create(&stratum_thread, NULL, &stratum_client_thread, server);

    // Loop penambangan
    while(get_next_job(&header, target)) {
        mining_loop((uint8_t*)&header, target, &found_nonce);
        submit_solution(found_nonce);
    }

    pthread_join(stratum_thread, NULL);
    return 0;
}
