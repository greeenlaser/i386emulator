//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#pragma once

#include "macros.hpp"

namespace RaylibDemo::Core
{
    class LIB_API RaylibDemoCore
    {
    public:
        KNODISCARD
        static bool IsInitialized();
        //Call once to create the window and the emulator display
        static void Initialize();

        //Call once per frame to draw to the window
        //and get the latest pixel buffer from the emulator display
        static void Update();

        //Call once to destroy the window,
        //keeps the i386 emulator display alive
        static void Shutdown();
    };
}