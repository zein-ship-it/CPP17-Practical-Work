; =====================================================================
;  Задание 4. Память, массивы, строки
;  ФИО: ____________________   Группа: ______   Вариант: __
; =====================================================================
%include "abi.inc"

section .rodata
hex_digits  db  "0123456789abcdef"

section .text
global arr_sum, my_strlen, xor_buf, to_hex

; int64_t arr_sum(const int32_t* a, size_t n)  (ПРИМЕР, уже написана)
arr_sum:
    xor     eax, eax            ; сумма
    xor     r10d, r10d          ; i = 0
.loop:
    cmp     r10, ARG2
    jae     .done               ; i >= n
    movsxd  r11, dword [ARG1 + r10*4]   ; a[i] со знаком -> 64 бита
    add     rax, r11
    inc     r10
    jmp     .loop
.done:
    ret

; size_t my_strlen(const char* s)

; size_t my_strlen(const char* s)
my_strlen:
    xor     eax, eax

.loop:
    cmp     byte [ARG1 + rax], 0
    je      .done
    inc     rax
    jmp     .loop

.done:
    ret

; void xor_buf(uint8_t* buf, size_t n, uint8_t key)
xor_buf:
    xor     r10d, r10d
    mov     r11b, ARG3b

.loop:
    cmp     r10, ARG2
    jae     .done

    xor     byte [ARG1 + r10], r11b
    inc     r10
    jmp     .loop

.done:
    ret

; void to_hex(const uint8_t* src, size_t n, char* dst)
to_hex:
    mov     r10, ARG1
    mov     r11, ARG3
    mov     rcx, ARG2
    lea     r9, [rel hex_digits]

.loop:
    test    rcx, rcx
    jz      .done

    movzx   eax, byte [r10]

    mov     edx, eax
    shr     edx, 4
    mov     dl, [r9 + rdx]
    mov     [r11], dl

    and     eax, 0x0F
    mov     al, [r9 + rax]
    mov     [r11 + 1], al

    inc     r10
    add     r11, 2
    dec     rcx
    jmp     .loop

.done:
    mov     byte [r11], 0
    ret

