//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#include "std/string.hpp"
#include "std/memory.hpp"
#include "kernel.hpp"

//Converts Unicode code point to a CP437 character byte,
//returns '?' if the character is unsupported
static u8 ToCP437(const u32 codePoint);

//Decodes the first UTF8 character into a Unicode code point,
//returns '?' if the encoding is invalid
static u32 DecodeUTF8(
    const char* text,
    u8& bytesConsumed);

//Multiply a reversed decimal digit array and add a carry
static void MultiplyDigits(
    u8* digits,
    u32& count,
    const u32 multiplier,
    u32 carry)
{
    for (u32 i = 0; i < count; i++)
    {
        const u32 value = digits[i] * multiplier + carry;

        digits[i] = scast<u8>(value % 10);
        carry = value / 10;
    }

    while (carry)
    {
        digits[count++] = scast<u8>(carry % 10);
        carry /= 10;
    }
}

//Divide a reversed decimal digit array by two,
//returns the remainder
static u32 DivideDigits(
    u8* digits,
    u32& count)
{
    u32 remainder{};

    for (u32 i = count; i > 0; i--)
    {
        const u32 value = remainder * 10 + digits[i - 1];

        digits[i - 1] = scast<u8>(value / 2);
        remainder = value % 2;
    }

    while (count > 1 && !digits[count - 1]) count--;

    return remainder;
}

//Convert an unsigned int to reversed decimal digits
//without requiring 64-bit division
static void ConvertDigits(
    u64 value,
    u8* digits,
    u32& count)
{
    count = 1;
    digits[0] = 0;

    for (u32 i = 0; i < 64; i++)
    {
        const u32 bit = scast<u32>(value >> 63);

        MultiplyDigits(digits, count, 2, bit);

        value <<= 1;
    }
}

namespace Kernel::std
{
    string::string(const char* text) { Set(text); }
    string::string(const string& other)
    {
        maxSize = other.maxSize;
        if (other.size) SetBytes(other.data, other.size);
    }
    string::string(string&& other) noexcept : 
        data(other.data),
        size(other.size),
        capacity(other.capacity),
        maxSize(other.maxSize)
    {
        other.data = nullptr;
        other.size = 0;
        other.capacity = 0;
        other.maxSize = 0;
    }
    string::~string() { Free(); }

    const char* string::GetData() const { return data ? data : ""; }
    u32 string::GetSize() const { return size; }
    u32 string::GetCapacity() const { return capacity; }
    u32 string::GetMaxSize() const { return maxSize; }
    bool string::IsEmpty() const { return size == 0; }

    void string::SetMaxSize(const u32 newValue)
    {
        if (newValue != 0
            && newValue < size)
        {
            KPANIC(
                "STRING ERROR",
                "Max size was below the current string size!");
        }

        maxSize = newValue;
    }

    void string::Insert(
        const char* text,
        const u32 index)
    {
        if (!text)
        {
            KPANIC(
                "STRING ERROR",
                "Text was invalid!");
        }

        InsertBytes(text, index, Kernel::std::GetSize(text));
    }
    void string::Insert(
        const string& text,
        const u32 index)
    {
        InsertBytes(text.GetData(), index, text.GetSize());
    }
    void string::InsertBytes(
        const char* text,
        const u32 index,
        const u32 byteCount)
    {
        //nothing to insert
        if (!byteCount) return;

        if (!text)
        {
            KPANIC(
                "STRING ERROR",
                "Text was invalid!");
        }
        if (index > size)
        {
            KPANIC(
                "STRING ERROR",
                "Index exceeded the string size!");
        }
        if (size == UINT32_MAX
            || byteCount > UINT32_MAX - size - 1)
        {
            KPANIC(
                "STRING ERROR",
                "String size caused an integer overflow!");
        }

        const u32 newSize = size + byteCount;

        if (maxSize != 0
            && newSize > maxSize)
        {
            KPANIC(
                "STRING ERROR",
                "New string size exceeded the maximum size!");
        }

        //source must not alias the destination allocation
        if (data
            && rcast<u32>(text) >= rcast<u32>(data)
            && rcast<u32>(text) - rcast<u32>(data) <= capacity)
        {
            KPANIC(
                "STRING ERROR",
                "Source text aliased the destination allocation!");
        }

        //grow allocated capacity, including the null terminator
        u32 allocatedCapacity = data ? capacity + 1 : 0;
        void* allocation = data;

        Grow(&allocation, &allocatedCapacity, newSize + 1);

        data = scast<char*>(allocation);
        capacity = allocatedCapacity - 1;

        //shift existing text forward
        if (index < size)
        {
            Copy(
                data + index + byteCount,
                data + index,
                size + index);
        }

        //insert text into the resulting gap
        Copy(
            data + index,
            text,
            byteCount);

        size = newSize;
        data[size] = '\0';
    }

