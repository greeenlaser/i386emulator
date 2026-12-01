//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#include <thread>
#include <span>

#include "string_utils.hpp"

#include "kc_core.hpp"

#include "core/i386_core.hpp"
#include "hardware/i386_ram.hpp"
#include "hardware/i386_disk.hpp"

#include "core/rldemo_core.hpp"

using KalaHeaders::KalaString::HexToDec;
using KalaHeaders::KalaString::DecToHex;
using KalaHeaders::KalaString::StringToInt;

using KalaCLI::KalaCLICore;
using KalaCLI::COMMAND_PREFIX;

using i386::Core::i386Core;
using i386::Hardware::VirtualRAM;
using i386::Hardware::VirtualDisk;

using RaylibDemo::Core::RaylibDemoCore;

using std::string;
using std::string_view;
using std::vector;
using std::chrono::milliseconds;
using std::this_thread::sleep_for;
using std::span;

static constexpr string_view I386_EMULATOR_VERSION = "0.0.1";

//Max allowed bytes of hex data that can be written once via --ram write or --disk write
static constexpr u16 MAX_HEX_SIZE = 4096;

static bool IsValidHex(const string& value)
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
}

static void Command_Version(const vector<string>& _)
{
    KalaCLICore::AppendToPage("i386 emulator " + string(I386_EMULATOR_VERSION));
}

static void Command_Power_On_Emulator(const vector<string>& params)
{
    if (params.size() > 1)
    {
        KalaCLICore::AppendToPage("ERROR: Too many arguments! This command does not support any parameters.");

        return;
    }

    i386Core::PowerOn();
}
static void Command_Power_On_Emulator_And_Display(const vector<string>& params)
{
    if (params.size() > 1)
    {
        KalaCLICore::AppendToPage("ERROR: Too many arguments! This command does not support any parameters.");

        return;
    }

    i386Core::PowerOn();
    RaylibDemoCore::Initialize();
}
static void Command_Power_Off_Emulator(const vector<string>& params)
{
    if (params.size() > 1)
    {
        KalaCLICore::AppendToPage("ERROR: Too many arguments! This command does not support any parameters.");

        return;
    }

    if (RaylibDemoCore::IsInitialized()) RaylibDemoCore::Shutdown();
    i386Core::PowerOff();
}

static void Command_Display_On(const vector<string>& params)
{
    if (params.size() > 1)
    {
        KalaCLICore::AppendToPage("ERROR: Too many arguments! This command does not support any parameters.");

        return;
    }

    RaylibDemoCore::Initialize();
}
static void Command_Display_Off(const vector<string>& params)
{
    if (params.size() > 1)
    {
        KalaCLICore::AppendToPage("ERROR: Too many arguments! This command does not support any parameters.");

        return;
    }

    RaylibDemoCore::Shutdown();
}

