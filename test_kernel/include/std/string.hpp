//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#pragma once

#include "macros.hpp"

namespace Kernel::std
{
    struct string
    {
        string() = default;
        string(const char* text);
        string(const string& other);
        string(string&& other) noexcept;
        ~string();

        //
        // PROPERTIES
        //

        KNODISCARD
        const char* GetData() const;
        KNODISCARD
        u32 GetSize() const;
        KNODISCARD
        u32 GetCapacity() const;
        KNODISCARD
        u32 GetMaxSize() const;
        KNODISCARD
        bool IsEmpty() const;

        void SetMaxSize(const u32 newValue);

        //
        // STRING OPERATIONS
        //

        void Insert(
            const char* text,
            const u32 index);
        void Insert(
            const string& text,
            const u32 index);
        void InsertBytes(
            const char* text,
            const u32 index,
            const u32 byteCount);

        void Append(const char* text);
        void Append(const string& text);
        void AppendBytes(
            const char* text,
            const u32 byteCount);

        void Set(const char* text);
        void Set(const string& text);
        void SetBytes(
            const char* text,
            const u32 byteCount);

        //clears text while retaining allocated capacity
        void Clear();
        //releases allocated memory and resets the string
        void Free();

        //
        // CONVERSION
        //

        template<IsNumber T>
        KNODISCARD
        static string ToString(const T value);

        //
        // OPERATORS
        //

        string& operator=(const char* text);
        string& operator=(const string& other);
        string& operator=(string&& other) noexcept;

        KNODISCARD
        bool operator==(const char* text) const;
        KNODISCARD
        bool operator==(const string& other) const;

        KNODISCARD
        string operator+(const char* text) const;
        KNODISCARD
        string operator+(const string& other) const;

        string& operator+=(const char* text);
        string& operator+=(const string& other);

        KNODISCARD
        char& operator[](const u32 index);
        KNODISCARD
        const char& operator[](const u32 index) const;

    private:
        char* data{};
        u32 size{};
        u32 capacity{};
        u32 maxSize{};
    };

    //Returns the total number of bytes in the string,
    //including newline characters but excluding the null terminator
    KNODISCARD
    u32 GetSize(const char* text);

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
    //Appends text to the end of the existing text within the buffer capacity
    void Append(
        char* buffer,
        const u32 bufferSize,
        const char* text);

    //Converts UTF8 text to null-terminated CP437 text,
    //caller must provide output buffer and its capacity
    void ConvertUTF8ToCP437(
        const char* text,
        char* output,
        const u32 outputCapacity);
}