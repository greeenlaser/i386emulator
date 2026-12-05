//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#pragma once

#include <stddef.h>

#include "macros.hpp"

namespace Kernel::std
{
    //
    // MEMORY MANAGEMENT
    //

    //malloc
    KNODISCARD
    Result Allocate(
        void** data,
        const u32 size);
    //realloc
    KNODISCARD
    Result Reallocate(
        void** data,
        const u32 newSize);
    //free
    void Free(void* data);

    //
    //  MEMORY OPERATIONS
    //

    //memcpy
    void Copy(
        void* dest,
        const void* source,
        const u32 size);
    //memmove
    void Move(
        void* dest,
        const void* source,
        const u32 size);
    //memset
    void Set(
        void* dest,
        const u8 value,
        const u32 size);
    //memcmp
    KNODISCARD
    i32 Compare(
        const void* first,
        const void* second,
        const u32 size);

    KNODISCARD
    Result Grow(
        void** data,
        size_t* capacity,
        size_t requiredBytes);
}