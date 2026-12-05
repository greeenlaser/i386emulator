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

    ; Preserve BIOS boot drive
    mov [boot_drive], dl

    ; Enable interrupts for BIOS services
    sti

    ; Get conventional RAM in KiB
    int 0x12
    mov [conventional_memory], ax

    ; Get extended RAM in KiB
    mov ah, 0x88
    int 0x15
    jc .extended_memory_failed

    mov [extended_memory], ax

.extended_memory_failed:

    ; Get installed equipment flags
    int 0x11
    mov [equipment_flags], ax

    ; Get boot drive geometry
    mov dl, [boot_drive]
    mov ah, 0x08
    int 0x13
    jc .disk_selection_failed

    mov [drive_count], dl

    ; Decode cylinder count
    movzx ax, cl
    and ax, 0x00C0
    shl ax, 2
    mov al, ch
    inc ax
    mov [disk_cylinders], ax

    ; Decode head count
    movzx ax, dh
    inc ax
    mov [disk_heads], ax

    ; Decode sectors per track
    movzx ax, cl
    and ax, 0x003F
    mov [disk_sectors_per_track], ax

.disk_selection_failed:

    ; Set VGA to 80x25 text mode
    mov ax, 0x0003
    int 0x10

    ; Get current video mode and columns
    mov ah, 0x0F
    int 0x10
    and al, 0x7F
    mov [video_mode], al
    mov [video_columns], ah

    ; Read row count from BIOS data area
    mov al, [0x0484]
    inc al
    mov [video_rows], al

    ; Detect VGA display adapter
    mov ax, 0x1A00
    int 0x10
    cmp al, 0x1A
    jne .video_detection_failed

    mov [video_adapter], bl

.video_detection_failed:

    cli

    ; Enable A20 address line
    in al, 0x92
    or al, 0x02
    and al, 0xFE
    out 0x92, al

    ; Load Global Descriptor Table
    lgdt [gdt_descriptor]

    ; Enable protected mode
    mov eax, cr0
    or eax, 1
    mov cr0, eax

    ; Enter 32-bit code segment
    jmp 0x08:protected_mode

; Hardware information
align 2

hardware_info:

conventional_memory:
    dw 0

extended_memory:
    dw 0

equipment_flags:
    dw 0

boot_drive:
    db 0

drive_count:
    db 0

disk_cylinders:
    dw 0

disk_heads:
    dw 0

disk_sectors_per_track:
    dw 0

video_mode:
    db 0

video_columns:
    db 0

video_rows:
    db 0

video_adapter:
    db 0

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

    ; Pass hardware information address
    mov ebx, hardware_info

    ; Transfer execution to the kernel
    jmp 0x7E00

; Pad bootloader to 510 bytes
times 510 - ($ - $$) db 0

; Boot signature
dw 0xAA55