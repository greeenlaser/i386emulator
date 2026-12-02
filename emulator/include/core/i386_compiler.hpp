//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#pragma once

#include <string>
#include <array>
#include <filesystem>

#include "macros.hpp"

namespace i386::Core
{
    using std::string;
    using std::string_view;
    using std::array;
    using std::filesystem::path;

    static constexpr string_view DISK_FILE_EXTENSION = ".vdisk";
    static constexpr string_view BIOS_FILE_EXTENSION = ".vbios";

    static constexpr array<u16, 1> HDD_SECTOR_SIZES = { 512 };
    static constexpr u16 DEFAULT_HDD_SECTOR_SIZE = 512;

    static constexpr array<u16, 4> FLOPPY_SECTOR_SIZES = 
    { 
        128,
        256,
        512,
        1024
    };
    static constexpr u16 DEFAULT_FLOPPY_SECTOR_SIZE = 512;

    static constexpr array<u16, 4> CD_ROM_SECTOR_SIZES = 
    { 
        2048,
        2324,
        2336,
        2352
    };
    static constexpr u16 DEFAULT_CD_ROM_SECTOR_SIZE = 2048;

    static constexpr array<u8, 4> DISK_FILE_MAGIC = { 'V', 'D', 'S', 'K' };
    static constexpr u8 DISK_FILE_VERSION = 1;

    static constexpr array<u8, 4> BIOS_FILE_MAGIC = { 'V', 'B', 'I', 'O' };
    static constexpr u8 BIOS_FILE_VERSION = 1;

    //Header written at the top of each disk file
    struct LIB_API DiskFileHeader
    {
        //required magic to verify file type
        array<u8, 4> magic = DISK_FILE_MAGIC;
        //supported disk file version
        //u8 version = DISK_FILE_VERSION;
        //0 = HDD, 1 = floppy, 2 = CD-ROM
        //u8 diskType = 0;
        //number of bytes in a single addressable block of disk storage
        //u16 sectorSize = DEFAULT_HDD_SECTOR_SIZE;
        u64 payloadSize{};
    };

    //Header written at the top of each bios file
    struct LIB_API BIOSFileHeader
    {
        //required magic to verify file type
        array<u8, 4> magic = BIOS_FILE_MAGIC;
        //supported bios file version
        u8 version = BIOS_FILE_VERSION;
        //size of raw assembly code,
        //filled automatically after NASM compiler finishes
        u64 payloadSize{};
    };

    class LIB_API Compiler
    {
        //Verifies if the disk file is valid, returns string on error
        KNODISCARD
        static string ValidateDiskFile(const path& targetPath);
        //Creates a new disk file with given header to target path, returns string on error
        KNODISCARD
        static string CompileDisk(
            const path& targetPath,
            const DiskFileHeader& header);

        //Verifies if the bios file is valid, returns string on error
        KNODISCARD
        static string ValidateBIOSFile(const path& targetPath);
        //Creates a new bios file with given header and raw assembly code to target path,
        //compiles raw assembly code with NASM to temporary location,
        //returns string on error
        KNODISCARD
        static string CompileBIOS(
            const path& targetPath,
            const BIOSFileHeader& header,
            const string_view rawBIOSCode);
    };
}