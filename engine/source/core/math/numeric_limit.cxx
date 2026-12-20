module;

#include <cfloat>
#include <climits>

export module mini.core:numeric_limit;

import :type.config;
import :math_type;

namespace mini {

export template <ArithmeticT T>
class NumericLimit;

template <IntegralT T>
class NumericLimit<T> {
public:
    typedef T Type;

private:
    static constexpr byte charBit = CHAR_BIT;
    static constexpr byte signedFlag = SignedT<Type> ? 1 : 0;

public:
    static constexpr uint32 digits = static_cast<int>((sizeof(Type) * charBit) - signedFlag);
    static constexpr uint32 digits10 = digits * 3 / 10;
    static constexpr uint32 radix = 2;

    static constexpr Type min = (signedFlag != 0u) ? Type(Type(1) << digits) : 0;
    static constexpr Type max = (signedFlag != 0u) ? Type(Type(~0) ^ min) : Type(~0);
};

template <>
class NumericLimit<float32> {
public:
    typedef float32 Type;

public:
    static constexpr uint32 digits = FLT_MANT_DIG;
    static constexpr uint32 digits10 = 2 + ((digits * 30103l) / 100000l);
    static constexpr uint32 radix = FLT_RADIX;

    static constexpr Type min = -FLT_MAX;
    static constexpr Type max = FLT_MAX;
    static constexpr Type minPositive = FLT_MIN;
    static constexpr Type minDenorm = FLT_TRUE_MIN;
    static constexpr Type epsilon = FLT_EPSILON;
};

template <>
class NumericLimit<float64> {
public:
    typedef float64 Type;

public:
    static constexpr uint32 digits = DBL_MANT_DIG;
    static constexpr uint32 digits10 = 2 + ((digits * 30103l) / 100000l);
    static constexpr uint32 radix = FLT_RADIX;

    static constexpr Type min = -DBL_MAX;
    static constexpr Type max = DBL_MAX;
    static constexpr Type minPositive = DBL_MIN;
    static constexpr Type minDenorm = DBL_TRUE_MIN;
    static constexpr Type epsilon = DBL_EPSILON;
};

template <typename T>
class NumericLimit<const T> : public NumericLimit<T> { };

template <typename T>
class NumericLimit<volatile T> : public NumericLimit<T> { };

template <typename T>
class NumericLimit<const volatile T> : public NumericLimit<T> { };

} // namespace mini