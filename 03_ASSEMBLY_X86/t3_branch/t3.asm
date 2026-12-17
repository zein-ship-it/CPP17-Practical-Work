
%include "abi.inc"

section .text
global my_abs, max3, gcd, checked_add

; Absolute value
my_abs:
    mov     rax, ARG1
    test    rax, rax
    jns     .done
    neg     rax
.done:
    ret

; Maximum of three signed integers
max3:
    mov     rax, ARG1
    cmp     rax, ARG2
    cmovl   rax, ARG2
    cmp     rax, ARG3
    cmovl   rax, ARG3
    ret

; Greatest common divisor (Euclidean algorithm)
gcd:
    mov     rax, ARG1
    mov     r10, ARG2

.loop:
    test    r10, r10
    jz      .done

    xor     edx, edx
    div     r10

    mov     rax, r10
    mov     r10, rdx
    jmp     .loop

.done:
    ret

; Checked signed addition
checked_add:
    mov     rax, ARG1
    add     rax, ARG2
    jo      .overflow

    mov     [ARG3], rax
    mov     eax, 1
    ret

.overflow:
    xor     eax, eax
    ret
