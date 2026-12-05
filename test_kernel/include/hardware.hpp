//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#pragma once

#include "macros.hpp"

namespace Kernel::Hardware
{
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

    enum class VGAMode : u8
    {
        TEXT_16_COLOR = 0x03, //80x25 characters
        GFX_256_COLOR = 0x13  //320x200 pixels
    };

    inline const HardwareInfo* hardwareInfo{};

    bool HasFPU();

    u32 GetConventionalMemory();
    u32 GetExtendedMemory();
    u32 GetDiskSectorCount();

    u8 GetBootVideoMode();
    u8 GetBootVideoColumns();
    u8 GetBootVideoRows();
    u8 GetVideoAdapter();

    u8 GetBootDrive();
    u8 GetDriveCount();
    u16 GetDiskCylinders();
    u16 GetDiskHeads();
    u16 GetDiskSectorsPerTrack();
    u32 GetDiskSectorCount();

    VGAMode GetVGAMode();
    void SetVGAMode(VGAMode mode);

    //Read data from an IO port
    u32 ReadIO(
        const u16 port,
        const u8 size);

    //Write data to an IO port
    void WriteIO(
        const u16 port,
        const u32 value,
        const u8 size);
}