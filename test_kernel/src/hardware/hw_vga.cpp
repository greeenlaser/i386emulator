//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#include "hardware.hpp"

using Kernel::Hardware::VGAMode;

static VGAMode currentVGAMode = VGAMode::TEXT_16_COLOR;

namespace Kernel::Hardware
{
    VGAMode GetVGAMode() { return currentVGAMode; }

    void SetVGAMode(VGAMode mode)
    {

    }

    u8 GetBootVideoMode() { return hardwareInfo->videoMode; }
    u8 GetBootVideoColumns() { return hardwareInfo->videoColumns; }
    u8 GetBootVideoRows() { return hardwareInfo->videoRows; }
    u8 GetVideoAdapter() { return hardwareInfo->videoAdapter; }
}