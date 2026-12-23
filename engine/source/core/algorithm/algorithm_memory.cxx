export module mini.core:algorithm_memory;

import :type.match;
import :type.transform;
import :type.assign;
import :cmemory;
import :memory_operation;

namespace mini::memory {

template <typename T, typename U>
consteval bool triviallyCopyAssignable() noexcept
{
    if constexpr (PointerT<T> && PointerT<U>) {
        using ValueT = RemoveConstT<RemovePointerT<T>>;
        using ValueU = RemoveConstT<RemovePointerT<U>>;

        return SameAsT<ValueT, ValueU> && TriviallyCopyAssignableT<ValueT>;
    }

    // TODO: contiguous iterator case
    return false;
}

template <typename T, typename U>
consteval bool triviallyMoveAssignable() noexcept
{
    if constexpr (PointerT<T> && PointerT<U>) {
        using ValueT = RemoveConstT<RemovePointerT<T>>;
        using ValueU = RemoveConstT<RemovePointerT<U>>;

        return SameAsT<ValueT, ValueU> && TriviallyMoveAssignableT<ValueT>;
    }

    // TODO: contiguous iterator case
    return false;
}

export template <typename T, typename U>
constexpr void copyRange(T dest, U begin, U end)
{
    if constexpr (triviallyCopyAssignable<T, U>()) {
        memcopy(dest, begin, static_cast<size_t>(end - begin));
        return;
    }

    for (; begin != end; ++begin, ++dest) {
        *address(dest) = *address(begin);
    }
}

export template <typename T, typename U>
constexpr void copyBackward(T dest, U begin, U end)
{
    if constexpr (triviallyCopyAssignable<T, U>()) {
        memcopyBackward(dest, end, static_cast<size_t>(end - begin));
        return;
    }

    for (; end != begin;) {
        *address(--dest) = *address(--end);
    }
}

export template <typename T, typename U>
constexpr void moveRange(T dest, U begin, U end)
{
    if constexpr (triviallyMoveAssignable<T, U>()) {
        memcopy(dest, begin, static_cast<size_t>(end - begin));
        return;
    }

    for (; begin != end; ++begin, ++dest) {
        *address(dest) = moveCast(*address(begin));
    }
}

export template <typename T, typename U>
constexpr void moveBackward(T dest, U begin, U end)
{
    if constexpr (triviallyMoveAssignable<T, U>()) {
        memcopyBackward(dest, end, static_cast<size_t>(end - begin));
        return;
    }

    for (; end != begin;) {
        *address(--dest) = moveCast(*address(--end));
    }
}

export template <typename T, typename U>
constexpr bool equalRange(T begin1, U begin2, U end2)
{
    for (; begin2 != end2; ++begin1, ++begin2) {
        if (*address(begin1) != *address(begin2)) {
            return false;
        }
    }

    return true;
}

export template <typename T, typename U>
constexpr bool equalRange(T begin1, T end1, U begin2, U end2)
{
    for (; begin1 != end1 && begin2 != end2; ++begin1, ++begin2) {
        if (*address(begin1) != *address(begin2)) {
            return false;
        }
    }

    return begin1 == end1 && begin2 == end2;
}

export template <typename T, typename U>
constexpr void fillRange(T begin, T end, U const& value)
{
    for (; begin != end; ++begin) {
        *address(begin) = value;
    }
}

export template <typename T, typename U>
constexpr T find(T first, T last, U const& value)
{
    for (; first != last; ++first) {
        if (*address(first) == value) {
            return first;
        }
    }

    return first;
}

export template <typename T, typename PredT>
constexpr T findIf(T first, T last, PredT pred)
{
    for (; first != last; ++first) {
        if (pred(*address(first))) {
            return first;
        }
    }

    return first;
}

export template <typename T, typename PredT>
constexpr T findIfNot(T first, T last, PredT pred)
{
    for (; first != last; ++first) {
        if (!pred(*address(first))) {
            return first;
        }
    }

    return first;
}

} // namespace mini::memory