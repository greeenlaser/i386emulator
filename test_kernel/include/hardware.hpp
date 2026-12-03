//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#pragma once

#include "macros.hpp"

namespace Kernel::Hardware
{
    enum class VGAMode : u8
    {
        TEXT_16_COLOR = 0x03, //80x25 pixels
        GFX_256_COLOR = 0x13  //320x200 pixels
    };

    VGAMode GetVGAMode();
    void SetVGAMode(VGAMode mode);
}