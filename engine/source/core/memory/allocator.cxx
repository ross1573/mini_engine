module;

#include "memory.h"

export module mini.core:allocator;

import :type.config;
import :type.category;
import :type.match;
import :type.callable;
import :type.object;
import :assert;
import :numeric_limit;
import :memory_operation;

namespace mini {

export template <typename T>
struct AllocationResult;

export template <typename T>
struct Allocator;

export template <typename T>
concept UnboundAllocatorT =               //
    CopyableT<T> &&                       //
    NonReferenceT<typename T::Value> &&   //
    PointerT<typename T::Pointer> &&      //
    PointerT<typename T::ConstPointer> && //
    requires(T alloc, size_t size, T::Pointer loc) {
        { alloc.allocate(size) } -> SameAsT<AllocationResult<typename T::Value>>;
        { alloc.deallocate(loc, size) };
    };

export template <typename AllocT, typename T>
concept AllocatorT =             //
    UnboundAllocatorT<AllocT> && //
    SameAsT<typename AllocT::Value, T>;

export template <typename AllocT, typename T>
concept NoThrowAllocatorT =                                  //
    AllocatorT<AllocT, T> &&                                 //
    NoThrowCopyableT<AllocT> &&                              //
    NoThrowCallableT<decltype(&AllocT::allocate), size_t> && //
    NoThrowCallableT<decltype(&AllocT::deallocate), typename AllocT::Pointer, size_t>;

template <typename AllocT, typename T>
concept AllocatorDecayT = AllocatorT<DecayT<AllocT>, T>;

export template <typename T>
struct AllocationResult {
    T* pointer;
    size_t capacity;
};

export template <typename T>
struct Allocator {
    typedef T Value;
    typedef T* Pointer;
    typedef T const* ConstPointer;

    [[nodiscard]] constexpr AllocationResult<T> allocate(size_t size) const noexcept;
    constexpr void deallocate(Pointer ptr, size_t size) const noexcept;

private:
    template <typename... Args>
    [[nodiscard]] AllocationResult<T> operatorNew(size_t size, Args&&... args) const noexcept;

    template <typename... Args>
    void operatorDelete(Pointer loc, size_t size, Args&&... args) const noexcept;
};

template <typename T>
constexpr AllocationResult<T> Allocator<T>::allocate(size_t size) const noexcept
{
    if consteval {
        Pointer ptr = CONSTEXPR_ALLOC(T, size);
        return {.pointer = ptr, .capacity = size};
    }

    try {
        if constexpr (alignof(T) > 16) { // TODO: move this value to config
            return operatorNew(size, std::align_val_t{alignof(T)});
        }

        return operatorNew(size);
    } catch (...) {
        ASSERT(false, "allocate of {}*{} failed. possible out-of-memory", size, sizeof(T));
    }

    return {.pointer = nullptr, .capacity = size};
}

template <typename T>
constexpr void Allocator<T>::deallocate(Pointer ptr, size_t size) const noexcept
{
    if consteval {
        if (ptr == nullptr) {
            return;
        }

        CONSTEXPR_DEALLOC(T, ptr, size);
        return;
    }

    try {
        if constexpr (alignof(T) > 16) { // TODO: move this value to config
            operatorDelete(ptr, size, std::align_val_t{alignof(T)});
        } else {
            operatorDelete(ptr, size);
        }
    } catch (...) {
        ASSERT(false, "deallocate failed on {}", static_cast<void*>(ptr));
    }
}

template <typename T>
template <typename... Args>
AllocationResult<T> Allocator<T>::operatorNew(size_t size, Args&&... args) const noexcept
{
    size_t bytes = size * sizeof(T);
    Pointer ptr = static_cast<T*>(BUILTIN_OPERATOR_NEW(bytes, forwardCast<Args>(args)...));
    return {.pointer = ptr, .capacity = size};
}

template <typename T>
template <typename... Args>
void Allocator<T>::operatorDelete(Pointer loc, [[maybe_unused]] size_t size, Args&&... args) const noexcept
{
    BUILTIN_OPERATOR_DELETE(static_cast<void*>(loc), forwardCast<Args>(args)...);
}

export template <typename U, typename T>
constexpr mini::Allocator<U> rebind(mini::Allocator<T> /*unused*/)
{
    return mini::Allocator<U>{};
}

export template <typename T, typename U>
constexpr bool operator==(Allocator<T> const& /*unused*/, Allocator<U> const& /*unused*/)
{
    return true;
}

export struct UnboundAllocator {
public:
    typedef void Value;
    typedef void* Pointer;
    typedef void const* ConstPointer;

    template <typename T>
    AllocationResult<void> allocate(T&& /*unused*/) const noexcept
    {
        UNSUPPORTED("dummy allocator should be rebinded");
    }

    template <typename T, typename U>
    void deallocate(T&& /*unused*/, U&& /*unused*/) const noexcept
    {
        UNSUPPORTED("dummy allocator should be rebinded");
    }
};

export template <typename U>
constexpr Allocator<U> rebind(UnboundAllocator /*unused*/)
{
    return mini::Allocator<U>{};
}

export constexpr bool operator==(UnboundAllocator /*unused*/, UnboundAllocator /*unused*/)
{
    return true;
}

template <typename AllocT, typename U>
concept RebindableWithT = requires(AllocT alloc) {
    { rebind<U>(alloc) } -> AllocatorDecayT<U>;
};

} // namespace mini