//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#pragma once

#include "macros.hpp"

namespace Kernel::Core
{
    //
    // PHYSICAL MEMORY ADDRESSES
    //

    //VGA text mode framebuffer
    static constexpr u32 VGA_TEXT_ADDRESS = 0x000B8000;

    //VGA graphics mode framebuffer
    static constexpr u32 VGA_GRAPHICS_ADDRESS = 0x000A0000;

    extern "C" void KernelMain();
}