module;

#include <type_traits>

export module mini.core:type.assign;

import :type.category;
import :type.common;
import :type.transform;
import :forward;

namespace mini {

export template <typename T, typename From>
concept AssignableFromT =                                                              //
    LValueReferenceT<T> &&                                                             //
    CommonReferenceWithT<RemoveReferenceT<T> const&, RemoveReferenceT<From> const&> && //
    requires(T to, From from) {
        { to = forwardCast<From>(from) } -> SameAsT<T>;
    };

export template <typename T, typename From>
concept TriviallyAssignableFromT = //
    AssignableFromT<T, From> &&    //
    std::is_trivially_assignable<T, From>::value;

export template <typename T, typename From>
concept NoThrowAssignableFromT = //
    AssignableFromT<T, From> &&  //
    std::is_nothrow_assignable<T, From>::value;

export template <typename T>
concept MoveAssignableT = AssignableFromT<T&, T&&>;

export template <typename T>
concept TriviallyMoveAssignableT = //
    MoveAssignableT<T> &&          //
    std::is_trivially_move_assignable<T>::value;

export template <typename T>
concept NoThrowMoveAssignableT = //
    MoveAssignableT<T> &&        //
    std::is_nothrow_move_assignable<T>::value;

export template <typename T>
concept CopyAssignableT =      //
    MoveAssignableT<T> &&      //
    AssignableFromT<T&, T&> && //
    AssignableFromT<T&, T const&>;

export template <typename T>
concept TriviallyCopyAssignableT = //
    CopyAssignableT<T> &&          //
    std::is_trivially_copy_assignable<T>::value;

export template <typename T>
concept NoThrowCopyAssignableT = //
    CopyAssignableT<T> &&        //
    std::is_nothrow_copy_assignable<T>::value;

} // namespace mini