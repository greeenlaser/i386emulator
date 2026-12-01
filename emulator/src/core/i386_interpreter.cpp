//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#include "log_utils.hpp"

#include "core/i386_interpreter.hpp"
#include "core/i386_core.hpp"
#include "hardware/i386_ram.hpp"

using KalaHeaders::KalaLog::Log;
using KalaHeaders::KalaLog::LogType;

using i386::Core::i386Core;
using i386::Hardware::VirtualRAM;

using i386::Hardware::MAX_INSTRUCTION_LENGTH;

using std::span;

namespace i386::Core
{
    void Interpreter::StoreInstruction(
        u32 address,
        const Instruction& instruction)
    {
        if (!i386Core::IsPoweredOn())
        {
            Log::Print(
                "Failed to store CPU instruction to RAM because the emulator was not initialized!",
                "I386_INTERPRETER",
                LogType::LOG_WARNING);

            return;
        }

        if (instruction.size == 0
            || instruction.size > MAX_INSTRUCTION_LENGTH)
        {
            Log::Print(
                "Failed to store instruction to RAM because instruction size was invalid!",
                "I386_INTERPRETER",
                LogType::LOG_WARNING);

            return;
        }

        VirtualRAM::Write(
            address,
            span<const u8>(instruction.bytes.data(), instruction.size));
    }
}