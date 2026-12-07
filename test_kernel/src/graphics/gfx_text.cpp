//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#include "graphics.hpp"
#include "kernel.hpp"
#include "hardware.hpp"
#include "std/string.hpp"

using Kernel::std::ivec;
using Kernel::std::ConvertUTF8ToCP437;
using Kernel::Hardware::VGA_TEXT_ADDRESS;
using Kernel::Hardware::VGA_GRAPHICS_ADDRESS;
using Kernel::Hardware::VGA_CRTC_INDEX_PORT;
using Kernel::Hardware::VGA_CRTC_DATA_PORT;
using Kernel::Hardware::VGA_CURSOR_SHAPE_START;
using Kernel::Hardware::VGA_CURSOR_POS_HIGH;
using Kernel::Hardware::VGA_CURSOR_POS_LOW;
using Kernel::Hardware::VGA_CURSOR_DISABLE_VISIBLE_BIT;
using Kernel::Hardware::VGAMode;
using Kernel::Hardware::GetVGAMode;
using Kernel::Hardware::ReadIO;
using Kernel::Hardware::WriteIO;

static volatile u16* const vga_text = rcast<volatile u16*>(VGA_TEXT_ADDRESS);
static volatile u8* const vga_gfx = rcast<volatile u8*>(VGA_GRAPHICS_ADDRESS);

static bool cursorState{};
static ivec cursorPos{};

static bool Is16ColorMode() { return GetVGAMode() == VGAMode::TEXT_16_COLOR; }
static bool IsValidColor(const u8 color)
{ 
    return Is16ColorMode() ? color <= 0xF : true;
}

namespace Kernel::Graphics
{
    bool IsCursorVisible() { return cursorState; }
    void SetCursorVisibility(const bool newValue)
    {
        if (Is16ColorMode())
        {
            //select cursor shape start register
            WriteIO(VGA_CRTC_INDEX_PORT, VGA_CURSOR_SHAPE_START, 1);

            //read existing register value
            u8 value = scast<u8>(ReadIO(VGA_CRTC_DATA_PORT, 1));

            //update visibility bit without modifying cursor shape
            if (newValue) value &= ~VGA_CURSOR_DISABLE_VISIBLE_BIT;
            else value |= VGA_CURSOR_DISABLE_VISIBLE_BIT;

            //write updated register value
            WriteIO(VGA_CRTC_DATA_PORT, value, 1);
        }
        else
        {
            //TODO: set cursor state using bitmap font
        }

        cursorState = newValue;
    }

    ivec GetCursorPos() { return cursorPos; }
    void SetCursorPos(const ivec pos)
    {
        if (pos.x < 0
            || pos.y < 0)
        {
            KPANIC(
                "CURSOR ERROR",
                "Position was below allowed range!");
        }

        const ivec maxPos = Is16ColorMode()
            ? ivec{ scast<i32>(TEXT_SCREEN_WIDTH), scast<i32>(TEXT_SCREEN_HEIGHT) }
            : ivec{ scast<i32>(GFX_SCREEN_WIDTH), scast<i32>(GFX_SCREEN_HEIGHT) };

        if (pos.x >= maxPos.x
            || pos.y >= maxPos.y)
        {
            KPANIC(
                "CURSOR ERROR",
                "Position was above allowed range!");
        }
        
        cursorPos = pos;

        if (Is16ColorMode())
        {
            const u16 index = scast<u16>(pos.y * TEXT_SCREEN_WIDTH + pos.x);

            //write high byte
            WriteIO(VGA_CRTC_INDEX_PORT, VGA_CURSOR_POS_HIGH, 1);
            WriteIO(VGA_CRTC_DATA_PORT, (index >> 8) & 0xFF, 1);

            //write low byte
            WriteIO(VGA_CRTC_INDEX_PORT, VGA_CURSOR_POS_LOW, 1);
            WriteIO(VGA_CRTC_DATA_PORT, index & 0xFF, 1);
        }
        else
        {
            //no need to draw cursor if its not visible
            if (!cursorState) return;

            //TODO: set cursor pos using bitmap font
        }
    }

