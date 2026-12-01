//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#include "core_utils.hpp"
#include "log_utils.hpp"

#include "hardware/i386_display.hpp"
#include "core/i386_core.hpp"

using KalaHeaders::KalaCore::ContainsValue;

using KalaHeaders::KalaLog::Log;
using KalaHeaders::KalaLog::LogType;

using KalaHeaders::KalaMath::vec2;

using i386::Core::i386Core;

using std::to_string;
using std::vector;

static bool isInitialized{};

static vec2 resolution{};
static u8 refreshRate{};

static vector<u8> pixelBuffer{};

//Fills the screen with a dark green color for the current resolution
static void SetPixelBufferColor()
{
    const size_t pixelCount = scast<size_t>(resolution.x) * scast<size_t>(resolution.y);
    pixelBuffer.resize(pixelCount * 4);

    for (size_t i = 0; i < pixelBuffer.size(); i += 4)
    {
        pixelBuffer[i + 0] = 0;   //red
        pixelBuffer[i + 1] = 64;  //green
        pixelBuffer[i + 2] = 0;   //blue
        pixelBuffer[i + 3] = 255; //alpha
    }
}

namespace i386::Hardware
{
    bool VirtualDisplay::IsInitialized() { return isInitialized; }
    void VirtualDisplay::Initialize(
        vec2 newResoltion,
        u8 newRefreshRate)
    {
        if (!i386Core::HasStartedPowerOn())
        {
            Log::Print(
                "Failed to initialize display because the emulator was not initialized!",
                "I386_DISPLAY",
                LogType::LOG_WARNING);

            return; 
        }

        if (isInitialized)
        {
            Log::Print(
                "Failed to initialize display because it is already initialized!",
                "I386_DISPLAY",
                LogType::LOG_WARNING);

            return;
        }

        if (!ContainsValue(ALLOWED_RESOLUTIONS, newResoltion))
        {
            Log::Print(
                "Failed to initialize display because provided resolution '" 
                + to_string(newResoltion.x) + "x" + to_string(newResoltion.y) + "' is not allowed!",
                "I386_DISPLAY",
                LogType::LOG_WARNING);

            return;
        }
        if (!ContainsValue(ALLOWED_REFRESH_RATES, newRefreshRate))
        {
            Log::Print(
                "Failed to initialize display because provided refresh rate '" 
                + to_string(newRefreshRate) + "' is not allowed!",
                "I386_DISPLAY",
                LogType::LOG_WARNING);

            return;
        }

        resolution = newResoltion;
        refreshRate = newRefreshRate;

        SetPixelBufferColor();

        isInitialized = true;

        Log::Print(
            "Initialized display!",
            "I386_DISPLAY",
            LogType::LOG_SUCCESS);
    }

    const vector<u8>& VirtualDisplay::GetPixelBuffer()
    {
        static vector<u8> empty{};

        if (!isInitialized)
        {
            Log::Print(
                "Failed to get pixel buffer because display is not initialized!",
                "I386_DISPLAY",
                LogType::LOG_WARNING);

            return empty;
        }

        return pixelBuffer;
    }
    void VirtualDisplay::SetPixelBuffer(vector<u8>&& newValue)
    {
        if (isInitialized)
        {
            Log::Print(
                "Failed to set pixel buffer because display is not initialized!",
                "I386_DISPLAY",
                LogType::LOG_WARNING);
        }

        //ignore if already same
        if (pixelBuffer == newValue) return;

        pixelBuffer = std::move(newValue);
    }

    vec2 VirtualDisplay::GetResolution()
    {
        if (!isInitialized)
        {
            Log::Print(
                "Failed to get resolution because display is not initialized!",
                "I386_DISPLAY",
                LogType::LOG_WARNING);

            return {};
        }

        return resolution;
    }
    void VirtualDisplay::SetResolution(vec2 newValue)
    {
        if (!isInitialized)
        {
            Log::Print(
                "Failed to set resolution because display is not initialized!",
                "I386_DISPLAY",
                LogType::LOG_WARNING);

            return;
        }

        if (!ContainsValue(ALLOWED_RESOLUTIONS, newValue))
        {
            Log::Print(
                "Failed to set display resolution because provided value '" 
                + to_string(newValue.x) + "x" + to_string(newValue.y) + "' is not allowed!",
                "I386_DISPLAY",
                LogType::LOG_WARNING);

            return;
        }

        resolution = newValue;
        SetPixelBufferColor();

        Log::Print(
            "Set display resolution to '" 
            + to_string(resolution.x) + "x" 
            + to_string(resolution.y) + "'!",
            "I386_DISPLAY",
            LogType::LOG_SUCCESS);
    }

    u8 VirtualDisplay::GetRefreshRate() 
    {
        if (!isInitialized)
        {
            Log::Print(
                "Failed to get refresh rate because display is not initialized!",
                "I386_DISPLAY",
                LogType::LOG_WARNING);

            return 0;
        }

        return refreshRate;
    }
    void VirtualDisplay::SetRefreshRate(u8 newValue)
    {
        if (!isInitialized)
        {
            Log::Print(
                "Failed to set refresh rate because display is not initialized!",
                "I386_DISPLAY",
                LogType::LOG_WARNING);

            return;
        }

        if (!ContainsValue(ALLOWED_REFRESH_RATES, newValue))
        {
            Log::Print(
                "Failed to set display refresh rate because provided value '" 
                + to_string(newValue) + "' is not allowed!",
                "I386_DISPLAY",
                LogType::LOG_WARNING);

            return;
        }

        refreshRate = newValue;

        Log::Print(
            "Set display refresh rate to '" 
            + to_string(refreshRate) + "'!",
            "I386_DISPLAY",
            LogType::LOG_SUCCESS);
    }

    void VirtualDisplay::Shutdown()
    {
        if (!isInitialized)
        {
            Log::Print(
                "Failed to shut down display because it is not initialized!",
                "I386_DISPLAY",
                LogType::LOG_WARNING);

            return;
        }

        resolution = {};
        refreshRate = 0;

        pixelBuffer = {};

        isInitialized = false;

        Log::Print(
            "Shut down display!",
            "I386_DISPLAY",
            LogType::LOG_SUCCESS);
    }
}