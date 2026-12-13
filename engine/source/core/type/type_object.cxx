module;

#include <type_traits>

export module mini.core:type.object;

import :type.convert;
import :type.construct;
import :type.assign;

namespace mini {

export template <typename T>
concept ValidatableT = requires(T const& ele) {
    { ele.valid() } -> BooleanTestableT;
};

export template <typename T>
concept MovableT =              //
    std::is_object<T>::value && //
    MoveConstructibleT<T> &&    //
    MoveAssignableT<T>;

export template <typename T>
concept NoThrowMovableT =           //
    std::is_object<T>::value &&     //
    NoThrowMoveConstructibleT<T> && //
    NoThrowMoveAssignableT<T>;

export template <typename T>
concept TriviallyMovableT =           //
    std::is_object<T>::value &&       //
    TriviallyMoveConstructibleT<T> && //
    TriviallyMoveAssignableT<T>;

export template <typename T>
concept CopyableT =          //
    MovableT<T> &&           //
    CopyConstructibleT<T> && //
    CopyAssignableT<T>;

export template <typename T>
concept NoThrowCopyableT =          //
    MovableT<T> &&                  //
    NoThrowCopyConstructibleT<T> && //
    NoThrowCopyAssignableT<T>;

export template <typename T>
concept TriviallyCopyableT = //
    CopyableT<T> &&          //
    std::is_trivially_copyable<T>::value;

export template <typename Derived, typename Base>
concept DerivedFromT =                       //
    std::is_base_of<Base, Derived>::value && //
    ImplicitlyConvertibleToT<Derived const volatile*, Base const volatile*>;

} // namespace mini