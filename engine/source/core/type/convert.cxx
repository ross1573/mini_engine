module;

#include <type_traits>

export module mini.core:type.convert;

import :declval;
import :forward;

namespace mini {

export template <typename From, typename To>
concept ImplicitlyConvertibleToT = std::is_convertible<From, To>::value;

export template <typename From, typename To>
concept NoThrowImplicitlyConvertibleToT = std::is_nothrow_convertible<From, To>::value;

export template <typename From, typename To>
concept ExplicitlyConvertibleToT = requires { static_cast<To>(declval<From>()); };

export template <typename From, typename To>
concept NoThrowExplicitlyConvertibleToT = requires {
    { static_cast<To>(declval<From>()) } noexcept;
};

export template <typename From, typename To>
concept ConvertibleToT =                  //
    ImplicitlyConvertibleToT<From, To> && //
    ExplicitlyConvertibleToT<From, To>;

export template <typename From, typename To>
concept NoThrowConvertibleToT =                  //
    NoThrowImplicitlyConvertibleToT<From, To> && //
    NoThrowExplicitlyConvertibleToT<From, To>;

export template <typename T, typename U>
concept ConvertibleWithT =  //
    ConvertibleToT<T, U> && //
    ConvertibleToT<U, T>;

export template <typename T, typename U>
concept NoThrowConvertibleWithT =  //
    NoThrowConvertibleToT<T, U> && //
    NoThrowConvertibleToT<U, T>;

} // namespace mini

namespace mini {

template <typename T>
concept BooleanTestableT =     //
    ConvertibleToT<T, bool> && //
    requires(T&& t) {
        { !forwardCast<T>(t) } -> ConvertibleToT<bool>;
    };

} // namespace mini