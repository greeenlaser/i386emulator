//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#include "hardware.hpp"
#include "kernel.hpp"

using Kernel::Hardware::GetConventionalMemory;
using Kernel::Hardware::GetExtendedMemory;
using Kernel::Hardware::MAX_PHYSICAL_ADDRESS;
using Kernel::Hardware::EXTENDED_MEMORY_START;

enum class MemoryRangeError
{
    NONE,
    EMPTY_RANGE,
    ADDRESS_OVERFLOW,
    RESERVED_MEMORY,
    OUT_OF_BOUNDS
};

static MemoryRangeError ValidateMemoryRange(
    const u32 address,
    const u32 size)
{
    if (!size) return MemoryRangeError::EMPTY_RANGE;

    if (size - 1 > MAX_PHYSICAL_ADDRESS - address)
    {
        return MemoryRangeError::ADDRESS_OVERFLOW;
    }

    const u32 conventionalSize = GetConventionalMemory();
    const u32 extendedSize = GetExtendedMemory();

    //conventional RAM
    if (address < conventionalSize)
    {
        return size <= conventionalSize - address
            ? MemoryRangeError::NONE
            : MemoryRangeError::RESERVED_MEMORY;
    }

    //reserved memory between conventional and extended RAM
    if (address < EXTENDED_MEMORY_START)
    {
        return MemoryRangeError::RESERVED_MEMORY;
    }

    //extended RAM
    const u32 offset = address - EXTENDED_MEMORY_START;

    if (offset >= extendedSize
        || size > extendedSize - offset)
    {
        return MemoryRangeError::OUT_OF_BOUNDS;
    }

    return MemoryRangeError::NONE;
}

static const char* GetMemoryRangeErrorText(const MemoryRangeError error)
{
    switch (error)
    {
    case MemoryRangeError::EMPTY_RANGE:
        return "Memory range size was zero!";
    case MemoryRangeError::ADDRESS_OVERFLOW:
        return "Memory range exceeded the 32-bit address space!";
    case MemoryRangeError::RESERVED_MEMORY:
        return "Memory range accessed reserved memory!";
    case MemoryRangeError::OUT_OF_BOUNDS:
        return "Memory range exceeded available RAM!";
    default:
        return nullptr;
    }
}

namespace Kernel::Hardware
{
    u32 GetConventionalMemory() { return scast<u32>(hardwareInfo->conventionalMemoryKiB) * 1024; }
    u32 GetExtendedMemory() { return scast<u32>(hardwareInfo->extentedMemoryKiB) * 1024; }

    void ReadMemory(
        const u32 address,
        void* destination,
        const u32 size)
    {
        if (!destination)
        {
            KPANIC("RAM ERROR", "Destination buffer was invalid!");
        }

        const MemoryRangeError sourceError = ValidateMemoryRange(address, size);
        if (sourceError != MemoryRangeError::NONE)
        {
            KPANIC("RAM ERROR", GetMemoryRangeErrorText(sourceError));
        }

        const MemoryRangeError destError = 
            ValidateMemoryRange(rcast<u32>(destination), size);
        if (destError != MemoryRangeError::NONE)
        {
            KPANIC("RAM ERROR", GetMemoryRangeErrorText(destError));
        }

        const volatile u8* source = rcast<const volatile u8*>(address);
        u8* dest = rcast<u8*>(destination);

        for (u32 i = 0; i < size; i++) dest[i] = source[i];
    }

    void WriteMemory(
        const u32 address,
        const void* source,
        const u32 size)
    {
        if (!source)
        {
            KPANIC("RAM ERROR", "Source buffer was invalid!");
        }

        const MemoryRangeError sourceError = 
            ValidateMemoryRange(rcast<u32>(source), size);
        if (sourceError != MemoryRangeError::NONE)
        {
            KPANIC("RAM ERROR", GetMemoryRangeErrorText(sourceError));
        }

        const MemoryRangeError destError = ValidateMemoryRange(address, size);
        if (destError != MemoryRangeError::NONE)
        {
            KPANIC("RAM ERROR", GetMemoryRangeErrorText(destError));
        }

        const u8* src = rcast<const u8*>(source);
        volatile u8* dest = rcast<volatile u8*>(address);

        for (u32 i = 0; i < size; i++) dest[i] = src[i];
    }

    void CopyMemory(
        const u32 source,
        const u32 destination,
        const u32 size)
    {
        const MemoryRangeError sourceError = ValidateMemoryRange(source, size);
        if (sourceError != MemoryRangeError::NONE)
        {
            KPANIC("RAM ERROR", GetMemoryRangeErrorText(sourceError));
        }

        const MemoryRangeError destError = ValidateMemoryRange(destination, size);
        if (destError != MemoryRangeError::NONE)
        {
            KPANIC("RAM ERROR", GetMemoryRangeErrorText(destError));
        }

        const volatile u8* src = rcast<const volatile u8*>(source);
        volatile u8* dest = rcast<volatile u8*>(destination);

        //copy backwards if the destination overlaps the source from above
        if (destination > source
            && destination - source < size)
        {
            for (u32 i = size; i > 0; i--) dest[i - 1] = src[i - 1];
        }
        else for (u32 i = 0; i < size; i++) dest[i] = src[i];
    }

    void FillMemory(
        const u32 address,
        const u8 value,
        const u32 size)
    {
        const MemoryRangeError error = ValidateMemoryRange(address, size);
        if (error != MemoryRangeError::NONE)
        {
            KPANIC("RAM ERROR", GetMemoryRangeErrorText(error));
        }

        volatile u8* dest = rcast<volatile u8*>(address);

        for (u32 i = 0; i < size; i++) dest[i] = value;
    }

    i32 CompareMemory(
        const u32 first,
        const u32 second,
        const u32 size)
    {
        const MemoryRangeError firstError = ValidateMemoryRange(first, size);
        if (firstError != MemoryRangeError::NONE)
        {
            KPANIC("RAM ERROR", GetMemoryRangeErrorText(firstError));
        }

        const MemoryRangeError secondError = ValidateMemoryRange(second, size);
        if (secondError != MemoryRangeError::NONE)
        {
            KPANIC("RAM ERROR", GetMemoryRangeErrorText(secondError));
        }

        const volatile u8* a = rcast<const volatile u8*>(first);
        const volatile u8* b = rcast<const volatile u8*>(second);

        for (u32 i = 0; i < size; i++)
        {
            if (a[i] != b[i]) return scast<i32>(a[i]) - scast<i32>(b[i]);
        }

        return 0;
    }
}