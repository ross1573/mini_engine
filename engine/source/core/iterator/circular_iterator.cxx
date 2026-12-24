export module mini.core:circular_iterator;

import :type.match;
import :type.transform;
import :type.convert;
import :assert;
import :iterator;

namespace mini {

export template <typename T, typename CircularT>
class CircularIterator;

template <typename T, typename CircularT, typename U, typename CircularU>
concept CircularIteratorConvertibleT = //
    ConvertibleToT<U*, T*> &&          //
    SameAsT<DecayT<CircularT>, DecayT<CircularU>>;

template <typename T, typename CircularT>
class CircularIterator {
public:
    typedef T Value;
    typedef T* Pointer;
    typedef T& Reference;

protected:
    size_t m_offset;
    size_t m_capacity;
    Pointer m_begin;
    CircularT* m_circular;

public:
    constexpr CircularIterator() noexcept;

    template <typename U, typename CircularU>
    constexpr CircularIterator(CircularIterator<U, CircularU> const& other) noexcept
        requires(CircularIteratorConvertibleT<T, CircularT, U, CircularU>);

    constexpr void reset() noexcept;

    [[nodiscard]] constexpr Pointer address() const noexcept;
    [[nodiscard]] constexpr bool valid() const noexcept;

    template <typename U, typename CircularU>
    [[nodiscard]] constexpr bool ownerEquals(CircularIterator<U, CircularU> const& other) const noexcept
        requires(CircularIteratorConvertibleT<T, CircularT, U, CircularU>);

    [[nodiscard]] constexpr Pointer operator->() const noexcept;
    [[nodiscard]] constexpr Reference operator*() const noexcept;
    [[nodiscard]] constexpr Reference operator[](offset_t offset) const noexcept;

    constexpr CircularIterator& operator++() noexcept;
    constexpr CircularIterator& operator--() noexcept;
    constexpr CircularIterator& operator+=(offset_t offset) noexcept;
    constexpr CircularIterator& operator-=(offset_t offset) noexcept;
    constexpr CircularIterator operator++(int) noexcept;
    constexpr CircularIterator operator--(int) noexcept;
    constexpr CircularIterator operator+(offset_t offset) const noexcept;
    constexpr CircularIterator operator-(offset_t offset) const noexcept;

    template <typename U, typename CircularU>
    constexpr CircularIterator& operator=(CircularIterator<U, CircularU> const& other) noexcept
        requires(CircularIteratorConvertibleT<T, CircularT, U, CircularU>);

protected:
    constexpr CircularIterator(size_t idx, size_t cap, Pointer first, CircularT* base) noexcept;

    template <typename U, typename C>
    friend class CircularIterator;
    friend CircularT;

    template <typename U, typename CircularU, typename Y, typename CircularY>
    friend constexpr offset_t operator-(CircularIterator<U, CircularU> const& lhs,
                                        CircularIterator<Y, CircularY> const& rhs) noexcept
        requires(SameAsT<DecayT<CircularU>, DecayT<CircularY>>);

    template <typename U, typename CircularU, typename Y, typename CircularY>
    friend constexpr bool operator==(CircularIterator<U, CircularU> const& lhs,
                                     CircularIterator<Y, CircularY> const& rhs) noexcept
        requires(SameAsT<DecayT<CircularU>, DecayT<CircularY>> && EqualityComparableWithT<U*, Y*>);

    template <typename U, typename CircularU, typename Y, typename CircularY>
    friend constexpr auto operator<=>(CircularIterator<U, CircularU> const& lhs,
                                      CircularIterator<Y, CircularY> const& rhs) noexcept
        requires(SameAsT<DecayT<CircularU>, DecayT<CircularY>> && ThreeWayComparableWithT<U*, Y*>);

