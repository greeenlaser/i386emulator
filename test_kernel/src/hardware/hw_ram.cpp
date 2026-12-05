//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#include "hardware.hpp"

namespace Kernel::Hardware
{
    u32 GetConventionalMemory() { return scast<u32>(hardwareInfo->conventionalMemoryKiB) * 1024; }
    u32 GetExtendedMemory() { return scast<u32>(hardwareInfo->extentedMemoryKiB) * 1024; }
}