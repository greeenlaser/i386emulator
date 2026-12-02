//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#include "log_utils.hpp"

#if defined(KWIN_ANY)
#include <windows.h>
#else
#include <csignal>
#include <linux/limits.h>
#endif

#include "core/i386_core.hpp"
#include "hardware/i386_cpu.hpp"
#include "hardware/i386_motherboard.hpp"
#include "hardware/i386_ram.hpp"
#include "hardware/i386_vga.hpp"
#include "hardware/i386_disk.hpp"

using KalaHeaders::KalaLog::Log;
using KalaHeaders::KalaLog::LogType;
using KalaHeaders::KalaLog::TimeFormat;
using KalaHeaders::KalaLog::DateFormat;

using i386::Hardware::DEFAULT_CPU_FREQUENCY;
using i386::Hardware::VirtualCPU;
using i386::Hardware::VirtualMotherboard;
using i386::Hardware::RAMConfig;
using i386::Hardware::VirtualRAM;
using i386::Hardware::VGAConfig;
using i386::Hardware::VirtualVGA;
using i386::Hardware::DEFAULT_DISK_CAPACITY;
using i386::Hardware::VirtualDisk;

using std::string;
using std::to_string;
using std::filesystem::path;

static bool isPoweredOn{};
static bool hasStartedPowerOn{};

static path exePath{};

namespace i386::Core
{
    bool i386Core::IsPoweredOn() { return isPoweredOn; }
    bool i386Core::HasStartedPowerOn() { return hasStartedPowerOn; }

    const path& i386Core::GetExePath()
    {
		if (!exePath.empty()) return exePath;

#if defined(KWIN_ANY)
		wchar_t buffer[MAX_PATH]{};
		DWORD length = GetModuleFileNameW(
			nullptr,
			buffer,
			MAX_PATH);

		if (length > 0
			&& length < MAX_PATH)
		{	
			exePath = path(buffer);
		}
		else
		{
			ForceClose(
				"KalaWindow core error",
				"Failed to get path to executable!");
		}
#else
		char buffer[PATH_MAX]{};
		ssize_t length = readlink(
			"/proc/self/exe",
			buffer,
			sizeof(buffer) - 1);

		if (length > 0)
		{
			buffer[length] = '\0';
			exePath = path(buffer);
		}
		else
		{
			ForceClose(
				"KalaWindow core error",
				"Failed to get path to executable!");
		}
#endif
		return exePath;
    }

    string i386Core::PowerOn()
    {
        if (isPoweredOn
            || hasStartedPowerOn)
        {
            return "Emulator is already enabled!";
        }

        hasStartedPowerOn = true;

        const path exeParentPath = GetExePath().parent_path();

        string err = VirtualMotherboard::SetConfig(
            {
                .overwriteOnLoad = false,
                .biosFilePath = exeParentPath / "i386_emulator_bios.vbios"
            });
        if (!err.empty())
        {
            hasStartedPowerOn = false;
            return "Motherboard config couldn't be set! Reason: " + err;
        }
        err = VirtualMotherboard::Initialize();
        if (!err.empty())
        {
            hasStartedPowerOn = false;
            return "Motherboard couldn't be initialized! Reason: " + err;
        }

        err = VirtualCPU::SetConfig(DEFAULT_CPU_FREQUENCY);
        if (!err.empty())
        {
            VirtualMotherboard::Shutdown();
            hasStartedPowerOn = false;
            
            return "CPU config couldn't be set! Reason: " + err;
        }
        err = VirtualCPU::Initialize();
        if (!err.empty())
        {
            VirtualMotherboard::Shutdown();
            hasStartedPowerOn = false;

            return "CPU couldn't be initialized! Reason: " + err;
        }

        err = VirtualRAM::SetConfig(RAMConfig{});
        if (!err.empty())
        {
            VirtualCPU::Shutdown();
            VirtualMotherboard::Shutdown();
            hasStartedPowerOn = false;

            return "RAM config couldn't be set! Reason: " + err;
        }
        err = VirtualRAM::Initialize();
        if (!err.empty())
        {
            VirtualCPU::Shutdown();
            VirtualMotherboard::Shutdown();
            hasStartedPowerOn = false;

            return "RAM couldn't be initialized! Reason: " + err;
        }

        err = VirtualVGA::SetConfig(VGAConfig{});
        if (!err.empty())
        {
            VirtualRAM::Shutdown();
            VirtualCPU::Shutdown();
            VirtualMotherboard::Shutdown();
            hasStartedPowerOn = false;

            return "VGA config couldn't be set! Reason: " + err;
        }
        err = VirtualVGA::Initialize();
        if (!err.empty())
        {
            VirtualRAM::Shutdown();
            VirtualCPU::Shutdown();
            VirtualMotherboard::Shutdown();
            hasStartedPowerOn = false;

            return "VGA couldn't be initialized! Reason: " + err;
        }

        err = VirtualDisk::SetConfig(
            {
                .diskFilePath = exeParentPath / "i386_emulator_disk.vdisk",
                .capacity = DEFAULT_DISK_CAPACITY
            });
        if (!err.empty())
        {
            VirtualVGA::Shutdown();
            VirtualRAM::Shutdown();
            VirtualCPU::Shutdown();
            VirtualMotherboard::Shutdown();
            hasStartedPowerOn = false;

            return "Disk config couldn't be set! Reason: " + err;
        }
        err = VirtualDisk::Initialize();
        if (!err.empty())
        {
            VirtualVGA::Shutdown();
            VirtualRAM::Shutdown();
            VirtualCPU::Shutdown();
            VirtualMotherboard::Shutdown();
            hasStartedPowerOn = false;

            return "Disk couldn't be initialized! Reason: " + err;
        }

        isPoweredOn = true;

        Log::Print(
            "Powered on emulator!",
            "I386_CORE",
            LogType::LOG_SUCCESS);

        return "";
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

        VirtualDisk::Shutdown();
        VirtualVGA::Shutdown();
        VirtualRAM::Shutdown();
        VirtualCPU::Shutdown();
        VirtualMotherboard::Shutdown();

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