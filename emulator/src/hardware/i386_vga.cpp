//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#include "core_utils.hpp"
#include "log_utils.hpp"

#include "hardware/i386_vga.hpp"
#include "core/i386_core.hpp"

using KalaHeaders::KalaCore::ContainsValue;

using KalaHeaders::KalaLog::Log;
using KalaHeaders::KalaLog::LogType;

using KalaHeaders::KalaMath::vec2;

using i386::Core::i386Core;

using std::string;
using std::to_string;
using std::vector;
using std::format;

static bool isInitialized{};

static vec2 resolution{};
static u8 refreshRate{};

static vector<u8> pixelBuffer{};

static u64 vgaCapacity{};
static vector<u8> vgaData{};

static string GetCapacityString(u64 capacity)
{
    return format("{:.2f} MiB", scast<f64>(capacity) / (1024.0 * 1024.0));
}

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
    bool VirtualVGA::IsInitialized() { return isInitialized; }
    void VirtualVGA::Initialize(VGAConfig config)
    {
        if (!i386Core::HasStartedPowerOn())
        {
            Log::Print(
                "Failed to initialize VGA because the emulator was not initialized!",
                "I386_VGA",
                LogType::LOG_WARNING);

            return; 
        }

        if (isInitialized)
        {
            Log::Print(
                "Failed to initialize VGA because it is already initialized!",
                "I386_VGA",
                LogType::LOG_WARNING);

            return;
        }

        if (!ContainsValue(ALLOWED_RESOLUTIONS, config.resolution))
        {
            Log::Print(
                "Failed to initialize VGA because provided resolution '" 
                + to_string(config.resolution.x) + "x" + to_string(config.resolution.y) + "' is not allowed!",
                "I386_VGA",
                LogType::LOG_WARNING);

            return;
        }
        if (!ContainsValue(ALLOWED_REFRESH_RATES, config.refreshRate))
        {
            Log::Print(
                "Failed to initialize VGA because provided refresh rate '" 
                + to_string(config.refreshRate) + "' is not allowed!",
                "I386_VGA",
                LogType::LOG_WARNING);

            return;
        }

        resolution = config.resolution;
        refreshRate = config.refreshRate;

        SetPixelBufferColor();

        if (config.capacity < MIN_VRAM_CAPACITY
            || config.capacity > MAX_VRAM_CAPACITY)
        {
            Log::Print(
                "Failed to initialize VGA because its capacity '" 
                + GetCapacityString(config.capacity) + "' was out of range!",
                "I386_VGA",
                LogType::LOG_WARNING);

            return;
        }

        try
        {
            vgaData.resize(scast<size_t>(config.capacity));
        }
        catch (const std::bad_alloc&)
        {
            Log::Print(
                "Failed to initialize VGA because its capacity '" 
                + GetCapacityString(config.capacity) + "' couldn't be allocated!",
                "I386_VGA",
                LogType::LOG_ERROR,
                2);

            return;
        }

        vgaCapacity = config.capacity;

        isInitialized = true;

        Log::Print(
            "Initialized VGA at '" + GetCapacityString(vgaCapacity) + "' capacity!",
            "I386_VGA",
            LogType::LOG_SUCCESS);
    }

    vec2 VirtualVGA::GetResolution()
    {
        if (!isInitialized)
        {
            Log::Print(
                "Failed to get resolution because VGA is not initialized!",
                "I386_VGA",
                LogType::LOG_WARNING);

            return {};
        }

        return resolution;
    }
    void VirtualVGA::SetResolution(vec2 newValue)
    {
        if (!isInitialized)
        {
            Log::Print(
                "Failed to set resolution because VGA is not initialized!",
                "I386_VGA",
                LogType::LOG_WARNING);

            return;
        }

        if (!ContainsValue(ALLOWED_RESOLUTIONS, newValue))
        {
            Log::Print(
                "Failed to set VGA resolution because provided value '" 
                + to_string(newValue.x) + "x" + to_string(newValue.y) + "' is not allowed!",
                "I386_VGA",
                LogType::LOG_WARNING);

            return;
        }

        resolution = newValue;
        SetPixelBufferColor();

        Log::Print(
            "Set VGA resolution to '" 
            + to_string(resolution.x) + "x" 
            + to_string(resolution.y) + "'!",
            "I386_VGA",
            LogType::LOG_SUCCESS);
    }

    u8 VirtualVGA::GetRefreshRate() 
    {
        if (!isInitialized)
        {
            Log::Print(
                "Failed to get refresh rate because VGA is not initialized!",
                "I386_VGA",
                LogType::LOG_WARNING);

            return 0;
        }

        return refreshRate;
    }
    void VirtualVGA::SetRefreshRate(u8 newValue)
    {
        if (!isInitialized)
        {
            Log::Print(
                "Failed to set refresh rate because VGA is not initialized!",
                "I386_VGA",
                LogType::LOG_WARNING);

            return;
        }

        if (!ContainsValue(ALLOWED_REFRESH_RATES, newValue))
        {
            Log::Print(
                "Failed to set VGA refresh rate because provided value '" 
                + to_string(newValue) + "' is not allowed!",
                "I386_VGA",
                LogType::LOG_WARNING);

            return;
        }

        refreshRate = newValue;

        Log::Print(
            "Set VGA refresh rate to '" 
            + to_string(refreshRate) + "'!",
            "I386_VGA",
            LogType::LOG_SUCCESS);
    }

    u32 VirtualVGA::GetCapacity()
    {
        if (!isInitialized)
        {
            Log::Print(
                "Failed to get VGA capacity because it has not been initialized!",
                "I386_VGA",
                LogType::LOG_WARNING);

            return 0;
        }

        return vgaCapacity;
    }
    void VirtualVGA::SetCapacity(u32 newValue)
    {
        if (!isInitialized)
        {
            Log::Print(
                "Failed to set VGA capacity because it has not been initialized!",
                "I386_VGA",
                LogType::LOG_WARNING);

            return;
        }

        if (newValue < MIN_VRAM_CAPACITY
            || newValue > MAX_VRAM_CAPACITY)
        {
            Log::Print(
                "Failed to set VGA capacity to '" + GetCapacityString(newValue) + "' because it was out of range!",
                "I386_VGA",
                LogType::LOG_WARNING);

            return;
        }

        try
        {
            vgaData.resize(scast<size_t>(newValue));
        }
        catch (const std::bad_alloc&)
        {
            Log::Print(
                "Failed to set VGA capacity to '" + GetCapacityString(newValue) + "' because it couldn't be allocated!",
                "I386_VGA",
                LogType::LOG_ERROR,
                2);

            return;
        }

        if (newValue < vgaCapacity)
        {
            Log::Print(
                "New ram capacity is below old ram capacity! Data loss is unavoidable.",
                "I386_VGA",
                LogType::LOG_WARNING);
        }

        vgaCapacity = newValue;

        Log::Print(
            "Set VGA capacity to '" + GetCapacityString(vgaCapacity) + "'!",
            "I386_VGA",
            LogType::LOG_SUCCESS);
    }

    span<const u8> VirtualVGA::Read(
        u32 address,
        u32 size)
    {
        if (!isInitialized)
        {
            Log::Print(
                "Failed to read data from VGA because it has not been initialized!",
                "I386_VGA",
                LogType::LOG_WARNING);

            return {};
        }

        if (size == 0)
        {
            Log::Print(
                "Failed to read data from VGA because size was empty!",
                "I386_VGA",
                LogType::LOG_WARNING);

            return {};
        }

        if (address >= vgaCapacity)
        {
            Log::Print(
                "Failed to read data from VGA because address '" 
                + to_string(address) + "' was outside of VGA capacity '" + GetCapacityString(vgaCapacity) + "'!",
                "I386_VGA",
                LogType::LOG_WARNING);

            return {};
        }
        if (size > vgaCapacity - address)
        {
            Log::Print(
                "Failed to read data from VGA because data size '" + to_string(size) 
                + "' exceeded disk capacity '" + GetCapacityString(vgaCapacity) + "'!",
                "I386_VGA",
                LogType::LOG_WARNING);

            return {};
        }

        return span<const u8>(vgaData.data() + address, scast<size_t>(size));
    }
    void VirtualVGA::Write(
        u32 address,
        span<const u8> data)
    {
        if (!isInitialized)
        {
            Log::Print(
                "Failed to write data to VGA because it has not been initialized!",
                "I386_VGA",
                LogType::LOG_WARNING);

            return;
        }

        if (data.empty())
        {
            Log::Print(
                "Failed to write data to VGA because data was empty!",
                "I386_VGA",
                LogType::LOG_WARNING);

            return;
        }

        if (address >= vgaCapacity)
        {
            Log::Print(
                "Failed to write data to VGA because address '" 
                + to_string(address) + "' was outside of VGA capacity '" + GetCapacityString(vgaCapacity) + "'!",
                "I386_VGA",
                LogType::LOG_WARNING);

            return;
        }
        if (data.size() > vgaCapacity - address)
        {
            Log::Print(
                "Failed to write data to VGA because data size '" + to_string(data.size()) 
                + "' exceeded VGA capacity '" + GetCapacityString(vgaCapacity) + "'!",
                "I386_VGA",
                LogType::LOG_WARNING);

            return;
        }

        memmove(
            vgaData.data() + address,
            data.data(),
            data.size());
    }

    const vector<u8>& VirtualVGA::GetPixelBuffer()
    {
        static vector<u8> empty{};

        if (!isInitialized)
        {
            Log::Print(
                "Failed to get pixel buffer because VGA is not initialized!",
                "I386_VGA",
                LogType::LOG_WARNING);

            return empty;
        }

        return pixelBuffer;
    }
    void VirtualVGA::SetPixelBuffer(vector<u8>&& newValue)
    {
        if (isInitialized)
        {
            Log::Print(
                "Failed to set pixel buffer because VGA is not initialized!",
                "I386_VGA",
                LogType::LOG_WARNING);
        }

        //ignore if already same
        if (pixelBuffer == newValue) return;

        pixelBuffer = std::move(newValue);
    }

    void VirtualVGA::Shutdown()
    {
        if (!isInitialized)
        {
            Log::Print(
                "Failed to shut down VGA because it is not initialized!",
                "I386_VGA",
                LogType::LOG_WARNING);

            return;
        }

        resolution = {};
        refreshRate = 0;

        pixelBuffer = {};

        vector<u8>{}.swap(vgaData);
        vgaCapacity = 0;

        isInitialized = false;

        Log::Print(
            "Shut down VGA!",
            "I386_VGA",
            LogType::LOG_SUCCESS);
    }
}