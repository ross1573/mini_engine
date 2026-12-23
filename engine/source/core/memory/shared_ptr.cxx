export module mini.core:shared_ptr;

import :type.config;
import :type.category;
import :type.transform;
import :type.convert;
import :type.compare;
import :type.construct;
import :assert;
import :move;
import :swap;
import :memory_operation;
import :allocator;
import :deleter;
import :shared_counter;
import :ptr_view;

namespace mini {

template <typename T, typename AllocT, typename DelT>
class SharedBlock;

template <typename T, typename AllocT>
class InplaceSharedBlock;

export template <NonReferenceT T>
class WeakPtr;

template <typename ArgT, typename T>
concept SharedPtrPlaceableT = //
    NonReferenceT<ArgT> &&    //
    ConvertibleToT<ArgT*, T*>;

template <typename T,
          typename DelArgT,
          typename AllocArgT = UnboundAllocator,
          typename DelT = RemoveConstRefT<DelArgT>,
          typename AllocT = RemoveConstRefT<AllocArgT>>
concept SharedBlockPlaceableT =  //
    DeleterT<DelT, T> &&         //
    UnboundAllocatorT<AllocT> && //
    RebindableWithT<AllocT, SharedBlock<T, AllocT, DelT>>;

template <typename T,
          typename AllocArgT = UnboundAllocator,
          typename AllocT = RemoveConstRefT<AllocArgT>>
concept InplaceSharedBlockPlaceableT = //
    UnboundAllocatorT<AllocT> &&       //
    RebindableWithT<AllocT, InplaceSharedBlock<T, AllocT>>;

template <typename T, typename AllocT, typename DelT>
class SharedBlock : public SharedCounter {
private:
    T* m_ptr;
    [[emptyable_address]] AllocT m_alloc;
    [[emptyable_address]] DelT m_deleter;

public:
    template <typename AllocArgT, typename DelArgT>
    constexpr SharedBlock(T* ptr, AllocArgT&& alloc, DelArgT&& del) noexcept
        : SharedCounter()
        , m_ptr(ptr)
        , m_alloc(forwardCast<AllocArgT>(alloc))
        , m_deleter(forwardCast<DelArgT>(del))
    {
    }

    constexpr T* get() noexcept { return m_ptr; }

protected:
    constexpr void deletePointer() noexcept override
    {
        m_deleter(m_ptr);
        m_ptr = nullptr;
    }

    constexpr void deleteSharedBlock() noexcept override
    {
        using mini::rebind;
        auto alloc = rebind<SharedBlock>(moveCast(m_alloc));
        memory::destructAt(this);
        alloc.deallocate(this, 1);
    }

public:
    SharedBlock(SharedBlock const&) = delete;
    SharedBlock(SharedBlock&&) = delete;

    SharedBlock& operator=(SharedBlock const&) = delete;
    SharedBlock& operator=(SharedBlock&&) = delete;
};

template <typename T, typename AllocT>
class InplaceSharedBlock : public SharedCounter {
private:
    alignas(alignof(T)) byte m_buffer[sizeof(T)];
    [[emptyable_address]] AllocT m_alloc;

public:
    template <typename AllocArgT, typename... Args>
    InplaceSharedBlock(AllocArgT&& alloc, Args&&... args) noexcept(NoThrowConstructibleFromT<T, Args...>)
        requires(ConstructibleFromT<T, Args...>)
        : SharedCounter()
        , m_alloc(forwardCast<AllocArgT>(alloc))
    {
        T* ptr = reinterpret_cast<T*>(&m_buffer[0]);
        memory::constructAt(ptr, forwardCast<Args>(args)...);
    }

    T* get() noexcept { return reinterpret_cast<T*>(&m_buffer[0]); }

protected:
    void deletePointer() noexcept override
    {
        T* ptr = reinterpret_cast<T*>(&m_buffer[0]);
        memory::destructAt(ptr);
    }