    ivec GetTextSize(const char* text)
    {
        if (!text || !text[0]) return {};

        ivec size{ 0, 1 };
        i32 lineLength{};

        for (u32 i = 0; text[i] != '\0'; i++)
        {
            if (text[i] == '\n')
            {
                lineLength = 0;
                size.y++;
                continue;
            }

            lineLength++;

            if (lineLength > size.x) size.x = lineLength;
        }

        return size;
    }

    ivec GetTextCenter(const ivec size)
    {
        return
        {
            size.x < TEXT_SCREEN_WIDTH
                ? scast<i32>((TEXT_SCREEN_WIDTH - size.x) / 2)
                : 0,
            size.y < TEXT_SCREEN_HEIGHT
                ? scast<i32>((TEXT_SCREEN_HEIGHT - size.y) / 2)
                : 0
        };
    }

    void DrawChar(
        const u8 text,
        const ivec pos,
        const u8 color,
        const bool updateCursorPos)
    {
        if (pos.x < 0
            || pos.y < 0)
        {
            KPANIC(
                "TEXT ERROR",
                "Position was below allowed range!");
        }

        const ivec maxPos = Is16ColorMode()
            ? ivec{ scast<i32>(TEXT_SCREEN_WIDTH), scast<i32>(TEXT_SCREEN_HEIGHT) }
            : ivec{ scast<i32>(GFX_SCREEN_WIDTH), scast<i32>(GFX_SCREEN_HEIGHT) };

        if (pos.x >= maxPos.x
            || pos.y >= maxPos.y)
        {
            KPANIC(
                "TEXT ERROR",
                "Position was above allowed range!");
        }

        if (!IsValidColor(color))
        {
            KPANIC(
                "TEXT ERROR",
                "Color was invalid in 16-color mode!");
        }

        if (Is16ColorMode())
        {
            const u32 index = pos.y * TEXT_SCREEN_WIDTH + pos.x;
            const u8 textColor = GetCorrectTextColor(color, GetBackgroundColor());

            vga_text[index] = (textColor << 8) | text;

            if (updateCursorPos) SetCursorPos(pos);
        }
        else
        {
            //TODO: render text using bitmap font
        }
    }
    void DrawChar(
        const char* text,
        const ivec pos,
        const u8 color,
        const bool updateCursorPos)
    {
        if (!text || text[0] == '\0')
        {
            KPANIC(
                "TEXT ERROR",
                "Text was invalid!");
        }

        char convertedText[2]{};

        ConvertUTF8ToCP437(
            text,
            convertedText,
            2);

        DrawChar(
            scast<u8>(convertedText[0]),
            pos,
            color,
            updateCursorPos);
    }

