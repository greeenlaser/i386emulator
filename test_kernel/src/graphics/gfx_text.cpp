//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#include "graphics.hpp"
#include "kernel.hpp"
#include "hardware.hpp"

using Kernel::Core::VGA_TEXT_ADDRESS;
using Kernel::Core::VGA_GRAPHICS_ADDRESS;
using Kernel::Hardware::VGAMode;
using Kernel::Hardware::GetVGAMode;

static volatile u16* const vga_text = rcast<volatile u16*>(VGA_TEXT_ADDRESS);
static volatile u8* const vga_gfx = rcast<volatile u8*>(VGA_GRAPHICS_ADDRESS);

static bool Is16ColorMode() { return GetVGAMode() == VGAMode::TEXT_16_COLOR; }
static bool IsValidColor(const u8 color)
{ 
    return Is16ColorMode() ? color <= 0xF : true;
}

namespace Kernel::Graphics
{
    void DrawChar(
        const char text,
        const u32 x,
        const u32 y,
        const u8 color)
    {
        //invalid color in 16-color mode
        if (!IsValidColor(color)) return;

        if (Is16ColorMode())
        {
            if (x >= TEXT_SCREEN_WIDTH
                || y >= TEXT_SCREEN_HEIGHT)
            {
                //text is out of screen area
                return;
            }

            const u32 index = y * TEXT_SCREEN_WIDTH + x;
            const u8 textColor = GetCorrectTextColor(color, GetBackgroundColor());

            vga_text[index] = (textColor << 8) | scast<u8>(text);
        }
        else
        {
            //TODO: render text using bitmap font
        }
    }

    void DrawText(
        const char* text,
        const u32 x,
        const u32 y,
        const u8 color,
        TextOverflowMode textOverflowMode)
    {
        if (!text
            || !IsValidColor(color))
        {
            //no text or invalid color in 16-color mode
            return;
        }

        if (Is16ColorMode())
        {
            if (x >= TEXT_SCREEN_WIDTH
                || y >= TEXT_SCREEN_HEIGHT)
            {
                //text is out of screen area
                return;
            }

            const u32 availableWidth = TEXT_SCREEN_WIDTH - x;

            switch (textOverflowMode)
            {
            default:
            case TextOverflowMode::IGNORE:
            {
                for (u32 i = 0; i < availableWidth && text[i] != '\0'; i++)
                {
                    DrawChar(text[i], x + i, y, color);
                }
            }
            case TextOverflowMode::REMIND:
            {
                u32 length{};
                while (length < availableWidth && text[length] != '\0') length++;

                const bool exceedsWidth = text[length] != '\0';

                //reserve up to three character cells for dots
                const u32 dotCount = exceedsWidth
                    ? (availableWidth < 3 ? availableWidth : 3)
                    : 0;

                const u32 drawLength = length - dotCount;

                for (u32 i = 0; i < drawLength; i++)
                {
                    DrawChar(text[i], x + i, y, color);
                }

                for (u32 i = 0; i < dotCount; i++)
                {
                    DrawChar('.', x + drawLength + i, y, color);
                }
            }
            case TextOverflowMode::NEWLINE:
            {
                
            }
            }
        }
        else
        {
            //TODO: render text using bitmap font
        }
    }
}