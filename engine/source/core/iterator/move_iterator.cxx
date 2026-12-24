export module mini.core:move_iterator;

import :type.config;
import :type.transform;
import :type.compare;
import :type.convert;
import :move;
import :iterator;

namespace mini {

export template <ForwardIteratorT T>
class MoveIterator {
private:
    template <ForwardIteratorT U>
    friend class MoveIterator;

public:
    typedef T::Value Value;
    typedef T::Pointer Pointer;
    typedef RemoveReferenceT<typename T::Reference>&& Reference;

protected:
    T m_iter;

public:
    constexpr MoveIterator() noexcept = default;
    explicit constexpr MoveIterator(T iter);

    template <ForwardIteratorT U>
    constexpr MoveIterator(MoveIterator<U> const& other)
        requires(ConvertibleToT<U const&, T>);

    [[nodiscard]] constexpr T const& base() const& noexcept;
    [[nodiscard]] constexpr T base() && noexcept;

    [[nodiscard]] constexpr Pointer address() const noexcept;
    [[nodiscard]] constexpr bool valid() const;

    template <ForwardIteratorT U>
    [[nodiscard]] constexpr bool ownerEquals(MoveIterator<U> const& other)
        requires(ConvertibleToT<U const&, T>);

    [[nodiscard]] constexpr Pointer operator->() const;
    [[nodiscard]] constexpr Reference operator*() const;
    [[nodiscard]] constexpr Reference operator[](offset_t offset) const
        requires(RandomAccessIteratorT<T>);

    constexpr MoveIterator& operator++();
    constexpr MoveIterator operator++(int);
    constexpr MoveIterator& operator--()
        requires(BidirectionalIteratorT<T>);
    constexpr MoveIterator operator--(int)
        requires(BidirectionalIteratorT<T>);
    constexpr MoveIterator& operator+=(offset_t offset)
        requires(RandomAccessIteratorT<T>);
    constexpr MoveIterator& operator-=(offset_t offset)
        requires(RandomAccessIteratorT<T>);
    constexpr MoveIterator operator+(offset_t offset) const
        requires(RandomAccessIteratorT<T>);
    constexpr MoveIterator operator-(offset_t offset) const
        requires(RandomAccessIteratorT<T>);

