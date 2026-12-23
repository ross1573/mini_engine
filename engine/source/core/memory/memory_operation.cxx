module;

#include "memory.h"

export module mini.core:memory_operation;

import :type.config;
import :type.category;
import :type.transform;
import :type.construct;
import :assert;
import :move;
import :cmemory;

namespace mini {

template <typename T>
concept IndirectAddressableT = requires(T ele) { *ele; };

template <typename T>
concept AddressExposedT = requires(T ele) {
    { ele.address() } -> PointerT;
};

export template <typename T>
concept AddressableT = IndirectAddressableT<T> || AddressExposedT<T>;

export template <AddressableT T>
constexpr decltype(auto) address(T const& ele) noexcept
{
    if constexpr (AddressExposedT<T>) {
        return ele.address();
    } else if constexpr (IndirectAddressableT<T>) {
        return ele;
    } else {
        UNSUPPORTED("unknown type for address conversion", T);
    }
}

export template <typename T>
constexpr decltype(auto) addressof(T& ele)
{
    return BUILTIN_ADDRESS_OF(ele);
}

export template <typename T>
constexpr decltype(auto) addressof(T const&& rval) = deleted_function("cannot get address of r-value");

template <PointerT T, PointerT U>
constexpr bool pointerOverlapping(T ptr, U begin, U end)
{
    if consteval {
        return false;
    }

    return (begin <= ptr) && (end > ptr);
}

template <PointerT T, PointerT U>
constexpr bool pointerOverlapping(T b1, T e1, U b2, U e2)
{
    if consteval {
        return false;
    }

    return pointerOverlapping(b1, b2, e2) || pointerOverlapping(e1, b2, e2);
}

} // namespace mini

namespace mini::memory {

template <typename T, typename U>
consteval bool triviallyCopyConstructible()
{
    if constexpr (PointerT<T> && PointerT<U>) {
        using ValueT = RemoveConstT<RemovePointerT<T>>;
        using ValueU = RemoveConstT<RemovePointerT<U>>;

        return SameAsT<ValueT, ValueU> && TriviallyCopyConstructibleT<ValueT>;
    }

    // TODO: contiguous iterator case
    return false;
}

template <typename T, typename U>
consteval bool triviallyMoveConstructible()
{
    if constexpr (PointerT<T> && PointerT<U>) {
        using ValueT = RemoveConstT<RemovePointerT<T>>;
        using ValueU = RemoveConstT<RemovePointerT<U>>;

        return SameAsT<ValueT, ValueU> && TriviallyMoveConstructibleT<ValueT>;
    }

    // TODO: contiguous iterator case
    return false;
}

// msvc won't evaluate placement new at compile time if there's no return.
// expression has to be decorated with [[msvc::constexpr]]
template <typename T, typename... Args>
constexpr T* constructAtImpl(T* ptr, Args&&... args) noexcept(NoThrowConstructibleFromT<T, Args...>)
{
    MSVC_CONSTEXPR return ::new (static_cast<void*>(ptr)) T(forwardCast<Args>(args)...);
}

export template <NonArrayT T, typename... Args>
constexpr void constructAt(T* ptr, Args&&... args) noexcept(NoThrowConstructibleFromT<T, Args...>)
    requires(ConstructibleFromT<T, Args...>)
{
#if MSVC
    if consteval {
        constructAtImpl(ptr, forwardCast<Args>(args)...);
        return;
    }
#endif

    ASSERT(ptr != nullptr, "invalid location for object");
    ::new (static_cast<void*>(ptr)) T(forwardCast<Args>(args)...);
}

template <typename T>
constexpr void beginLifetime(T* begin, T* end) noexcept
    requires(NonArrayT<T> && DefaultConstructibleT<T>)
{
    ASSERT(begin <= end, "invalid range");

    if consteval {
        for (; begin != end; ++begin) {
            constructAt(begin);
        }
    }
}

template <typename T>
constexpr void beginLifetime(T* loc) noexcept
    requires(NonArrayT<T> && DefaultConstructibleT<T>)
{
    if consteval {
        constructAt(loc);
    }
}

export template <NonArrayT T>
constexpr void destructAt(T* ptr) noexcept(DestructibleT<T>)
    requires(DestructibleT<T>)
{
    ASSERT(ptr != nullptr, "invalid location for object");

    if constexpr (TriviallyDestructibleT<T>) {
        return;
    }

    ptr->~T();
}

export template <AddressableT T, typename... Args>
constexpr void constructRangeArgs(T begin, T end, Args&&... args)
{
    for (; begin != end; ++begin) {
        constructAt(address(begin), forwardCast<Args>(args)...);
    }
}

export template <AddressableT T, typename U>
constexpr void constructRange(T dest, U begin, U end)
{
    if constexpr (triviallyCopyConstructible<T, U>()) {
        size_t size = static_cast<size_t>(end - begin);
        beginLifetime(dest, dest + size);
        memcopy(dest, begin, size);
        return;
    }

    for (; begin != end; ++begin, ++dest) {
        constructAt(address(dest), *begin);
    }
}

export template <AddressableT T, typename U>
constexpr void constructBackward(T dest, U begin, U end)
{
    if constexpr (triviallyCopyConstructible<T, U>()) {
        size_t size = static_cast<size_t>(end - begin);
        beginLifetime(dest - size, dest);
        memcopyBackward(dest, end, static_cast<size_t>(end - begin));
        return;
    }

    for (; end != begin;) {
        constructAt(address(--dest), *(--end));
    }
}

export template <AddressableT T, typename U>
constexpr void moveconstructRange(T dest, U begin, U end)
{
    if constexpr (triviallyMoveConstructible<T, U>()) {
        size_t size = static_cast<size_t>(end - begin);
        beginLifetime(dest, dest + size);
        memcopy(dest, begin, size);
        return;
    }

    for (; begin != end; ++begin, ++dest) {
        constructAt(address(dest), moveCast(*begin));
    }
}

export template <AddressableT T, typename U>
constexpr void moveconstructBackward(T dest, U begin, U end)
{
    if constexpr (triviallyMoveConstructible<T, U>()) {
        size_t size = static_cast<size_t>(end - begin);
        beginLifetime(dest - size, dest);
        memcopyBackward(dest, end, static_cast<size_t>(end - begin));
        return;
    }

    for (; end != begin;) {
        constructAt(address(--dest), moveCast(*(--end)));
    }
}

export template <AddressableT T>
constexpr void destructRange(T begin, T end)
{
    for (; begin != end; ++begin) {
        destructAt(address(begin));
    }
}

} // namespace mini::memory