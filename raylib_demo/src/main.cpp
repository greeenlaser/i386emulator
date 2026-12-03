//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#include <thread>
#include <span>

#include "string_utils.hpp"

#include "kc_core.hpp"

#include "core/i386_core.hpp"
#include "hardware/i386_motherboard.hpp"
#include "hardware/i386_ram.hpp"
#include "hardware/i386_vga.hpp"
#include "hardware/i386_disk.hpp"

#include "core/rldemo_core.hpp"

using KalaHeaders::KalaString::HexToDec;
using KalaHeaders::KalaString::DecToHex;
using KalaHeaders::KalaString::StringToInt;

using KalaCLI::KalaCLICore;
using KalaCLI::COMMAND_PREFIX;

using i386::Core::i386Core;
using i386::Hardware::VirtualMotherboard;
using i386::Hardware::VirtualRAM;
using i386::Hardware::VirtualVGA;
using i386::Hardware::VirtualDisk;

using RaylibDemo::Core::RaylibDemoCore;

using std::string;
using std::string_view;
using std::vector;
using std::chrono::milliseconds;
using std::this_thread::sleep_for;
using std::span;

static constexpr string_view I386_EMULATOR_VERSION = "0.0.1";

//Max allowed bytes of hex data that can be read or written manually,
//prevents very large writes and reads that KalaCLI may struggle with
static constexpr u16 MAX_HEX_SIZE = 512;

enum class ReadWriteTarget
{
    MEMORY, //memory bus
    ROM,    //rom storage for bios
    RAM,    //virtual ram
    VGA,    //virtual vram
    DISK    //virtual disk
};

static string GetTargetName(ReadWriteTarget rwt)
{
    switch (rwt)
    {
    default:
    case ReadWriteTarget::MEMORY:
    {
        return "memory bus";
    }
    case ReadWriteTarget::ROM:
    {
        return "ROM";
    }
    case ReadWriteTarget::RAM:
    {
        return "RAM";
    }
    case ReadWriteTarget::VGA:
    {
        return "VGA";
    }
    case ReadWriteTarget::DISK:
    {
        return "disk";
    }
    }
}

static string VerifyWritableReadableCommand(const vector<string>& params)
{
    if (params.size() < 3)
    {
        return "ERROR: Too few arguments! This command requires a target action, address and value.";
    }
    if (params.size() > 3)
    {
        return "ERROR: Too many arguments! This command can only have a target action, address and value.";
    }

    return "";
}

