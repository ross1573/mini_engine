export module mini.core:array_iterator;

import :type.match;
import :type.transform;
import :type.convert;
import :assert;
import :iterator;

namespace mini {

export template <typename T, typename ArrayT>
class ArrayIterator;

template <typename T, typename ArrayT, typename U, typename ArrayU>
concept ArrayIteratorConvertibleT = //
    ConvertibleToT<U*, T*> &&       //
    SameAsT<DecayT<ArrayT>, DecayT<ArrayU>>;

template <typename T, typename ArrayT>
class ArrayIterator {
public:
    typedef T Value;
    typedef T* Pointer;
    typedef T& Reference;

protected:
    Pointer m_ptr;
    ArrayT* m_array;

public:
    constexpr ArrayIterator() noexcept;

    template <typename U, typename ArrayU>
    constexpr ArrayIterator(ArrayIterator<U, ArrayU> other) noexcept
        requires(ArrayIteratorConvertibleT<T, ArrayT, U, ArrayU>);

    constexpr void reset() noexcept;

    [[nodiscard]] constexpr Pointer address() const noexcept;
    [[nodiscard]] constexpr bool valid() const noexcept;
    template <typename U, typename ArrayU>
    [[nodiscard]] constexpr bool validWith(ArrayIterator<U, ArrayU> other) const noexcept
        requires(ArrayIteratorConvertibleT<T, ArrayT, U, ArrayU>);

    [[nodiscard]] constexpr Pointer operator->() const noexcept;
    [[nodiscard]] constexpr Reference operator*() const noexcept;
    [[nodiscard]] constexpr Reference operator[](offset_t offset) const noexcept;

    constexpr ArrayIterator& operator++() noexcept;
    constexpr ArrayIterator& operator--() noexcept;
    constexpr ArrayIterator& operator+=(offset_t offset) noexcept;
    constexpr ArrayIterator& operator-=(offset_t offset) noexcept;
    constexpr ArrayIterator operator++(int) noexcept;
    constexpr ArrayIterator operator--(int) noexcept;
    constexpr ArrayIterator operator+(offset_t offset) const noexcept;
    constexpr ArrayIterator operator-(offset_t offset) const noexcept;

