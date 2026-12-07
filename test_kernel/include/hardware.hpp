//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#pragma once

#include "macros.hpp"

namespace Kernel::Hardware
{
    //
    // PHYSICAL MEMORY ADDRESSES
    //

    //start of extended RAM (1 MiB)
    static constexpr u32 EXTENDED_MEMORY_START = 0x00100000;

    //highest address in the 32-bit physical address space
    static constexpr u32 MAX_PHYSICAL_ADDRESS = 0xFFFFFFFFu;

    //VGA text mode framebuffer
    static constexpr u32 VGA_TEXT_ADDRESS = 0x000B8000;

    //VGA graphics mode framebuffer
    static constexpr u32 VGA_GRAPHICS_ADDRESS = 0x000A0000;

    //
    // HEAP CONFIGURATION
    //

    //start of the kernel heap
    static constexpr u32 HEAP_START = 0x00100000;

    //heap allocation alignment in bytes
    static constexpr u32 HEAP_ALIGNMENT = 8;

    //
    // VGA IO PORT ADDRESSES
    //

    static constexpr u16 VGA_CRTC_INDEX_PORT = 0x03D4;
    static constexpr u16 VGA_CRTC_DATA_PORT = 0x03D5;

    //
    // VGA CRTC REGISTER INDICES
    //

    static constexpr u8 VGA_CURSOR_SHAPE_START = 0x0A;
    static constexpr u8 VGA_CURSOR_SHAPE_END = 0x0B;

    static constexpr u8 VGA_CURSOR_POS_HIGH = 0x0E;
    static constexpr u8 VGA_CURSOR_POS_LOW = 0x0F;

    static constexpr u8 VGA_CURSOR_DISABLE_VISIBLE_BIT = 0x20;

    //
    // HARDWARE INFO 
    //

    struct HardwareInfo
    {
        //RAM
        u16 conventionalMemoryKiB{};
        u16 extentedMemoryKiB{};

        //CPU and installed equipment
        u16 equipmentFlags{};

        //disk
        u8 bootDrive{};
        u8 driveCount{};
        u16 diskCylinders{};
        u16 diskHeads{};
        u16 diskSectorsPerTrack{};

        //VGA
        u8 videoMode{};
        u8 videoColumns{};
        u8 videoRows{};
        u8 videoAdapter{};
    };

    inline const HardwareInfo* hardwareInfo{};

    KNODISCARD
    bool HasFPU();

    KNODISCARD
    u32 GetConventionalMemory();
    KNODISCARD
    u32 GetExtendedMemory();
    KNODISCARD
    u32 GetDiskSectorCount();

    KNODISCARD
    u8 GetBootVideoMode();
    KNODISCARD
    u8 GetBootVideoColumns();
    KNODISCARD
    u8 GetBootVideoRows();
    KNODISCARD
    u8 GetVideoAdapter();

    KNODISCARD
    u8 GetBootDrive();
    KNODISCARD
    u8 GetDriveCount();
    KNODISCARD
    u16 GetDiskCylinders();
    KNODISCARD
    u16 GetDiskHeads();
    KNODISCARD
    u16 GetDiskSectorsPerTrack();
    KNODISCARD
    u32 GetDiskSectorCount();

    //
    // IO BUS
    //

    //Read data from an IO port
    u32 ReadIO(
        const u16 port,
        const u8 size);

    //Write data to an IO port
    void WriteIO(
        const u16 port,
        const u32 value,
        const u8 size);

    //
    // VGA
    //

    enum class VGAMode : u8
    {
        TEXT_16_COLOR = 0x03, //80x25 characters
        GFX_256_COLOR = 0x13  //320x200 pixels
    };

    VGAMode GetVGAMode();
    void SetVGAMode(VGAMode mode);

    //
    // RAM
    //

    //Reads bytes from a physical memory address
    void ReadMemory(
        const u32 address,
        void* destination,
        const u32 size);

    //Writes bytes into a physical memory address
    void WriteMemory(
        const u32 address,
        const void* source,
        const u32 size);

    //Copies bytes between physical memory addresses
    void CopyMemory(
        const u32 source,
        const u32 destination,
        const u32 size);

    //Fills a physical memory range with a byte value
    void FillMemory(
        const u32 address,
        const u8 value,
        const u32 size);

    //Compares bytes between physical memory addresses,
    //returns zero if identical or the difference between the first differing bytes
    KNODISCARD
    i32 CompareMemory(
        const u32 first,
        const u32 second,
        const u32 size);
}