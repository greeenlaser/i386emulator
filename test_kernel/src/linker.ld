/*Copyright(C) 2026 Lost Empire Entertainment
This program comes with ABSOLUTELY NO WARRANTY.
This is free software, and you are welcome to redistribute it under certain conditions.
Read LICENSE.md for more information.*/

OUTPUT_FORMAT(elf32-i386)
OUTPUT_ARCH(i386)
ENTRY(_start)

SECTIONS
{
    . = 0x7E00;

    .text :
    {
        KEEP(*(.text.entry))
        *(.text*)
    }

    .rodata :
    {
        *(.rodata*)
    }

    .data :
    {
        *(.data*)
    }

    .bss :
    {
        __bss_start = .;

        *(.bss*)
        *(COMMON)

        __bss_end = .;
    }
}

ASSERT(_start == 0x7E00, "Invalid kernel entry address!")