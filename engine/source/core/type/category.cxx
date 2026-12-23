module;

#include <type_traits>

export module mini.core:type.category;

import :type.transform;

namespace mini {

export template <typename T>
concept EnumT = std::is_enum<T>::value;

export template <typename T>
concept PointerT = std::is_pointer<T>::value;

export template <typename T>
concept ReferenceT = std::is_reference<T>::value;

export template <typename T>
concept LValueReferenceT = std::is_lvalue_reference<T>::value;

export template <typename T>
concept RValueReferenceT = std::is_rvalue_reference<T>::value;

export template <typename T>
concept ArrayT = std::is_array<T>::value;

export template <typename T>
concept FunctionT = std::is_function<T>::value;

export template <typename T>
concept FunctionPtrT = //
    PointerT<T> &&     //
    FunctionT<RemovePointerT<T>>;

export template <typename T>
concept NonPointerT = !PointerT<T>;

export template <typename T>
concept NonReferenceT = !ReferenceT<T>;

export template <typename T>
concept NonArrayT = !ArrayT<T>;

export template <typename T>
concept ValueT =        //
    NonPointerT<T> &&   //
    NonReferenceT<T> && //
    NonArrayT<T>;

export template <typename T>
concept ConstT = std::is_const<T>::value;

export template <typename T>
concept AbstractT = std::is_abstract<T>::value;

} // namespace mini