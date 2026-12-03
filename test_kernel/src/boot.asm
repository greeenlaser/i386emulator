;Copyright(C) 2026 Lost Empire Entertainment
;This program comes with ABSOLUTELY NO WARRANTY.
;This is free software, and you are welcome to redistribute it under certain conditions.
;Read LICENSE.md for more information.

CPU 386
BITS 16
ORG 0x7C00

start:
    cli

    ; Initialize segment registers
    xor ax, ax
    mov ds, ax
    mov es, ax
    mov ss, ax

    ; Initialize temporary stack
    mov sp, 0x7C00

    ; Clear direction flag
    cld

    ; Set VGA to 80x25 text mode
    mov ax, 0x0003
    int 0x10

    cli

    ; Load Global Descriptor Table
    lgdt [gdt_descriptor]

    ; Enable protected mode
    mov eax, cr0
    or eax, 1
    mov cr0, eax

    ; Enter 32-bit code segment
    jmp 0x08:protected_mode

; Global Descriptor Table
align 8

gdt_start:

    ; Null descriptor
    dq 0x0000000000000000

    ; 32-bit code descriptor
    dq 0x00CF9A000000FFFF

    ; 32-bit data descriptor
    dq 0x00CF92000000FFFF

gdt_end:

gdt_descriptor:
    dw gdt_end - gdt_start - 1
    dd gdt_start

BITS 32

protected_mode:

    ; Initialize protected-mode segment registers
    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax

    ; Initialize 32-bit stack
    mov esp, 0x7C00

    ; Transfer execution to the kernel
    jmp 0x7E00

; Pad bootloader to 510 bytes
times 510 - ($ - $$) db 0

; Boot signature
dw 0xAA55