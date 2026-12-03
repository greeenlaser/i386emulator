//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#include "kernel.hpp"
#include "graphics.hpp"

using Kernel::Graphics::COLOR_RED;
using Kernel::Graphics::DEFAULT_16_COLOR_MODE_TEXT_COLOR;
using Kernel::Graphics::DEFAULT_16_COLOR_MODE_BACKGROUND_COLOR;
using Kernel::Graphics::TextOverflowMode;
using Kernel::Graphics::ClearScreen;
using Kernel::Graphics::GetCorrectTextColor;
using Kernel::Graphics::DrawText;

namespace Kernel::Core
{
    extern "C" void KernelMain()
    {
        ClearScreen();

        DrawText(
            "i386 Kernel Test",
            2,
            1,
            COLOR_RED);
    }
}