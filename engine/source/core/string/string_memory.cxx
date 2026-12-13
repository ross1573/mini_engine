module;

#include "memory/cstring.h"
#include "memory/cwstring.h"

export module mini.core:string_memory;

import :type.config;
import :type.operation;
import :numeric_limit;
import :string_type;

namespace mini::memory {

export template <CharT T>
constexpr T const* strfind(T const* str, T value) noexcept
{
    if !consteval {
        if constexpr (AnyOfT<T, char, char8>) {
            return BUILTIN_STRCHR(reinterpret_cast<char const*>(str), char(value));
        } else if constexpr (SameAsT<T, wchar>) {
            return BUILTIN_WCSCHR(str, value);
        }
    }

    for (; *str != T(0) && *str != value; ++str) { }
    return str;
}

export template <CharT T>
constexpr T const* strfind(T const* str, T value, size_t count) noexcept
{
    if !consteval {
        if constexpr (AnyOfT<T, char, char8>) {
            return BUILTIN_MEMCHR(str, reinterpret_cast<char>(value), count);
        } else if constexpr (SameAsT<T, wchar>) {
            return BUILTIN_WMEMCHR(str, value, count);
        }
    }

    for (; count; --count) {
        if (*str == value) {
            return str;
        }
    }

    return nullptr;
}

export template <CharT T>
constexpr size_t strlen(T const* str) noexcept
{
    if !consteval {
        if constexpr (AnyOfT<T, char, char8>) {
            auto len = BUILTIN_STRLEN(reinterpret_cast<char const*>(str));
            return static_cast<size_t>(len);
        } else if constexpr (SameAsT<T, wchar>) {
            return static_cast<size_t>(BUILTIN_WCSLEN(str));
        }
    }

    T const* pos = str;
    for (; *pos != T(0); ++pos) { }
    return static_cast<size_t>(pos - str);
}

export template <CharT T>
constexpr size_t strlen(T const* str, size_t count) noexcept
{
    if !consteval {
        if constexpr (AnyOfT<T, char, char8>) {
            void const* ptr = BUILTIN_MEMCHR(reinterpret_cast<char const*>(str), char{0}, count);
            return ptr == nullptr ? 0 : static_cast<size_t>(static_cast<T const*>(ptr) - str);
        } else if constexpr (SameAsT<T, wchar>) {
            wchar const* end = BUILTIN_WMEMCHR(str, wchar{0}, count);
            return end == nullptr ? 0 : static_cast<size_t>(end - str);
        }
    }

    T const* pos = str;
    for (; count && *pos != T(0); --count, ++pos) { }
    return static_cast<size_t>(pos - str);
}

export template <CharT T>
constexpr T* strfill(T* dest, T value, size_t count) noexcept
{
    if !consteval {
        if constexpr (AnyOfT<T, char, char8>) {
            void* ptr = BUILTIN_MEMSET(reinterpret_cast<char*>(dest), static_cast<int32>(value), count);
            return static_cast<T*>(ptr);
        } else if constexpr (SameAsT<T, wchar>) {
            return BUILTIN_WMEMSET(dest, value, count);
        }
    }

    for (T* ptr = dest; count != 0; --count) {
        *ptr++ = value;
    }

    return dest;
}

export template <CharT T>
constexpr int32 strcomp(T const* lhs, T const* rhs) noexcept
{
    if !consteval {
        if constexpr (AnyOfT<T, char, char8>) {
            char const* s1 = reinterpret_cast<char const*>(lhs);
            char const* s2 = reinterpret_cast<char const*>(rhs);
            return static_cast<int32>(BUILTIN_STRCMP(s1, s2));
        } else if constexpr (SameAsT<T, wchar>) {
            return static_cast<int32>(BUILTIN_WCSCMP(lhs, rhs));
        }
    }

    T lch = T(0);
    T rch = T(0);

    for (; lch == rch; ++lhs, ++rhs) {
        lch = *lhs;
        rch = *rhs;

        if (lch == T(0)) {
            return static_cast<int32>(lch - rch);
        }
    }

    return static_cast<int32>(lch - rch);
}

export template <CharT T>
constexpr int32 strcomp(T const* lhs, T const* rhs, size_t count) noexcept
{
    if !consteval {
        if constexpr (AnyOfT<T, char, char8>) {
            char const* s1 = reinterpret_cast<char const*>(lhs);
            char const* s2 = reinterpret_cast<char const*>(rhs);
            return static_cast<int32>(BUILTIN_STRNCMP(s1, s2, count));
        } else if constexpr (SameAsT<T, wchar>) {
            return static_cast<int32>(BUILTIN_WCSNCMP(lhs, rhs, count));
        }
    }

    for (; count != 0; --count, ++lhs, ++rhs) {
        T lch = *lhs;
        T rch = *rhs;

        if (lch != rch) {
            return static_cast<int32>(lch - rch);
        }
    }

    return 0;
}

} // namespace mini::memory