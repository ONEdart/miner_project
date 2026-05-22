%include "common.inc"
SECTION .text
global mining_loop

; void mining_loop(uint8_t *header, uint32_t *target, uint32_t *out_nonce)
mining_loop:
    push rbp
    mov rbp, rsp
    mov rcx, 0            ; nonce awal = 0
mine:
    mov [rdi+76], ecx     ; tulis nonce ke header offset 76
    lea rsi, [rdi]        ; input block
    lea rdx, [rbp-32]     ; digest buffer
    call sha256_block
    ; cek digest[0] <= target[0]
    mov eax, [rbp-32]
    cmp eax, [rsi]        ; target di arg2?
    ja  skip
    mov [rdi+80], ecx     ; simpan nonce hasil
    jmp done
skip:
    inc rcx
    jmp mine
done:
    pop rbp
    ret
