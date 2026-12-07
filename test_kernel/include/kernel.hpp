//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#pragma once

#include "macros.hpp"
#include "hardware.hpp"

namespace Kernel::Core
{
    using Hardware::HardwareInfo;

    //Main entry point into kernel
    KEXTC
    void KernelMain(const HardwareInfo* hardware);

    //Unrecoverable error. Show dedicated diagnostic screen,
    //disable interrupts and halt the CPU
    KNORETURN
    void KernelPanic(
        const char* title,
        const char* description,
        const char* function = nullptr,
        const char* file = nullptr,
        const u32 line = 0);

#define KPANIC(title, description) \
    ::Kernel::Core::KernelPanic( \
    title, description, __func__, __FILE__, __LINE__)
}