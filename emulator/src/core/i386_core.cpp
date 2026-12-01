//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#include "log_utils.hpp"

#if defined(KWIN_ANY)
#include <windows.h>
#else
#include <csignal>
#endif

#include "core/i386_core.hpp"
#include "hardware/i386_cpu.hpp"
#include "hardware/i386_ram.hpp"
#include "hardware/i386_vga.hpp"
#include "hardware/i386_disk.hpp"

using KalaHeaders::KalaLog::Log;
using KalaHeaders::KalaLog::LogType;
using KalaHeaders::KalaLog::TimeFormat;
using KalaHeaders::KalaLog::DateFormat;

using i386::Hardware::VirtualCPU;
using i386::Hardware::VirtualRAM;
using i386::Hardware::VirtualVGA;
using i386::Hardware::VirtualDisk;

using std::string;
using std::to_string;

static bool isPoweredOn{};
static bool hasStartedPowerOn{};

namespace i386::Core
{
    bool i386Core::IsPoweredOn() { return isPoweredOn; }
    bool i386Core::HasStartedPowerOn() { return hasStartedPowerOn; }

    void i386Core::PowerOn()
    {
        if (isPoweredOn
            || hasStartedPowerOn)
        {
            Log::Print(
                "Failed to power on emulator because it is already powered on!",
                "I386_CORE",
                LogType::LOG_WARNING);

            return;
        }

        hasStartedPowerOn = true;

        VirtualCPU::Initialize();
        if (!VirtualCPU::IsInitialized())
        {
            Log::Print(
                "Failed to power on emulator because CPU couldn't be initialized!",
                "I386_CORE",
                LogType::LOG_ERROR,
                2);

            hasStartedPowerOn = false;
            return;
        }

        VirtualRAM::Initialize();
        if (!VirtualRAM::IsInitialized())
        {
            Log::Print(
                "Failed to power on emulator because RAM couldn't be initialized!",
                "I386_CORE",
                LogType::LOG_ERROR,
                2);

            hasStartedPowerOn = false;
            return;
        }

        VirtualVGA::Initialize();
        if (!VirtualVGA::IsInitialized())
        {
            Log::Print(
                "Failed to power on emulator because VGA couldn't be initialized!",
                "I386_CORE",
                LogType::LOG_ERROR,
                2);

            hasStartedPowerOn = false;
            return;
        }

        VirtualDisk::Initialize();
        if (!VirtualDisk::IsInitialized())
        {
            Log::Print(
                "Failed to power on emulator because disk couldn't be initialized!",
                "I386_CORE",
                LogType::LOG_ERROR,
                2);

            hasStartedPowerOn = false;
            return;
        }

        isPoweredOn = true;

        Log::Print(
            "Powered on emulator!",
            "I386_CORE",
            LogType::LOG_SUCCESS);
    }
    void i386Core::PowerOff()
    {
        if (!isPoweredOn)
        {
            Log::Print(
                "Failed to power off emulator because it is already powered off!",
                "I386_CORE",
                LogType::LOG_WARNING);

            return;
        }

        if (VirtualDisk::IsInitialized()) VirtualDisk::Shutdown();
        if (VirtualVGA::IsInitialized()) VirtualVGA::Shutdown();
        if (VirtualRAM::IsInitialized()) VirtualRAM::Shutdown();
        if (VirtualCPU::IsInitialized()) VirtualCPU::Shutdown();

        hasStartedPowerOn = false;
        isPoweredOn = false;

        Log::Print(
            "Powered off emulator!",
            "I386_CORE",
            LogType::LOG_SUCCESS);
    }

    void i386Core::ForceClose(
        string_view title, 
        string_view reason, 
        const source_location& location)
    {
		Log::Print(
			"\n================"
			"\nFORCE CLOSE"
			"\n================\n",
			true);

        string crashMessage = 
            "file: " + string(location.file_name()) +
			"function: " + string(location.function_name()) +
			"line: " + to_string(location.line()) +
			"column: " + to_string(location.column());

		Log::Print(
			string(reason) + "\n\n" + crashMessage,
			title,
			LogType::LOG_ERROR,
			2,
			true,
			TimeFormat::TIME_NONE,
			DateFormat::DATE_NONE);

#if defined(KWIN_ANY)
		__debugbreak();
#else
		raise(SIGTRAP);
#endif

		_Exit(1);
    }
}