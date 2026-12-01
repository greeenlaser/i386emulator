//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#pragma once

#include <string_view>
#include <filesystem>

#include "macros.hpp"

namespace i386::Hardware
{
    using std::string_view;
    using std::filesystem::path;

    static constexpr string_view DISK_FILE_EXTENSION = ".vdisk";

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
        //DiskSimulationType simType{};
        //DiskType diskType{};

        //disk capacity (bytes)
        u64 capacity = DEFAULT_DISK_CAPACITY;
    };

    class LIB_API VirtualDisk
    {
    public:
        static bool IsInitialized();
        static void Initialize(DiskConfig config = {});

        static u64 GetCapacity();
        //Change disk capacity at runtime,
        //highly discouraged to set below existing amount
        //because data loss is unavoidable!
        static void SetCapacity(u64 newValue);

        static void Shutdown();
    };
}