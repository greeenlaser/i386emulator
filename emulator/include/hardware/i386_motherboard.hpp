//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#pragma once

#include <string>
#include <filesystem>
#include <span>

#include "macros.hpp"

namespace i386::Core
{
    class i386Core;
}

namespace i386::Hardware
{
    using std::string;
    using std::string_view;
    using std::filesystem::path;
    using std::span;

    //Fixed motherboard ROM capacity (64 KiB)
    static constexpr u32 ROM_CAPACITY = 64 * 1024;

    struct LIB_API MotherboardConfig
    {
        //if true then each new power on rewrites the ROM stored in memory,
        //otherwise it stores BIOS to ROM on first try and reuses it on each new power-on
        bool overwriteOnLoad{};
        path biosFilePath{};
    };

    class LIB_API VirtualMotherboard
    {
    friend class i386::Core::i386Core;
    public:
        KNODISCARD
        static bool IsInitialized();
        KNODISCARD
        static string SetConfig(MotherboardConfig config);

        //Can get ROM path at any point at emulator lifetime or when its turned off
        KNODISCARD
        static const path& GetBIOSFilePath();

        //Can read ROM at any point at emulator lifetime or when its turned off,
        //ROM is not writable like disk, RAM or VGA
        KNODISCARD
        static span<const u8> ReadROM(
            u32 address,
            u32 size);

        //Read within full range of physical memory, automatically reaches the right memory device
        KNODISCARD
        static span<const u8> ReadMemory(
            u32 address,
            u32 size);
        //Write within full range of physical memory, automatically reaches the right memory device
        static void WriteMemory(
            u32 address,
            span<const u8> data);

        //Read data from an IO port, automatically reaches the right IO device
        KNODISCARD
        static u32 ReadIO(
            u16 port,
            u8 size);
        //Write data to an IO port, automatically reaches the right IO device
        static void WriteIO(
            u16 port,
            u32 value,
            u8 size);
    private:
        KNODISCARD
        static string Initialize();
        static void Shutdown();
    };
}