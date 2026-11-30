//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#include "log_utils.hpp"

#include "core/i386_core.hpp"

using KalaHeaders::KalaLog::Log;
using KalaHeaders::KalaLog::LogType;

namespace i386::Core
{
    void i386Core::Test()
    {
        Log::Print(
            "@@@@@ hello from i386 library",
            "I386_CORE",
            LogType::LOG_INFO);
    }
}