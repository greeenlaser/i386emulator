//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#include "log_utils.hpp"

#include "hardware/i386_cpu.hpp"
#include "core/i386_core.hpp"

using KalaHeaders::KalaLog::Log;
using KalaHeaders::KalaLog::LogType;

using i386::Core::i386Core;

using std::string;
using std::to_string;
using std::format;

static bool isInitialized{};

static u32 cpuFrequency{};

static string GetFrequencyString(u32 frequency)
{
    return format("{:.2f} MHz", scast<f64>(frequency) / 1'000'000.0);
}

namespace i386::Hardware
{
    bool VirtualCPU::IsInitialized() { return isInitialized; }
    void VirtualCPU::Initialize(u32 newValue)
    {
        if (!i386Core::HasStartedPowerOn())
        {
            Log::Print(
                "Failed to initialize CPU because the emulator was not initialized!",
                "I386_CPU",
                LogType::LOG_WARNING);

            return; 
        }

        if (isInitialized)
        {
            Log::Print(
                "Failed to initialize CPU because it is already initialized!",
                "I386_CPU",
                LogType::LOG_WARNING);

            return;
        }

        if (newValue < MIN_CPU_FREQUENCY
            || newValue > MAX_CPU_FREQUENCY)
        {
            Log::Print(
                "Failed to initialize CPU because its frequency '" + GetFrequencyString(newValue) + "' was out of range!",
                "I386_CPU",
                LogType::LOG_WARNING);

            return;
        }

        cpuFrequency = newValue;

        isInitialized = true;

        Log::Print(
            "Initialized CPU at '" + GetFrequencyString(cpuFrequency) + "' frequency!",
            "I386_CPU",
            LogType::LOG_SUCCESS);
    }

    u32 VirtualCPU::GetFrequency()
    {
        if (!isInitialized)
        {
            Log::Print(
                "Failed to get CPU frequency because it has not been initialized!",
                "I386_CPU",
                LogType::LOG_WARNING);

            return 0;
        }

        return cpuFrequency;
    }
    void VirtualCPU::SetFrequency(u32 newValue)
    {
        if (!isInitialized)
        {
            Log::Print(
                "Failed to set CPU frequency because it has not been initialized!",
                "I386_CPU",
                LogType::LOG_WARNING);

            return;
        }

        if (newValue < MIN_CPU_FREQUENCY
            || newValue > MAX_CPU_FREQUENCY)
        {
            Log::Print(
                "Failed to set CPU frequency to '" + GetFrequencyString(newValue) + "' because it was out of range!",
                "I386_CPU",
                LogType::LOG_WARNING);

            return;
        }

        cpuFrequency = newValue;

        Log::Print(
            "Set CPU frequency to '" + GetFrequencyString(cpuFrequency) + "'!",
            "I386_CPU",
            LogType::LOG_SUCCESS);
    }

    void VirtualCPU::Update()
    {

    }

    void VirtualCPU::Shutdown()
    {
        if (!isInitialized)
        {
            Log::Print(
                "Failed to shut down CPU because it is not initialized!",
                "I386_CPU",
                LogType::LOG_WARNING);

            return;
        }

        isInitialized = false;

        Log::Print(
            "Shut down CPU!",
            "I386_CPU",
            LogType::LOG_SUCCESS);
    }
}