; sha256.asm — Implementasi SHA-256 kompresi block 512-bit
%include "common.inc"
SECTION .text
global sha256_block

; void sha256_block(uint8_t *block, uint32_t *digest)
sha256_block:
    push rbp
    mov rbp, rsp
    ; arg1: rdi = pointer ke block[64]
    ; arg2: rsi = pointer ke digest[8]
    ; ... implementasi lengkap: init state, message schedule W, 64 ronde ...
    ; Akhir: tulis state a..h ke [rsi]
    pop rbp
    ret
