;Copyright(C) 2026 Lost Empire Entertainment
;This program comes with ABSOLUTELY NO WARRANTY.
;This is free software, and you are welcome to redistribute it under certain conditions.
;Read LICENSE.md for more information.

CPU 386
BITS 32

; Mark as executable
section .text.entry progbits alloc exec nowrite align=16

global _start

extern __bss_start
extern __bss_end
extern KernelMain

_start:

    ; Initialize kernel stack
    mov esp, 0x7C00

    ; Clear direction flag
    cld

    ; Calculate BSS size
    mov edi, __bss_start
    mov ecx, __bss_end
    sub ecx, edi

    ; Zero-initialize BSS
    xor eax, eax
    rep stosb

    ; Pass hardware information to the kernel
    sub esp, 12
    push ebx
    call KernelMain
    add esp, 16

    ; Halt CPU if the kernel returns
    cli

.halt:
    hlt
    jmp .halt