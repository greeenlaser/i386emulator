//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#include <thread>

#include "kc_core.hpp"

#include "core/i386_core.hpp"

#include "core/rldemo_core.hpp"

using KalaCLI::KalaCLICore;
using KalaCLI::COMMAND_PREFIX;

using i386::Core::i386Core;

using RaylibDemo::Core::RaylibDemoCore;

using std::string;
using std::string_view;
using std::vector;
using std::chrono::milliseconds;
using std::this_thread::sleep_for;

static constexpr string_view I386_EMULATOR_VERSION = "0.0.1";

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