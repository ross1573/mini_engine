import mini.test;

using mini::NumericLimit;
using mini::bit::bitCast;

template <typename T>
constexpr bool digitsIs(mini::uint32 expected)
{
    return NumericLimit<T>::digits == expected && NumericLimit<T const>::digits == expected &&
           NumericLimit<T volatile>::digits == expected && NumericLimit<T const volatile>::digits == expected;
}

template <typename T>
constexpr bool digits10Is(mini::uint32 expected)
{
    return NumericLimit<T>::digits10 == expected && NumericLimit<T const>::digits10 == expected &&
           NumericLimit<T volatile>::digits10 == expected && NumericLimit<T const volatile>::digits10 == expected;
}

template <typename T>
constexpr bool radixIs(mini::uint32 expected)
{
    return NumericLimit<T>::radix == expected && NumericLimit<T const>::radix == expected &&
           NumericLimit<T volatile>::radix == expected && NumericLimit<T const volatile>::radix == expected;
}

template <typename T>
constexpr bool minIs(T expected)
{
    return NumericLimit<T>::min == expected && NumericLimit<T const>::min == expected &&
           NumericLimit<T volatile>::min == expected && NumericLimit<T const volatile>::min == expected;
}

template <typename T>
constexpr bool maxIs(T expected)
{
    return NumericLimit<T>::max == expected && NumericLimit<T const>::max == expected &&
           NumericLimit<T volatile>::max == expected && NumericLimit<T const volatile>::max == expected;
}

template <typename T>
constexpr bool minPositiveIs(T expected)
{
    return NumericLimit<T>::minPositive == expected && NumericLimit<T const>::minPositive == expected &&
           NumericLimit<T volatile>::minPositive == expected && NumericLimit<T const volatile>::minPositive == expected;
}

template <typename T>
constexpr bool minDenormIs(T expected)
{
    return NumericLimit<T>::minDenorm == expected && NumericLimit<T const>::minDenorm == expected &&
           NumericLimit<T volatile>::minDenorm == expected && NumericLimit<T const volatile>::minDenorm == expected;
}

template <typename T>
constexpr bool epsilonIs(T expected)
{
    return NumericLimit<T>::epsilon == expected && NumericLimit<T const>::epsilon == expected &&
           NumericLimit<T volatile>::epsilon == expected && NumericLimit<T const volatile>::epsilon == expected;
}

constexpr int testDigits()
{
    TEST_ENSURE(digitsIs<mini::int8>(7u));
    TEST_ENSURE(digitsIs<mini::int16>(15u));
    TEST_ENSURE(digitsIs<mini::int32>(31u));
    TEST_ENSURE(digitsIs<mini::int64>(63u));
    TEST_ENSURE(digitsIs<mini::uint8>(8u));
    TEST_ENSURE(digitsIs<mini::uint16>(16u));
    TEST_ENSURE(digitsIs<mini::uint32>(32u));
    TEST_ENSURE(digitsIs<mini::uint64>(64u));
    TEST_ENSURE(digitsIs<long long>(63u));
    TEST_ENSURE(digitsIs<unsigned long long>(64u));
    TEST_ENSURE(digitsIs<mini::char8>(8u));
    TEST_ENSURE(digitsIs<mini::char16>(16u));
    TEST_ENSURE(digitsIs<mini::char32>(32u));
    TEST_ENSURE(digitsIs<mini::float32>(24u));
    TEST_ENSURE(digitsIs<mini::float64>(53u));

    return 0;
}

constexpr int testDigits10()
{
    TEST_ENSURE(digits10Is<mini::int8>(2u));
    TEST_ENSURE(digits10Is<mini::int16>(4u));
    TEST_ENSURE(digits10Is<mini::int32>(9u));
    TEST_ENSURE(digits10Is<mini::int64>(18u));
    TEST_ENSURE(digits10Is<mini::uint8>(2u));
    TEST_ENSURE(digits10Is<mini::uint16>(4u));
    TEST_ENSURE(digits10Is<mini::uint32>(9u));
    TEST_ENSURE(digits10Is<mini::uint64>(19u));
    TEST_ENSURE(digits10Is<long long>(18u));
    TEST_ENSURE(digits10Is<unsigned long long>(19u));
    TEST_ENSURE(digits10Is<mini::char8>(2u));
    TEST_ENSURE(digits10Is<mini::char16>(4u));
    TEST_ENSURE(digits10Is<mini::char32>(9u));
    TEST_ENSURE(digits10Is<mini::float32>(6u));
    TEST_ENSURE(digits10Is<mini::float64>(15u));

    return 0;
}

