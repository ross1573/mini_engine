module;

#include <type_traits>

export module mini.core:type.destruct;

namespace mini {

export template <typename T>
concept DestructibleT = std::is_nothrow_destructible<T>::value;

export template <typename T>
concept TriviallyDestructibleT =              //
    std::is_nothrow_destructible<T>::value && //
    std::is_trivially_destructible<T>::value;

} // namespace mini