    void string::Append(const char* text) { Insert(text, size); }
    void string::Append(const string& text) { Insert(text, size); }
    void string::AppendBytes(
        const char* text,
        const u32 byteCount)
    {
        InsertBytes(text, size, byteCount);
    }

    void string::Set(const char* text)
    {
        if (!text)
        {
            KPANIC(
                "STRING ERROR",
                "Text was invalid!");
        }

        SetBytes(text, Kernel::std::GetSize(text));
    }
    void string::Set(const string& text)
    {
        if (this == &text) return;
        SetBytes(text.GetData(), text.GetSize());
    }
    void string::SetBytes(
        const char* text,
        const u32 byteCount)
    {
        //empty text clears the existing string
        if (!byteCount)
        {
            Clear();
            return;
        }

        if (!text)
        {
            KPANIC(
                "STRING ERROR",
                "Text was invalid!");
        }
        if (byteCount == UINT32_MAX)
        {
            KPANIC(
                "STRING ERROR",
                "String size caused an integer overflow!");
        }
        if (maxSize != 0
            && byteCount > maxSize)
        {
            KPANIC(
                "STRING ERROR",
                "New string size exceeded the maximum size!");
        }

        //source must not alias the destination allocation
        if (data
            && rcast<u32>(text) >= rcast<u32>(data)
            && rcast<u32>(text) - rcast<u32>(data) <= capacity)
        {
            KPANIC(
                "STRING ERROR",
                "Source text aliased the destination allocation!");
        }

        //grow allocated capacity, including the null terminator
        u32 allocatedCapacity = data ? capacity + 1 : 0;
        void* allocation = data;

        Grow(&allocation, &allocatedCapacity, byteCount + 1);

        data = scast<char*>(allocation);
        capacity = allocatedCapacity - 1;

        //replace existing text
        Copy(data, text, byteCount);

        size = byteCount;
        data[size] = '\0';
    }

    void string::Clear()
    {
        size = 0;
        if (data) data[0] = '\0';
    }
    void string::Free()
    {
        if (data)
        {
            void* allocation = data;
            Kernel::std::Free(&allocation);
        }

        data = nullptr;
        size = 0;
        capacity = 0;
        maxSize = 0;
    }

    template<IsNumber T>
    string string::ToString(const T value)
    {
        //maximum output size including sign, decimal point and null terminator
        char buffer[327];

        Kernel::std::ToString(value, buffer, sizeof(buffer));

        return string(buffer);
    }

    template string string::ToString(u8);
    template string string::ToString(u16);
    template string string::ToString(u32);
    template string string::ToString(u64);

    template string string::ToString(i8);
    template string string::ToString(i16);
    template string string::ToString(i32);
    template string string::ToString(i64);

    template string string::ToString(f32);
    template string string::ToString(f64);

    string& string::operator=(const char* text)
    {
        if (!text)
        {
            KPANIC(
                "STRING ERROR",
                "Text was invalid!");
        }

        Set(text);
        return *this;
    }
    string& string::operator=(const string& other)
    {
        if (this == &other) return *this;

        maxSize = other.maxSize;
        Set(other);
        return *this;
    }
    string& string::operator=(string&& other) noexcept
    {
        if (this == &other) return *this;

        Free();

        data = other.data;
        size = other.size;
        capacity = other.capacity;
        maxSize = other.maxSize;

        other.data = nullptr;
        other.size = 0;
        other.capacity = 0;
        other.maxSize = 0;

        return *this;
    }

    bool string::operator==(const char* text) const
    {
        if (!text)
        {
            KPANIC(
                "STRING ERROR",
                "Text was invalid!");
        }

        const u32 textSize = Kernel::std::GetSize(text);

        if (size != textSize) return false;
        if (!size) return true;

        return Compare(data, text, size) == 0;
    }
    bool string::operator==(const string& other) const
    {
        if (this == &other) return true;
        if (size != other.size) return false;
        if (!size) return true;

        return Compare(data, other.data, size) == 0;
    }

