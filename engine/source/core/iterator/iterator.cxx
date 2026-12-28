module;

#include <iterator>

export module mini.core:iterator;

import :type.config;
import :type.category;
import :type.match;
import :type.convert;
import :type.compare;
import :type.construct;
import :type.object;
import :forward;
import :move;

namespace mini {

export template <typename T>
concept ForwardIteratorT =                         //
    DefaultConstructibleT<T> &&                    //
    CopyableT<T> &&                                //
    EqualityComparableT<T> &&                      //
    !ConvertibleToT<size_t, T> &&                  //
    !ReferenceT<typename T::Value> &&              //
    PointerT<typename T::Pointer> &&               //
    ReferenceT<typename T::Reference> &&           //
    requires(T iter, T const citer, T const other) //
{
    { citer.valid() } -> BooleanTestableT;
    { citer.validWith(iter) } -> BooleanTestableT;
    { citer.validWith(other) } -> BooleanTestableT;

    { citer.address() } -> SameAsT<typename T::Pointer>;
    { citer.operator->() } -> SameAsT<typename T::Pointer>;

    { *iter } -> SameAsT<typename T::Reference>;
    { ++iter } -> SameAsT<T &>;
    { iter++ } -> SameAsT<T>;
};

export template <typename T>
concept BidirectionalIteratorT = //
    ForwardIteratorT<T> &&       //
    requires(T iter)             //
{
    { --iter } -> SameAsT<T &>;
    { iter-- } -> SameAsT<T>;
};

export template <typename T>
concept RandomAccessIteratorT =                                     //
    BidirectionalIteratorT<T> &&                                    //
    ComparableT<T> &&                                               //
    requires(T iter, T const citer, T const other, offset_t offset) //
{
    { iter += offset } -> SameAsT<T &>;
    { iter -= offset } -> SameAsT<T &>;
    { citer + offset } -> SameAsT<T>;
    { citer - offset } -> SameAsT<T>;
    { offset + citer } -> SameAsT<T>;
    { citer - other } -> SameAsT<offset_t>;
    { citer[offset] } -> SameAsT<typename T::Reference>;
};

export template <typename T, typename U>
concept IteratorCopyableFromT = //
    ForwardIteratorT<T> &&      //
    ForwardIteratorT<U> &&      //
    requires(T iter, U value) { *iter = forwardCast<U>(*value); };

export template <typename T, typename U>
concept IteratorMovableFromT = //
    ForwardIteratorT<T> &&     //
    ForwardIteratorT<U> &&     //
    requires(T iter, U value) { *iter = moveCast(*value); };

export template <typename Iter, typename T>
concept ForwardIteratableByT = //
    ForwardIteratorT<Iter> &&  //
    ConvertibleToT<typename Iter::Value, T>;

export template <typename Iter, typename T>
concept BidirectionalIteratableByT = //
    BidirectionalIteratorT<Iter> &&  //
    ConvertibleToT<typename Iter::Value, T>;

export template <typename Iter, typename T>
concept RandomAccessIteratableByT = //
    RandomAccessIteratorT<Iter> &&  //
    ConvertibleToT<typename Iter::Value, T>;

} // namespace mini

namespace mini {

export template <typename T>
constexpr T::Iterator begin(T &iter)
    requires(ForwardIteratorT<typename T::Iterator>)
{
    return iter.begin();
}

export template <typename T>
constexpr T::Iterator end(T &iter)
    requires(ForwardIteratorT<typename T::Iterator>)
{
    return iter.end();
}

export template <typename T>
constexpr T::ConstIterator begin(T const &iter)
    requires(ForwardIteratorT<typename T::ConstIterator>)
{
    return iter.begin();
}

export template <typename T>
constexpr T::ConstIterator end(T const &iter)
    requires(ForwardIteratorT<typename T::ConstIterator>)
{
    return iter.end();
}

export template <typename T>
constexpr T::ConstIterator cbegin(T const &iter)
    requires(ForwardIteratorT<typename T::ConstIterator>)
{
    return iter.begin();
}

export template <typename T>
constexpr T::ConstIterator cend(T const &iter)
    requires(ForwardIteratorT<typename T::ConstIterator>)
{
    return iter.end();
}

export template <RandomAccessIteratorT T>
constexpr bool validForward(T begin, T end) noexcept
{
    if (begin == end) {
        return true;
    }

    if (!begin.validWith(end)) {
        return false;
    }

    return begin < end;
}

export template <RandomAccessIteratorT T>
constexpr bool validBackward(T begin, T end) noexcept
{
    if (begin == end) {
        return true;
    }

    if (!begin.validWith(end)) {
        return false;
    }

    return begin > end;
}

} // namespace mini

// NOLINTBEGIN
namespace std {

template <mini::ForwardIteratorT T>
consteval auto iteratorCategory()
{
    if constexpr (mini::RandomAccessIteratorT<T>) {
        return std::random_access_iterator_tag{};
    } else if constexpr (mini::BidirectionalIteratorT<T>) {
        return std::bidirectional_iterator_tag{};
    } else {
        return std::forward_iterator_tag{};
    }
}

export template <mini::ForwardIteratorT T>
struct iterator_traits<T> {
    typedef decltype(iteratorCategory<T>()) iterator_category;
    typedef T::Value value_type;
    typedef T::Pointer pointer;
    typedef T::Reference reference;
    typedef mini::offset_t difference_type;
};

} // namespace std
// NOLINTEND