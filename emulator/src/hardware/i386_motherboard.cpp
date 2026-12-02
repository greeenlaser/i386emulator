//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#include <vector>
#include <format>

#include "log_utils.hpp"

#include "hardware/i386_motherboard.hpp"
#include "core/i386_core.hpp"
#include "core/i386_compiler.hpp"

using KalaHeaders::KalaLog::Log;
using KalaHeaders::KalaLog::LogType;

using i386::Core::i386Core;
using i386::Core::BIOS_FILE_EXTENSION;

using std::string;
using std::to_string;
using std::vector;
using std::format;
using std::filesystem::path;
using std::filesystem::is_directory;

static bool isInitialized{};
static bool hasBIOSInROM{};
static bool overwriteOnLoad{};

static vector<u8> romData{};
static path biosFilePath{};

static string GetCapacityString(u64 capacity)
{
    return format("{:.2f} KiB", scast<f64>(capacity) / 1024.0);
}

static string LoadBIOS()
{
    //TODO: fill...

    return "";
}

namespace i386::Hardware
{
    bool VirtualMotherboard::IsInitialized() { return isInitialized; }
    string VirtualMotherboard::SetConfig(MotherboardConfig config)
    {
        if (i386Core::IsPoweredOn()) return "The emulator is enabled!";

        if (config.biosFilePath.empty()) return "BIOS file path was not set!";
        if (is_directory(config.biosFilePath)) return "BIOS file path leads to a directory!";
        if (config.biosFilePath.extension() != BIOS_FILE_EXTENSION) return "BIOS file extension is not valid!";

        try
        {
            romData.resize(scast<size_t>(ROM_CAPACITY));
        }
        catch (const std::bad_alloc&)
        {
            return "ROM capacity '" + GetCapacityString(ROM_CAPACITY) + "' couldn't be allocated!";
        }

        overwriteOnLoad = config.overwriteOnLoad;
        biosFilePath = config.biosFilePath;

        string configData =
            "    overwrite ROM on load: " + string(overwriteOnLoad ? "true" : "false") + "\n" 
            "    BIOS file path: " + biosFilePath.string() + "\n"
            "    ROM capacity: " + GetCapacityString(ROM_CAPACITY);

        Log::Print(
            "Updated motherboard config! Latest data:\n" + configData,
            "I386_MOTHERBOARD",
            LogType::LOG_SUCCESS);

        return "";
    }
    string VirtualMotherboard::Initialize()
    {
        if (!i386Core::HasStartedPowerOn()) return "The emulator is not turned on!";
        if (isInitialized) return "Motherboard is already initialized!";
        if (romData.empty()) return "Motherboard config has not been set!";

        if (!hasBIOSInROM
            || overwriteOnLoad)
        {
            string err = LoadBIOS();
            if (!err.empty()) return "Failed to load BIOS into ROM! Reason: " + err;
        }

        isInitialized = true;

        Log::Print(
            "Initialized motherboard!",
            "I386_MOTHERBOARD",
            LogType::LOG_SUCCESS);

        return "";
    }

    const path& VirtualMotherboard::GetBIOSFilePath() { return biosFilePath; }

    span<const u8> VirtualMotherboard::ReadROM(
        u32 address,
        u32 size)
    {

    }

    span<const u8> VirtualMotherboard::ReadMemory(
        u32 address,
        u32 size)
    {
        
    }
    void VirtualMotherboard::WriteMemory(
        u32 address,
        span<const u8> data)
    {

    }

    u32 VirtualMotherboard::ReadIO(
        u16 port,
        u8 size)
    {

    }
    void VirtualMotherboard::WriteIO(
        u16 port,
        u32 value,
        u8 size)
    {

    }

    void VirtualMotherboard::Shutdown()
    {
        if (!isInitialized)
        {
            Log::Print(
                "Failed to shut down motherboard because it is not initialized!",
                "I386_MOTHERBOARD",
                LogType::LOG_WARNING);

            return;
        }

        biosFilePath.clear();

        vector<u8>{}.swap(romData);

        isInitialized = false;

        Log::Print(
            "Shut down motherboard!",
            "I386_MOTHERBOARD",
            LogType::LOG_SUCCESS);
    }
}