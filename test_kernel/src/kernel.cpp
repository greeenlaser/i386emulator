//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#include "../include/macros.hpp"
#include "../include/kernel.hpp"

static constexpr char message[] = "Hello, World!";

static constexpr u32 VGA_ADDRESS = 0xB8000;
static constexpr u32 VGA_WIDTH = 80;
static constexpr u32 VGA_HEIGHT = 25;

static constexpr u8 VGA_COLOR = 0x07;

extern "C" void KernelMain()
{
    volatile u16* vga = rcast<volatile u16*>(VGA_ADDRESS);

    //clear the screen
    for (u32 i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++)
    {
        vga[i] = (VGA_COLOR << 8) | ' ';
    }

    //print text
    for (u32 i = 0; message[i] != '\0'; i++)
    {
        vga[i] = (VGA_COLOR << 8) | message[i];
    }
}