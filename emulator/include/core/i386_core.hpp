//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#pragma once

#include <string_view>
#include <source_location>

#include "macros.hpp"

namespace i386::Core
{
    using std::string_view;
    using std::source_location;

    class LIB_API i386Core
    {
    public:
        KNODISCARD
        static bool IsPoweredOn();

        static void PowerOn();
        static void PowerOff();

		//Use this when you absolutely need a hard crash at this very moment
		KNORETURN
		static void ForceClose(
			string_view title,
			string_view reason,
			const source_location& location = source_location::current());
    };
}