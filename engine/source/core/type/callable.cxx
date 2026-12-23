module;

#include <type_traits>

export module mini.core:type.callable;

namespace mini {

export template <typename T, typename... Args>
concept CallableT = std::is_invocable<T, Args...>::value;

export template <typename T, typename Ret, typename... Args>
concept CallableWithReturnT = std::is_invocable_r<Ret, T, Args...>::value;

export template <typename T, typename... Args>
concept NoThrowCallableT = std::is_nothrow_invocable<T, Args...>::value;

export template <typename T, typename Ret, typename... Args>
concept NoThrowCallableWithReturnT = std::is_nothrow_invocable_r<Ret, T, Args...>::value;

} // namespace mini