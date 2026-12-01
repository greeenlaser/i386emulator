//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#pragma once

#include <array>
#include <vector>

#include "math_utils.hpp"

namespace i386::Core
{
    class i386Core;
}

namespace i386::Graphics
{
    using std::array;
    using std::vector;

    using KalaHeaders::KalaMath::vec2;

    static constexpr array<vec2, 10> ALLOWED_RESOLUTIONS = 
    {{
        { 320, 200 },
        { 320, 240 },
        { 640, 200 },
        { 640, 350 },
        { 640, 480 },
        { 720, 400 },
        { 800, 600 },
        { 1024, 768 },
        { 1280, 1024 },
        { 1600, 1200 }   
    }};

    static constexpr array<u8, 6> ALLOWED_REFRESH_RATES = 
    {
        56,
        60,
        70,
        72,
        75,
        85
    };

    class LIB_API Display
    {
    friend class i386::Core::i386Core;
    public:
        static bool IsInitialized();
        //Create a display with your chosen resolution and refresh rate,
        //there can only be one display for the cpu.
        static void Initialize(
            vec2 resoltion = { 640, 480 },
            u8 refreshRate = 60);

        //Get the pixel buffer data that should be sent to your desired render frontend
        static const vector<u8>& GetPixelBuffer();

        static vec2 GetResolution();
        static void SetResolution(vec2 newValue);

        static u8 GetRefreshRate();
        static void SetRefreshRate(u8 newValue);

        //Shut down this display so it can no longer render anything,
        //counts as disconnected monitor
        static void Shutdown();
    private:
        static void SetPixelBuffer(vector<u8>&& pixelBuffer);
    };
}