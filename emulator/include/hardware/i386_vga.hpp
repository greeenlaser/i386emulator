//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#pragma once

#include <string>
#include <array>
#include <vector>
#include <span>

#include "math_utils.hpp"

namespace i386::Core
{
    class i386Core;
}

namespace i386::Hardware
{
    using KalaHeaders::KalaMath::vec2;

    using std::string;
    using std::array;
    using std::vector;
    using std::span;

    //Lowest allowed VRAM capacity (64 KiB, lowest reasonable range)
    static constexpr u32 MIN_VRAM_CAPACITY = 64 * 1024;
    //Highest allowed VRAM capacity (16 MiB, highest reasonable range)
    static constexpr u32 MAX_VRAM_CAPACITY = 16 * 1024 * 1024;

    //Default RAM capacity (2 MiB, suitable for Windows 95 and gaming)
    static constexpr u32 DEFAULT_VRAM_CAPACITY = 2 * 1024 * 1024;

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


    enum class VGASimulationType
    {
        UNRESTRICTED, //execute as fast as the host allows
        TIMED         //simulates virtual cycles
    };

    struct LIB_API VGAConfig
    {       
        //VGASimulationType simType{};
        
        vec2 resolution = { 640, 480 };
        u8 refreshRate = 60;

        //VRAM capacity (bytes)
        u32 capacity = DEFAULT_VRAM_CAPACITY;
    };

    class LIB_API VirtualVGA
    {
    friend class i386::Core::i386Core;
    public:
        KNODISCARD
        static bool IsInitialized();
        KNODISCARD
        static string SetConfig(VGAConfig config);

        KNODISCARD
        static vec2 GetResolution();
        static void SetResolution(vec2 newValue);

        KNODISCARD
        static u8 GetRefreshRate();
        static void SetRefreshRate(u8 newValue);

        KNODISCARD
        static u32 GetCapacity();
        //Change VRAM capacity at runtime,
        //highly discouraged to set below existing amount
        //because data loss is unavoidable!
        static void SetCapacity(u32 newValue);

        //Get read-only data from a known address in VRAM,
        //returned span becomes invalid when VRAM is resized or emulator is shut down
        KNODISCARD
        static span<const u8> Read(
            u32 address,
            u32 size);
        //Write data to a known address in VRAM
        static void Write(
            u32 address,
            span<const u8> data);

        //Get the pixel buffer data that should be sent to your desired render frontend
        KNODISCARD
        static const vector<u8>& GetPixelBuffer();

    private:
        KNODISCARD
        static string Initialize();
        static void SetPixelBuffer(vector<u8>&& pixelBuffer);
        static void Shutdown();
    };
}