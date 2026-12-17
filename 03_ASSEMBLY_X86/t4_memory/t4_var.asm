
%include "abi.inc"

section .text

%if VARIANT == 1

; size_t count_byte(const uint8_t* p, size_t n, uint8_t b)
global count_byte

count_byte:
    xor     eax, eax
    xor     r10d, r10d
    movzx   r9d, ARG3b

.loop:
    cmp     r10, ARG2
    jae     .done

    cmp     byte [ARG1 + r10], r9b
    jne     .next

    inc     rax

.next:
    inc     r10
    jmp     .loop

.done:
    ret

%endif
