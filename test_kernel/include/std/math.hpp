//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#pragma once

#include "macros.hpp"
#include "std/optional.hpp"

namespace Kernel::std
{
    struct vec
    {
        f32 x{};
        f32 y{};
        optional<f32> z{};
        optional<f32> w{};
    };
    struct ivec
    {
        i32 x{};
        i32 y{};
        optional<i32> z{};
        optional<i32> w{};
    };
}