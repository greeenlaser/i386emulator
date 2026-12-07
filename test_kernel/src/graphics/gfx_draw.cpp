//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#include "graphics.hpp"
#include "kernel.hpp"
#include "hardware.hpp"

using Kernel::Hardware::VGA_TEXT_ADDRESS;
using Kernel::Hardware::VGA_GRAPHICS_ADDRESS;
using Kernel::Hardware::VGAMode;
using Kernel::Hardware::GetVGAMode;

static volatile u16* const vga_text = rcast<volatile u16*>(VGA_TEXT_ADDRESS);
static volatile u8* const vga_gfx = rcast<volatile u8*>(VGA_GRAPHICS_ADDRESS);

static u8 current16ColorModeBackgroundColor = Kernel::Graphics::DEFAULT_16_COLOR_MODE_BACKGROUND_COLOR;

static bool Is16ColorMode() { return GetVGAMode() == VGAMode::TEXT_16_COLOR; }

namespace Kernel::Graphics
{
    u8 GetCorrectTextColor(
        const u8 foreground,
        const u8 background)
    {
        if (foreground > 0xF
            || background > 0x7)
        {
            return COLOR_LIGHT_GRAY;
        }

        return (background << 4) | foreground;
    }

    void ClearScreen()
    {
        if (Is16ColorMode())
        {
            current16ColorModeBackgroundColor = DEFAULT_16_COLOR_MODE_BACKGROUND_COLOR;

            const u8 color = GetCorrectTextColor(
                DEFAULT_16_COLOR_MODE_TEXT_COLOR,
                current16ColorModeBackgroundColor);

            for (u32 i = 0; i < TEXT_SCREEN_AREA; i++)
            {
                vga_text[i] = (color << 8) | ' ';
            }
        }
        else
        {
            for (u32 i = 0; i < GFX_SCREEN_AREA; i++)
            {
                vga_gfx[i] = COLOR_BLACK;
            }
        }
    }

    u8 GetBackgroundColor()
    {
        //cannot get background color in 256-color mode
        if (!Is16ColorMode()) return 0;

        return current16ColorModeBackgroundColor;
    }
    void SetBackgroundColor(const u8 color)
    {
        if (!Is16ColorMode())
        {
            KPANIC(
                "COLOR ERROR",
                "Cannot call in 256-color mode!");
        }
        if (color > 0x7)
        {
            KPANIC(
                "COLOR ERROR",
                "Color was invalid in 16-color mode!");
        }

        for (u32 i = 0; i < TEXT_SCREEN_AREA; i++)
        {
            vga_text[i] = (vga_text[i] & 0x8FFF) | (color << 12);
        }

        current16ColorModeBackgroundColor = color;
    }
}