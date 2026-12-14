module;

#include <type_traits>

export module mini.core:type.operation;

namespace mini {

template <typename T, typename... Args>
struct AnyOfImpl {
    static constexpr bool value = (std::is_same<T, Args>::value || ...);
};

template <typename T>
struct AnyOfImpl<T> {
    static constexpr bool value = false;
};

export template <typename T, typename... Args>
concept AnyOfT = AnyOfImpl<T, Args...>::value;

export template <typename T, typename U>
concept SameAsT = std::is_same<T, U>::value;

} // namespace mini

namespace mini {

export template <typename T>
using DecayT = std::decay<T>::type;

export template <bool ConditionN, typename T, typename F>
using ConditionalT = std::conditional<ConditionN, T, F>::type;

} // namespace mini

namespace mini {

export template <typename T>
using AddLValueReferenceT = typename std::add_lvalue_reference<T>::type;

export template <typename T>
using AddRValueReferenceT = typename std::add_rvalue_reference<T>::type;

export template <typename T>
using AddPointer = typename std::add_pointer<T>::type;

export template <typename T>
using AddConst = typename std::add_const<T>::type;

export template <typename T>
using AddVolatile = typename std::add_volatile<T>::type;

export template <typename T>
using AddConstVolatile = typename std::add_cv<T>::type;

} // namespace mini

namespace mini {

export template <typename T>
using RemoveReferenceT = std::remove_reference<T>::type;

export template <typename T>
using RemovePointerT = std::remove_pointer<T>::type;

export template <typename T>
using RemoveConstT = std::remove_const<T>::type;

export template <typename T>
using RemoveVolatileT = std::remove_volatile<T>::type;

export template <typename T>
using RemoveConstRefT = RemoveConstT<RemoveReferenceT<T>>;

export template <typename T>
using RemoveConstVolatileT = std::remove_cv<T>::type;

export template <typename T>
using RemoveConstVolatileRefT = std::remove_cvref<T>::type;

} // namespace mini