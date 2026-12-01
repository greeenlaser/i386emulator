//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#pragma once

#include <array>

#include "macros.hpp"

namespace i386::Hardware
{
    using std::array;

    //Lowest allowed CPU frequency (1 MHz, lowest reasonable range)
    static constexpr u32 MIN_CPU_FREQUENCY = 1'000'000;
    //Highest allowed CPU frequency (250 MHz, highest reasonable range)
    static constexpr u32 MAX_CPU_FREQUENCY = 250'000'000;

    //Default CPU frequency (33 MHz, historically accurate)
    static constexpr u32 DEFAULT_CPU_FREQUENCY = 33'000'000;

    //Lowest accessible address by the CPU
    static constexpr u32 MIN_PHYSICAL_ADDRESS = 0x00000000;
    //Highest accessible address by the CPU
    static constexpr u32 MAX_PHYSICAL_ADDRESS = 0xFFFFFFFF;

    //Total physical address space accessible by the CPU, in bytes
    static constexpr u64 PHYSICAL_ADDRESS_SPACE_SIZE = 
        scast<u64>(MAX_PHYSICAL_ADDRESS) 
        - MIN_PHYSICAL_ADDRESS + 1;

    //Highest possible CPU instruction size
    static constexpr u8 MAX_INSTRUCTION_LENGTH = 15;

    struct LIB_API Instruction
    {
        array<u8, MAX_INSTRUCTION_LENGTH> bytes{};
        u8 size{};
    };

    class LIB_API VirtualCPU
    {
    public:
        static bool IsInitialized();
        static void Initialize(u32 cpuFrequency = DEFAULT_CPU_FREQUENCY);

        static u32 GetFrequency();
        static void SetFrequency(u32 newValue);

        //Call once per frame to process all instructions waiting in virtual ram
        static void Update();

        static void Shutdown();
    };
}