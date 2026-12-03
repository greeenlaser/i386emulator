//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#pragma once

#include "macros.hpp"
    
namespace i386::Core::MemoryRange
{
    //
    // CPU RANGES
    //

    //Lowest accessible address by the CPU
    static constexpr u32 MIN_PHYSICAL_ADDRESS = 0x00000000;
    //Highest accessible address by the CPU
    static constexpr u32 MAX_PHYSICAL_ADDRESS = 0xFFFFFFFF;

    //Total physical address space accessible by the CPU, in bytes
    static constexpr u64 PHYSICAL_ADDRESS_SPACE_SIZE = 
        scast<u64>(MAX_PHYSICAL_ADDRESS) 
        - MIN_PHYSICAL_ADDRESS + 1;

    //
    // MOTHERBOARD MEMORY RANGES
    //

    //Conventional system RAM (640 KiB)
    static constexpr u32 CONVENTIONAL_RAM_START = 0x00000000;
    static constexpr u32 CONVENTIONAL_RAM_END   = 0x0009FFFF;

    //VGA memory window (128 KiB)
    static constexpr u32 VGA_MEMORY_START = 0x000A0000;
    static constexpr u32 VGA_MEMORY_END   = 0x000BFFFF;

    //Reserved memory and expansion ROMs (192 KiB)
    static constexpr u32 RESERVED_MEMORY_START = 0x000C0000;
    static constexpr u32 RESERVED_MEMORY_END   = 0x000EFFFF;

    //Legacy BIOS ROM (64 KiB)
    static constexpr u32 LOW_ROM_START = 0x000F0000;
    static constexpr u32 LOW_ROM_END   = 0x000FFFFF;

    //Extended system RAM
    static constexpr u32 EXTENDED_RAM_START = 0x00100000;
    static constexpr u32 EXTENDED_RAM_END   = 0xFFFEFFFF;

    //High BIOS ROM mirror (64 KiB)
    static constexpr u32 HIGH_ROM_START = 0xFFFF0000;
    static constexpr u32 HIGH_ROM_END   = 0xFFFFFFFF;

    //
    // IO BUS RANGES
    //

    //TODO: add...
}