//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#include "graphics.hpp"
#include "kernel.hpp"
#include "hardware.hpp"

using Kernel::Hardware::VGA_GRAPHICS_ADDRESS;
using Kernel::Hardware::VGAMode;
using Kernel::Hardware::GetVGAMode;

static volatile u8* const vga_gfx = rcast<volatile u8*>(VGA_GRAPHICS_ADDRESS);

static bool IsCorrectMode() { return GetVGAMode() == VGAMode::GFX_256_COLOR; }

namespace Kernel::Graphics
{
    
}