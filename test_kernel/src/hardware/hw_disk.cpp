//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#include "hardware.hpp"

namespace Kernel::Hardware
{
    u8 GetBootDrive() { return hardwareInfo->bootDrive; }
    u8 GetDriveCount() { return hardwareInfo->driveCount; }
    u16 GetDiskCylinders() { return hardwareInfo->diskCylinders; }
    u16 GetDiskHeads() { return hardwareInfo->diskHeads; }
    u16 GetDiskSectorsPerTrack() { return hardwareInfo->diskSectorsPerTrack; }
    u32 GetDiskSectorCount()
    {
        return
            scast<u32>(hardwareInfo->diskCylinders)
            * hardwareInfo->diskHeads
            * hardwareInfo->diskSectorsPerTrack;
    }
}