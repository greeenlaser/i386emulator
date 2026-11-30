//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#include "log_utils.hpp"

#include "core/i386_core.hpp"

#include "core/rldemo_core.hpp"

using KalaHeaders::KalaLog::Log;
using KalaHeaders::KalaLog::LogType;

using i386::Core::i386Core;

namespace RaylibDemo::Core
{
    void RaylibDemoCore::Test_Raylib_Demo()
    {
        i386Core::Test();
    }
}