; common.inc — Makro dan konstanta untuk SHA-256
%ifndef COMMON_INC
%define COMMON_INC

BITS 64

; ROTR dan SHR makro
%macro ROTR 2
    ror %1, %2
%endmacro

%macro SHR 2
    shr %1, %2
%endmacro

; SHA-256 Sigma functions
%macro SIG0 2
    mov eax, %1
    rotr eax, 2
    mov ebx, %1
    rotr ebx, 13
    xor eax, ebx
    mov ebx, %1
    rotr ebx, 22
    xor eax, ebx
    %2 eax
%endmacro

%macro SIG1 2
    mov eax, %1
    rotr eax, 6
    mov ebx, %1
    rotr ebx, 11
    xor eax, ebx
    mov ebx, %1
    rotr ebx, 25
    xor eax, ebx
    %2 eax
%endmacro

; Choice and Majority
Ch macro e,f,g, out
    mov eax, e
    and eax, f
    mov ebx, e
    not ebx
    and ebx, g
    or eax, ebx
    mov out, eax
endm

Maj macro a,b,c,out
    mov eax, a
    and eax, b
    mov ebx, a
    and ebx, c
    or eax, ebx
    mov ebx, b
    and ebx, c
    or eax, ebx
    mov out, eax
endm

; Tabel konstanta K[0..63]
SECTION .rodata
K:
    dd 0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5
    dd 0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5
    dd 0xd807aa98,0x12835b01,0x243185be,0x550c7dc3
    ; ... (total 64 word)
%endif
