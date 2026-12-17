
%include "abi.inc"

section .text
global hash_v

; uint32_t hash_v(const uint8_t* p, size_t n)
; Variant 1: DJB2

hash_v:
    mov     r10, ARG1
    mov     r11, ARG2
    mov     eax, 5381

.loop:
    test    r11, r11
    jz      .done

    mov     r8d, eax
    shl     eax, 5
    add     eax, r8d

    movzx   r9d, byte [r10]
    add     eax, r9d

    inc     r10
    dec     r11
    jmp     .loop

.done:
    ret
