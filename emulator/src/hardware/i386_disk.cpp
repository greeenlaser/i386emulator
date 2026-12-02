//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#include "log_utils.hpp"

#include "hardware/i386_disk.hpp"
#include "hardware/i386_cpu.hpp"
#include "core/i386_core.hpp"
#include "core/i386_compiler.hpp"

using KalaHeaders::KalaLog::Log;
using KalaHeaders::KalaLog::LogType;

using i386::Core::i386Core;
using i386::Core::DISK_FILE_EXTENSION;

using std::string;
using std::to_string;
using std::vector;
using std::format;
using std::filesystem::path;
using std::filesystem::is_directory;

static bool isInitialized{};

static u64 diskCapacity{};
static vector<u8> diskData{};
static path diskFilePath{};

static string GetCapacityString(u64 capacity)
{
    return format("{:.2f} MiB", scast<f64>(capacity) / (1024.0 * 1024.0));
}

static string LoadDisk()
{
    //TODO: fill...

    return "";
}

namespace i386::Hardware
{
    bool VirtualDisk::IsInitialized() { return isInitialized; }
    string VirtualDisk::SetConfig(DiskConfig config)
    {
        if (i386Core::IsPoweredOn()) return "The emulator is enabled!";

        if (config.diskFilePath.empty()) return "Disk file path was not set!";
        if (is_directory(config.diskFilePath)) return "Disk file path leads to a directory!";
        if (config.diskFilePath.extension() != DISK_FILE_EXTENSION) return "Disk file extension is not valid!";

        if (config.capacity < MIN_DISK_CAPACITY
            || config.capacity > MAX_DISK_CAPACITY)
        {
            return "Disk capacity '" + GetCapacityString(config.capacity) + "' was out of range!";
        }

        try
        {
            diskData.resize(scast<size_t>(config.capacity));
        }
        catch (const std::bad_alloc&)
        {
            return "Disk capacity '" + GetCapacityString(config.capacity) + "' couldn't be allocated!";
        }

        diskFilePath = config.diskFilePath;
        diskCapacity = config.capacity;

        string configData = 
            "    disk file path: " + diskFilePath.string() + "\n" +
            "    disk capacity: " + GetCapacityString(diskCapacity);

        Log::Print(
            "Updated disk config! Latest data:\n" + configData,
            "I386_DISK",
            LogType::LOG_SUCCESS);

        return "";
    }
    string VirtualDisk::Initialize()
    {
        if (!VirtualCPU::IsInitialized()) return "CPU was not initialized!";
        if (isInitialized) return "Disk is already initialized!";
        if (diskCapacity == 0) return "Disk config has not been set!";

        string err = LoadDisk();
        if (!err.empty()) return "Failed to load disk! Reason: " + err;

        isInitialized = true;

        Log::Print(
            "Initialized disk!",
            "I386_DISK",
            LogType::LOG_SUCCESS);

        return "";
    }

    const path& VirtualDisk::GetDiskFilePath() { return diskFilePath; }
    void VirtualDisk::Flush()
    {
        if (!isInitialized)
        {
            Log::Print(
                "Failed to flush disk because it has not been initialized!",
                "I386_DISK",
                LogType::LOG_WARNING);

            return;
        }

        //TODO: flush here...

        Log::Print(
            "Flushed disk to '" + diskFilePath.string() + "'!",
            "I386_DISK",
            LogType::LOG_SUCCESS);
    }

    u64 VirtualDisk::GetCapacity() { return diskCapacity;}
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

        diskFilePath.clear();

        vector<u8>{}.swap(diskData);
        diskCapacity = 0;

        isInitialized = false;

        Log::Print(
            "Shut down disk!",
            "I386_DISK",
            LogType::LOG_SUCCESS);
    }
}