static string VerifyRead(
    const vector<string>& params,
    ReadWriteTarget target)
{
    string targetStr = GetTargetName(target);

    auto read_target = [&targetStr](
        const ReadWriteTarget target,
        const u64 address,
        const u64 size) -> span<const u8>
        {
            switch (target)
            {
            default:
            case ReadWriteTarget::MEMORY:
            {
                return VirtualMotherboard::ReadMemory(
                    scast<u32>(address),
                    scast<u32>(size));
            }
            case ReadWriteTarget::ROM:
            {
                return VirtualMotherboard::ReadROM(
                    scast<u32>(address),
                    scast<u32>(size));
            }
            case ReadWriteTarget::RAM:
            {
                return VirtualRAM::Read(
                    scast<u32>(address),
                    scast<u32>(size));
            }
            case ReadWriteTarget::VGA:
            {
                targetStr = "VGA";

                return VirtualVGA::Read(
                    scast<u32>(address),
                    scast<u32>(size));
            }
            case ReadWriteTarget::DISK:
            {
                return VirtualDisk::Read(
                    address,
                    size);
            }
            }

            return {};
        };

    const bool isU32 = target != ReadWriteTarget::DISK;

    u32 address32{};
    u64 address64{};
    string err = isU32
        ? StringToInt(params[1], address32)
        : StringToInt(params[1], address64);
    if (!err.empty())
    {
        return "ERROR: Failed to read from " + targetStr + " because address was invalid! Reason: " + err;
    }

    u32 size32{};
    u64 size64{};
    err = isU32
        ? StringToInt(params[2], size32)
        : StringToInt(params[2], size64);
    if (!err.empty())
    {
        return "ERROR: Failed to read from " + targetStr + " because size was invalid! Reason: " + err;
    }

    if (size32 > MAX_HEX_SIZE
        || size64 > MAX_HEX_SIZE)
    {
        return "ERROR: Failed to read from " + targetStr + " because size was too big!";
    }

    span<const u8> result = read_target(
        target,
        (isU32 ? address32 : address64),
        (isU32 ? size32 : size64));

    if (result.empty())
    {
        return "ERROR: Failed to read from " + targetStr + " because read operation failed!";
    }

    string resultStr{};
    resultStr.reserve(result.size() * 2);

    for (const u8 byte : result)
    {
        string hex{};
        DecToHex(byte, hex, true);
        resultStr += hex;
    }

    KalaCLICore::AppendToPage(
        "Read result from " + targetStr + " - "
        "address: " + params[1] 
        + ", size: " + params[2] 
        + ", result: " + resultStr);

    return "";
}
static string VerifyWrite(
    const vector<string>& params,
    ReadWriteTarget target)
{
    string targetStr = GetTargetName(target);

    auto is_valid_hex = [](const string& value) -> bool
        {
            if (value.empty()
                || value.size() % 2 != 0
                || value.size() / 2 > MAX_HEX_SIZE)
            {
                return false;
            }

            for (const char c : value)
            {
                if (!((c >= '0' && c <= '9')
                    || (c >= 'A' && c <= 'F')
                    || (c >= 'a' && c <= 'f')))
                {
                    return false;
                }
            }

            return true;
        };

    auto write_to_target = [](
        ReadWriteTarget target,
        u64 address,
        span<const u8> data) -> void
        {
            switch (target)
            {
            default:
            case ReadWriteTarget::RAM:
            {
                VirtualRAM::Write(
                    scast<u32>(address),
                    data);

                return;
            }
            case ReadWriteTarget::VGA:
            {
                VirtualVGA::Write(
                    scast<u32>(address),
                    data);
                    
                return;
            }
            case ReadWriteTarget::DISK:
            {
                VirtualDisk::Write(
                    address,
                    data);
                    
                return;
            }
            }
        };

    const bool isU32 = target != ReadWriteTarget::DISK;

    u32 address32{};
    u64 address64{};
    string err = isU32 
        ? StringToInt(params[1], address32)
        : StringToInt(params[1], address64);
    if (!err.empty())
    {
        return "ERROR: Failed to write to " + targetStr + " because address was invalid! Reason: " + err;
    }

    if (!is_valid_hex(params[2]))
    {
        return
            "ERROR: Failed to write to " + targetStr + " because data "
            "is not a hexadecimal string or its size is invalid!";
    }

    string_view hex = params[2];

    vector<u8> data{};
    data.reserve(hex.size() / 2);

    for (size_t i = 0; i < hex.size(); i += 2)
    {
        u64 byte{};
        string err = HexToDec(
            hex.substr(i, 2),
            byte);
        if (!err.empty())
        {
            return "ERROR: Failed to write to " + targetStr + "! Reason: " + err;
        }

        data.push_back(scast<u8>(byte));
    }

    write_to_target(
        target,
        (isU32 ? address32 : address64),
        data);

    return "";
}

static void Command_Version(const vector<string>& _)
{
    KalaCLICore::AppendToPage("i386 emulator " + string(I386_EMULATOR_VERSION));
}

static void Command_Power_Actions(const vector<string>& params)
{
    if (params.size() < 1)
    {
        KalaCLICore::AppendToPage("ERROR: Too few arguments! This command requires a target action.");

        return;
    }
    if (params.size() > 1)
    {
        KalaCLICore::AppendToPage("ERROR: Too many arguments! This command can only have a target action.");

        return;
    }

    if (params[0] == "on")
    {
        string err = i386Core::PowerOn();
        if (!err.empty())
        {
            KalaCLICore::AppendToPage("ERROR: Failed to power on emulator! Reason: " + err);

            return;
        }

        RaylibDemoCore::Initialize();

        return;
    }
    else if (params[0] == "off")
    {
        if (RaylibDemoCore::IsInitialized()) RaylibDemoCore::Shutdown();
        i386Core::PowerOff();

        return;
    }

    KalaCLICore::AppendToPage("ERROR: Unknown target action, only 'on' and 'off' are currently supported.");
}

