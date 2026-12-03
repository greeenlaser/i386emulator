//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#pragma once

#include <string>
#include <span>

#include "macros.hpp"

#include "core/i386_memory_range.hpp"

namespace i386::Core
{
    class i386Core;
}

namespace i386::Hardware
{
    using i386::Core::MemoryRange::PHYSICAL_ADDRESS_SPACE_SIZE;

    using std::string;
    using std::span;

    //Lowest allowed RAM capacity (256 KiB, lowest reasonable range)
    static constexpr u64 MIN_RAM_CAPACITY = 256ULL * 1024;
    //Highest allowed RAM capacity (4 GiB, highest allowed by CPU)
    static constexpr u64 MAX_RAM_CAPACITY = PHYSICAL_ADDRESS_SPACE_SIZE;

    //Default RAM capacity (16 MiB, suitable for Windows 95 and gaming)
    static constexpr u64 DEFAULT_RAM_CAPACITY = 16ULL * 1024 * 1024;

    enum class RAMSimulationType
    {
        UNRESTRICTED, //execute as fast as the host allows
        TIMED         //simulates virtual cycles
    };

    enum class RAMGeneration
    {
        FPM,  //fast page mode DRAM
        EDO,  //extended data out DRAM
        SDRAM //synchronous dynamic RAM
    };

    struct LIB_API RAMConfig
    {
        //RAMSimulationType simType{};
        //RAMGeneration generation{};

        //RAM capacity (bytes)
        u64 capacity = DEFAULT_RAM_CAPACITY;
        //RAM speed (MT/s - million transfers per second)
        //u32 transferRate = 11;
        //initial read latency (ns)
        //u32 readLatency = 80;
        //initial write latency (ns)
        //u32 writeLatency = 80;
        //data transferred per operation (bits per channel)
        //u8 busWidth = 32;
        //number of independent memory channels
        //u8 channelCount = 1;
    };

    class LIB_API VirtualRAM
    {
    friend class i386::Core::i386Core;
    public:
        KNODISCARD
        static bool IsInitialized();
        KNODISCARD
        static string SetConfig(RAMConfig config);

        KNODISCARD
        static u64 GetCapacity();
        //Change RAM capacity at runtime,
        //highly discouraged to set below existing amount
        //because data loss is unavoidable!
        static void SetCapacity(u64 newValue);

        //Get read-only data from a known address in RAM,
        //returned span becomes invalid when RAM is resized or emulator is shut down
        KNODISCARD
        static span<const u8> Read(
            u32 address,
            u32 size);
        //Write data to a known address in RAM
        static void Write(
            u32 address,
            span<const u8> data);

    private:
        KNODISCARD
        static string Initialize();
        static void Shutdown();
    };
}