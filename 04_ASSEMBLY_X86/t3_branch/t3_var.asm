
%include "abi.inc"

section .text
global t3_var

; Calculate n! (factorial)
; Return 0 if the result overflows uint64_t

t3_var:
    mov     r10, ARG1
    mov     rax, 1

    cmp     r10, 1
    jbe     .done

.loop:
    mul     r10
    jc      .overflow

    dec     r10
    cmp     r10, 1
    ja      .loop

.done:
    ret

.overflow:
    xor     eax, eax
    ret
