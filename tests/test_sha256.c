#include <stdio.h>
#include <string.h>
#include "utils.h"

int main() {
    uint8_t out[32];
    sha256("abc",3,out);
    const char *expected = "BA7816BF8F01CFEA414140DE5DAE2223B00361A396177A9CB410FF61F20015AD";
    char hex[65]={0};
    for(int i=0;i<32;i++) sprintf(hex+2*i,"%02X",out[i]);
    if(strcmp(hex,expected)==0) {
        printf("SHA256 test passed\n");
        return 0;
    } else {
        printf("SHA256 test failed: %s\n",hex);
        return 1;
    }
}
