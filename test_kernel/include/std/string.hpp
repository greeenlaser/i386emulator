//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#pragma once

#include <stddef.h>

#include "macros.hpp"
#include "std/memory.hpp"

namespace Kernel::std
{
    struct string
    {
        char* data;
        size_t size;
        size_t capacity;
        size_t maxSize;
    };

    //Returns the total number of bytes in the string,
    //including newline characters but excluding the null terminator
    KNODISCARD
    size_t GetSize(const char* text);

    //Converts a numeric value into a null-terminated string.
    //Integers are converted without rounding,
    //floats are rounded to 6 decimal places,
    //doubles are rounded to 16 decimal places
    template<IsNumber T>
    void ToString(
        const T value,
        char* buffer,
        const u32 bufferSize);

    //Inserts text at the specified byte index,
    //shifting existing text forward within the buffer capacity
    void Insert(
        char* buffer,
        const u32 bufferSize,
        const char* text,
        const u32 index);

    //Converts UTF8 text to null-terminated CP437 text,
    //caller must provide output buffer and its capacity
    void ConvertUTF8ToCP437(
        const char* text,
        char* output,
        const u32 outputCapacity);

    /*
    // Source must not alias the destination allocation for insert/append.
    KNODISCARD
    Result string_insert_bytes(
        string* str, 
        size_t pos, 
        const char* value, 
        size_t byteCount)
    {
        if (byteCount == 0) return Result::SUCCESS;
        if (str == NULL || value == NULL) return Result::EMPTY_ARGUMENT;
        if (pos > str->size) return Result::OUT_OF_BOUNDS;
        if (str->size == SIZE_MAX 
            || byteCount > SIZE_MAX - str->size - 1)
        {
            return Result::OVERFLOW;
        }

        size_t newSize = str->size + byteCount;

        if (str->maxSize != 0 
            && newSize > str->maxSize)
        {
            return Result::OUT_OF_BOUNDS;
        }

        size_t allocatedCapacity = str->data ? str->capacity + 1 : 0;

        void* data = str->data;

        Result result = Grow(&data, &allocatedCapacity, newSize + 1);
        if (result != Result::SUCCESS) return result;

        str->data = scast<char*>(data);
        str->capacity = allocatedCapacity - 1;

        Move(str->data + pos + byteCount, str->data + pos, str->size - pos);
        Copy(str->data + pos, value, byteCount);

        str->size = newSize;
        str->data[newSize] = '\0';

        return Result::SUCCESS;
    }
    KNODISCARD
    Result string_insert(string* str, size_t pos, const char* value)
    {
        if (!value) return Result::EMPTY_ARGUMENT;
        return string_insert_bytes(str, pos, value, StringLength(value));
    }
    KNODISCARD
    Result string_append_bytes(
        string* str, 
        const char* value, 
        size_t byteCount)
    {
        if (byteCount == 0) return Result::SUCCESS;
        if (!str) return Result::EMPTY_ARGUMENT;
        return string_insert_bytes(str, str->size, value, byteCount);
    }
    KNODISCARD
    Result string_append(
        string* str, 
        const char* value)
    {
        if (!value) return Result::EMPTY_ARGUMENT;
        return string_append_bytes(str, value, StringLength(value));
    }
    void string_clear(string* str)
    {
        if (!str) return;
        str->size = 0;
        if (str->data) str->data[0] = '\0';
    }
    void string_free(string* str)
    {
        if (!str) return;
        Free(str->data);
        *str = (string){0};
    }
    KNODISCARD
    Result string_set_bytes(
        string* str, 
        const char* value, 
        size_t byteCount)
    {
        if (!str) return Result::EMPTY_ARGUMENT;
        string temp = {.maxSize = str->maxSize};
        Result result = string_append_bytes(&temp, value, byteCount);
        if (result != Result::SUCCESS) return result;
        string_free(str);
        *str = temp;
        return Result::SUCCESS;
    }
    KNODISCARD
    Result string_set(
        string* str, 
        const char* value)
    {
        if (!value) return Result::EMPTY_ARGUMENT;
        return string_set_bytes(str, value, StringLength(value));
    }
    */
}