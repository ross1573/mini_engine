import mini.test;

using mini::bit::bitCast;
using mini::bit::countLeftOne;
using mini::bit::countLeftZero;
using mini::bit::countRightOne;
using mini::bit::countRightZero;
using mini::bit::rotateLeft;
using mini::bit::rotateRight;

constexpr auto int32Max = mini::NumericLimit<mini::int32>::max;
constexpr auto int32Min = mini::NumericLimit<mini::int32>::min;

template <typename T>
constexpr mini::int32 digitsOf()
{
    return static_cast<mini::int32>(mini::NumericLimit<T>::digits);
}

template <typename T>
constexpr T repeat(mini::uint8 byte)
{
    T result = 0;
    for (mini::size_t i = 0; i < sizeof(T); ++i) {
        result = static_cast<T>(static_cast<T>(result << 4) << 4);
        result = static_cast<T>(result | byte);
    }

    return result;
}

template <typename T>
constexpr T pattern(mini::int32 index)
{
    switch (index) {
        case 0:  return T(0);
        case 1:  return T(1);
        case 2:  return mini::NumericLimit<T>::max;
        case 3:  return static_cast<T>(mini::NumericLimit<T>::max - 1);
        case 4:  return static_cast<T>(T(1) << (digitsOf<T>() - 1));
        case 5:  return repeat<T>(0x55);
        case 6:  return repeat<T>(0xAA);
        case 7:  return repeat<T>(0x0F);
        case 8:  return repeat<T>(0xF0);
        case 9:  return static_cast<T>(0x8001u);
        default: return static_cast<T>(0xA5C3u);
    }
}

constexpr mini::int32 patternCount = 11;

template <typename T>
constexpr bool bitAt(T num, mini::int32 index)
{
    return static_cast<T>(static_cast<T>(num >> index) & T(1)) != T(0);
}

template <typename T>
constexpr mini::int32 expectedCount(T num, bool fromLeft, bool value)
{
    constexpr mini::int32 digits = digitsOf<T>();

    mini::int32 count = 0;
    while (count < digits && bitAt(num, fromLeft ? digits - 1 - count : count) == value) {
        ++count;
    }

    return count;
}

template <typename T>
constexpr mini::int32 normalizedShift(mini::int32 shift)
{
    constexpr mini::int32 digits = digitsOf<T>();

    mini::int32 amount = shift % digits;
    if (amount < 0) {
        amount += digits;
    }

    return amount;
}

template <typename T>
constexpr T expectedRotateLeft(T num, mini::int32 shift)
{
    constexpr mini::int32 digits = digitsOf<T>();
    mini::int32 amount = normalizedShift<T>(shift);

    T result = 0;
    for (mini::int32 i = 0; i < digits; ++i) {
        if (bitAt(num, i)) {
            result = static_cast<T>(result | static_cast<T>(T(1) << ((i + amount) % digits)));
        }
    }

    return result;
}

template <typename T>
constexpr T expectedRotateRight(T num, mini::int32 shift)
{
    constexpr mini::int32 digits = digitsOf<T>();
    mini::int32 amount = normalizedShift<T>(shift);

    T result = 0;
    for (mini::int32 i = 0; i < digits; ++i) {
        if (bitAt(num, i)) {
            result = static_cast<T>(result | static_cast<T>(T(1) << ((i + digits - amount) % digits)));
        }
    }

    return result;
}

template <typename T, typename FuncT>
constexpr bool matches(FuncT func, bool fromLeft, bool value)
{
    auto matches = [&](T num) { return func(num) == static_cast<mini::uint32>(expectedCount(num, fromLeft, value)); };

    for (mini::int32 i = 0; i < 256; ++i) {
        if (!matches(static_cast<T>(i))) {
            return false;
        }
    }

    for (mini::int32 i = 0; i < patternCount; ++i) {
        if (!matches(pattern<T>(i))) {
            return false;
        }
    }

    for (mini::int32 i = 0; i < digitsOf<T>(); ++i) {
        T bit = static_cast<T>(T(1) << i);
        T bitInverse = static_cast<T>(~bit);
        if (!matches(bit) || !matches(bitInverse)) {
            return false;
        }

        T lowMask = static_cast<T>(bit - 1);
        T lowMaskInverse = static_cast<T>(~lowMask);
        if (!matches(lowMask) || !matches(lowMaskInverse)) {
            return false;
        }
    }

    return true;
}