static void Command_ROM_Actions(const vector<string>& params)
{
    string err = VerifyWritableReadableCommand(params);
    if (!err.empty())
    {
        KalaCLICore::AppendToPage(err);
        return;
    }

    if (params[0] == "read")
    {
        err = VerifyRead(params, ReadWriteTarget::ROM);
        if (!err.empty()) KalaCLICore::AppendToPage(err);

        return;
    }

    KalaCLICore::AppendToPage("ERROR: Unknown target action, only 'read' is currently supported.");
}
static void Command_MemoryBus_Actions(const vector<string>& params)
{
    string err = VerifyWritableReadableCommand(params);
    if (!err.empty())
    {
        KalaCLICore::AppendToPage(err);
        return;
    }

    if (params[0] == "read")
    {
        err = VerifyRead(params, ReadWriteTarget::MEMORY);
        if (!err.empty()) KalaCLICore::AppendToPage(err);

        return;
    }
    else if (params[0] == "write")
    {
        err = VerifyWrite(params, ReadWriteTarget::MEMORY);
        if (!err.empty()) KalaCLICore::AppendToPage(err);

        return;
    }

    KalaCLICore::AppendToPage("ERROR: Unknown target action, only 'read' and 'write' are currently supported.");
}
static void Command_IOBus_Actions(const vector<string>& params)
{
    auto verify_io_read = [&params]() -> string
        {
            if (params.size() < 3)
            {
                return "ERROR: Too few arguments! This command requires a target action, port and size.";
            }
            if (params.size() > 3)
            {
                return "ERROR: Too many arguments! This command can only have a target action, port and size.";
            }

            u16 port{};
            u8 size{};

            string err = StringToInt(params[1], port);
            if (!err.empty())
            {
                return "ERROR: Failed to read from IO bus because port was invalid! Reason: " + err;
            }

            err = StringToInt(params[2], size);
            if (!err.empty())
            {
                return "ERROR: Failed to read from IO bus because size was invalid! Reason: " + err;
            }

            u32 result = VirtualMotherboard::ReadIO(
                port,
                size);

            string resultStr{};
            DecToHex(result, resultStr, true);

            KalaCLICore::AppendToPage(
                "Read result from IO bus - "
                "port: " + params[1] 
                + ", size: " + params[2] 
                + ", result: " + resultStr);

            return "";
        };

    auto verify_io_write = [&params]() -> string
        {
            if (params.size() < 4)
            {
                return "ERROR: Too few arguments! This command requires a target action, port, value and size.";
            }
            if (params.size() > 4)
            {
                return "ERROR: Too many arguments! This command can only have a target action, port, value and size.";
            }

            u16 port{};
            u32 value{};
            u8 size{};

            string err = StringToInt(params[1], port);
            if (!err.empty())
            {
                return "ERROR: Failed to write to IO bus because port was invalid! Reason: " + err;
            }

            err = StringToInt(params[2], value);
            if (!err.empty())
            {
                return "ERROR: Failed to write to IO bus because value was invalid! Reason: " + err;
            }

            err = StringToInt(params[3], size);
            if (!err.empty())
            {
                return "ERROR: Failed to write to IO bus because size was invalid! Reason: " + err;
            }

            VirtualMotherboard::WriteIO(
                port,
                value,
                size);

            return "";
        };

    if (params[0] == "read")
    {
        string err = verify_io_read();
        if (!err.empty()) KalaCLICore::AppendToPage(err);

        return;
    }
    else if (params[0] == "write")
    {
        string err = verify_io_write();
        if (!err.empty()) KalaCLICore::AppendToPage(err);

        return;
    }

    KalaCLICore::AppendToPage("ERROR: Unknown target action, only 'read' and 'write' are currently supported.");
}

static void Command_RAM_Actions(const vector<string>& params)
{
    string err = VerifyWritableReadableCommand(params);
    if (!err.empty())
    {
        KalaCLICore::AppendToPage(err);
        return;
    }

    if (params[0] == "read")
    {
        err = VerifyRead(params, ReadWriteTarget::RAM);
        if (!err.empty()) KalaCLICore::AppendToPage(err);

        return;
    }
    else if (params[0] == "write")
    {
        err = VerifyWrite(params, ReadWriteTarget::RAM);
        if (!err.empty()) KalaCLICore::AppendToPage(err);

        return;
    }

    KalaCLICore::AppendToPage("ERROR: Unknown target action, only 'read' and 'write' are currently supported.");
}
static void Command_VGA_Actions(const vector<string>& params)
{
    string err = VerifyWritableReadableCommand(params);
    if (!err.empty())
    {
        KalaCLICore::AppendToPage(err);
        return;
    }

    if (params[0] == "read")
    {
        err = VerifyRead(params, ReadWriteTarget::VGA);
        if (!err.empty()) KalaCLICore::AppendToPage(err);

        return;
    }
    else if (params[0] == "write")
    {
        err = VerifyWrite(params, ReadWriteTarget::VGA);
        if (!err.empty()) KalaCLICore::AppendToPage(err);

        return;
    }

    KalaCLICore::AppendToPage("ERROR: Unknown target action, only 'read' and 'write' are currently supported.");
}
static void Command_Disk_Actions(const vector<string>& params)
{
    string err = VerifyWritableReadableCommand(params);
    if (!err.empty())
    {
        KalaCLICore::AppendToPage(err);
        return;
    }

    if (params[0] == "read")
    {
        err = VerifyRead(params, ReadWriteTarget::DISK);
        if (!err.empty()) KalaCLICore::AppendToPage(err);

        return;
    }
    else if (params[0] == "write")
    {
        err = VerifyWrite(params, ReadWriteTarget::DISK);
        if (!err.empty()) KalaCLICore::AppendToPage(err);

        return;
    }

    KalaCLICore::AppendToPage("ERROR: Unknown target action, only 'read' and 'write' are currently supported.");
}

