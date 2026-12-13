module;

#include <type_traits>

#include "cmath.h"

export module mini.core:math_type;

import :type.config;
import :type.operation;
import :type.convert;

namespace mini {

export template <typename T>
concept IntegralT = std::is_integral<T>::value && (!SameAsT<T, bool>);

export template <typename T>
concept FloatingT = std::is_floating_point<T>::value;

export template <typename T>
concept ArithmeticT = IntegralT<T> || FloatingT<T>;

export template <typename T>
concept SignedT = ArithmeticT<T> && std::is_signed<T>::value;

export template <typename T>
concept UnsignedT = ArithmeticT<T> && std::is_unsigned<T>::value;

export template <typename T>
concept SignedIntegralT = IntegralT<T> && SignedT<T>;

export template <typename T>
concept UnsignedIntegralT = IntegralT<T> && UnsignedT<T>;

export template <ArithmeticT T>
using SignedOfT = std::make_signed<T>::type;

export template <ArithmeticT T>
using UnsignedOfT = std::make_unsigned<T>::type;

template <typename T>
concept Int8ConvertibleT = ConvertibleToT<T, int8>;

template <typename T>
concept Int16ConvertibleT = ConvertibleToT<T, int16>;

template <typename T>
concept Int32ConvertibleT = ConvertibleToT<T, int32>;

template <typename T>
concept Int64ConvertibleT = ConvertibleToT<T, int64>;

template <typename T>
concept Uint8ConvertibleT = ConvertibleToT<T, uint8>;

template <typename T>
concept Uint16ConvertibleT = ConvertibleToT<T, uint16>;

template <typename T>
concept Uint32ConvertibleT = ConvertibleToT<T, uint32>;

template <typename T>
concept Uint64ConvertibleT = ConvertibleToT<T, uint64>;

template <typename T>
concept Float32ConvertibleT = ConvertibleToT<T, float32>;

template <typename T>
concept Float64ConvertibleT = ConvertibleToT<T, float64>;

} // namespace mini