module;

#include "cstring.h"

export module mini.core:cmemory;

import :type.config;
import :type.assign;
import :type.compare;

namespace mini::memory {

CORE_API void unsupportedHelper([[maybe_unused]] char const* message)
{
    // msvc won't compile the fucking code without this hack when it's constant evaluated
    throw message; // NOLINT
}

export template <typename T>
constexpr void memcopy(T* dest, T const* src, size_t len) noexcept
{
    if !consteval {
        BUILTIN_MEMCPY(dest, src, len * sizeof(T));
        return;
    }

    if constexpr (!CopyAssignableT<T>) {
        unsupportedHelper("copy assignable is required");
    } else {
        for (; len; --len) {
            *dest++ = *src++;
        }
    }
}

export template <typename T>
constexpr void memcopyBackward(T* dest, T const* src, size_t len) noexcept
{
    if !consteval {
        BUILTIN_MEMMOVE(dest - len, src - len, len * sizeof(T));
        return;
    }

    if constexpr (!CopyAssignableT<T>) {
        unsupportedHelper("copy assignable is required");
    } else {
        for (; len; --len) {
            *(--dest) = *(--src);
        }
    }
}

export template <typename T>
constexpr void memmove(T* dest, T const* src, size_t len) noexcept
{
    if !consteval {
        BUILTIN_MEMMOVE(dest, src, len * sizeof(T));
        return;
    }

    if (static_cast<T const*>(dest) < src) {
        memcopy(dest, src, len);
    } else {
        memcopyBackward(dest + len, src + len, len);
    }
}

export template <typename T>
constexpr int32 memcomp(T const* x, T const* y, size_t len) noexcept
{
    if !consteval {
        return BUILTIN_MEMCMP(x, y, len * sizeof(T));
    }

    if constexpr (!ComparableT<T>) {
        unsupportedHelper("comparable is required on non-constant evaluation.");
    } else {
        for (; len; --len) {
            if (*x != *y) {
                return (*x < *y) ? -1 : 1;
            }

            ++x;
            ++y;
        }
    }

    return 0;
}

export template <typename T>
T* memset(T* dest, byte value, size_t len) noexcept
{
    void* ptr = BUILTIN_MEMSET(reinterpret_cast<char*>(dest), static_cast<int32>(value), len * sizeof(T));
    return static_cast<T*>(ptr);
}

} // namespace mini::memory