    void DrawText(
        const char* text,
        const ivec pos,
        const u8 color,
        const bool updateCursorPos,
        const TextOverflowMode textOverflowMode)
    {
        if (pos.x < 0
            || pos.y < 0)
        {
            KPANIC(
                "TEXT ERROR",
                "Position was below allowed range!");
        }

        const ivec maxPos = Is16ColorMode()
            ? ivec{ scast<i32>(TEXT_SCREEN_WIDTH), scast<i32>(TEXT_SCREEN_HEIGHT) }
            : ivec{ scast<i32>(GFX_SCREEN_WIDTH), scast<i32>(GFX_SCREEN_HEIGHT) };

        if (pos.x >= maxPos.x
            || pos.y >= maxPos.y)
        {
            KPANIC(
                "TEXT ERROR",
                "Position was above allowed range!");
        }

        if (!text || text[0] == '\0')
        {
            KPANIC(
                "TEXT ERROR",
                "Text was invalid!");
        }

        if (!IsValidColor(color))
        {
            KPANIC(
                "TEXT ERROR",
                "Color was invalid in 16-color mode!");
        }

        if (Is16ColorMode())
        {
            auto draw_char = [&color](const u8 character, const ivec charPos) -> void
                {
                    DrawChar(
                        character,
                        charPos,
                        color,
                        false);
                };

            const u32 availableWidth = TEXT_SCREEN_WIDTH - pos.x;

            ivec endPos = pos;
            bool hasDrawnText{};

            switch (textOverflowMode)
            {
            default:
            case TextOverflowMode::IGNORE:
            {
                u32 i{};

                for (; i < availableWidth && text[i] != '\0'; i++)
                {
                    draw_char(
                        text[i],
                        {pos.x + scast<i32>(i), pos.y});
                }

                if (i > 0)
                {
                    endPos = { pos.x + scast<i32>(i - 1), pos.y };
                    hasDrawnText = true;
                }

                break;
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
                    draw_char(
                        text[i],
                        {pos.x + scast<i32>(i), pos.y});
                }

                for (u32 i = 0; i < dotCount; i++)
                {
                    draw_char(
                        '.',
                        {pos.x + scast<i32>(drawLength + i), pos.y});
                }

                if (drawLength + dotCount > 0)
                {
                    endPos =
                    {
                        pos.x + scast<i32>(drawLength + dotCount - 1),
                        pos.y
                    };

                    hasDrawnText = true;
                }

                break;
            }
            case TextOverflowMode::NEWLINE:
            case TextOverflowMode::NEWLINE_NO_PRESERVE_HORIZONTAL:
            {
                u32 currentX = pos.x;
                u32 currentY = pos.y;
                u32 rowStartX = pos.x;

                for (u32 i = 0; text[i] != '\0';)
                {
                    if (currentY >= TEXT_SCREEN_HEIGHT) break;

                    //newline
                    if (text[i] == '\n')
                    {
                        rowStartX = (textOverflowMode == TextOverflowMode::NEWLINE)
                            ? pos.x
                            : 0;

                        currentX = rowStartX;
                        currentY++;
                        i++;
                        
                        continue;
                    }

                    //calculate the length of the next word
                    u32 wordLength{};
                    while (text[i + wordLength] != '\0'
                        && text[i + wordLength] != ' '
                        && text[i + wordLength] != '\n')
                    {
                        wordLength++;
                    }

                    //move word to next row if it fits better there
                    if (wordLength > TEXT_SCREEN_WIDTH - currentX
                        && currentX != rowStartX)
                    {
                        rowStartX = (textOverflowMode == TextOverflowMode::NEWLINE)
                            ? pos.x
                            : 0;

                        currentX = rowStartX;
                        currentY++;
                    }

                    //draw word, splitting it if it exceeds the full row width
                    for (u32 j = 0; j < wordLength; j++)
                    {
                        if (currentX >= TEXT_SCREEN_WIDTH)
                        {
                            rowStartX = (textOverflowMode == TextOverflowMode::NEWLINE)
                                ? pos.x
                                : 0;
                                
                            currentX = rowStartX;
                            currentY++;
                        }

                        if (currentY >= TEXT_SCREEN_HEIGHT) break;

                        endPos = { scast<i32>(currentX), scast<i32>(currentY) };

                        draw_char(
                            text[i + j],
                            endPos);

                        currentX++;
                        hasDrawnText = true;
                    }

                    i += wordLength;

                    //draw separating space if there is room
                    if (text[i] == ' ')
                    {
                        if (currentX < TEXT_SCREEN_WIDTH
                            && currentY < TEXT_SCREEN_HEIGHT)
                        {
                            endPos = { scast<i32>(currentX), scast<i32>(currentY) };

                            draw_char(
                                ' ',
                                endPos);

                            currentX++;
                            hasDrawnText = true;
                        }

                        i++;
                    }
                }

                break;
            }
            }

            if (updateCursorPos
                && hasDrawnText)
            {
                const ivec currPos = GetCursorPos();

                if (currPos.x != endPos.x
                    || currPos.y != endPos.y)
                {
                    SetCursorPos(endPos);
                }
            }
        }
        else
        {
            //TODO: render text using bitmap font
        }
    }
    void DrawText(
        const string& text,
        const ivec pos,
        const u8 color,
        const bool updateCursorPos,
        const TextOverflowMode textOverflowMode)
    {
        DrawText(
            text.GetData(),
            pos,
            color,
            updateCursorPos,
            textOverflowMode);
    }
}