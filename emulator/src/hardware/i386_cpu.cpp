//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#include "log_utils.hpp"

#include "hardware/i386_cpu.hpp"
#include "hardware/i386_motherboard.hpp"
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
    string VirtualCPU::SetConfig(u32 newValue)
    {
        if (i386Core::IsPoweredOn()) return "The emulator is enabled!";

        if (newValue < MIN_CPU_FREQUENCY
            || newValue > MAX_CPU_FREQUENCY)
        {
            return "CPU frequency '" + GetFrequencyString(newValue) + "' was out of range!";
        }

        cpuFrequency = newValue;

        string configData = "    CPU frequency: " + GetFrequencyString(cpuFrequency);

        Log::Print(
            "Updated CPU config! Latest data:\n" + configData,
            "I386_CPU",
            LogType::LOG_SUCCESS);

        return "";
    }
    string VirtualCPU::Initialize()
    {
        if (!VirtualMotherboard::IsInitialized()) return "Motherboard was not initialized!";
        if (isInitialized) return "CPU is already initialized!";
        if (cpuFrequency == 0) return "CPU config has not been set!";

        isInitialized = true;

        Log::Print(
            "Initialized CPU!",
            "I386_CPU",
            LogType::LOG_SUCCESS);

        return "";
    }

    u32 VirtualCPU::GetFrequency() { return cpuFrequency; }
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