    string string::operator+(const char* text) const
    {
        if (!text)
        {
            KPANIC(
                "STRING ERROR",
                "Text was invalid!");
        }

        string result(*this);
        result.Append(text);
        return result;
    }
    string string::operator+(const string& other) const
    {
        string result(*this);
        result.Append(other);
        return result;
    }

    string& string::operator+=(const char* text)
    {
        if (!text)
        {
            KPANIC(
                "STRING ERROR",
                "Text was invalid!");
        }

        Append(text);
        return *this;
    }
    string& string::operator+=(const string& other)
    {
        Append(other);
        return *this;
    }

    char& string::operator[](const u32 index)
    {
        if (index >= size)
        {
            KPANIC(
                "STRING ERROR",
                "Index exceeded the string size!");
        }

        return data[index];
    }
    const char& string::operator[](const u32 index) const
    {
        if (index >= size)
        {
            KPANIC(
                "STRING ERROR",
                "Index exceeded the string size!");
        }

        return data[index];
    }

    u32 GetSize(const char* text)
    {
        if (!text) return 0;

        u32 length{};

        while (text[length] != '\0') ++length;

        return length;
    }

    template<IsNumber T>
    void ToString(
        const T value,
        char* buffer,
        const u32 bufferSize)
    {
        if (!buffer || !bufferSize)
        {
            KPANIC(
                "STRING ERROR",
                "Buffer was empty!");
        }
        if (bufferSize < 2)
        {
            KPANIC(
                "STRING ERROR",
                "Buffer size was below allowed range!");
        }

        buffer[0] = '\0';

        //maximum f64 integer digits (309) + decimal precision (15)
        u8 digits[324];
        u32 count{};

        bool negative{};
        u32 precision{};

        //
        // INTEGER CONVERSION
        //

        if constexpr (IsInteger<T>)
        {
            u64 magnitude = scast<u64>(value);

            if constexpr (IsSignedInteger<T>)
            {
                negative = value < 0;

                if (negative) magnitude = scast<u64>(0) - magnitude;
            }

            ConvertDigits(magnitude, digits, count);
        }

        //
        // FLOATING-POINT CONVERSION
        //

        else if constexpr (IsFloat<T>)
        {
            precision = IsSame<T, f32> ? 6 : 15;

            //read the IEEE 754 representation
            //without performing floating-point arithmetic
            u64 bits{};

            const u8* source = rcast<const u8*>(&value);
            u8* destination = rcast<u8*>(&bits);

            for (u32 i = 0; i < sizeof(T); i++)
            {
                destination[i] = source[i];
            }

            constexpr u32 fractionBits = IsSame<T, f32> ? 23 : 52;
            constexpr u32 exponentBits = IsSame<T, f32> ? 8 : 11;
            constexpr i32 exponentBias = IsSame<T, f32> ? 127 : 1023;

            constexpr u64 fractionMask = (1ULL << fractionBits) - 1;
            constexpr u32 exponentMask = (1U << exponentBits) - 1;

            negative = (bits >> (fractionBits + exponentBits)) != 0;

            const u32 exponent = scast<u32>(bits >> fractionBits) & exponentMask;

            u64 fraction = bits & fractionMask;

            //handle infinity and NaN
            if (exponent == exponentMask)
            {
                const char* text = fraction
                    ? "nan"
                    : negative ? "-inf" : "inf";
                
                const u32 length = fraction
                    ? 3
                    : negative ? 4 : 3;

                if (length + 1 > bufferSize)
                {
                    KPANIC(
                        "STRING ERROR",
                        "Floating point conversion exceeded the buffer size!");
                }

                for (u32 i = 0; i <= length; i++)
                {
                    buffer[i] = text[i];
                }

                return;
            }

            const i32 power = 
                (exponent ? scast<i32>(exponent) : 1)
                - exponentBias
                - scast<i32>(fractionBits);

            //restore the implicit leading bit for normal values
            if (exponent) fraction |= 1ULL << fractionBits;

            ConvertDigits(fraction, digits, count);

            //scale to the required decimal precision
            for (u32 i = 0; i < precision; i++)
            {
                MultiplyDigits(digits, count, 10, 0);
            }

            //apply the binary exponent
            if (power >= 0)
            {
                for (i32 i = 0; i < power; i++)
                {
                    MultiplyDigits(digits, count, 2, 0);
                }
            }
            else
            {
                u32 remainder{};

                for (i32 i = 0; i < -power; i++)
                {
                    remainder = DivideDigits(digits, count);
                }

                //round the final decimal point
                if (remainder) MultiplyDigits(digits, count, 1, 1);
            }
        }

        //ensure there is at least one digit before the decimal point
        while (count <= precision) digits[count++] = 0;

        //calculate the required buffer size,
        //including the sign, decimal point and null terminator
        const u32 requiredSize = 
            count
            + (negative ? 1 : 0)
            + (precision ? 1 : 0)
            + 1;

        if (requiredSize > bufferSize)
        {
            KPANIC(
                "STRING ERROR",
                "Buffer size was above allowed range!");
        }

        //
        // WRITE STRING
        //

        u32 index{};

        if (negative) buffer[index++] = '-';

        for (u32 i = count; i > 0; i--)
        {
            if (precision
                && i == precision)
            {
                buffer[index++] = '.';
            }

            buffer[index++] = scast<char>('0' + digits[i - 1]);
        }

        buffer[index] = '\0';
    }

