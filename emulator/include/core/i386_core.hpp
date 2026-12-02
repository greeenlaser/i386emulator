//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#pragma once

#include <string>
#include <source_location>
#include <filesystem>

#include "macros.hpp"

namespace i386::Core
{
    using std::string;
    using std::string_view;
    using std::source_location;
    using std::filesystem::path;

    class LIB_API i386Core
    {
    public:
        KNODISCARD
        static const path& GetExePath();

        //Returns true if the emulator is already fully powered on
        KNODISCARD
        static bool IsPoweredOn();
        //Returns true if the emulator is powering on or has already fully powered on
        KNODISCARD
        static bool HasStartedPowerOn();

        //Turn on the emulator, requires a valid disk and bios file path
        //before emulator can be turned on, returns string on error
        KNODISCARD
        static string PowerOn();
        static void PowerOff();

		//Use this when you absolutely need a hard crash at this very moment
		KNORETURN
		static void ForceClose(
			string_view title,
			string_view reason,
			const source_location& location = source_location::current());
    };
}