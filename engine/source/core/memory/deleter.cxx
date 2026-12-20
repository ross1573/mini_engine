export module mini.core:deleter;

import :type.category;
import :type.callable;
import :type.convert;
import :type.object;

namespace mini {

export template <typename T, typename Value>
concept DeleterT =         //
    NoThrowCopyableT<T> && //
    CallableT<T, Value*>;

export template <NonArrayT T>
struct DefaultDeleter {
public:
    constexpr DefaultDeleter() noexcept = default;

    template <NonArrayT U>
    constexpr DefaultDeleter(DefaultDeleter<U> const& /*unused*/) noexcept
        requires(ConvertibleToT<U*, T*>)
    {
    }

    template <NonArrayT U>
    constexpr DefaultDeleter& operator=(DefaultDeleter<U> const& /*unused*/) noexcept
        requires(ConvertibleToT<U*, T*>)
    {
        return *this;
    }

    constexpr void operator()(T* ptr) { delete ptr; }
    constexpr void operator()(nullptr_t) noexcept { }
};

} // namespace mini