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
    using std::filesystem::path;
    using std::span;

    //Lowest allowed disk capacity (1 MiB, lowest reasonable range)
    static constexpr u64 MIN_DISK_CAPACITY = 1024ULL * 1024;
    //Highest allowed disk capacity (8 GiB, highest reasonable range)
    static constexpr u64 MAX_DISK_CAPACITY = 8ULL * 1024 * 1024 * 1024;

    //Default disk capacity (256 MiB, suitable for Windows 95 and gaming)
    static constexpr u64 DEFAULT_DISK_CAPACITY = 256ULL * 1024 * 1024;

    enum class DiskSimulationType
    {
        UNRESTRICTED, //read/write as fast as the host allows
        TIMED         //simulates virtual disk speeds
    };

    enum class DiskType
    {
        HDD,    //primary persistent storage for OS-es, games and user data
        FLOPPY, //essential for older DOS versions, boot disks and recovery tools
        CD_ROM  //essential for installing CD-based OS-es and many commercial games
    };

    struct LIB_API DiskConfig
    {
        path diskFilePath{};

        //DiskSimulationType simType{};
        //DiskType diskType{};

        //0 = HDD, 1 = floppy, 2 = CD-ROM
        //u8 diskType = 0;
        //number of bytes in a single addressable block of disk storage
        //u16 sectorSize = DEFAULT_HDD_SECTOR_SIZE;

        //disk capacity (bytes)
        u64 capacity = DEFAULT_DISK_CAPACITY;
    };

    class LIB_API VirtualDisk
    {
    friend class i386::Core::i386Core;
    public:
        static bool IsInitialized();
        KNODISCARD
        static string SetConfig(DiskConfig config);

        //Can get disk path at any point at emulator lifetime or when its turned off
        KNODISCARD
        static const path& GetDiskFilePath();
        //Flush disk data from memory to disk path,
        //can only be called when emulator is on
        static void Flush();

        KNODISCARD
        static u64 GetCapacity();
        //Change disk capacity at runtime,
        //highly discouraged to set below existing amount
        //because data loss is unavoidable!
        static void SetCapacity(u64 newValue);

        //Get read-only data from a known address from disk,
        //returned span becomes invalid when the disk is resized or the emulator is shut down
        KNODISCARD
        static span<const u8> Read(
            u64 address,
            u64 size);
        //Write data to a known address from disk
        static void Write(
            u64 address,
            span<const u8> data);
    private:
        KNODISCARD
        static string Initialize();
        static void Shutdown();
    };
}