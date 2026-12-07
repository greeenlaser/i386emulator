//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#pragma once

#include "std/math.hpp"
#include "std/string.hpp"

namespace Kernel::Graphics
{
    using Kernel::std::ivec;
    using Kernel::std::string;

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
        //clip text at the right edge of screen
        IGNORE,
        //clip text and replace the last three characters with dots
        REMIND,
        //move words that don't fit to the next row,
        //starts next row at the start of text pos
        NEWLINE,
        //move words that don't fit to the next row,
        //starts next row at the left edge
        NEWLINE_NO_PRESERVE_HORIZONTAL
    };

    //Get the right color value, useful in DrawChar and DrawText
    KNODISCARD
    u8 GetCorrectTextColor(
        const u8 foreground,
        const u8 background = COLOR_BLACK);

    //Clear the screen with default color, erases all text and shapes
    void ClearScreen();

    //Returns the active background color if in 16-color mode,
    //only supported in 16-color text mode
    KNODISCARD
    u8 GetBackgroundColor();
    //Sets background color without modifying existing text,
    //only supported in 16-color text mode
    void SetBackgroundColor(const u8 color);

    //Returns whether the text cursor is visible
    KNODISCARD
    bool IsCursorVisible();
    //Enables or disables the text cursor
    void SetCursorVisibility(const bool newValue);

    //Returns the current text cursor position
    KNODISCARD
    ivec GetCursorPos();
    //Sets the text cursor position
    void SetCursorPos(const ivec newValue);

    //Returns the widest line in x and the total row count in y,
    //does not count for automatic text wrapping
    KNODISCARD
    ivec GetTextSize(const char* text);

    //Returns the top-left position of a text block centered
    //horizontally and vertically within the screen.
    //If a dimention exceeds the screen bounds,
    //its corresponding position is set to zero
    KNODISCARD
    ivec GetTextCenter(const ivec size);

    //Draw a single raw CP437 character at the chosen position,
    //set updateCursorPos to true to set the cursor pos to this char pos
    void DrawChar(
        const u8 text,
        const ivec pos = {},
        const u8 color = COLOR_LIGHT_GRAY,
        const bool updateCursorPos = false);

    //Draw a single unicode character at the chosen position,
    //set updateCursorPos to true to set the cursor pos to this char pos
    void DrawChar(
        const char* text,
        const ivec pos = {},
        const u8 color = COLOR_LIGHT_GRAY,
        const bool updateCursorPos = false);

    //Draw any text length to chosen position with optional text overflow mode,
    //set updateCursorPos to true to set the cursor pos to the end of this text
    void DrawText(
        const char* text,
        const ivec pos = {},
        const u8 color = COLOR_LIGHT_GRAY,
        const bool updateCursorPos = true,
        const TextOverflowMode textOverflowMode = TextOverflowMode::IGNORE);
    //Draw any text length to chosen position with optional text overflow mode,
    //set updateCursorPos to true to set the cursor pos to the end of this text
    void DrawText(
        const string& text,
        const ivec pos = {},
        const u8 color = COLOR_LIGHT_GRAY,
        const bool updateCursorPos = true,
        const TextOverflowMode textOverflowMode = TextOverflowMode::IGNORE);
}