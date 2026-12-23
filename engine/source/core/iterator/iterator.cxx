module;

#include <iterator>

export module mini.core:iterator;

import :type.config;
import :type.category;
import :type.match;
import :type.convert;
import :type.compare;
import :type.object;
import :forward;
import :move;

namespace mini {

export template <typename T>
concept ForwardIteratorT =                         //
    CopyableT<T> &&                                //
    EqualityComparableT<T> &&                      //
    !ConvertibleToT<size_t, T> &&                  //
    !ReferenceT<typename T::Value> &&              //
    PointerT<typename T::Pointer> &&               //
    ReferenceT<typename T::Reference> &&           //
    requires(T iter, T const citer, T const other) //
{
    { citer.valid() } -> BooleanTestableT;
    { citer.validWith(other) } -> BooleanTestableT;
    { iter.increment() } -> BooleanTestableT;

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
    { iter.decrement() } -> BooleanTestableT;

    { --iter } -> SameAsT<T &>;
    { iter-- } -> SameAsT<T>;
};

export template <typename T>
concept RandomAccessIteratorT =                                     //
    BidirectionalIteratorT<T> &&                                    //
    ComparableT<T> &&                                               //
    requires(T iter, T const citer, T const other, offset_t offset) //
{
    { iter.advance(offset) } -> BooleanTestableT;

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
    requires(T iter, U value) { *iter = forwardCast<typename U::Value>(*value); };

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

} // namespace mini

// NOLINTBEGIN
export namespace std {

template <mini::ForwardIteratorT T>
struct iterator_traits<T> {
    typedef std::forward_iterator_tag iterator_category;
    typedef T::Value value_type;
    typedef T::Pointer pointer;
    typedef T::Reference reference;
    typedef mini::offset_t difference_type;
};

template <mini::BidirectionalIteratorT T>
struct iterator_traits<T> {
    typedef std::bidirectional_iterator_tag iterator_category;
    typedef T::Value value_type;
    typedef T::Pointer pointer;
    typedef T::Reference reference;
    typedef mini::offset_t difference_type;
};

template <mini::RandomAccessIteratorT T>
struct iterator_traits<T> {
    typedef std::random_access_iterator_tag iterator_category;
    typedef T::Value value_type;
    typedef T::Pointer pointer;
    typedef T::Reference reference;
    typedef mini::offset_t difference_type;
};

} // namespace std
// NOLINTEND