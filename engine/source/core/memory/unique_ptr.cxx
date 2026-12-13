export module mini.core:unique_ptr;

import :type.config;
import :type.category;
import :type.convert;
import :type.compare;
import :assert;
import :swap;
import :deleter;
import :ptr_view;

namespace mini {

export template <NonReferenceT T, DeleterT<T> DelT = DefaultDeleter<T>>
class UniquePtr {
private:
    template <NonReferenceT U, DeleterT<U> DelU>
    friend class UniquePtr;

public:
    typedef T Value;
    typedef T* Pointer;
    typedef T& Reference;

private:
    Pointer m_ptr;
    [[emptyable_address]] DelT m_deleter;

public:
    constexpr UniquePtr() noexcept;
    constexpr ~UniquePtr() noexcept;
    constexpr UniquePtr(UniquePtr&& other) noexcept;
    explicit constexpr UniquePtr(Pointer ptr) noexcept;
    constexpr UniquePtr(Pointer ptr, DelT const& deleter) noexcept;
    constexpr UniquePtr(Pointer ptr, DelT&& deleter) noexcept;
    constexpr UniquePtr(nullptr_t) noexcept;

    template <NonReferenceT U, DeleterT<U> DelU>
    constexpr UniquePtr(UniquePtr<T, DelU>&& other) noexcept
        requires ConvertibleToT<U*, T*> && ConvertibleToT<DelU, DelT>;

    [[nodiscard]] constexpr Pointer get() const noexcept;
    [[nodiscard]] constexpr bool valid() const noexcept;

    [[nodiscard]] constexpr Pointer detach() noexcept;
    constexpr void swap(UniquePtr& other) noexcept;
    constexpr void reset(nullptr_t) noexcept;
    constexpr void reset(Pointer ptr = Pointer()) noexcept;
    template <NonReferenceT U>
    constexpr void reset(U* ptr) noexcept
        requires ConvertibleToT<U*, T*>;

    [[nodiscard]] constexpr Pointer operator->() const noexcept;
    [[nodiscard]] constexpr Reference operator*() const noexcept;

    template <NonReferenceT U>
    constexpr operator PtrView<U>() const noexcept
        requires ConvertibleToT<T*, U*>;

    constexpr UniquePtr& operator=(nullptr_t) noexcept;
    constexpr UniquePtr& operator=(UniquePtr&& other) noexcept;

    template <NonReferenceT U, DeleterT<U> DelU>
    constexpr UniquePtr& operator=(UniquePtr<U, DelU>&& other) noexcept
        requires ConvertibleToT<U*, T*> && ConvertibleToT<DelU, DelT>;

public:
    template <NonReferenceT U, DeleterT<U> DelU>
    UniquePtr(UniquePtr<T, DelU> const&) = delete;
    UniquePtr(UniquePtr const&) = delete;