    template <ForwardIteratorT U>
    constexpr MoveIterator& operator=(MoveIterator<U> const& other)
        requires(ConvertibleToT<U const&, T>);
};

template <ForwardIteratorT T>
constexpr MoveIterator<T>::MoveIterator(T iter)
    : m_iter(iter)
{
}

template <ForwardIteratorT T>
template <ForwardIteratorT U>
constexpr MoveIterator<T>::MoveIterator(MoveIterator<U> const& other)
    requires(ConvertibleToT<U const&, T>)
    : m_iter(other.m_iter)
{
}

template <ForwardIteratorT T>
template <ForwardIteratorT U>
constexpr MoveIterator<T>& MoveIterator<T>::operator=(MoveIterator<U> const& other)
    requires(ConvertibleToT<U const&, T>)
{
    m_iter = other.m_iter;
    return *this;
}

template <ForwardIteratorT T>
constexpr T const& MoveIterator<T>::base() const& noexcept
{
    return m_iter;
}

template <ForwardIteratorT T>
constexpr T MoveIterator<T>::base() && noexcept
{
    return moveCast(m_iter);
}

template <ForwardIteratorT T>
constexpr MoveIterator<T>::Pointer MoveIterator<T>::address() const noexcept
{
    return m_iter.address();
}

template <ForwardIteratorT T>
constexpr bool MoveIterator<T>::valid() const
{
    return m_iter.valid();
}

template <ForwardIteratorT T>
template <ForwardIteratorT U>
constexpr bool MoveIterator<T>::ownerEquals(MoveIterator<U> const& other)
    requires(ConvertibleToT<U const&, T>)
{
    return m_iter.ownerEquals(other.m_iter);
}

template <ForwardIteratorT T>
constexpr MoveIterator<T>::Pointer MoveIterator<T>::operator->() const
{
    return m_iter.operator->();
}

template <ForwardIteratorT T>
constexpr MoveIterator<T>::Reference MoveIterator<T>::operator*() const
{
    return moveCast(*m_iter);
}

template <ForwardIteratorT T>
constexpr MoveIterator<T>::Reference MoveIterator<T>::operator[](offset_t offset) const
    requires(RandomAccessIteratorT<T>)
{
    return moveCast(m_iter[offset]);
}

template <ForwardIteratorT T>
constexpr MoveIterator<T>& MoveIterator<T>::operator++()
{
    ++m_iter;
    return *this;
}

template <ForwardIteratorT T>
constexpr MoveIterator<T> MoveIterator<T>::operator++(int)
{
    MoveIterator<T> tmp(*this);
    ++(*this);
    return tmp;
}

template <ForwardIteratorT T>
constexpr MoveIterator<T>& MoveIterator<T>::operator--()
    requires(BidirectionalIteratorT<T>)
{
    --m_iter;
    return *this;
}

template <ForwardIteratorT T>
constexpr MoveIterator<T> MoveIterator<T>::operator--(int)
    requires(BidirectionalIteratorT<T>)
{
    MoveIterator<T> tmp(*this);
    --(*this);
    return tmp;
}

template <ForwardIteratorT T>
constexpr MoveIterator<T>& MoveIterator<T>::operator+=(offset_t offset)
    requires(RandomAccessIteratorT<T>)
{
    m_iter += offset;
    return *this;
}

template <ForwardIteratorT T>
constexpr MoveIterator<T>& MoveIterator<T>::operator-=(offset_t offset)
    requires(RandomAccessIteratorT<T>)
{
    m_iter -= offset;
    return *this;
}

template <ForwardIteratorT T>
constexpr MoveIterator<T> MoveIterator<T>::operator+(offset_t offset) const
    requires(RandomAccessIteratorT<T>)
{
    MoveIterator tmp(*this);
    tmp += offset;
    return tmp;
}

template <ForwardIteratorT T>
constexpr MoveIterator<T> MoveIterator<T>::operator-(offset_t offset) const
    requires(RandomAccessIteratorT<T>)
{
    MoveIterator tmp(*this);
    tmp -= offset;
    return tmp;
}

export template <RandomAccessIteratorT T>
constexpr MoveIterator<T> operator+(offset_t offset, MoveIterator<T> iter)
{
    return iter + offset;
}

export template <RandomAccessIteratorT T, RandomAccessIteratorT U>
constexpr offset_t operator-(MoveIterator<T> const& lhs, MoveIterator<U> const& rhs)
{
    return lhs.base() - rhs.base();
}

export template <ForwardIteratorT T, ForwardIteratorT U>
constexpr bool operator==(MoveIterator<T> const& lhs, MoveIterator<U> const& rhs)
{
    return lhs.base() == rhs.base();
}

export template <RandomAccessIteratorT T, RandomAccessIteratorT U>
constexpr bool operator<(MoveIterator<T> const& lhs, MoveIterator<U> const& rhs)
{
    return lhs.base() < rhs.base();
}

export template <RandomAccessIteratorT T, RandomAccessIteratorT U>
constexpr bool operator>(MoveIterator<T> const& lhs, MoveIterator<U> const& rhs)
{
    return lhs.base() > rhs.base();
}

export template <RandomAccessIteratorT T, RandomAccessIteratorT U>
constexpr bool operator<=(MoveIterator<T> const& lhs, MoveIterator<U> const& rhs)
{
    return lhs.base() <= rhs.base();
}

export template <RandomAccessIteratorT T, RandomAccessIteratorT U>
constexpr bool operator>=(MoveIterator<T> const& lhs, MoveIterator<U> const& rhs)
{
    return lhs.base() >= rhs.base();
}

export template <RandomAccessIteratorT T, RandomAccessIteratorT U>
constexpr auto operator<=>(MoveIterator<T> const& lhs, MoveIterator<U> const& rhs)
    requires(ThreeWayComparableWithT<T, U>)
{
    return lhs.base() <=> rhs.base();
}

export template <RandomAccessIteratorT T>
[[nodiscard]] constexpr bool validRange(MoveIterator<T> const& lhs, MoveIterator<T> const& rhs)
{
    return validRange(lhs.base(), rhs.base());
}

} // namespace mini