//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#include "hardware.hpp"

#if defined(KMSVC)
#include <intrin.h>
#endif

static bool IsAllowedSize(u8 size) 
{ 
    return 
        size == 1 
        || size == 2 
        || size == 4;
}

namespace Kernel::Hardware
{
    u32 ReadIO(
        const u16 port,
        const u8 size)
    {
        //size is not allowed value
        if (!IsAllowedSize(size)) return {};

        switch(size)
        {
        default:
        case 1:
        {
#if defined(KMSVC)
            return __inbyte(port);
#else
            u8 value{};

            asm volatile(
                "inb %w1, %0"
                : "=a"(value)
                : "Nd"(port)
                : "memory");

            return value;
#endif
        }
        case 2:
        {
#if defined(KMSVC)
            return __inword(port);
#else
            u16 value{};

            asm volatile(
                "inw %w1, %0"
                : "=a"(value)
                : "Nd"(port)
                : "memory");

            return value;
#endif
        }
        case 4:
        {
#if defined(KMSVC)
            return __indword(port);
#else
            u32 value{};

            asm volatile(
                "inl %w1, %0"
                : "=a"(value)
                : "Nd"(port)
                : "memory");

            return value;
#endif
        }
        }
    }

    void WriteIO(
        const u16 port,
        const u32 value,
        const u8 size)
    {
        //size is not allowed value
        if (!IsAllowedSize(size)) return;

        switch(size)
        {
        case 1:
        {
#if defined(KMSVC)
            __outbyte(port, scast<u8>(value));
#else
            asm volatile(
                "outb %0, %w1"
                :
                : "a"(scast<u8>(value)), "Nd"(port)
                : "memory");
#endif
            return;
        }
        case 2:
        {
#if defined(KMSVC)
            __outword(port, scast<u16>(value));
#else
            asm volatile(
                "outw %0, %w1"
                :
                : "a"(scast<u16>(value)), "Nd"(port)
                : "memory");
#endif
            return;
        }
        case 4:
        {
#if defined(KMSVC)
            __outdword(port, value);
#else
            asm volatile(
                "outl %0, %w1"
                :
                : "a"(value), "Nd"(port)
                : "memory");
#endif
            return;
        }
        }
    }
}