    //
    // UNSIGNED INTEGER INSTANTIATIONS
    //

    template void ToString<u64>(u64, char*, u32);
    template void ToString<u32>(u32, char*, u32);
    template void ToString<u16>(u16, char*, u32);
    template void ToString<u8>(u8, char*, u32);

    //
    // SIGNED INTEGER INSTANTIATIONS
    //

    template void ToString<i64>(i64, char*, u32);
    template void ToString<i32>(i32, char*, u32);
    template void ToString<i16>(i16, char*, u32);
    template void ToString<i8>(i8, char*, u32);

    //
    // FLOATING-POINT INSTANTIATIONS
    //

    template void ToString<f64>(f64, char*, u32);
    template void ToString<f32>(f32, char*, u32);

    void Insert(
        char* buffer,
        const u32 bufferSize,
        const char* text,
        const u32 index)
    {
        if (!buffer 
            || !bufferSize)
        {
            KPANIC(
                "STRING ERROR",
                "Buffer or buffer size was invalid!");
        }
        if (!text
            || text[0] == '\0')
        {
            KPANIC(
                "STRING ERROR", 
                "Text was invalid!");
        }

        //find the existing string length within the buffer
        u32 length{};
        while (length < bufferSize
            && buffer[length] != '\0')
        {
            length++;
        }

        if (length == bufferSize)
        {
            KPANIC(
                "STRING ERROR",
                "Buffer was not null-terminated!");
        }

        if (index > length)
        {
            KPANIC(
                "STRING ERROR",
                "Index was out of bounds!");
        }

        const u32 insertLength = GetSize(text);
        if (insertLength >= bufferSize - length)
        {
            KPANIC(
                "STRING ERROR",
                "Exceeded the buffer capacity!");
        }

        //shift existing text forward, including the null terminator
        for (u32 i = length + 1; i > index; i--)
        {
            buffer[i - 1 + insertLength] = buffer[i - 1];
        }

        //insert text into the resulting gap
        for (u32 i = 0; i < insertLength; i++)
        {
            buffer[index + i] = text[i];
        }
    }
    void Append(
        char* buffer,
        const u32 bufferSize,
        const char* text)
    {
        if (!buffer
            || !bufferSize)
        {
            KPANIC(
                "STRING ERROR",
                "Buffer or buffer size was invalid!");
        }
        if (!text
            || text[0] == '\0')
        {
            KPANIC(
                "STRING ERROR", 
                "Text was invalid!");
        }

        u32 length{};
        while (length < bufferSize
            && buffer[length] != '\0')
        {
            length++;
        }

        if (length == bufferSize)
        {
            KPANIC(
                "STRING ERROR",
                "Buffer was not null-terminated!");
        }

        Insert(buffer, bufferSize, text, length);
    }

    void ConvertUTF8ToCP437(
        const char* text,
        char* output,
        const u32 outputCapacity)
    {
        if (!output || outputCapacity == 0)
        {
            KPANIC(
                "CONVERSION ERROR", 
                "Output buffer or capacity was invalid!");
        }
        if (!text || text[0] == '\0')
        {
            KPANIC(
                "CONVERSION ERROR", 
                "Text was invalid!");
        }

        u32 inputIndex{};
        u32 outputLength{};

        while(text[inputIndex] != '\0')
        {
            if (outputLength >= outputCapacity - 1)
            {
                KPANIC(
                    "CONVERSION ERROR", 
                    "Buffer was above allowed range!");
            }
            
            u8 bytesConsumed{};

            DecodeUTF8(
                text + inputIndex,
                bytesConsumed);

            inputIndex += bytesConsumed;
            outputLength++;
        }

        //convert text after successful validation
        inputIndex = 0;
        u32 outputIndex{};

        while (text[inputIndex] != '\0')
        {
            u8 bytesConsumed{};

            const u32 codePoint = DecodeUTF8(
                text + inputIndex,
                bytesConsumed);

            output[outputIndex++] = scast<char>(ToCP437(codePoint));

            inputIndex += bytesConsumed;
        }

        //null-terminate the converted text
        output[outputIndex] = '\0';
    }
}