int main(int argc, char* argv[])
{
    //all commands require -- prefix
    KalaCLICore::SetPrefixlessInputAction([](string& _)
        {
            KalaCLICore::AppendToPage("ERROR: You must add the '" + string(COMMAND_PREFIX) + "' prefix to commands!");
        });

    KalaCLICore::AddCommand(
        {
            .allowInHeadlessMode = true,
            .primaryParam = "version",
            .description =
                "Prints current i386 emulator version.",
            .targetFunction = [](const vector<string>& params) { Command_Version(params); }
        });

    KalaCLICore::AddCommand(
        {
            .allowInHeadlessMode = false,
            .primaryParam = "power",
            .description =
                "Turn on the emulator with 'on', turn off the emulator with 'off'.",
            .targetFunction = [](const vector<string>& params) { Command_Power_Actions(params); }
        });

    KalaCLICore::AddCommand(
        {
            .allowInHeadlessMode = false,
            .primaryParam = "rom",
            .description =
                "Read (address and size) ROM data, ROM does not allow writing.",
            .targetFunction = [](const vector<string>& params) { Command_ROM_Actions(params); }
        });
    KalaCLICore::AddCommand(
        {
            .allowInHeadlessMode = false,
            .primaryParam = "membus",
            .description =
                "Read (address and size) and write (address and hex data) memory bus data.",
            .targetFunction = [](const vector<string>& params) { Command_MemoryBus_Actions(params); }
        });
    KalaCLICore::AddCommand(
        {
            .allowInHeadlessMode = false,
            .primaryParam = "iobus",
            .description =
                "Read (port and size) and write (port, value and size) IO bus data.",
            .targetFunction = [](const vector<string>& params) { Command_IOBus_Actions(params); }
        });
    KalaCLICore::AddCommand(
        {
            .allowInHeadlessMode = false,
            .primaryParam = "ram",
            .description =
                "Read (address and size) and write (address and hex data) RAM data.",
            .targetFunction = [](const vector<string>& params) { Command_RAM_Actions(params); }
        });
    KalaCLICore::AddCommand(
        {
            .allowInHeadlessMode = false,
            .primaryParam = "vga",
            .description =
                "Read (address and size) and write (address and hex data) VGA data.",
            .targetFunction = [](const vector<string>& params) { Command_VGA_Actions(params); }
        });
    KalaCLICore::AddCommand(
        {
            .allowInHeadlessMode = false,
            .primaryParam = "disk",
            .description =
                "Read (address and size) and write (address and hex data) disk data.",
            .targetFunction = [](const vector<string>& params) { Command_Disk_Actions(params); }
        });

    if (argc > 1)
    {
        string command{};
        for (int i = 1; i < argc; ++i)
        {
            if (i > 1) command += " ";
            command += argv[i];
        }

        KalaCLICore::SendCommand(command);

        //always exits if a command was passed, otherwise goes into cli mode
        exit(0);
    }

    KalaCLICore::SetConsoleWritesToPageState(true);
    KalaCLICore::SetWrapState(true);
    KalaCLICore::SetPageTitle("i386 emulator " + string(I386_EMULATOR_VERSION));

    KalaCLICore::AppendToPage(" ");
    KalaCLICore::AppendToPage("Type '" + string(COMMAND_PREFIX) + "help' to list all commands.");
    
    while(true)
    {
        if (RaylibDemoCore::IsInitialized()) RaylibDemoCore::Update();
        
        KalaCLICore::UpdateDisplayedContent();

        sleep_for(milliseconds(33)); //30 frames per second
    }

    return 0;
}