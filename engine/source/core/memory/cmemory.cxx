module;

#include "cstring.h"

export module mini.core:cmemory;

import :type.config;
import :type.assign;
import :type.compare;

namespace mini::memory {

export template <typename T>
constexpr void memcopy(T* dest, T const* src, size_t len) noexcept
{
    if !consteval {
        BUILTIN_MEMCPY(dest, src, len * sizeof(T));
        return;
    }

    if constexpr (!CopyAssignableT<T>) {
        UNSUPPORTED("copy assignable is required", T);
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
        UNSUPPORTED("copy assignable is required", T);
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
        UNSUPPORTED("comparable is required on non-constant evaluation.", T);
    } else {
        for (; len; --len) {
            if (*x != *y) {
                return (*x < *y) ? -1 : 1;
            }

            ++x;
            ++y;
        }

        return 0;
    }
}

} // namespace mini::memory