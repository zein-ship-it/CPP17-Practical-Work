
%include "abi.inc"

section .text
global sum3, mul10, low32, sext32, poly

; a + b + c
sum3:
    mov     rax, ARG1
    add     rax, ARG2
    add     rax, ARG3
    ret

; 10 * x = 2 * (x + 4*x)
mul10:
    lea     rax, [ARG1 + ARG1*4]
    add     rax, rax
    ret

; Keep only the lowest 32 bits
low32:
    mov     eax, ARG1d
    ret

; Sign extension from 32 to 64 bits
sext32:
    movsxd  rax, ARG1d
    ret

; 3*x*x - 5*x + 7
%define POLY_A 3
%define POLY_B -5
%define POLY_C 7

poly:
    mov     r10, ARG1
    mov     r11, r10

    imul    r10, r11
    imul    r10, POLY_A

    imul    r11, POLY_B
    add     r10, r11
    add     r10, POLY_C

    mov     rax, r10
    ret