    void deleteSharedBlock() noexcept override
    {
        using mini::rebind;
        auto alloc = rebind<InplaceSharedBlock>(moveCast(m_alloc));
        memory::destructAt(this);
        alloc.deallocate(this, 1);
    }

public:
    InplaceSharedBlock(InplaceSharedBlock const&) = delete;
    InplaceSharedBlock(InplaceSharedBlock&&) = delete;

    InplaceSharedBlock& operator=(InplaceSharedBlock const&) = delete;
    InplaceSharedBlock& operator=(InplaceSharedBlock&&) = delete;
};

export template <NonReferenceT T>
class SharedPtr {
private:
    template <NonReferenceT U>
    friend class SharedPtr;
    template <NonReferenceT U>
    friend class WeakPtr;

public:
    typedef T Value;
    typedef T* Pointer;
    typedef T& Reference;

private:
    Pointer m_ptr;
    SharedCounter* m_counter;

public:
    constexpr SharedPtr() noexcept;
    constexpr ~SharedPtr();
    constexpr SharedPtr(SharedPtr const& other) noexcept;
    constexpr SharedPtr(SharedPtr&& other) noexcept;
    template <typename U>
    constexpr SharedPtr(SharedPtr<U> const& other) noexcept
        requires(SharedPtrPlaceableT<U, T>);
    template <typename U>
    constexpr SharedPtr(SharedPtr<U>&& other) noexcept
        requires(SharedPtrPlaceableT<U, T>);
    constexpr SharedPtr(nullptr_t) noexcept;
    template <NonReferenceT U>
    constexpr SharedPtr(SharedPtr<U> const& other, Pointer ptr) noexcept;
    template <NonReferenceT U>
    constexpr SharedPtr(SharedPtr<U>&& other, Pointer ptr) noexcept;

    template <typename U>
    explicit constexpr SharedPtr(U* ptr) noexcept
        requires(SharedPtrPlaceableT<U, T> && SharedBlockPlaceableT<U, DefaultDeleter<U>>);
    template <typename U, typename DelArgT>
    constexpr SharedPtr(U* ptr, DelArgT&& deleter) noexcept
        requires(SharedPtrPlaceableT<U, T> && SharedBlockPlaceableT<U, DelArgT>);
    template <typename U, typename DelArgT, typename AllocArgT>
    constexpr SharedPtr(U* ptr, DelArgT&& deleter, AllocArgT&& allocator) noexcept
        requires(SharedPtrPlaceableT<U, T> && SharedBlockPlaceableT<U, DelArgT, AllocArgT>);

    [[nodiscard]] constexpr Pointer get() const noexcept;
    [[nodiscard]] constexpr bool valid() const noexcept;

    constexpr void swap(SharedPtr& other) noexcept;
    constexpr void reset() noexcept;
    template <typename U>
    constexpr void reset(U* ptr) noexcept
        requires(SharedPtrPlaceableT<U, T> && SharedBlockPlaceableT<U, DefaultDeleter<U>>);
    template <typename U, typename DelArgT>
    constexpr void reset(U* ptr, DelArgT&& deleter) noexcept
        requires(SharedPtrPlaceableT<U, T> && SharedBlockPlaceableT<U, DelArgT>);
    template <typename U, typename DelArgT, typename AllocArgT>
    constexpr void reset(U* ptr, DelArgT&& deleter, AllocArgT&& allocator) noexcept
        requires(SharedPtrPlaceableT<U, T> && SharedBlockPlaceableT<U, DelArgT, AllocArgT>);

    template <NonReferenceT U>
    [[nodiscard]] constexpr bool equals(SharedPtr<U> const& other) const noexcept
        requires(EqualityComparableWithT<T*, U*>);
    template <NonReferenceT U>
    [[nodiscard]] constexpr bool ownerEquals(SharedPtr<U> const& other) const noexcept;

    [[nodiscard]] constexpr Pointer operator->() const noexcept;
    [[nodiscard]] constexpr Reference operator*() const noexcept;

    template <NonReferenceT U>
    constexpr operator PtrView<U>() const noexcept
        requires(ConvertibleToT<T*, U*>);

