//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#pragma once

#include "macros.hpp"

namespace Kernel::Graphics
{
    //
    // SCREEN
    //

    static constexpr u32 TEXT_SCREEN_WIDTH = 80;
    static constexpr u32 TEXT_SCREEN_HEIGHT = 25;
    static constexpr u32 TEXT_SCREEN_AREA = 
        TEXT_SCREEN_WIDTH 
        * TEXT_SCREEN_HEIGHT;

    static constexpr u32 GFX_SCREEN_WIDTH = 320;
    static constexpr u32 GFX_SCREEN_HEIGHT = 200;
    static constexpr u32 GFX_SCREEN_AREA = 
        GFX_SCREEN_WIDTH 
        * GFX_SCREEN_HEIGHT;

    //
    // VGA TEXT MODE COLORS
    //

    static constexpr u8 COLOR_BLACK         = 0x0;
    static constexpr u8 COLOR_BLUE          = 0x1;
    static constexpr u8 COLOR_GREEN         = 0x2;
    static constexpr u8 COLOR_CYAN          = 0x3;
    static constexpr u8 COLOR_RED           = 0x4;
    static constexpr u8 COLOR_MAGENTA       = 0x5;
    static constexpr u8 COLOR_BROWN         = 0x6;
    static constexpr u8 COLOR_LIGHT_GRAY    = 0x7;
    static constexpr u8 COLOR_DARK_GRAY     = 0x8;
    static constexpr u8 COLOR_LIGHT_BLUE    = 0x9;
    static constexpr u8 COLOR_LIGHT_GREEN   = 0xA;
    static constexpr u8 COLOR_LIGHT_CYAN    = 0xB;
    static constexpr u8 COLOR_LIGHT_RED     = 0xC;
    static constexpr u8 COLOR_LIGHT_MAGENTA = 0xD;
    static constexpr u8 COLOR_YELLOW        = 0xE;
    static constexpr u8 COLOR_WHITE         = 0xF;

    static constexpr u8 COLOR_GRAY_0 = COLOR_BLACK;      //black
    static constexpr u8 COLOR_GRAY_1 = COLOR_DARK_GRAY;  //dark gray
    static constexpr u8 COLOR_GRAY_2 = COLOR_LIGHT_GRAY; //light gray
    static constexpr u8 COLOR_GRAY_3 = COLOR_WHITE;      //white

    static constexpr u8 DEFAULT_16_COLOR_MODE_TEXT_COLOR = COLOR_LIGHT_GRAY;
    static constexpr u8 DEFAULT_16_COLOR_MODE_BACKGROUND_COLOR = COLOR_BLACK;

    enum class TextOverflowMode
    {
        IGNORE, //clip text at the right edge of screen
        REMIND, //clip text and replace the last three characters with dots
        NEWLINE //move words that don't fit to the next row
    };

    //Get the right color value, useful in DrawChar and DrawText
    u8 GetCorrectTextColor(
        u8 foreground,
        u8 background = COLOR_BLACK);

    //Clear the screen with default color, erases all text and shapes
    void ClearScreen();

    //Returns the active background color if in 16-color mode,
    //not supported in 256-color mode
    u8 GetBackgroundColor();
    //Sets background color without modifying existing text,
    //only supported in 16-color text mode
    void SetBackgroundColor(const u8 color);

    //Draw a single character at the chosen position
    void DrawChar(
        const char text,
        const u32 x,
        const u32 y,
        const u8 color = COLOR_LIGHT_GRAY);

    //Draw any text length to chosen position with optional text overflow mode
    void DrawText(
        const char* text,
        const u32 x,
        const u32 y,
        const u8 color = COLOR_LIGHT_GRAY,
        TextOverflowMode textOverflowMode = TextOverflowMode::IGNORE);
}