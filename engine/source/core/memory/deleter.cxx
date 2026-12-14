export module mini.core:deleter;

import :type.category;
import :type.callable;
import :type.object;

namespace mini {

export template <typename T, typename Value>
concept DeleterT =         //
    NoThrowCopyableT<T> && //
    CallableT<T, Value*>;

export template <NonArrayT T>
struct DefaultDeleter {
public:
    constexpr void operator()(T* ptr) { delete ptr; }
    constexpr void operator()(nullptr_t) noexcept { }
};

} // namespace mini