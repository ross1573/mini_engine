export module mini.core:deleter;

import :type.category;
import :type.object;

namespace mini {

export template <typename T, typename Value>
concept DeleterT = NoThrowCopyableT<T> && requires(T del, Value* ptr) { del(ptr); };

export template <NonArrayT T>
struct DefaultDeleter {
public:
    constexpr void operator()(T* ptr) { delete ptr; }
};

export struct UnboundDeleter {
public:
    template <typename T>
    constexpr void operator()(T&& /*unused*/)
    {
        UNSUPPORTED("UnboundDeleter should not be called");
    }
};

} // namespace mini