    template <NonReferenceT U, DeleterT<U> DelU>
    UniquePtr& operator=(UniquePtr<U, DelU> const&) = delete;
    UniquePtr& operator=(UniquePtr const&) = delete;
};

template <NonReferenceT T, DeleterT<T> DelT>
constexpr UniquePtr<T, DelT>::UniquePtr() noexcept
    : m_ptr(nullptr)
    , m_deleter{}
{
}

template <NonReferenceT T, DeleterT<T> DelT>
constexpr UniquePtr<T, DelT>::~UniquePtr() noexcept
{
    m_deleter(m_ptr);
    m_ptr = nullptr;
}

template <NonReferenceT T, DeleterT<T> DelT>
constexpr UniquePtr<T, DelT>::UniquePtr(UniquePtr&& other) noexcept
    : m_ptr(other.m_ptr)
    , m_deleter(moveCast(other.m_deleter))
{
    other.m_ptr = nullptr;
}

template <NonReferenceT T, DeleterT<T> DelT>
constexpr UniquePtr<T, DelT>::UniquePtr(Pointer ptr) noexcept
    : m_ptr(ptr)
    , m_deleter{}
{
}

template <NonReferenceT T, DeleterT<T> DelT>
constexpr UniquePtr<T, DelT>::UniquePtr(Pointer ptr, DelT const& del) noexcept
    : m_ptr(ptr)
    , m_deleter(del)
{
}

template <NonReferenceT T, DeleterT<T> DelT>
constexpr UniquePtr<T, DelT>::UniquePtr(Pointer ptr, DelT&& del) noexcept
    : m_ptr(ptr)
    , m_deleter(moveCast(del))
{
}

template <NonReferenceT T, DeleterT<T> DelT>
constexpr UniquePtr<T, DelT>::UniquePtr(nullptr_t) noexcept
    : m_ptr(nullptr)
    , m_deleter{}
{
}

template <NonReferenceT T, DeleterT<T> DelT>
template <NonReferenceT U, DeleterT<U> DelU>
constexpr UniquePtr<T, DelT>::UniquePtr(UniquePtr<T, DelU>&& other) noexcept
    requires ConvertibleToT<U*, T*> && ConvertibleToT<DelU, DelT>
    : m_ptr(static_cast<Pointer>(other.m_ptr))
    , m_deleter(moveCast(other.m_deleter))
{
}

template <NonReferenceT T, DeleterT<T> DelT>
constexpr UniquePtr<T, DelT>::Pointer UniquePtr<T, DelT>::get() const noexcept
{
    return m_ptr;
}

template <NonReferenceT T, DeleterT<T> DelT>
constexpr bool UniquePtr<T, DelT>::valid() const noexcept
{
    if (m_ptr == nullptr) {
        return false;
    }

    if constexpr (ValidatableT<T>) {
        return m_ptr->valid();
    }

    return true;
}

template <NonReferenceT T, DeleterT<T> DelT>
constexpr UniquePtr<T, DelT>::Pointer UniquePtr<T, DelT>::detach() noexcept
{
    Pointer tmp = m_ptr;
    m_ptr = nullptr;
    return tmp;
}

template <NonReferenceT T, DeleterT<T> DelT>
constexpr void UniquePtr<T, DelT>::swap(UniquePtr& other) noexcept
{
    mini::swap(m_ptr, other.m_ptr);
    mini::swap(m_deleter, other.m_deleter);
}

template <NonReferenceT T, DeleterT<T> DelT>
constexpr void UniquePtr<T, DelT>::reset(nullptr_t) noexcept
{
    m_deleter(m_ptr);
    m_ptr = nullptr;
}

template <NonReferenceT T, DeleterT<T> DelT>
constexpr void UniquePtr<T, DelT>::reset(Pointer ptr) noexcept
{
    m_deleter(m_ptr);
    m_ptr = ptr;
}

template <NonReferenceT T, DeleterT<T> DelT>
template <NonReferenceT U>
constexpr void UniquePtr<T, DelT>::reset(U* ptr) noexcept
    requires ConvertibleToT<U*, T*>
{
    m_deleter(m_ptr);
    m_ptr = static_cast<Pointer>(ptr);
}

template <NonReferenceT T, DeleterT<T> DelT>
constexpr UniquePtr<T, DelT>::Pointer UniquePtr<T, DelT>::operator->() const noexcept
{
    ASSERT(valid(), "deference on invalid object pointer");
    return m_ptr;
}

template <NonReferenceT T, DeleterT<T> DelT>
constexpr UniquePtr<T, DelT>::Reference UniquePtr<T, DelT>::operator*() const noexcept
{
    ASSERT(valid(), "deference on invalid object pointer");
    return *m_ptr;
}

template <NonReferenceT T, DeleterT<T> DelT>
template <NonReferenceT U>
constexpr UniquePtr<T, DelT>::operator PtrView<U>() const noexcept
    requires ConvertibleToT<T*, U*>
{
    return PtrView<U>(m_ptr);
}

template <NonReferenceT T, DeleterT<T> DelT>
constexpr UniquePtr<T, DelT>& UniquePtr<T, DelT>::operator=(nullptr_t) noexcept
{
    m_deleter(m_ptr);
    m_ptr = nullptr;
    return *this;
}

template <NonReferenceT T, DeleterT<T> DelT>
constexpr UniquePtr<T, DelT>& UniquePtr<T, DelT>::operator=(UniquePtr&& other) noexcept
{
    m_deleter(m_ptr);
    m_ptr = other.m_ptr;
    m_deleter = moveCast(other.m_deleter);
    other.m_ptr = nullptr;
    return *this;
}

template <NonReferenceT T, DeleterT<T> DelT>
template <NonReferenceT U, DeleterT<U> DelU>
constexpr UniquePtr<T, DelT>& UniquePtr<T, DelT>::operator=(UniquePtr<U, DelU>&& other) noexcept
    requires ConvertibleToT<U*, T*> && ConvertibleToT<DelU, DelT>
{
    m_deleter(m_ptr);
    m_ptr = static_cast<Pointer>(other.m_ptr);
    m_deleter = moveCast(other.m_deleter);
    other.m_ptr = nullptr;
    return *this;
}

export template <NonReferenceT T, typename... Args>
constexpr UniquePtr<T> makeUnique(Args&&... args)
    requires ConstructibleFromT<T, Args...>
{
    return UniquePtr<T>(new T(forwardCast<Args>(args)...));
}

export template <NonReferenceT T, DeleterT<T> DelT, NonReferenceT U, DeleterT<U> DelU>
constexpr bool operator==(UniquePtr<T, DelT> const& lhs, UniquePtr<U, DelU> const& rhs) noexcept
    requires EqualityComparableWithT<T*, U*>
{
    return lhs.get() == rhs.get();
}

export template <NonReferenceT T, DeleterT<T> DelT, NonReferenceT U, DeleterT<U> DelU>
constexpr bool operator<=>(UniquePtr<T, DelT> const& lhs, UniquePtr<U, DelU> const& rhs) noexcept
    requires ThreeWayComparableWithT<T*, U*>
{
    return lhs.get() <=> rhs.get();
}

export template <NonReferenceT T, DeleterT<T> DelT>
constexpr bool operator==(UniquePtr<T, DelT> const& ptr, nullptr_t) noexcept
{
    return ptr.get() == nullptr;
}

export template <NonReferenceT T, DeleterT<T> DelT>
constexpr bool operator<=>(UniquePtr<T, DelT> const& ptr, nullptr_t) noexcept
{
    return ptr.get() <=> nullptr;
}

} // namespace mini