    template <typename U, typename ArrayU>
    constexpr ArrayIterator& operator=(ArrayIterator<U, ArrayU> other) noexcept
        requires(ArrayIteratorConvertibleT<T, ArrayT, U, ArrayU>);

protected:
    constexpr ArrayIterator(Pointer ptr, ArrayT* base) noexcept;

private:
    template <typename U, typename ArrayU>
    friend class ArrayIterator;
    friend ArrayT;
};

template <typename T, typename ArrayT>
constexpr ArrayIterator<T, ArrayT>::ArrayIterator() noexcept
    : m_ptr(nullptr)
    , m_array(nullptr)
{
}

template <typename T, typename ArrayT>
constexpr ArrayIterator<T, ArrayT>::ArrayIterator(Pointer ptr, ArrayT* base) noexcept
    : m_ptr(ptr)
    , m_array(base)
{
}

template <typename T, typename ArrayT>
template <typename U, typename ArrayU>
constexpr ArrayIterator<T, ArrayT>::ArrayIterator(ArrayIterator<U, ArrayU> other) noexcept
    requires(ArrayIteratorConvertibleT<T, ArrayT, U, ArrayU>)
    : m_ptr(static_cast<T*>(other.m_ptr))
    , m_array(other.m_array)
{
}

template <typename T, typename ArrayT>
template <typename U, typename ArrayU>
constexpr ArrayIterator<T, ArrayT>& ArrayIterator<T, ArrayT>::operator=(ArrayIterator<U, ArrayU> other) noexcept
    requires(ArrayIteratorConvertibleT<T, ArrayT, U, ArrayU>)
{
    m_ptr = static_cast<T*>(other.m_ptr);
    m_array = other.m_array;
    return *this;
}

template <typename T, typename ArrayT>
constexpr void ArrayIterator<T, ArrayT>::reset() noexcept
{
    if (m_array == nullptr) [[unlikely]] {
        return;
    }

    m_ptr = m_array->begin().m_ptr;
}

template <typename T, typename ArrayT>
constexpr ArrayIterator<T, ArrayT>::Pointer ArrayIterator<T, ArrayT>::address() const noexcept
{
    return m_ptr;
}

template <typename T, typename ArrayT>
constexpr bool ArrayIterator<T, ArrayT>::valid() const noexcept
{
    return m_array != nullptr && m_array->valid(*this);
}

template <typename T, typename ArrayT>
template <typename U, typename ArrayU>
constexpr bool ArrayIterator<T, ArrayT>::validWith(ArrayIterator<U, ArrayU> other) const noexcept
    requires(ArrayIteratorConvertibleT<T, ArrayT, U, ArrayU>)
{
    return m_array != nullptr && m_array->validWith(*this, other);
}

template <typename T, typename ArrayT>
constexpr T* ArrayIterator<T, ArrayT>::operator->() const noexcept
{
    ASSERT(valid(), "invalid access");
    return m_ptr;
}

template <typename T, typename ArrayT>
constexpr T& ArrayIterator<T, ArrayT>::operator*() const noexcept
{
    ASSERT(valid(), "invalid access");
    return *m_ptr;
}

template <typename T, typename ArrayT>
constexpr T& ArrayIterator<T, ArrayT>::operator[](offset_t offset) const noexcept
{
    ArrayIterator t(*this);
    t += offset;
    return *t;
}

template <typename T, typename ArrayT>
constexpr ArrayIterator<T, ArrayT>& ArrayIterator<T, ArrayT>::operator++() noexcept
{
    ++m_ptr;
    return *this;
}

template <typename T, typename ArrayT>
constexpr ArrayIterator<T, ArrayT>& ArrayIterator<T, ArrayT>::operator--() noexcept
{
    --m_ptr;
    return *this;
}

template <typename T, typename ArrayT>
constexpr ArrayIterator<T, ArrayT>& ArrayIterator<T, ArrayT>::operator+=(offset_t offset) noexcept
{
    m_ptr += offset;
    return *this;
}

template <typename T, typename ArrayT>
constexpr ArrayIterator<T, ArrayT>& ArrayIterator<T, ArrayT>::operator-=(offset_t offset) noexcept
{
    m_ptr -= offset;
    return *this;
}

template <typename T, typename ArrayT>
constexpr ArrayIterator<T, ArrayT> ArrayIterator<T, ArrayT>::operator++(int) noexcept
{
    ArrayIterator t(*this);
    ++(*this);
    return t;
}

template <typename T, typename ArrayT>
constexpr ArrayIterator<T, ArrayT> ArrayIterator<T, ArrayT>::operator--(int) noexcept
{
    ArrayIterator t(*this);
    --(*this);
    return t;
}

template <typename T, typename ArrayT>
constexpr ArrayIterator<T, ArrayT> ArrayIterator<T, ArrayT>::operator+(offset_t offset) const noexcept
{
    ArrayIterator t(*this);
    t.m_ptr += offset;
    return t;
}

template <typename T, typename ArrayT>
constexpr ArrayIterator<T, ArrayT> ArrayIterator<T, ArrayT>::operator-(offset_t offset) const noexcept
{
    ArrayIterator t(*this);
    t.m_ptr -= offset;
    return t;
}

export template <typename T, typename ArrayT>
constexpr ArrayIterator<T, ArrayT> operator+(offset_t offset, ArrayIterator<T, ArrayT> other) noexcept
{
    return other + offset;
}

export template <typename T, typename ArrayT, typename U, typename ArrayU>
constexpr offset_t operator-(ArrayIterator<T, ArrayT> lhs, ArrayIterator<U, ArrayU> rhs) noexcept
    requires(SameAsT<DecayT<ArrayT>, DecayT<ArrayU>>)
{
    ASSERT(lhs.ownerEquals(rhs), "cannot get distance across different container");
    return static_cast<offset_t>(lhs.address() - rhs.address());
}

export template <typename T, typename ArrayT, typename U, typename ArrayU>
constexpr bool operator==(ArrayIterator<T, ArrayT> lhs, ArrayIterator<U, ArrayU> rhs) noexcept
    requires(SameAsT<DecayT<ArrayT>, DecayT<ArrayU>> && EqualityComparableWithT<T*, U*>)
{
    return lhs.address() == rhs.address();
}

export template <typename T, typename ArrayT, typename U, typename ArrayU>
constexpr auto operator<=>(ArrayIterator<T, ArrayT> lhs, ArrayIterator<U, ArrayU> rhs) noexcept
    requires(SameAsT<DecayT<ArrayT>, DecayT<ArrayU>> && ThreeWayComparableWithT<T*, U*>)
{
    ASSERT(lhs.ownerEquals(rhs), "cannot compare across different container");
    return lhs.address() <=> rhs.address();
}

} // namespace mini