//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#include "log_utils.hpp"

#include "hardware/i386_disk.hpp"
#include "core/i386_core.hpp"

using KalaHeaders::KalaLog::Log;
using KalaHeaders::KalaLog::LogType;

using i386::Core::i386Core;

using std::string;
using std::to_string;
using std::vector;
using std::format;
using std::array;
using std::filesystem::path;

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

//Header written at the top of each .vdisk file
struct LIB_API DiskFileHeader
{
    //required magic to verify file type
    array<u8, 4> magic = DISK_FILE_MAGIC;
    //supported .vdisk version
    u8 version = DISK_FILE_VERSION;
    //0 = HDD, 1 = floppy, 2 = CD-ROM
    u8 diskType = 0;
    u16 sectorSize = DEFAULT_HDD_SECTOR_SIZE;
    u64 payloadSize{};
};

static bool isInitialized{};

static u64 diskCapacity{};
static vector<u8> diskData{};
static path diskPath{};

static string GetCapacityString(u64 capacity)
{
    return format("{:.2f} MiB", scast<f64>(capacity) / (1024.0 * 1024.0));
}

namespace i386::Hardware
{
    bool VirtualDisk::IsInitialized() { return isInitialized; }
    void VirtualDisk::Initialize(DiskConfig config)
    {
        if (!i386Core::HasStartedPowerOn())
        {
            Log::Print(
                "Failed to initialize disk because the emulator was not initialized!",
                "I386_DISK",
                LogType::LOG_WARNING);

            return; 
        }

        if (isInitialized)
        {
            Log::Print(
                "Failed to initialize disk because it is already initialized!",
                "I386_DISK",
                LogType::LOG_WARNING);

            return;
        }

        if (config.capacity < MIN_DISK_CAPACITY
            || config.capacity > MAX_DISK_CAPACITY)
        {
            Log::Print(
                "Failed to initialize disk because its capacity '" 
                + GetCapacityString(config.capacity) + "' was out of range!",
                "I386_DISK",
                LogType::LOG_WARNING);

            return;
        }

        try
        {
            diskData.resize(scast<size_t>(config.capacity));
        }
        catch (const std::bad_alloc&)
        {
            Log::Print(
                "Failed to initialize disk because its capacity '" 
                + GetCapacityString(config.capacity) + "' couldn't be allocated!",
                "I386_DISK",
                LogType::LOG_ERROR,
                2);

            return;
        }

        diskCapacity = config.capacity;

        isInitialized = true;

        Log::Print(
            "Initialized disk at '" + GetCapacityString(diskCapacity) + "' capacity!",
            "I386_DISK",
            LogType::LOG_SUCCESS);
    }

    u64 VirtualDisk::GetCapacity()
    {
        if (!isInitialized)
        {
            Log::Print(
                "Failed to get disk capacity because it has not been initialized!",
                "I386_DISK",
                LogType::LOG_WARNING);

            return 0;
        }

        return diskCapacity;
    }
    void VirtualDisk::SetCapacity(u64 newValue)
    {
        if (!isInitialized)
        {
            Log::Print(
                "Failed to set disk capacity because it has not been initialized!",
                "I386_DISK",
                LogType::LOG_WARNING);

            return;
        }

        if (newValue < MIN_DISK_CAPACITY
            || newValue > MAX_DISK_CAPACITY)
        {
            Log::Print(
                "Failed to set disk capacity to '" + GetCapacityString(newValue) + "' because it was out of range!",
                "I386_DISK",
                LogType::LOG_WARNING);

            return;
        }

        try
        {
            diskData.resize(scast<size_t>(newValue));
        }
        catch (const std::bad_alloc&)
        {
            Log::Print(
                "Failed to set disk capacity to '" + GetCapacityString(newValue) + "' because it couldn't be allocated!",
                "I386_DISK",
                LogType::LOG_ERROR,
                2);

            return;
        }

        if (newValue < diskCapacity)
        {
            Log::Print(
                "New ram capacity is below old ram capacity! Data loss is unavoidable.",
                "I386_DISK",
                LogType::LOG_WARNING);
        }

        diskCapacity = newValue;

        Log::Print(
            "Set disk capacity to '" + GetCapacityString(diskCapacity) + "'!",
            "I386_DISK",
            LogType::LOG_SUCCESS);
    }

    span<const u8> VirtualDisk::Read(
        u64 address,
        u64 size)
    {
        if (!isInitialized)
        {
            Log::Print(
                "Failed to read data from disk because it has not been initialized!",
                "I386_DISK",
                LogType::LOG_WARNING);

            return {};
        }

        if (size == 0)
        {
            Log::Print(
                "Failed to read data from disk because size was empty!",
                "I386_DISK",
                LogType::LOG_WARNING);

            return {};
        }

        if (address >= diskCapacity)
        {
            Log::Print(
                "Failed to read data from disk because address '" 
                + to_string(address) + "' was outside of disk capacity '" + GetCapacityString(diskCapacity) + "'!",
                "I386_DISK",
                LogType::LOG_WARNING);

            return {};
        }
        if (size > diskCapacity - address)
        {
            Log::Print(
                "Failed to read data from disk because data size '" + to_string(size) 
                + "' exceeded disk capacity '" + GetCapacityString(diskCapacity) + "'!",
                "I386_DISK",
                LogType::LOG_WARNING);

            return {};
        }

        return span<const u8>(diskData.data() + address, scast<size_t>(size));
    }
    void VirtualDisk::Write(
        u64 address,
        span<const u8> data)
    {
        if (!isInitialized)
        {
            Log::Print(
                "Failed to write data to disk because it has not been initialized!",
                "I386_DISK",
                LogType::LOG_WARNING);

            return;
        }

        if (data.empty())
        {
            Log::Print(
                "Failed to write data to disk because data was empty!",
                "I386_DISK",
                LogType::LOG_WARNING);

            return;
        }

        if (address >= diskCapacity)
        {
            Log::Print(
                "Failed to write data to disk because address '" 
                + to_string(address) + "' was outside of disk capacity '" + GetCapacityString(diskCapacity) + "'!",
                "I386_DISK",
                LogType::LOG_WARNING);

            return;
        }
        if (data.size() > diskCapacity - address)
        {
            Log::Print(
                "Failed to write data to disk because data size '" + to_string(data.size()) 
                + "' exceeded disk capacity '" + GetCapacityString(diskCapacity) + "'!",
                "I386_DISK",
                LogType::LOG_WARNING);

            return;
        }

        memmove(
            diskData.data() + address,
            data.data(),
            data.size());
    }

    void VirtualDisk::Shutdown()
    {
        if (!isInitialized)
        {
            Log::Print(
                "Failed to shut down disk because it is not initialized!",
                "I386_DISK",
                LogType::LOG_WARNING);

            return;
        }

        vector<u8>{}.swap(diskData);
        diskCapacity = 0;

        isInitialized = false;

        Log::Print(
            "Shut down disk!",
            "I386_DISK",
            LogType::LOG_SUCCESS);
    }
}