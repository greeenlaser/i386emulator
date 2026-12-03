//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#include <vector>
#include <format>

#include "log_utils.hpp"

#include "hardware/i386_motherboard.hpp"
#include "hardware/i386_ram.hpp"
#include "hardware/i386_vga.hpp"
#include "core/i386_core.hpp"
#include "core/i386_compiler.hpp"
#include "core/i386_memory_range.hpp"

using KalaHeaders::KalaLog::Log;
using KalaHeaders::KalaLog::LogType;

using i386::Core::i386Core;
using i386::Core::BIOS_FILE_EXTENSION;
using i386::Core::MemoryRange::CONVENTIONAL_RAM_START;
using i386::Core::MemoryRange::CONVENTIONAL_RAM_END;
using i386::Core::MemoryRange::VGA_MEMORY_START;
using i386::Core::MemoryRange::VGA_MEMORY_END;
using i386::Core::MemoryRange::LOW_ROM_START;
using i386::Core::MemoryRange::LOW_ROM_END;
using i386::Core::MemoryRange::EXTENDED_RAM_START;
using i386::Core::MemoryRange::EXTENDED_RAM_END;
using i386::Core::MemoryRange::HIGH_ROM_START;
using i386::Core::MemoryRange::HIGH_ROM_END;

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
        if (!hasBIOSInROM)
        {
            Log::Print(
                "Failed to read data from ROM because it has not been initialized!",
                "I386_MOTHERBOARD",
                LogType::LOG_WARNING);

            return {};
        }

        if (size == 0)
        {
            Log::Print(
                "Failed to read data from ROM because size was empty!",
                "I386_MOTHERBOARD",
                LogType::LOG_WARNING);

            return {};
        }

        if (address >= ROM_CAPACITY)
        {
            Log::Print(
                "Failed to read data from ROM because address '" 
                + to_string(address) + "' was outside of ROM capacity '" + GetCapacityString(ROM_CAPACITY) + "'!",
                "I386_MOTHERBOARD",
                LogType::LOG_WARNING);

            return {};
        }
        if (size > ROM_CAPACITY - address)
        {
            Log::Print(
                "Failed to read data from ROM because data size '" + to_string(size) 
                + "' exceeded ROM capacity '" + GetCapacityString(ROM_CAPACITY) + "'!",
                "I386_MOTHERBOARD",
                LogType::LOG_WARNING);

            return {};
        }

        return span<const u8>(romData.data() + address, scast<size_t>(size));
    }

    span<const u8> VirtualMotherboard::ReadMemory(
        u32 address,
        u32 size)
    {
        if (!isInitialized)
        {
            Log::Print(
                "Failed to read data from memory because the motherboard has not been initialized!",
                "I386_MOTHERBOARD",
                LogType::LOG_WARNING);

            return {};
        }

        if (size == 0)
        {
            Log::Print(
                "Failed to read data from memory because size was empty!",
                "I386_MOTHERBOARD",
                LogType::LOG_WARNING);

            return {};
        }

        const u64 endAddress = scast<u64>(address) + size - 1;

        //conventional RAM
        if (address >= CONVENTIONAL_RAM_START
            && endAddress <= CONVENTIONAL_RAM_END)
        {
            return VirtualRAM::Read(address, size);
        }

        //VGA
        if (address >= VGA_MEMORY_START
            && endAddress <= VGA_MEMORY_END)
        {
            return VirtualVGA::Read(address - VGA_MEMORY_START, size);
        }

        //low BIOS ROM
        if (address >= LOW_ROM_START
            && endAddress <= LOW_ROM_END)
        {
            return ReadROM(address - LOW_ROM_START, size);
        }

        //extended RAM
        if (address >= EXTENDED_RAM_START
            && endAddress <= EXTENDED_RAM_END)
        {
            return VirtualRAM::Read(address, size);
        }

        //high BIOS ROM
        if (address >= HIGH_ROM_START
            && endAddress <= HIGH_ROM_END)
        {
            return ReadROM(address - HIGH_ROM_START, size);
        }

        Log::Print(
            "Failed to read from memory bus because "
            "requested memory address '" + to_string(address) 
            + "' with size '" + to_string(size) + "' was invalid!",
            "I386_MOTHERBOARD",
            LogType::LOG_WARNING);

        return {};
    }
    void VirtualMotherboard::WriteMemory(
        u32 address,
        span<const u8> data)
    {
        if (!isInitialized)
        {
            Log::Print(
                "Failed to write data to memory because the motherboard has not been initialized!",
                "I386_MOTHERBOARD",
                LogType::LOG_WARNING);

            return;
        }

        if (data.empty())
        {
            Log::Print(
                "Failed to write data to memory because data was empty!",
                "I386_MOTHERBOARD",
                LogType::LOG_WARNING);

            return;
        }

        const u64 endAddress = scast<u64>(address) + data.size() - 1;

        //conventional RAM
        if (address >= CONVENTIONAL_RAM_START
            && endAddress <= CONVENTIONAL_RAM_END)
        {
            VirtualRAM::Write(address, data);
            return;
        }

        //VGA
        if (address >= VGA_MEMORY_START
            && endAddress <= VGA_MEMORY_END)
        {
            VirtualVGA::Write(address - VGA_MEMORY_START, data);
            return;
        }

        //extended RAM
        if (address >= EXTENDED_RAM_START
            && endAddress <= EXTENDED_RAM_END)
        {
            VirtualRAM::Write(address, data);
            return;
        }

        //low and high BIOS ROM
        if ((address >= LOW_ROM_START
            && endAddress <= LOW_ROM_END)
            || (address >= HIGH_ROM_START
            && endAddress <= HIGH_ROM_END))
        {
            Log::Print(
                "Failed to write to memory because ROM is read-only!",
                "I386_MOTHERBOARD",
                LogType::LOG_WARNING);

            return;
        }

        Log::Print(
            "Failed to write to memory bus because "
            "requested memory address '" + to_string(address) 
            + "' with size '" + to_string(data.size()) + "' was invalid!",
            "I386_MOTHERBOARD",
            LogType::LOG_WARNING);

        return;
    }

    u32 VirtualMotherboard::ReadIO(
        u16 port,
        u8 size)
    {
        if (size != 1
            && size != 2
            && size != 4)
        {
            Log::Print(
                "Failed to read from IO bus because size was not 1, 2 or 4!",
                "I386_MOTHERBOARD",
                LogType::LOG_WARNING);

            return 0;
        }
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