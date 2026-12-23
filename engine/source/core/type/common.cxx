module;

#include <type_traits>

export module mini.core:type.common;

import :type.match;
import :type.transform;
import :type.convert;

namespace mini {

export template <typename... Args>
using CommonT = std::common_type<Args...>::type;

export template <typename... Args>
using CommonReferenceT = std::common_reference<Args...>::type;

export template <typename T, typename U>
concept CommonReferenceWithT =                                 //
    SameAsT<CommonReferenceT<T, U>, CommonReferenceT<U, T>> && //
    ConvertibleToT<T, CommonReferenceT<T, U>> && ConvertibleToT<U, CommonReferenceT<T, U>>;

export template <typename T, typename U>
concept CommonWithT =
    SameAsT<CommonT<T, U>, CommonT<U, T>> && //
    CommonReferenceWithT<AddLValueReferenceT<T const>, AddLValueReferenceT<U const>> &&
    CommonReferenceWithT<AddLValueReferenceT<CommonT<T, U>>,
                         CommonReferenceT<AddLValueReferenceT<T const>, AddLValueReferenceT<U const>>> &&
    requires {
        static_cast<CommonT<T, U>>(declval<T>());
        static_cast<CommonT<T, U>>(declval<U>());
    };

} // namespace mini