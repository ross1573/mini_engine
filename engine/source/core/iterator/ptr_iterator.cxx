export module mini.core:ptr_iterator;

import :type.config;
import :type.transform;
import :type.category;
import :type.convert;
import :type.compare;
import :assert;
import :iterator;

namespace mini {

export template <PointerT T>
class PtrIterator {
private:
    template <PointerT U>
    friend class PtrIterator;

public:
    typedef RemovePointerT<T> Value;
    typedef Value* Pointer;
    typedef Value& Reference;

protected:
    Pointer m_ptr;

public:
    constexpr PtrIterator() noexcept;
    explicit constexpr PtrIterator(Pointer ptr) noexcept;

    template <PointerT U>
    constexpr PtrIterator(PtrIterator<U> const& other) noexcept
        requires(ConvertibleToT<U*, T*>);

    [[nodiscard]] constexpr Pointer address() const noexcept;
    [[nodiscard]] constexpr bool valid() const noexcept;

    template <PointerT U>
    [[nodiscard]] constexpr bool ownerEquals(PtrIterator<U> other) const noexcept
        requires(ConvertibleToT<U*, T*>);

    [[nodiscard]] constexpr Pointer operator->() const noexcept;
    [[nodiscard]] constexpr Reference operator*() const noexcept;
    [[nodiscard]] constexpr Reference operator[](offset_t offset) const noexcept;

    constexpr PtrIterator& operator++() noexcept;
    constexpr PtrIterator& operator--() noexcept;
    constexpr PtrIterator& operator+=(offset_t offset) noexcept;
    constexpr PtrIterator& operator-=(offset_t offset) noexcept;
    constexpr PtrIterator operator++(int) noexcept;
    constexpr PtrIterator operator--(int) noexcept;
    constexpr PtrIterator operator+(offset_t offset) const noexcept;
    constexpr PtrIterator operator-(offset_t offset) const noexcept;

    template <PointerT U>
    constexpr PtrIterator& operator=(PtrIterator<U> const& other) noexcept
        requires(ConvertibleToT<U*, T*>);
};

template <PointerT T>
constexpr PtrIterator<T>::PtrIterator() noexcept
    : m_ptr(nullptr)
{
}

template <PointerT T>
constexpr PtrIterator<T>::PtrIterator(Pointer ptr) noexcept
    : m_ptr(ptr)
{
}

template <PointerT T>
template <PointerT U>
constexpr PtrIterator<T>::PtrIterator(PtrIterator<U> const& other) noexcept
    requires(ConvertibleToT<U*, T*>)
    : m_ptr(other.m_ptr)
{
}

template <PointerT T>
template <PointerT U>
constexpr PtrIterator<T>& PtrIterator<T>::operator=(PtrIterator<U> const& other) noexcept
    requires(ConvertibleToT<U*, T*>)
{
    m_ptr = other.m_ptr;
    return *this;
}

template <PointerT T>
constexpr PtrIterator<T>::Pointer PtrIterator<T>::address() const noexcept
{
    return m_ptr;
}

template <PointerT T>
constexpr bool PtrIterator<T>::valid() const noexcept
{
    return m_ptr != nullptr;
}

template <PointerT T>
template <PointerT U>
constexpr bool PtrIterator<T>::ownerEquals(PtrIterator<U> other) const noexcept
    requires(ConvertibleToT<U*, T*>)
{
    return m_ptr != nullptr && other.m_ptr != nullptr;
}

template <PointerT T>
constexpr RemovePointerT<T>* PtrIterator<T>::operator->() const noexcept
{
    ASSERT(valid(), "invalid access on nullptr");
    return m_ptr;
}

template <PointerT T>
constexpr RemovePointerT<T>& PtrIterator<T>::operator*() const noexcept
{
    ASSERT(valid(), "invalid access on nullptr");
    return *m_ptr;
}

template <PointerT T>
constexpr RemovePointerT<T>& PtrIterator<T>::operator[](offset_t offset) const noexcept
{
    ASSERT(valid(), "invalid access on nullptr");
    return *(m_ptr + offset);
}

template <PointerT T>
constexpr PtrIterator<T>& PtrIterator<T>::operator++() noexcept
{
    ++m_ptr;
    return *this;
}

template <PointerT T>
constexpr PtrIterator<T>& PtrIterator<T>::operator--() noexcept
{
    --m_ptr;
    return *this;
}

template <PointerT T>
constexpr PtrIterator<T>& PtrIterator<T>::operator+=(offset_t offset) noexcept
{
    m_ptr += offset;
    return *this;
}

template <PointerT T>
constexpr PtrIterator<T>& PtrIterator<T>::operator-=(offset_t offset) noexcept
{
    m_ptr -= offset;
    return *this;
}

template <PointerT T>
constexpr PtrIterator<T> PtrIterator<T>::operator++(int) noexcept
{
    PtrIterator t(*this);
    ++(*this);
    return t;
}

template <PointerT T>
constexpr PtrIterator<T> PtrIterator<T>::operator--(int) noexcept
{
    PtrIterator t(*this);
    --(*this);
    return t;
}

template <PointerT T>
constexpr PtrIterator<T> PtrIterator<T>::operator+(offset_t offset) const noexcept
{
    PtrIterator t(*this);
    t += offset;
    return t;
}

template <PointerT T>
constexpr PtrIterator<T> PtrIterator<T>::operator-(offset_t offset) const noexcept
{
    PtrIterator t(*this);
    t -= offset;
    return t;
}

export template <PointerT T>
constexpr PtrIterator<T> operator+(offset_t offset, PtrIterator<T> iter) noexcept
{
    return iter + offset;
}

export template <PointerT T, PointerT U>
constexpr offset_t operator-(PtrIterator<T> lhs, PtrIterator<U> rhs) noexcept
{
    return static_cast<offset_t>(lhs.operator->() - rhs.operator->());
}

export template <PointerT T, PointerT U>
constexpr bool operator==(PtrIterator<T> lhs, PtrIterator<U> rhs) noexcept
    requires(EqualityComparableWithT<T, U>)
{
    return lhs.operator->() == rhs.operator->();
}

export template <PointerT T, PointerT U>
constexpr auto operator<=>(PtrIterator<T> lhs, PtrIterator<U> rhs) noexcept
    requires(ThreeWayComparableWithT<T, U>)
{
    return lhs.operator->() <=> rhs.operator->();
}

export template <PointerT T>
[[nodiscard]] constexpr bool validRange(PtrIterator<T> lhs, PtrIterator<T> rhs) noexcept
{
    return lhs.ownerEquals(rhs);
}

} // namespace mini