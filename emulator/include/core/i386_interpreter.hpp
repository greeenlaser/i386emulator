//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#pragma once

#include "macros.hpp"

#include "hardware/i386_cpu.hpp"

namespace i386::Core
{
    using i386::Hardware::Instruction;

    class LIB_API Interpreter
    {
    public:
        //Store an instruction to RAM at the given address
        static void StoreInstruction(
            u32 address,
            const Instruction& instruction);
    };
}