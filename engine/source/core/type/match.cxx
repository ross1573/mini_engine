module;

#include <type_traits>

export module mini.core:type.match;

namespace mini {

export template <typename T, typename U>
concept SameAsT = std::is_same<T, U>::value;

template <typename T, typename... Args>
struct AnyOfImpl {
    static constexpr bool value = (SameAsT<T, Args> || ...);
};

template <typename T>
struct AnyOfImpl<T> {
    static constexpr bool value = false;
};

export template <typename T, typename... Args>
concept AnyOfT = AnyOfImpl<T, Args...>::value;

template <typename T, typename... Args>
struct NoneOfImpl {
    static constexpr bool value = (!SameAsT<T, Args> || ...);
};

template <typename T>
struct NoneOfImpl<T> {
    static constexpr bool value = true;
};

export template <typename T, typename... Args>
concept NoneOfT = NoneOfImpl<T, Args...>::value;

} // namespace mini