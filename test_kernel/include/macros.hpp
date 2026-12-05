//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#pragma once

#include <stdint.h>

#define rcast reinterpret_cast
#define scast static_cast
#define ccast const_cast

using u64 = uint64_t;
using u32 = uint32_t;
using u16 = uint16_t;
using u8 = uint8_t;
using i64 = int64_t;
using i32 = int32_t;
using i16 = int16_t;
using i8 = int8_t;
using f64 = double;
using f32 = float;

enum class Result {
    SUCCESS,
    EMPTY_ARGUMENT,
    INVALID_ARGUMENT,
    OUT_OF_BOUNDS,
    ALLOCATION_FAILED,
    OVERFLOW
};

//detect cl compiler
#if defined(_MSC_VER) && !defined(__clang__)
    #define KMSVC
#endif

#define KEXTC extern "C"
#define KNORETURN [[noreturn]]
#define KNODISCARD [[nodiscard]]

template<typename T, typename U>
inline constexpr bool IsSame = false;

template<typename T>
inline constexpr bool IsSame<T, T> = true;

template<typename T>
concept IsSignedInteger =
    IsSame<T, i8>
    || IsSame<T, i16>
    || IsSame<T, i32>
    || IsSame<T, i64>;

template<typename T>
concept IsUnsignedInteger =
    IsSame<T, u8>
    || IsSame<T, u16>
    || IsSame<T, u32>
    || IsSame<T, u64>;

template<typename T>
concept IsInteger = IsSignedInteger<T> || IsUnsignedInteger<T>;

template<typename T>
concept IsFloat = IsSame<T, f32> || IsSame<T, f64>;

template<typename T>
concept IsNumber = IsInteger<T> || IsFloat<T>;