template <typename T>
constexpr int testRotateLeft()
{
    constexpr mini::int32 digits = digitsOf<T>();

    for (mini::int32 count = 0; count < patternCount; ++count) {
        T num = pattern<T>(count);
        for (mini::int32 i = -2 * digits; i <= 2 * digits; ++i) {
            TEST_ENSURE(rotateLeft(num, i) == expectedRotateLeft(num, i));
        }

        TEST_ENSURE(rotateLeft(num, int32Max) == expectedRotateLeft(num, int32Max));
        TEST_ENSURE(rotateLeft(num, int32Min) == expectedRotateLeft(num, int32Min));
    }

    return 0;
}

template <typename T>
constexpr int testRotateRight()
{
    constexpr mini::int32 digits = digitsOf<T>();

    for (mini::int32 count = 0; count < patternCount; ++count) {
        T num = pattern<T>(count);
        for (mini::int32 i = -2 * digits; i <= 2 * digits; ++i) {
            TEST_ENSURE(rotateRight(num, i) == expectedRotateRight(num, i));
        }

        TEST_ENSURE(rotateRight(num, int32Max) == expectedRotateRight(num, int32Max));
        TEST_ENSURE(rotateRight(num, int32Min) == expectedRotateRight(num, int32Min));
    }

    return 0;
}

template <typename T>
constexpr int testCountLeftZero()
{
    TEST_ENSURE(matches<T>([](T num) { return countLeftZero(num); }, true, false));

    return 0;
}

template <typename T>
constexpr int testCountLeftOne()
{
    TEST_ENSURE(matches<T>([](T num) { return countLeftOne(num); }, true, true));

    return 0;
}

template <typename T>
constexpr int testCountRightZero()
{
    TEST_ENSURE(matches<T>([](T num) { return countRightZero(num); }, false, false));

    return 0;
}

template <typename T>
constexpr int testCountRightOne()
{
    TEST_ENSURE(matches<T>([](T num) { return countRightOne(num); }, false, true));

    return 0;
}

constexpr int testBitCast()
{
    TEST_ENSURE(bitCast<mini::uint32>(-2.5f) == 0xC0200000u);
    TEST_ENSURE(bitCast<double>(0xC004000000000000ull) == -2.5);

    struct FloatBits {
        float value;
        mini::uint32 bits;
    };

    FloatBits floats[] = {
        {     0.f, 0x00000000u},
        {    -0.f, 0x80000000u},
        {     1.f, 0x3F800000u},
        {   -1.5f, 0xBFC00000u},
        {3.14159f, 0x40490FD0u},
        {  1e-30f, 0x0DA24260u},
        { 6.5e30f, 0x72A41544u},
    };
    for (FloatBits entry : floats) {
        float f = entry.value;
        TEST_ENSURE(bitCast<mini::uint32>(f) == entry.bits);
        TEST_ENSURE(bitCast<float>(bitCast<mini::uint32>(f)) == f);
    }

    struct DoubleBits {
        double value;
        mini::uint64 bits;
    };

    DoubleBits doubles[] = {
        {              0.0, 0x0000000000000000ull},
        {             -0.0, 0x8000000000000000ull},
        {              1.0, 0x3FF0000000000000ull},
        {             -1.5, 0xBFF8000000000000ull},
        {3.141592653589793, 0x400921FB54442D18ull},
        {           1e-300, 0x01A56E1FC2F8F359ull},
        {          6.5e300, 0x7E6369712E805F8Eull},
    };
    for (DoubleBits entry : doubles) {
        double d = entry.value;
        TEST_ENSURE(bitCast<mini::uint64>(d) == entry.bits);
        TEST_ENSURE(bitCast<double>(bitCast<mini::uint64>(d)) == d);
    }

    for (mini::int32 i = 0; i < patternCount; ++i) {
        mini::uint32 u32 = pattern<mini::uint32>(i);
        mini::uint64 u64 = pattern<mini::uint64>(i);
        TEST_ENSURE(bitCast<mini::uint32>(bitCast<float>(u32)) == u32);
        TEST_ENSURE(bitCast<mini::uint64>(bitCast<double>(u64)) == u64);
        TEST_ENSURE(bitCast<mini::uint32>(bitCast<mini::int32>(u32)) == u32);
        mini::int64 s64 =
            u64 >= 0x8000000000000000ull ? -static_cast<mini::int64>(~u64) - 1 : static_cast<mini::int64>(u64);
        TEST_ENSURE(bitCast<mini::int64>(u64) == s64);
    }

    TEST_ENSURE(bitCast<mini::int32>(0xFFFFFFFFu) == -1);
    TEST_ENSURE(bitCast<mini::uint8>(static_cast<mini::int8>(-128)) == 0x80u);
    TEST_ENSURE(bitCast<mini::int16>(static_cast<mini::uint16>(0x8000u)) == mini::NumericLimit<mini::int16>::min);

    return 0;
}