    constexpr SharedPtr& operator=(nullptr_t) noexcept;
    constexpr SharedPtr& operator=(SharedPtr const& other) noexcept;
    constexpr SharedPtr& operator=(SharedPtr&& other) noexcept;
    template <typename U>
    constexpr SharedPtr& operator=(SharedPtr<U> const& other) noexcept
        requires(SharedPtrPlaceableT<U, T>);
    template <typename U>
    constexpr SharedPtr& operator=(SharedPtr<U>&& other) noexcept
        requires(SharedPtrPlaceableT<U, T>);

private:
    template <typename U, typename AllocArgT, typename DelArgT>
    constexpr void allocateBlock(U* ptr, AllocArgT&& allocator, DelArgT&& deleter) noexcept
        requires(SharedPtrPlaceableT<U, T> && SharedBlockPlaceableT<U, DelArgT, AllocArgT>);
    template <typename AllocArgT, typename... Args>
    constexpr void allocateInplaceBlock(AllocArgT&& allocator, Args&&... args)
        noexcept(NoThrowConstructibleFromT<T, Args...>)
        requires(InplaceSharedBlockPlaceableT<T, AllocArgT>);

    template <NonReferenceT U, typename AllocArgT, typename... Args>
    friend constexpr SharedPtr<U> allocateShared(AllocArgT&&, Args&&...)
        requires(ConstructibleFromT<U, Args...>);
};

template <NonReferenceT T>
constexpr SharedPtr<T>::SharedPtr() noexcept
    : m_ptr(nullptr)
    , m_counter(nullptr)
{
}

template <NonReferenceT T>
constexpr SharedPtr<T>::~SharedPtr()
{
    if (m_counter != nullptr) {
        m_counter->release();
        m_counter = nullptr;
        m_ptr = nullptr;
    }
}

template <NonReferenceT T>
constexpr SharedPtr<T>::SharedPtr(SharedPtr const& other) noexcept
    : m_ptr(other.m_ptr)
    , m_counter(other.m_counter)
{
    if (m_counter != nullptr) {
        m_counter->retain();
    }
}

template <NonReferenceT T>
constexpr SharedPtr<T>::SharedPtr(SharedPtr&& other) noexcept
    : m_ptr(other.m_ptr)
    , m_counter(other.m_counter)
{
    other.m_ptr = nullptr;
    other.m_counter = nullptr;
}

template <NonReferenceT T>
template <typename U>
constexpr SharedPtr<T>::SharedPtr(SharedPtr<U> const& other) noexcept
    requires(SharedPtrPlaceableT<U, T>)
    : m_ptr(static_cast<SharedPtr<T>::Pointer>(other.m_ptr))
    , m_counter(other.m_counter)
{
    if (m_counter != nullptr) {
        m_counter->retain();
    }
}

template <NonReferenceT T>
template <typename U>
constexpr SharedPtr<T>::SharedPtr(SharedPtr<U>&& other) noexcept
    requires(SharedPtrPlaceableT<U, T>)
    : m_ptr(static_cast<SharedPtr<T>::Pointer>(other.m_ptr))
    , m_counter(other.m_counter)
{
    other.m_ptr = nullptr;
    other.m_counter = nullptr;
}

template <NonReferenceT T>
constexpr SharedPtr<T>::SharedPtr(nullptr_t) noexcept
    : m_ptr(nullptr)
    , m_counter(nullptr)
{
}

template <NonReferenceT T>
template <NonReferenceT U>
constexpr SharedPtr<T>::SharedPtr(SharedPtr<U> const& other, Pointer ptr) noexcept
    : m_ptr(ptr)
    , m_counter(ptr == nullptr ? nullptr : other.m_counter)
{
    if (m_counter != nullptr) {
        m_counter->retain();
    }
}

template <NonReferenceT T>
template <NonReferenceT U>
constexpr SharedPtr<T>::SharedPtr(SharedPtr<U>&& other, Pointer ptr) noexcept
    : m_ptr(ptr)
    , m_counter(nullptr)
{
    if (ptr != nullptr) {
        m_counter = other.m_counter;
    } else if (other.m_counter != nullptr) {
        other.m_counter->release();
    }

    other.m_ptr = nullptr;
    other.m_counter = nullptr;
}

template <NonReferenceT T>
template <typename U>
constexpr SharedPtr<T>::SharedPtr(U* ptr) noexcept
    requires(SharedPtrPlaceableT<U, T> && SharedBlockPlaceableT<U, DefaultDeleter<U>>)
    : m_ptr(nullptr)
    , m_counter(nullptr)
{
    if (ptr != nullptr) {
        allocateBlock(ptr, UnboundAllocator{}, DefaultDeleter<U>{});
    }
}

template <NonReferenceT T>
template <typename U, typename DelArgT>
constexpr SharedPtr<T>::SharedPtr(U* ptr, DelArgT&& del) noexcept
    requires(SharedPtrPlaceableT<U, T> && SharedBlockPlaceableT<U, DelArgT>)
    : m_ptr(nullptr)
    , m_counter(nullptr)
{
    if (ptr != nullptr) {
        allocateBlock(ptr, UnboundAllocator{}, forwardCast<DelArgT>(del));
    }
}

template <NonReferenceT T>
template <typename U, typename DelArgT, typename AllocArgT>
constexpr SharedPtr<T>::SharedPtr(U* ptr, DelArgT&& del, AllocArgT&& alloc) noexcept
    requires(SharedPtrPlaceableT<U, T> && SharedBlockPlaceableT<U, DelArgT, AllocArgT>)
    : m_ptr(nullptr)
    , m_counter(nullptr)
{
    if (ptr != nullptr) {
        allocateBlock(ptr, forwardCast<AllocArgT>(alloc), forwardCast<DelArgT>(del));
    }
}

template <NonReferenceT T>
constexpr SharedPtr<T>::Pointer SharedPtr<T>::get() const noexcept
{
    return m_ptr;
}

template <NonReferenceT T>
constexpr bool SharedPtr<T>::valid() const noexcept
{
    if (m_ptr == nullptr) {
        return false;
    }

    if constexpr (ValidatableT<T>) {
        return m_ptr->valid();
    }

    return true;
}

template <NonReferenceT T>
constexpr void SharedPtr<T>::swap(SharedPtr& other) noexcept
{
    mini::swap(m_ptr, other.m_ptr);
    mini::swap(m_counter, other.m_counter);
}

template <NonReferenceT T>
constexpr void SharedPtr<T>::reset() noexcept
{
    if (m_counter != nullptr) {
        m_counter->release();
        m_counter = nullptr;
        m_ptr = nullptr;
    }
}

template <NonReferenceT T>
template <typename U>
constexpr void SharedPtr<T>::reset(U* ptr) noexcept
    requires(SharedPtrPlaceableT<U, T> && SharedBlockPlaceableT<U, DefaultDeleter<U>>)
{
    SharedPtr(ptr).swap(*this);
}

template <NonReferenceT T>
template <typename U, typename DelArgT>
constexpr void SharedPtr<T>::reset(U* ptr, DelArgT&& del) noexcept
    requires(SharedPtrPlaceableT<U, T> && SharedBlockPlaceableT<U, DelArgT>)
{
    SharedPtr(ptr, forwardCast<DelArgT>(del)).swap(*this);
}

template <NonReferenceT T>
template <typename U, typename DelArgT, typename AllocArgT>
constexpr void SharedPtr<T>::reset(U* ptr, DelArgT&& del, AllocArgT&& alloc) noexcept
    requires(SharedPtrPlaceableT<U, T> && SharedBlockPlaceableT<U, DelArgT, AllocArgT>)
{
    SharedPtr(ptr, forwardCast<DelArgT>(del), forwardCast<AllocArgT>(alloc)).swap(*this);
}

template <NonReferenceT T>
template <NonReferenceT U>
constexpr bool SharedPtr<T>::equals(SharedPtr<U> const& other) const noexcept
    requires(EqualityComparableWithT<T*, U*>)
{
    return m_ptr == other.m_ptr && m_counter == other.m_counter;
}

template <NonReferenceT T>
template <NonReferenceT U>
constexpr bool SharedPtr<T>::ownerEquals(SharedPtr<U> const& other) const noexcept
{
    return m_counter == other.m_counter;
}

template <NonReferenceT T>
constexpr SharedPtr<T>::Pointer SharedPtr<T>::operator->() const noexcept
{
    ASSERT(valid(), "dereference on invalid object pointer");
    return m_ptr;
}

template <NonReferenceT T>
constexpr SharedPtr<T>::Reference SharedPtr<T>::operator*() const noexcept
{
    ASSERT(valid(), "dereference on invalid object pointer");
    return *m_ptr;
}

template <NonReferenceT T>
template <NonReferenceT U>
constexpr SharedPtr<T>::operator PtrView<U>() const noexcept
    requires(ConvertibleToT<T*, U*>)
{
    return PtrView<U>(m_ptr);
}

template <NonReferenceT T>
constexpr SharedPtr<T>& SharedPtr<T>::operator=(nullptr_t) noexcept
{
    reset();
    return *this;
}

template <NonReferenceT T>
constexpr SharedPtr<T>& SharedPtr<T>::operator=(SharedPtr const& other) noexcept
{
    SharedPtr{other}.swap(*this);
    return *this;
}

template <NonReferenceT T>
constexpr SharedPtr<T>& SharedPtr<T>::operator=(SharedPtr&& other) noexcept
{
    SharedPtr{moveCast(other)}.swap(*this);
    return *this;
}

template <NonReferenceT T>
template <typename U>
constexpr SharedPtr<T>& SharedPtr<T>::operator=(SharedPtr<U> const& other) noexcept
    requires(SharedPtrPlaceableT<U, T>)
{
    SharedPtr{other}.swap(*this);
    return *this;
}

template <NonReferenceT T>
template <typename U>
constexpr SharedPtr<T>& SharedPtr<T>::operator=(SharedPtr<U>&& other) noexcept
    requires(SharedPtrPlaceableT<U, T>)
{
    SharedPtr{moveCast(other)}.swap(*this);
    return *this;
}

template <NonReferenceT T>
template <typename U, typename AllocArgT, typename DelArgT>
constexpr void SharedPtr<T>::allocateBlock(U* ptr, AllocArgT&& alloc, DelArgT&& del) noexcept
    requires(SharedPtrPlaceableT<U, T> && SharedBlockPlaceableT<U, DelArgT, AllocArgT>)
{
    using AllocT = RemoveConstRefT<AllocArgT>;
    using DelT = RemoveConstRefT<DelArgT>;
    using Block = SharedBlock<U, AllocT, DelT>;
    using mini::rebind;

    AllocT tmpAlloc = alloc;
    auto blockAlloc = rebind<Block>(moveCast(tmpAlloc));
    AllocationResult<Block> result = blockAlloc.allocate(1);

    memory::constructAt(result.pointer, ptr, forwardCast<AllocArgT>(alloc), forwardCast<DelArgT>(del));
    m_ptr = static_cast<T*>(ptr);
    m_counter = result.pointer;
}

template <NonReferenceT T>
template <typename AllocArgT, typename... Args>
constexpr void SharedPtr<T>::allocateInplaceBlock(AllocArgT&& alloc, Args&&... args)
    noexcept(NoThrowConstructibleFromT<T, Args...>)
    requires(InplaceSharedBlockPlaceableT<T, AllocArgT>)
{
    using AllocT = RemoveConstRefT<AllocArgT>;
    using Block = InplaceSharedBlock<T, AllocT>;
    using mini::rebind;

    AllocT tmpAlloc = alloc;
    auto blockAlloc = rebind<Block>(moveCast(tmpAlloc));
    AllocationResult<Block> result = blockAlloc.allocate(1);

    try {
        memory::constructAt(result.pointer, forwardCast<AllocArgT>(alloc), forwardCast<Args>(args)...);
    } catch (...) {
        blockAlloc.deallocate(result.pointer, 1);
        throw;
    }

    m_ptr = result.pointer->get();
    m_counter = result.pointer;
}

export template <NonReferenceT T, typename AllocArgT, typename... Args>
constexpr SharedPtr<T> allocateShared(AllocArgT&& alloc, Args&&... args)
    requires(ConstructibleFromT<T, Args...>)
{
    SharedPtr<T> ret;

    if consteval {
        T* ptr = ::new T(forwardCast<Args>(args)...);
        ret.allocateBlock(ptr, forwardCast<AllocArgT>(alloc), DefaultDeleter<T>{});
    } else {
        ret.allocateInplaceBlock(forwardCast<AllocArgT>(alloc), forwardCast<Args>(args)...);
    }

    return ret;
}

export template <NonReferenceT T, typename... Args>
constexpr SharedPtr<T> makeShared(Args&&... args)
    requires(ConstructibleFromT<T, Args...>)
{
    return allocateShared<T, UnboundAllocator, Args...>({}, forwardCast<Args>(args)...);
}

export template <NonReferenceT T, NonReferenceT U>
constexpr bool operator==(SharedPtr<T> const& lhs, SharedPtr<U> const& rhs) noexcept
    requires(EqualityComparableWithT<T*, U*>)
{
    return lhs.get() == rhs.get();
}

export template <NonReferenceT T, NonReferenceT U>
constexpr auto operator<=>(SharedPtr<T> const& lhs, SharedPtr<U> const& rhs) noexcept
    requires(ThreeWayComparableWithT<T*, U*>)
{
    return lhs.get() <=> rhs.get();
}

export template <NonReferenceT T>
constexpr bool operator==(SharedPtr<T> const& ptr, nullptr_t) noexcept
{
    return ptr.get() == nullptr;
}

export template <NonReferenceT T>
constexpr auto operator<=>(SharedPtr<T> const& ptr, nullptr_t) noexcept
{
    return ptr.get() <=> static_cast<SharedPtr<T>::Pointer>(nullptr);
}

export template <NonReferenceT T, NonReferenceT U>
constexpr SharedPtr<T> staticCast(SharedPtr<U> const& other) noexcept
{
    return SharedPtr<T>(other, static_cast<SharedPtr<T>::Pointer>(other.get()));
}

export template <NonReferenceT T, NonReferenceT U>
constexpr SharedPtr<T> staticCast(SharedPtr<U>&& other) noexcept
{
    return SharedPtr<T>(moveCast(other), static_cast<SharedPtr<T>::Pointer>(other.get()));
}

export template <NonReferenceT T, NonReferenceT U>
constexpr SharedPtr<T> dynamicCast(SharedPtr<U> const& other) noexcept
{
    typename SharedPtr<T>::Pointer ptr = dynamic_cast<SharedPtr<T>::Pointer>(other.get());
    return ptr ? SharedPtr<T>(other, ptr) : SharedPtr<T>();
}

export template <NonReferenceT T, NonReferenceT U>
constexpr SharedPtr<T> dynamicCast(SharedPtr<U>&& other) noexcept
{
    typename SharedPtr<T>::Pointer ptr = dynamic_cast<SharedPtr<T>::Pointer>(other.get());
    return ptr ? SharedPtr<T>(moveCast(other), ptr) : SharedPtr<T>();
}

export template <NonReferenceT T, NonReferenceT U>
constexpr SharedPtr<T> constCast(SharedPtr<U> const& other) noexcept
{
    return SharedPtr<T>(other, const_cast<SharedPtr<T>::Pointer>(other.get()));
}

export template <NonReferenceT T, NonReferenceT U>
constexpr SharedPtr<T> constCast(SharedPtr<U>&& other) noexcept
{
    return SharedPtr<T>(moveCast(other), const_cast<SharedPtr<T>::Pointer>(other.get()));
}

export template <NonReferenceT T, NonReferenceT U>
constexpr SharedPtr<T> reinterpretCast(SharedPtr<U> const& other) noexcept
{
    return SharedPtr<T>(other, reinterpret_cast<SharedPtr<T>::Pointer>(other.get()));
}

export template <NonReferenceT T, NonReferenceT U>
constexpr SharedPtr<T> reinterpretCast(SharedPtr<U>&& other) noexcept
{
    return SharedPtr<T>(moveCast(other), reinterpret_cast<SharedPtr<T>::Pointer>(other.get()));
}

} // namespace mini
