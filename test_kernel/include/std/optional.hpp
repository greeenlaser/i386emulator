//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#pragma once

#include "macros.hpp"

namespace Kernel::std
{
    template<typename T>
    struct optional
    {
    private:
        bool hasValue{};
        T value{};
    public:
        KNODISCARD
        bool HasValue() const { return hasValue; }

        KNODISCARD
        const T& Get() const { return value; }
        void Set(const T& newValue)
        {
            value = newValue;
            hasValue = true;
        }

        void Reset()
        {
            value = T{};
            hasValue = false;
        }
    };
}
