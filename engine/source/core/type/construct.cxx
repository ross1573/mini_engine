module;

#include <type_traits>

export module mini.core:type.construct;

import :type.destruct;
import :type.convert;

namespace mini {

export template <typename T, typename... Args>
concept ConstructibleFromT = //
    DestructibleT<T> &&      //
    std::is_constructible<T, Args...>::value;

export template <typename T, typename... Args>
concept NoThrowConstructibleFromT = //
    DestructibleT<T> &&             //
    std::is_nothrow_constructible<T, Args...>::value;

export template <typename T, typename... Args>
concept TriviallyConstructibleFromT = //
    TriviallyDestructibleT<T> &&      //
    std::is_trivially_constructible<T, Args...>::value;

export template <typename T>
concept DefaultConstructibleT = //
    DestructibleT<T> &&         //
    std::is_default_constructible<T>::value;

export template <typename T>
concept NoThrowDefaultConstructibleT = //
    DestructibleT<T> &&                //
    std::is_nothrow_default_constructible<T>::value;

export template <typename T>
concept TriviallyDefaultConstructibleT = //
    TriviallyDestructibleT<T> &&         //
    std::is_trivially_default_constructible<T>::value;

export template <typename T>
concept MoveConstructibleT =    //
    ConstructibleFromT<T, T> && //
    ConvertibleToT<T, T>;

export template <typename T>
concept NoThrowMoveConstructibleT = //
    MoveConstructibleT<T> &&        //
    std::is_nothrow_move_constructible<T>::value;

export template <typename T>
concept TriviallyMoveConstructibleT = //
    TriviallyDestructibleT<T> &&      //
    MoveConstructibleT<T> &&          //
    std::is_trivially_move_constructible<T>::value;

export template <typename T>
concept CopyConstructibleT =                                        //
    MoveConstructibleT<T> &&                                        //
    ConstructibleFromT<T, T&> && ConvertibleToT<T&, T> &&           //
    ConstructibleFromT<T, T const> && ConvertibleToT<T const, T> && //
    ConstructibleFromT<T, T const&> && ConvertibleToT<T const&, T>;

export template <typename T>
concept NoThrowCopyConstructibleT = //
    CopyConstructibleT<T> &&        //
    std::is_nothrow_copy_constructible<T>::value;

export template <typename T>
concept TriviallyCopyConstructibleT = //
    TriviallyDestructibleT<T> &&      //
    CopyConstructibleT<T> &&          //
    std::is_trivially_copy_constructible<T>::value;

} // namespace mini