u8 ToCP437(const u32 codePoint)
{
    //standard ASCII characters
    if (codePoint <= 0x7F) return scast<u8>(codePoint);

    switch (codePoint)
    {
    //
    // TEXT CHARACTERS
    //

    case U'ä': return 0x84;
    case U'Ä': return 0x8E;
    case U'ö': return 0x94;
    case U'Ö': return 0x99;
    case U'ü': return 0x81;
    case U'Ü': return 0x9A;

    case U'à': return 0x85;
    case U'á': return 0xA0;
    case U'â': return 0x83;
    case U'å': return 0x86;
    case U'Å': return 0x8F;
    case U'æ': return 0x91;
    case U'Æ': return 0x92;

    case U'è': return 0x8A;
    case U'é': return 0x82;
    case U'É': return 0x90;
    case U'ê': return 0x88;
    case U'ë': return 0x89;

    case U'ì': return 0x8D;
    case U'í': return 0xA1;
    case U'î': return 0x8C;
    case U'ï': return 0x8B;

    case U'ò': return 0x95;
    case U'ó': return 0xA2;
    case U'ô': return 0x93;

    case U'ù': return 0x97;
    case U'ú': return 0xA3;
    case U'û': return 0x96;

    case U'ÿ': return 0x98;
    case U'ß': return 0xE1;
    case U'ñ': return 0xA4;
    case U'Ñ': return 0xA5;
    case U'ç': return 0x87;
    case U'Ç': return 0x80;

    //punctuation

    case U'ª': return 0xA6;
    case U'º': return 0xA7;
    case U'¿': return 0xA8;
    case U'¡': return 0xAD;
    case U'«': return 0xAE;
    case U'»': return 0xAF;
    case U'‼': return 0x13;
    case U'¶': return 0x14;
    case U'§': return 0x15;

    //currency

    case U'¢': return 0x9B;
    case U'£': return 0x9C;
    case U'¥': return 0x9D;
    case U'₧': return 0x9E;
    case U'ƒ': return 0x9F;

    //non-breaking space
    case 0x00A0: return 0xFF;

    //
    // MATHEMATICAL AND SCIENTIFIC SYMBOLS
    //

    //Greek letters

    case U'α': return 0xE0;
    case U'Γ': return 0xE2;
    case U'π': return 0xE3;
    case U'Σ': return 0xE4;
    case U'σ': return 0xE5;
    case U'µ': return 0xE6;
    case U'τ': return 0xE7;
    case U'Φ': return 0xE8;
    case U'Θ': return 0xE9;
    case U'Ω': return 0xEA;
    case U'δ': return 0xEB;
    case U'φ': return 0xED;
    case U'ε': return 0xEE;

    //operators and comparisons

    case U'⌐': return 0xA9;
    case U'¬': return 0xAA;
    case U'∞': return 0xEC;
    case U'∩': return 0xEF;
    case U'≡': return 0xF0;
    case U'±': return 0xF1;
    case U'≥': return 0xF2;
    case U'≤': return 0xF3;
    case U'⌠': return 0xF4;
    case U'⌡': return 0xF5;
    case U'÷': return 0xF6;
    case U'≈': return 0xF7;
    case U'°': return 0xF8;
    case U'∙': return 0xF9;
    case U'·': return 0xFA;
    case U'√': return 0xFB;
    case U'∟': return 0x1C;

    //fractions and superscripts

    case U'½': return 0xAB;
    case U'¼': return 0xAC;
    case U'ⁿ': return 0xFC;
    case U'²': return 0xFD;

    //
    // BOX DRAWING SYMBOLS
    //

    //single-line borders

    case U'│': return 0xB3;
    case U'─': return 0xC4;

    case U'┌': return 0xDA;
    case U'┐': return 0xBF;
    case U'└': return 0xC0;
    case U'┘': return 0xD9;

    case U'├': return 0xC3;
    case U'┤': return 0xB4;
    case U'┬': return 0xC2;
    case U'┴': return 0xC1;
    case U'┼': return 0xC5;

    //double-line borders

    case U'║': return 0xBA;
    case U'═': return 0xCD;

    case U'╔': return 0xC9;
    case U'╗': return 0xBB;
    case U'╚': return 0xC8;
    case U'╝': return 0xBC;

    case U'╠': return 0xCC;
    case U'╣': return 0xB9;
    case U'╦': return 0xCB;
    case U'╩': return 0xCA;
    case U'╬': return 0xCE;

    //mixed single-line and double-line borders

    case U'╒': return 0xD5;
    case U'╓': return 0xD6;
    case U'╕': return 0xB8;
    case U'╖': return 0xB7;
    case U'╘': return 0xD4;
    case U'╙': return 0xD3;
    case U'╛': return 0xBE;
    case U'╜': return 0xBD;

    case U'╞': return 0xC6;
    case U'╟': return 0xC7;
    case U'╡': return 0xB5;
    case U'╢': return 0xB6;
    case U'╤': return 0xD1;
    case U'╥': return 0xD2;
    case U'╧': return 0xCF;
    case U'╨': return 0xD0;
    case U'╪': return 0xD8;
    case U'╫': return 0xD7;

    //
    // MISC GRAPHICAL SYMBOLS
    //

    //blocks and shading

    case U'░': return 0xB0;
    case U'▒': return 0xB1;
    case U'▓': return 0xB2;
    case U'█': return 0xDB;
    case U'▄': return 0xDC;
    case U'▌': return 0xDD;
    case U'▐': return 0xDE;
    case U'▀': return 0xDF;
    case U'■': return 0xFE;
    case U'▬': return 0x16;

    //directional arrows

    case U'↑': return 0x18;
    case U'↓': return 0x19;
    case U'→': return 0x1A;
    case U'←': return 0x1B;
    case U'↕': return 0x12;
    case U'↔': return 0x1D;
    case U'↨': return 0x17;

    //directional triangles

    case U'▲': return 0x1E;
    case U'▼': return 0x1F;
    case U'►': return 0x10;
    case U'◄': return 0x11;

    //circles and indicators

    case U'•': return 0x07;
    case U'◘': return 0x08;
    case U'○': return 0x09;
    case U'◙': return 0x0A;

    //card suits

    case U'♥': return 0x03;
    case U'♦': return 0x04;
    case U'♣': return 0x05;
    case U'♠': return 0x06;

    //musical symbols

    case U'♪': return 0x0D;
    case U'♫': return 0x0E;

    //other symbols

    case U'☺': return 0x01;
    case U'☻': return 0x02;
    case U'♂': return 0x0B;
    case U'♀': return 0x0C;
    case U'☼': return 0x0F;
    case U'⌂': return 0x7F;

    default: return '?';
    }
}

