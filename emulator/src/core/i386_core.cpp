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
#include "graphics/i386_display.hpp"

using KalaHeaders::KalaLog::Log;
using KalaHeaders::KalaLog::LogType;
using KalaHeaders::KalaLog::TimeFormat;
using KalaHeaders::KalaLog::DateFormat;

using i386::Graphics::Display;

using std::string;
using std::to_string;

static bool isPoweredOn{};

namespace i386::Core
{
    bool i386Core::IsPoweredOn() { return isPoweredOn; }

    void i386Core::PowerOn()
    {
        if (isPoweredOn)
        {
            Log::Print(
                "Failed to power on emulator because it is already powered on!",
                "I386_CORE",
                LogType::LOG_WARNING);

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

        if (Display::IsInitialized()) Display::Shutdown();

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