    template <typename U, typename CircularU>
    friend constexpr bool validRange(CircularIterator<U, CircularU> const& lhs,
                                     CircularIterator<U, CircularU> const& rhs) noexcept;
};

template <typename T, typename CircularT>
constexpr CircularIterator<T, CircularT>::CircularIterator() noexcept
    : m_offset(0)
    , m_capacity(0)
    , m_begin(nullptr)
    , m_circular(nullptr)
{
}

template <typename T, typename CircularT>
constexpr CircularIterator<T, CircularT>::CircularIterator(size_t idx,
                                                           size_t cap,
                                                           Pointer first,
                                                           CircularT* base) noexcept
    : m_offset(idx)
    , m_capacity(cap)
    , m_begin(first)
    , m_circular(base)
{
}

template <typename T, typename CircularT>
template <typename U, typename CircularU>
constexpr CircularIterator<T, CircularT>::CircularIterator(CircularIterator<U, CircularU> const& other) noexcept
    requires(CircularIteratorConvertibleT<T, CircularT, U, CircularU>)
    : m_offset(other.m_offset)
    , m_capacity(other.m_capacity)
    , m_begin(other.m_begin)
    , m_circular(other.m_circular)
{
}

template <typename T, typename CircularT>
template <typename U, typename CircularU>
constexpr CircularIterator<T, CircularT>& CircularIterator<T, CircularT>::operator=(
    CircularIterator<U, CircularU> const& other) noexcept
    requires(CircularIteratorConvertibleT<T, CircularT, U, CircularU>)
{
    m_offset = other.m_offset;
    m_capacity = other.m_capacity;
    m_begin = other.m_begin;
    m_circular = other.m_circular;
    return *this;
}

template <typename T, typename CircularT>
constexpr CircularIterator<T, CircularT>::Pointer CircularIterator<T, CircularT>::address() const noexcept
{
    return m_begin + (m_offset == 0 ? 0 : (m_offset % m_capacity));
}

template <typename T, typename CircularT>
constexpr bool CircularIterator<T, CircularT>::valid() const noexcept
{
    return m_circular != nullptr && m_circular->validIterator(*this);
}

template <typename T, typename CircularT>
template <typename U, typename CircularU>
constexpr bool CircularIterator<T, CircularT>::ownerEquals(CircularIterator<U, CircularU> const& other) const noexcept
    requires(CircularIteratorConvertibleT<T, CircularT, U, CircularU>)
{
    return m_circular != nullptr && m_circular == other.m_circular;
}

template <typename T, typename CircularT>
constexpr void CircularIterator<T, CircularT>::reset() noexcept
{
    if (m_circular == nullptr) [[unlikely]] {
        return;
    }

    CircularIterator curbegin = m_circular->begin();
    m_begin = curbegin.m_begin;
    m_offset = curbegin.m_offset;
}

template <typename T, typename CircularT>
constexpr T* CircularIterator<T, CircularT>::operator->() const noexcept
{
    ASSERT(valid(), "invalid access");
    return m_begin + (m_offset % m_capacity);
}

template <typename T, typename CircularT>
constexpr T& CircularIterator<T, CircularT>::operator*() const noexcept
{
    ASSERT(valid(), "invalid access");
    return *(m_begin + (m_offset % m_capacity));
}

template <typename T, typename CircularT>
constexpr T& CircularIterator<T, CircularT>::operator[](offset_t const offset) const noexcept
{
    CircularIterator tmp(*this);
    tmp += offset;
    return *tmp;
}

template <typename T, typename CircularT>
constexpr CircularIterator<T, CircularT>& CircularIterator<T, CircularT>::operator++() noexcept
{
    ++m_offset;
    return *this;
}

template <typename T, typename CircularT>
constexpr CircularIterator<T, CircularT>& CircularIterator<T, CircularT>::operator--() noexcept
{
    --m_offset;
    return *this;
}

template <typename T, typename CircularT>
constexpr CircularIterator<T, CircularT>& CircularIterator<T, CircularT>::operator+=(offset_t offset) noexcept
{
    m_offset = static_cast<size_t>(static_cast<offset_t>(m_offset) + offset);
    return *this;
}

template <typename T, typename CircularT>
constexpr CircularIterator<T, CircularT>& CircularIterator<T, CircularT>::operator-=(offset_t offset) noexcept
{
    m_offset = static_cast<size_t>(static_cast<offset_t>(m_offset) - offset);
    return *this;
}

template <typename T, typename CircularT>
constexpr CircularIterator<T, CircularT> CircularIterator<T, CircularT>::operator++(int) noexcept
{
    CircularIterator tmp(*this);
    ++(*this);
    return tmp;
}

template <typename T, typename CircularT>
constexpr CircularIterator<T, CircularT> CircularIterator<T, CircularT>::operator--(int) noexcept
{
    CircularIterator tmp(*this);
    --(*this);
    return tmp;
}

template <typename T, typename CircularT>
constexpr CircularIterator<T, CircularT> CircularIterator<T, CircularT>::operator+(offset_t offset) const noexcept
{
    CircularIterator tmp(*this);
    tmp += offset;
    return tmp;
}

template <typename T, typename CircularT>
constexpr CircularIterator<T, CircularT> CircularIterator<T, CircularT>::operator-(offset_t offset) const noexcept
{
    CircularIterator tmp(*this);
    tmp -= offset;
    return tmp;
}

export template <typename T, typename CircularT>
constexpr CircularIterator<T, CircularT> operator+(offset_t offset, CircularIterator<T, CircularT> const& iter) noexcept
{
    return iter + offset;
}

export template <typename T, typename CircularT, typename U, typename CircularU>
constexpr offset_t operator-(CircularIterator<T, CircularT> const& lhs,
                             CircularIterator<U, CircularU> const& rhs) noexcept
    requires(SameAsT<DecayT<CircularT>, DecayT<CircularU>>)
{
    ASSERT(lhs.m_begin == rhs.m_begin);
    return static_cast<offset_t>(lhs.m_offset) - static_cast<offset_t>(rhs.m_offset);
}

export template <typename T, typename CircularT, typename U, typename CircularU>
constexpr bool operator==(CircularIterator<T, CircularT> const& lhs, CircularIterator<U, CircularU> const& rhs) noexcept
    requires(SameAsT<DecayT<CircularT>, DecayT<CircularU>> && EqualityComparableWithT<T*, U*>)
{
    return (lhs.m_offset == rhs.m_offset) && (lhs.m_begin == rhs.m_begin);
}

export template <typename T, typename CircularT, typename U, typename CircularU>
constexpr auto operator<=>(CircularIterator<T, CircularT> const& lhs,
                           CircularIterator<U, CircularU> const& rhs) noexcept
    requires(SameAsT<DecayT<CircularT>, DecayT<CircularU>> && ThreeWayComparableWithT<T*, U*>)
{
    ASSERT(lhs.m_begin == rhs.m_begin);
    return lhs.m_offset <=> rhs.m_offset;
}

export template <typename T, typename CircularT>
[[nodiscard]] constexpr bool validRange(CircularIterator<T, CircularT> const& lhs,
                                        CircularIterator<T, CircularT> const& rhs) noexcept
{
    return lhs.ownerEquals(rhs) && lhs.m_circular->validRange(lhs, rhs);
}

} // namespace mini