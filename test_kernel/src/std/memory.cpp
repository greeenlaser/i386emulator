//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#include "std/memory.hpp"

namespace Kernel::std
{
    /*
    Result Allocate(void** data, const u32 size)
    {
        if (data == NULL || byteCount == 0) return Result::EMPTY_ARGUMENT;

        void* allocated = Allocate(byteCount);
        if (allocated == NULL) return Result::ALLOCATION_FAILED;

        *data = allocated;
        return Result::SUCCESS;
    }

    static inline Result Resize(
        void** data,
        size_t byteCount)
    {
        if (data == NULL) return Result::EMPTY_ARGUMENT;
        if (byteCount == 0)
        {
            Free(*data);
            *data = NULL;
            return Result::SUCCESS;
        }

        void* resized = *data;
        Result res = Reallocate(&resized, byteCount);
        if (res != Result::SUCCESS) return res;

        *data = resized;
        return Result::SUCCESS;
    }
    */

    Result Allocate(
        void** data,
        const u32 size)
    {
        
    }
    Result Reallocate(
        void** data,
        const u32 newSize)
    {

    }
    void Free(void* data)
    {

    }

    void Copy(
        void* dest,
        const void* source,
        const u32 size)
    {

    }
    void Move(
        void* dest,
        const void* source,
        const u32 size)
    {

    }
    void Set(
        void* dest,
        const u8 value,
        const u32 size)
    {

    }
    i32 Compare(
        const void* first,
        const void* second,
        const u32 size)
    {

    }

    Result Grow(
        void** data,
        size_t* capacity,
        size_t requiredBytes)
    {
        if (data == NULL || capacity == NULL) return Result::EMPTY_ARGUMENT;
        if (requiredBytes <= *capacity) return Result::SUCCESS;

        size_t newCapacity = *capacity == 0 ? 16 : *capacity;
        while (newCapacity < requiredBytes)
        {
            if (newCapacity > SIZE_MAX / 2)
            {
                newCapacity = requiredBytes;
                break;
            }
            newCapacity *= 2;
        }

        Result resizeResult = Reallocate(data, newCapacity);
        if (resizeResult != Result::SUCCESS) return resizeResult;

        *capacity = newCapacity;
        return Result::SUCCESS;
    }
}