int main()
{
    TEST_CONSTEXPR_TEMPLATE(testRotateLeft, mini::uint8);
    TEST_CONSTEXPR_TEMPLATE(testRotateLeft, mini::uint16);
    TEST_CONSTEXPR_TEMPLATE(testRotateLeft, mini::uint32);
    TEST_CONSTEXPR_TEMPLATE(testRotateLeft, mini::uint64);
    TEST_CONSTEXPR_TEMPLATE(testRotateLeft, unsigned long);
    TEST_CONSTEXPR_TEMPLATE(testRotateLeft, mini::char8);
    TEST_CONSTEXPR_TEMPLATE(testRotateLeft, mini::char16);
    TEST_CONSTEXPR_TEMPLATE(testRotateLeft, mini::char32);

    TEST_CONSTEXPR_TEMPLATE(testRotateRight, mini::uint8);
    TEST_CONSTEXPR_TEMPLATE(testRotateRight, mini::uint16);
    TEST_CONSTEXPR_TEMPLATE(testRotateRight, mini::uint32);
    TEST_CONSTEXPR_TEMPLATE(testRotateRight, mini::uint64);
    TEST_CONSTEXPR_TEMPLATE(testRotateRight, unsigned long);
    TEST_CONSTEXPR_TEMPLATE(testRotateRight, mini::char8);
    TEST_CONSTEXPR_TEMPLATE(testRotateRight, mini::char16);
    TEST_CONSTEXPR_TEMPLATE(testRotateRight, mini::char32);

    TEST_CONSTEXPR_TEMPLATE(testCountLeftZero, mini::uint8);
    TEST_CONSTEXPR_TEMPLATE(testCountLeftZero, mini::uint16);
    TEST_CONSTEXPR_TEMPLATE(testCountLeftZero, mini::uint32);
    TEST_CONSTEXPR_TEMPLATE(testCountLeftZero, mini::uint64);
    TEST_CONSTEXPR_TEMPLATE(testCountLeftZero, unsigned long);
    TEST_CONSTEXPR_TEMPLATE(testCountLeftZero, mini::char8);
    TEST_CONSTEXPR_TEMPLATE(testCountLeftZero, mini::char16);
    TEST_CONSTEXPR_TEMPLATE(testCountLeftZero, mini::char32);

    TEST_CONSTEXPR_TEMPLATE(testCountLeftOne, mini::uint8);
    TEST_CONSTEXPR_TEMPLATE(testCountLeftOne, mini::uint16);
    TEST_CONSTEXPR_TEMPLATE(testCountLeftOne, mini::uint32);
    TEST_CONSTEXPR_TEMPLATE(testCountLeftOne, mini::uint64);
    TEST_CONSTEXPR_TEMPLATE(testCountLeftOne, unsigned long);
    TEST_CONSTEXPR_TEMPLATE(testCountLeftOne, mini::char8);
    TEST_CONSTEXPR_TEMPLATE(testCountLeftOne, mini::char16);
    TEST_CONSTEXPR_TEMPLATE(testCountLeftOne, mini::char32);

    TEST_CONSTEXPR_TEMPLATE(testCountRightZero, mini::uint8);
    TEST_CONSTEXPR_TEMPLATE(testCountRightZero, mini::uint16);
    TEST_CONSTEXPR_TEMPLATE(testCountRightZero, mini::uint32);
    TEST_CONSTEXPR_TEMPLATE(testCountRightZero, mini::uint64);
    TEST_CONSTEXPR_TEMPLATE(testCountRightZero, unsigned long);
    TEST_CONSTEXPR_TEMPLATE(testCountRightZero, mini::char8);
    TEST_CONSTEXPR_TEMPLATE(testCountRightZero, mini::char16);
    TEST_CONSTEXPR_TEMPLATE(testCountRightZero, mini::char32);

    TEST_CONSTEXPR_TEMPLATE(testCountRightOne, mini::uint8);
    TEST_CONSTEXPR_TEMPLATE(testCountRightOne, mini::uint16);
    TEST_CONSTEXPR_TEMPLATE(testCountRightOne, mini::uint32);
    TEST_CONSTEXPR_TEMPLATE(testCountRightOne, mini::uint64);
    TEST_CONSTEXPR_TEMPLATE(testCountRightOne, unsigned long);
    TEST_CONSTEXPR_TEMPLATE(testCountRightOne, mini::char8);
    TEST_CONSTEXPR_TEMPLATE(testCountRightOne, mini::char16);
    TEST_CONSTEXPR_TEMPLATE(testCountRightOne, mini::char32);

    TEST_CONSTEXPR(testBitCast);

    return 0;
}
