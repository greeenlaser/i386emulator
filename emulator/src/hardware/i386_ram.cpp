//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#include "log_utils.hpp"

#include "hardware/i386_ram.hpp"
#include "core/i386_core.hpp"

using KalaHeaders::KalaLog::Log;
using KalaHeaders::KalaLog::LogType;

using i386::Core::i386Core;

using std::string;
using std::to_string;
using std::vector;
using std::format;

static bool isInitialized{};

static u64 ramCapacity{};
static vector<u8> ramData{};

static string GetCapacityString(u64 capacity)
{
    return format("{:.2f} MiB", scast<f64>(capacity) / (1024.0 * 1024.0));
}

namespace i386::Hardware
{
    bool VirtualRAM::IsInitialized() { return isInitialized; }
    void VirtualRAM::Initialize(RAMConfig config)
    {
        if (!i386Core::HasStartedPowerOn())
        {
            Log::Print(
                "Failed to initialize RAM because the emulator was not initialized!",
                "I386_RAM",
                LogType::LOG_WARNING);

            return; 
        }

        if (isInitialized)
        {
            Log::Print(
                "Failed to initialize RAM because it is already initialized!",
                "I386_RAM",
                LogType::LOG_WARNING);

            return;
        }

        if (config.capacity < MIN_RAM_CAPACITY
            || config.capacity > MAX_RAM_CAPACITY)
        {
            Log::Print(
                "Failed to initialize RAM because its capacity '" 
                + GetCapacityString(config.capacity) + "' was out of range!",
                "I386_RAM",
                LogType::LOG_WARNING);

            return;
        }

        try
        {
            ramData.resize(scast<size_t>(config.capacity));
        }
        catch (const std::bad_alloc&)
        {
            Log::Print(
                "Failed to initialize RAM because its capacity '" 
                + GetCapacityString(config.capacity) + "' couldn't be allocated!",
                "I386_RAM",
                LogType::LOG_ERROR,
                2);

            return;
        }

        ramCapacity = config.capacity;

        isInitialized = true;

        Log::Print(
            "Initialized RAM at '" + GetCapacityString(ramCapacity) + "' capacity!",
            "I386_RAM",
            LogType::LOG_SUCCESS);
    }

    u64 VirtualRAM::GetCapacity()
    {
        if (!isInitialized)
        {
            Log::Print(
                "Failed to get RAM capacity because it has not been initialized!",
                "I386_RAM",
                LogType::LOG_WARNING);

            return 0;
        }

        return ramCapacity;
    }
    void VirtualRAM::SetCapacity(u64 newValue)
    {
        if (!isInitialized)
        {
            Log::Print(
                "Failed to set RAM capacity because it has not been initialized!",
                "I386_RAM",
                LogType::LOG_WARNING);

            return;
        }

        if (newValue < MIN_RAM_CAPACITY
            || newValue > MAX_RAM_CAPACITY)
        {
            Log::Print(
                "Failed to set RAM capacity to '" + GetCapacityString(newValue) + "' because it was out of range!",
                "I386_RAM",
                LogType::LOG_WARNING);

            return;
        }

        try
        {
            ramData.resize(scast<size_t>(newValue));
        }
        catch (const std::bad_alloc&)
        {
            Log::Print(
                "Failed to set RAM capacity to '" + GetCapacityString(newValue) + "' because it couldn't be allocated!",
                "I386_RAM",
                LogType::LOG_ERROR,
                2);

            return;
        }

        if (newValue < ramCapacity)
        {
            Log::Print(
                "New ram capacity is below old ram capacity! Data loss is unavoidable.",
                "I386_RAM",
                LogType::LOG_WARNING);
        }

        ramCapacity = newValue;

        Log::Print(
            "Set RAM capacity to '" + GetCapacityString(ramCapacity) + "'!",
            "I386_RAM",
            LogType::LOG_SUCCESS);
    }

    span<const u8> VirtualRAM::Read(
        u32 address,
        u32 size)
    {
        if (!isInitialized)
        {
            Log::Print(
                "Failed to read data from RAM because it has not been initialized!",
                "I386_RAM",
                LogType::LOG_WARNING);

            return {};
        }

        if (size == 0)
        {
            Log::Print(
                "Failed to read data from RAM because size was empty!",
                "I386_RAM",
                LogType::LOG_WARNING);

            return {};
        }

        if (address >= ramCapacity)
        {
            Log::Print(
                "Failed to read data from RAM because address '" 
                + to_string(address) + "' was outside of RAM capacity '" + GetCapacityString(ramCapacity) + "'!",
                "I386_RAM",
                LogType::LOG_WARNING);

            return {};
        }
        if (size > ramCapacity - address)
        {
            Log::Print(
                "Failed to read data from RAM because data size '" + to_string(size) 
                + "' exceeded disk capacity '" + GetCapacityString(ramCapacity) + "'!",
                "I386_RAM",
                LogType::LOG_WARNING);

            return {};
        }

        return span<const u8>(ramData.data() + address, scast<size_t>(size));
    }
    void VirtualRAM::Write(
        u32 address,
        span<const u8> data)
    {
        if (!isInitialized)
        {
            Log::Print(
                "Failed to write data to RAM because it has not been initialized!",
                "I386_RAM",
                LogType::LOG_WARNING);

            return;
        }

        if (data.empty())
        {
            Log::Print(
                "Failed to write data to RAM because data was empty!",
                "I386_RAM",
                LogType::LOG_WARNING);

            return;
        }

        if (address >= ramCapacity)
        {
            Log::Print(
                "Failed to write data to RAM because address '" 
                + to_string(address) + "' was outside of RAM capacity '" + GetCapacityString(ramCapacity) + "'!",
                "I386_RAM",
                LogType::LOG_WARNING);

            return;
        }
        if (data.size() > ramCapacity - address)
        {
            Log::Print(
                "Failed to write data to RAM because data size '" + to_string(data.size()) 
                + "' exceeded RAM capacity '" + GetCapacityString(ramCapacity) + "'!",
                "I386_RAM",
                LogType::LOG_WARNING);

            return;
        }

        memmove(
            ramData.data() + address,
            data.data(),
            data.size());
    }

    void VirtualRAM::Shutdown()
    {
        if (!isInitialized)
        {
            Log::Print(
                "Failed to shut down RAM because it is not initialized!",
                "I386_RAM",
                LogType::LOG_WARNING);

            return;
        }

        vector<u8>{}.swap(ramData);
        ramCapacity = 0;

        isInitialized = false;

        Log::Print(
            "Shut down RAM!",
            "I386_RAM",
            LogType::LOG_SUCCESS);
    }
}