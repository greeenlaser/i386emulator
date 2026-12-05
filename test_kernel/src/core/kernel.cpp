//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#include "kernel.hpp"

#if defined(KMSVC)
#include <intrin.h>
#endif

#include "std/vec.hpp"
#include "std/string.hpp"
#include "graphics.hpp"
#include "hardware.hpp"

using Kernel::std::ivec;
using Kernel::std::GetSize;
using Kernel::std::ToString;
using Kernel::std::Insert;
using Kernel::Graphics::COLOR_WHITE;
using Kernel::Graphics::COLOR_BLUE;
using Kernel::Graphics::COLOR_YELLOW;
using Kernel::Graphics::COLOR_LIGHT_GRAY;
using Kernel::Graphics::ClearScreen;
using Kernel::Graphics::SetBackgroundColor;
using Kernel::Graphics::TextOverflowMode;
using Kernel::Graphics::SetCursorVisibility;
using Kernel::Graphics::GetTextSize;
using Kernel::Graphics::GetTextCenter;
using Kernel::Graphics::DrawChar;
using Kernel::Graphics::DrawText;
using Kernel::Hardware::hardwareInfo;
using Kernel::Hardware::VGAMode;
using Kernel::Hardware::SetVGAMode;
using Kernel::Hardware::GetExtendedMemory;

static void Draw16ColorBorder()
{
    static constexpr u8 char_corner_top_left     = 0xDA;
    static constexpr u8 char_corner_top_right    = 0xBF;
    static constexpr u8 char_corner_bottom_left  = 0xC0;
    static constexpr u8 char_corner_bottom_right = 0xD9;
    static constexpr u8 char_horizontal_bar      = 0xC4;
    static constexpr u8 char_vertical_bar        = 0xB3;

    for (int x = 0; x < 80; x++)
    {
        for (int y = 0; y < 25; y++)
        {
            const ivec currPos = { x, y };

            if (x == 0 && y == 0) DrawChar(char_corner_top_left, currPos, COLOR_YELLOW);
            else if (x == 79 && y == 0) DrawChar(char_corner_top_right, currPos, COLOR_YELLOW);
            else if (x == 0 && y == 24) DrawChar(char_corner_bottom_left, currPos, COLOR_YELLOW);
            else if (x == 79 && y == 24) DrawChar(char_corner_bottom_right, currPos, COLOR_YELLOW);

            else if (x > 0 && x < 79
                && (y == 0 || y == 24))
            {
                DrawChar(char_horizontal_bar, currPos, COLOR_YELLOW);
            }
            else if (x == 0 || x == 79
                && (y > 0 && y < 24))
            {
                DrawChar(char_vertical_bar, currPos, COLOR_YELLOW);
            }
        }
    }
}

namespace Kernel::Core
{
    extern "C" void KernelMain(const HardwareInfo* hwinfo)
    {
        hardwareInfo = hwinfo;

        SetCursorVisibility(false);
        SetBackgroundColor(COLOR_BLUE);
        Draw16ColorBorder();

        char buffer[64];
        buffer[0] = '\0';

        Insert(buffer, sizeof(buffer), "Extended memory: ", 0);

        const u32 length = GetSize(buffer);
        
        ToString(
            GetExtendedMemory(),
            buffer + length,
            sizeof(buffer) - length);

        DrawText(
            buffer,
            { 3, 2 },
            COLOR_LIGHT_GRAY);
    }

    void KernelPanic(
        const char* title,
        const char* description,
        const char* function,
        const char* file,
        const u32 line)
    {
        //disable interrupts
#if defined(KMSVC)
        _disable();
#else
        asm volatile("cli" ::: "memory");
#endif

        SetVGAMode(VGAMode::TEXT_16_COLOR);

        ClearScreen();
        SetBackgroundColor(COLOR_BLUE);
        SetCursorVisibility(false);

        auto draw_centered = [](
            const char* text,
            const i32 y,
            const u8 color,
            bool newLine = false) -> void
            {
                const i32 x = GetTextCenter(GetTextSize(text)).x;

                DrawText(
                    text,
                    { x, y },
                    color,
                    false,
                    newLine 
                        ? TextOverflowMode::NEWLINE 
                        : TextOverflowMode::IGNORE);
            };

        draw_centered("!!! KERNEL PANIC !!!", 1, COLOR_WHITE);
        draw_centered(title, 3, COLOR_YELLOW);

        char descBuffer[512];
        descBuffer[0] = '\0';

        auto append = [&descBuffer](const char* text) -> void
            {
                if (!text || !text[0]) return;

                const u32 length = GetSize(descBuffer);
                if (GetSize(text) >= sizeof(descBuffer) - length) return;
                Insert(descBuffer, sizeof(descBuffer), text, length);
            };

        append(description);

        if (function
            && function[0])
        {
            append("\n\nFunction: ");
            append(function);
        }
        if (file
            && file[0])
        {
            append("\nFile: ");
            append(file);
        }
        if (line)
        {
            char lineText[11];
            ToString(line, lineText, sizeof(lineText));

            append("\nLine: ");
            append(lineText);
        }

        draw_centered(descBuffer, 5, COLOR_LIGHT_GRAY, true);

        //halt CPU permanently
        for (;;)
        {
#if defined(KMSVC)
            __halt();
#else
            asm volatile("hlt" ::: "memory");
#endif
        }
    }
}