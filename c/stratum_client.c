#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>
#include "cJSON.h"
#include "common.h"
#include "utils.h"

// Struktur thread argumen
typedef struct { char host[256]; int port; } StratumArgs;

void *stratum_client_thread(void *arg) {
    StratumArgs *sa = arg;
    int sock = connect_tcp(sa->host, sa->port);
    send_subscribe(sock);
    send_authorize(sock);
    while(1) {
        char *msg = recv_stratum(sock);
        cJSON *job = cJSON_Parse(msg);
        parse_job(job);
        cJSON_Delete(job);
        free(msg);
    }
    return NULL;
}

int connect_tcp(const char *host, int port) {
    struct sockaddr_in serv;
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    serv.sin_family = AF_INET;
    serv.sin_port = htons(port);
    inet_pton(AF_INET, host, &serv.sin_addr);
    if(connect(sock, (struct sockaddr*)&serv, sizeof(serv))<0){
        perror("connect");
        exit(1);
    }
    return sock;
}

void send_subscribe(int sock) { /* kirim JSON {"id":1,"method":"mining.subscribe"} */ }
void send_authorize(int sock)  { /* kirim JSON {"id":2,"method":"mining.authorize","params":[...]} */ }
char *recv_stratum(int sock)   { /* baca hingga newline, return malloc’d string */ }
void parse_job(cJSON *job)     { /* isi BlockHeader & target global */ }
void submit_solution(uint32_t nonce) { /* kirim mining.submit */ }