constexpr int testRadix()
{
    TEST_ENSURE(radixIs<mini::int8>(2u));
    TEST_ENSURE(radixIs<mini::int16>(2u));
    TEST_ENSURE(radixIs<mini::int32>(2u));
    TEST_ENSURE(radixIs<mini::int64>(2u));
    TEST_ENSURE(radixIs<mini::uint8>(2u));
    TEST_ENSURE(radixIs<mini::uint16>(2u));
    TEST_ENSURE(radixIs<mini::uint32>(2u));
    TEST_ENSURE(radixIs<mini::uint64>(2u));
    TEST_ENSURE(radixIs<long long>(2u));
    TEST_ENSURE(radixIs<unsigned long long>(2u));
    TEST_ENSURE(radixIs<mini::char8>(2u));
    TEST_ENSURE(radixIs<mini::char16>(2u));
    TEST_ENSURE(radixIs<mini::char32>(2u));
    TEST_ENSURE(radixIs<mini::float32>(2u));
    TEST_ENSURE(radixIs<mini::float64>(2u));

    return 0;
}

constexpr int testMin()
{
    TEST_ENSURE(minIs<mini::int8>(-128));
    TEST_ENSURE(minIs<mini::int16>(-32768));
    TEST_ENSURE(minIs<mini::int32>(-2147483647 - 1));
    TEST_ENSURE(minIs<mini::int64>(-9223372036854775807ll - 1));
    TEST_ENSURE(minIs<mini::uint8>(0));
    TEST_ENSURE(minIs<mini::uint16>(0));
    TEST_ENSURE(minIs<mini::uint32>(0u));
    TEST_ENSURE(minIs<mini::uint64>(0ull));
    TEST_ENSURE(minIs<long long>(-9223372036854775807ll - 1));
    TEST_ENSURE(minIs<unsigned long long>(0ull));
    TEST_ENSURE(minIs<mini::char8>(static_cast<mini::char8>(0)));
    TEST_ENSURE(minIs<mini::char16>(static_cast<mini::char16>(0)));
    TEST_ENSURE(minIs<mini::char32>(static_cast<mini::char32>(0)));
    TEST_ENSURE(minIs<mini::float32>(-3.40282347e+38f));
    TEST_ENSURE(minIs<mini::float64>(-1.7976931348623157e+308));

    return 0;
}

constexpr int testMax()
{
    TEST_ENSURE(maxIs<mini::int8>(127));
    TEST_ENSURE(maxIs<mini::int16>(32767));
    TEST_ENSURE(maxIs<mini::int32>(2147483647));
    TEST_ENSURE(maxIs<mini::int64>(9223372036854775807ll));
    TEST_ENSURE(maxIs<mini::uint8>(255));
    TEST_ENSURE(maxIs<mini::uint16>(65535));
    TEST_ENSURE(maxIs<mini::uint32>(4294967295u));
    TEST_ENSURE(maxIs<mini::uint64>(18446744073709551615ull));
    TEST_ENSURE(maxIs<long long>(9223372036854775807ll));
    TEST_ENSURE(maxIs<unsigned long long>(18446744073709551615ull));
    TEST_ENSURE(maxIs<mini::char8>(static_cast<mini::char8>(255)));
    TEST_ENSURE(maxIs<mini::char16>(static_cast<mini::char16>(65535)));
    TEST_ENSURE(maxIs<mini::char32>(static_cast<mini::char32>(4294967295u)));
    TEST_ENSURE(maxIs<mini::float32>(3.40282347e+38f));
    TEST_ENSURE(maxIs<mini::float64>(1.7976931348623157e+308));

    return 0;
}

constexpr int testMinPositive()
{
    TEST_ENSURE(minPositiveIs<mini::float32>(1.17549435e-38f));
    TEST_ENSURE(minPositiveIs<mini::float64>(2.2250738585072014e-308));

    TEST_ENSURE(bitCast<mini::uint32>(NumericLimit<mini::float32>::minPositive) == 0x00800000u);
    TEST_ENSURE(bitCast<mini::uint64>(NumericLimit<mini::float64>::minPositive) == 0x0010000000000000ull);

    return 0;
}

constexpr int testMinDenorm()
{
    TEST_ENSURE(minDenormIs<mini::float32>(1.40129846e-45f));
    TEST_ENSURE(minDenormIs<mini::float64>(4.9406564584124654e-324));

    TEST_ENSURE(bitCast<mini::uint32>(NumericLimit<mini::float32>::minDenorm) == 0x00000001u);
    TEST_ENSURE(bitCast<mini::uint64>(NumericLimit<mini::float64>::minDenorm) == 0x0000000000000001ull);

    return 0;
}

constexpr int testEpsilon()
{
    TEST_ENSURE(epsilonIs<mini::float32>(1.19209290e-07f));
    TEST_ENSURE(epsilonIs<mini::float64>(2.2204460492503131e-16));

    TEST_ENSURE(bitCast<mini::uint32>(NumericLimit<mini::float32>::epsilon) == 0x34000000u);
    TEST_ENSURE(bitCast<mini::uint64>(NumericLimit<mini::float64>::epsilon) == 0x3CB0000000000000ull);

    return 0;
}

int main()
{
    TEST_CONSTEXPR(testDigits);
    TEST_CONSTEXPR(testDigits10);
    TEST_CONSTEXPR(testRadix);
    TEST_CONSTEXPR(testMin);
    TEST_CONSTEXPR(testMax);
    TEST_CONSTEXPR(testMinPositive);
    TEST_CONSTEXPR(testMinDenorm);
    TEST_CONSTEXPR(testEpsilon);

    return 0;
}