static void Command_RAM_Actions(const vector<string>& params)
{
    if (params.size() < 3)
    {
        KalaCLICore::AppendToPage("ERROR: Too few arguments! This command requires a target action, address and value.");

        return;
    }
    if (params.size() > 3)
    {
        KalaCLICore::AppendToPage("ERROR: Too many arguments! This command can only have a target action, address and value.");

        return;
    }

    if (params[0] == "read")
    {
        u32 address{};
        string err = StringToInt(params[1], address);
        if (!err.empty())
        {
            KalaCLICore::AppendToPage("ERROR: Failed to read from RAM because second parameter (address) was invalid! Reason: " + err);
        
            return;
        }

        u32 size{};
        err = StringToInt(params[2], size);
        if (!err.empty())
        {
            KalaCLICore::AppendToPage("ERROR: Failed to read from RAM because third parameter (size) was invalid! Reason: " + err);
        
            return;
        }

        span<const u8> result = VirtualRAM::Read(
            address,
            size);

        if (result.empty())
        {
            KalaCLICore::AppendToPage("ERROR: Failed to read from RAM because read operation failed!");
        
            return;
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
            "Read result from RAM - "
            "address: " + params[1] 
            + ", size: " + params[2] 
            + ", result: " + resultStr);

        return;
    }
    else if (params[0] == "write")
    {
        u32 address{};
        string err = StringToInt(params[1], address);
        if (!err.empty())
        {
            KalaCLICore::AppendToPage(
                "ERROR: Failed to write to RAM because "
                "second parameter (address) was invalid! Reason: " + err);
        
            return;
        }

        if (!IsValidHex(params[2]))
        {
            KalaCLICore::AppendToPage(
                "ERROR: Failed to write to RAM because third parameter (data) "
                "is not a hexadecimal string or its size is invalid!");

            return;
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
                KalaCLICore::AppendToPage("ERROR: Failed to write to RAM! Reason: " + err);

                return;
            }

            data.push_back(scast<u8>(byte));
        }

        VirtualRAM::Write(
            address,
            data);

        return;
    }

    KalaCLICore::AppendToPage("ERROR: Unknown target action, only 'read' and 'write' are currently supported.");
}
static void Command_Disk_Actions(const vector<string>& params)
{
    if (params.size() < 3)
    {
        KalaCLICore::AppendToPage("ERROR: Too few arguments! This command requires a target action, address and value.");

        return;
    }
    if (params.size() > 3)
    {
        KalaCLICore::AppendToPage("ERROR: Too many arguments! This command can only have a target action, address and value.");

        return;
    }

    if (params[0] == "read")
    {
        u64 address{};
        string err = StringToInt(params[1], address);
        if (!err.empty())
        {
            KalaCLICore::AppendToPage("ERROR: Failed to read from disk because second parameter (address) was invalid! Reason: " + err);
        
            return;
        }

        u64 size{};
        err = StringToInt(params[2], size);
        if (!err.empty())
        {
            KalaCLICore::AppendToPage("ERROR: Failed to read from disk because third parameter (size) was invalid! Reason: " + err);
        
            return;
        }

        span<const u8> result = VirtualDisk::Read(
            address,
            size);

        if (result.empty())
        {
            KalaCLICore::AppendToPage("ERROR: Failed to read from disk because read operation failed!");
        
            return;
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
            "Read result from disk - "
            "address: " + params[1] 
            + ", size: " + params[2] 
            + ", result: " + resultStr);

        return;
    }
    else if (params[0] == "write")
    {
        u64 address{};
        string err = StringToInt(params[1], address);
        if (!err.empty())
        {
            KalaCLICore::AppendToPage(
                "ERROR: Failed to write to disk because "
                "second parameter (address) was invalid! Reason: " + err);
        
            return;
        }

        if (!IsValidHex(params[2]))
        {
            KalaCLICore::AppendToPage(
                "ERROR: Failed to write to disk because third parameter (data) "
                "is not a hexadecimal string or its size is invalid!");

            return;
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
                KalaCLICore::AppendToPage("ERROR: Failed to write to disk! Reason: " + err);

                return;
            }

            data.push_back(scast<u8>(byte));
        }

        VirtualDisk::Write(
            address,
            data);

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
            .allowInHeadlessMode = true,
            .primaryParam = "power-on",
            .description =
                "Turn on the emulator.",
            .targetFunction = [](const vector<string>& params) { Command_Power_On_Emulator(params); }
        });
    KalaCLICore::AddCommand(
        {
            .allowInHeadlessMode = true,
            .primaryParam = "pd-on",
            .description =
                "Turn on the emulator and the display.",
            .targetFunction = [](const vector<string>& params) { Command_Power_On_Emulator_And_Display(params); }
        });
    KalaCLICore::AddCommand(
        {
            .allowInHeadlessMode = true,
            .primaryParam = "power-off",
            .description =
                "Turn off the emulator.",
            .targetFunction = [](const vector<string>& params) { Command_Power_Off_Emulator(params); }
        });

    KalaCLICore::AddCommand(
        {
            .allowInHeadlessMode = true,
            .primaryParam = "display-on",
            .description =
                "Turn on the emulator display.",
            .targetFunction = [](const vector<string>& params) { Command_Display_On(params); }
        });
    KalaCLICore::AddCommand(
        {
            .allowInHeadlessMode = true,
            .primaryParam = "display-off",
            .description =
                "Turn off the emulator display.",
            .targetFunction = [](const vector<string>& params) { Command_Display_Off(params); }
        });

    KalaCLICore::AddCommand(
        {
            .allowInHeadlessMode = true,
            .primaryParam = "ram",
            .description =
                "Various RAM related actions. Currently supports read (address and size) and write (address and hex data).",
            .targetFunction = [](const vector<string>& params) { Command_RAM_Actions(params); }
        });
    KalaCLICore::AddCommand(
        {
            .allowInHeadlessMode = true,
            .primaryParam = "disk",
            .description =
                "Various disk related actions. Currently supports read (address and size) and write (address and hex data).",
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