u32 DecodeUTF8(
    const char* text,
    u8& bytesConsumed)
{
    if (!text || text[0] == '\0') return '?';

    bytesConsumed = 1;

    const u8 first = scast<u8>(text[0]);

    //single-byte ASCII character
    if (first <= 0x7F) return first;

    u32 codePoint{};
    u8 byteCount{};

    if ((first & 0xE0) == 0xC0)
    {
        codePoint = first & 0x1F;
        byteCount = 2;
    }
    else if ((first & 0xF0) == 0xE0)
    {
        codePoint = first & 0x0F;
        byteCount = 3;
    }
    else if ((first & 0xF8) == 0xF0)
    {
        codePoint = first & 0x07;
        byteCount = 4;
    }
    else return '?';

    //decode continuation bytes
    for (u8 i = 1; i < byteCount; i++)
    {
        const u8 byte = scast<u8>(text[i]);

        if ((byte & 0xC0) != 0x80) return '?';

        codePoint = (codePoint << 6) | (byte & 0x3F);
    }

    //reject invalid unicode code points and overlong encodings
    if ((byteCount == 2 && codePoint < 0x80)
        || (byteCount == 3 && codePoint < 0x800)
        || (byteCount == 4 && codePoint < 0x10000)
        || (codePoint >= 0xD800 && codePoint <= 0xDFFF)
        || codePoint > 0x10FFFF)
    {
        return '?';
    }

    bytesConsumed = byteCount;

    return codePoint;
}