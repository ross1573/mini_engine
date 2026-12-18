#define TEST_TIMEPOINT(x, y) TEST_ENSURE(timePointEqual(x, y) == true);

import mini.test;

using mini::Days;
using mini::Duration;
using mini::durationCast;
using mini::FloatMinutes;
using mini::FloatSeconds;
using mini::Hours;
using mini::Microseconds;
using mini::Milliseconds;
using mini::Minutes;
using mini::Nanoseconds;
using mini::Ratio;
using mini::Seconds;
using mini::TimePoint;
using mini::timePointCast;
using mini::TimePointT;

template <TimePointT T, typename U>
constexpr bool timePointEqual(T const& x, U const& count)
{
    return x.sinceEpoch().count() == count;
}

template <TimePointT T>
constexpr int testCtor()
{
    using DurationT = T::Duration;

    TEST_TIMEPOINT(T(), 0);
    TEST_TIMEPOINT(T(DurationT(1)), 1);
    TEST_TIMEPOINT(T(DurationT(-1)), -1);

    constexpr mini::int64 num = T::Period::num * 2;
    constexpr mini::int64 denom = T::Period::denom;
    using TestDurationT = Duration<mini::int64, Ratio<num, 1>>;

    TEST_TIMEPOINT(T(TestDurationT(1)), 2 * denom);
    TEST_TIMEPOINT(T(TestDurationT(-3)), -6 * denom);

    return 0;
}

template <TimePointT T>
constexpr int testLimits()
{
    if constexpr (sizeof(typename T::Value) == sizeof(mini::int64)) {
        TEST_TIMEPOINT(T::min(), -9223372036854775807LL - 1);
        TEST_TIMEPOINT(T::max(), 9223372036854775807LL);
    } else {
        TEST_TIMEPOINT(T::min(), -2147483647 - 1);
        TEST_TIMEPOINT(T::max(), 2147483647);
    }

    return 0;
}

template <TimePointT T>
constexpr int testAdd()
{
    using DurationT = T::Duration;

    constexpr mini::int64 num = T::Period::num * 2;
    constexpr mini::int64 denom = T::Period::denom;
    using TestDurationT = Duration<mini::int64, Ratio<num, 1>>;

    auto t = T(DurationT(1));

    TEST_TIMEPOINT(t + DurationT(3), 4);
    TEST_TIMEPOINT(DurationT(3) + t, 4);
    TEST_TIMEPOINT(t + TestDurationT(1), 1 + 2 * denom);

    TEST_TIMEPOINT(t += DurationT(2), 3);
    TEST_TIMEPOINT(t, 3);
    TEST_TIMEPOINT(t += TestDurationT(2), 3 + 4 * denom);
    TEST_TIMEPOINT(t, 3 + 4 * denom);

    return 0;
}

template <TimePointT T>
constexpr int testSubtract()
{
    using DurationT = T::Duration;

    constexpr mini::int64 num = T::Period::num * 2;
    constexpr mini::int64 denom = T::Period::denom;
    using TestDurationT = Duration<mini::int64, Ratio<num, 1>>;

    auto t = T(DurationT(9));

    TEST_TIMEPOINT(t - DurationT(3), 6);
    TEST_TIMEPOINT(t - TestDurationT(1), 9 - 2 * denom);

    TEST_TIMEPOINT(t -= DurationT(2), 7);
    TEST_TIMEPOINT(t, 7);
    TEST_TIMEPOINT(t -= TestDurationT(2), 7 - 4 * denom);
    TEST_TIMEPOINT(t, 7 - 4 * denom);

    return 0;
}

template <TimePointT T>
constexpr int testDifference()
{
    using DurationT = T::Duration;

    constexpr mini::int64 num = T::Period::num * 2;
    using TestDurationT = Duration<mini::int64, Ratio<num, 1>>;

    auto t = T(DurationT(1));

    TEST_ENSURE(((t + DurationT(5)) - t).count() == 5);
    TEST_ENSURE((t - (t + DurationT(5))).count() == -5);
    TEST_ENSURE((t - t) == DurationT::zero());
    TEST_ENSURE(((t + TestDurationT(1)) - t) == TestDurationT(1));

    return 0;
}

template <TimePointT T>
constexpr int testEqual()
{
    using DurationT = T::Duration;

    TEST_ENSURE(T(DurationT(1)) == T(DurationT(1)));
    TEST_ENSURE(T() == T(DurationT::zero()));
    TEST_ENSURE(!(T(DurationT(1)) == T(DurationT(2))));

    return 0;
}

template <TimePointT T>
constexpr int testLess()
{
    using DurationT = T::Duration;

    TEST_ENSURE(T(DurationT(1)) < T(DurationT(2)));
    TEST_ENSURE(T::min() < T());
    TEST_ENSURE(T() < T::max());
    TEST_ENSURE(!(T(DurationT(1)) < T(DurationT(1))));

    return 0;
}

template <TimePointT T>
constexpr int testFloatConvert()
{
    using DurationT = T::Duration;
    using FloatDurationT = Duration<mini::float64, typename T::Period>;
    using FloatTimePointT = TimePoint<FloatDurationT>;

    auto t = T(DurationT(1));

    auto ttp = FloatTimePointT(durationCast<FloatDurationT>(t.sinceEpoch()));

    TEST_TIMEPOINT(ttp, 1.0);
    TEST_ENSURE(ttp == t);

    ttp += FloatDurationT(1.6);

    TEST_TIMEPOINT(ttp, 0x1.4cccccccccccdp+1);

    if constexpr (!MSVC) {
        TEST_ENSURE((ttp > t));
        TEST_ENSURE((t < ttp));
    }

    return 0;
}

template <TimePointT T>
constexpr int testTimePointCast()
{
    using DurationT = T::Duration;
    using FloatDurationT = Duration<mini::float64, typename T::Period>;
    using FloatTimePointT = TimePoint<FloatDurationT>;

    auto ttp = FloatTimePointT(FloatDurationT(2.6));

    TEST_TIMEPOINT(timePointCast<DurationT>(ttp), 2);

    ttp = FloatTimePointT(FloatDurationT(-1.4));

    TEST_TIMEPOINT(timePointCast<DurationT>(ttp), -1);

    return 0;
}

template <TimePointT T>
constexpr int testFloor()
{
    using DurationT = T::Duration;
    using FloatDurationT = Duration<mini::float64, typename T::Period>;
    using FloatTimePointT = TimePoint<FloatDurationT>;

    auto ttp = FloatTimePointT(FloatDurationT(2.6));

    TEST_TIMEPOINT(floor<DurationT>(ttp), 2);

    ttp = FloatTimePointT(FloatDurationT(-1.4));

    TEST_TIMEPOINT(floor<DurationT>(ttp), -2);

    return 0;
}

template <TimePointT T>
constexpr int testCeil()
{
    using DurationT = T::Duration;
    using FloatDurationT = Duration<mini::float64, typename T::Period>;
    using FloatTimePointT = TimePoint<FloatDurationT>;

    auto ttp = FloatTimePointT(FloatDurationT(2.6));

    TEST_TIMEPOINT(ceil<DurationT>(ttp), 3);

    ttp = FloatTimePointT(FloatDurationT(-1.4));

    TEST_TIMEPOINT(ceil<DurationT>(ttp), -1);

    return 0;
}

template <TimePointT T>
constexpr int testRound()
{
    using DurationT = T::Duration;
    using FloatDurationT = Duration<mini::float64, typename T::Period>;
    using FloatTimePointT = TimePoint<FloatDurationT>;

    auto ttp = FloatTimePointT(FloatDurationT(2.6));

    TEST_TIMEPOINT(round<DurationT>(ttp), 3);

    ttp = FloatTimePointT(FloatDurationT(-1.4));

    TEST_TIMEPOINT(round<DurationT>(ttp), -1);

    return 0;
}

constexpr int testConvert()
{
    TimePoint<Minutes> minutes(Minutes(3));
    TimePoint<Seconds> seconds(minutes);
    TEST_ENSURE(seconds.sinceEpoch().count() == 180);

    TimePoint<FloatSeconds> floatSeconds(TimePoint<Milliseconds>(Milliseconds(1500)));
    TEST_ENSURE(floatSeconds.sinceEpoch().count() == 1.5);

    TEST_ENSURE(TimePoint<Seconds>(TimePoint<Days>(Days(-1))).sinceEpoch().count() == -86400);

    return 0;
}

constexpr int testLargeConvert()
{
    TimePoint<Nanoseconds> nanoseconds(TimePoint<Days>(Days(100000)));
    TEST_ENSURE(nanoseconds.sinceEpoch().count() == 8640000000000000000LL);
    TEST_ENSURE(nanoseconds == TimePoint<Days>(Days(100000)));
    TEST_ENSURE(timePointCast<Days>(nanoseconds).sinceEpoch().count() == 100000);

    TEST_ENSURE((TimePoint<Minutes>(Minutes(40000000)) + Seconds(0)).sinceEpoch().count() == 2400000000LL);
    TEST_ENSURE((TimePoint<Minutes>(Minutes(40000000)) - TimePoint<Seconds>()).count() == 2400000000LL);

    return 0;
}

constexpr int testTimePointCastUnit()
{
    TimePoint<Seconds> seconds(Seconds(90));

    TEST_ENSURE(timePointCast<Milliseconds>(seconds).sinceEpoch().count() == 90000);
    TEST_ENSURE(timePointCast<Minutes>(seconds).sinceEpoch().count() == 1);

    return 0;
}

constexpr int testRoundingUnit()
{
    TEST_ENSURE(floor<Minutes>(TimePoint<Seconds>(Seconds(90))).sinceEpoch().count() == 1);
    TEST_ENSURE(floor<Minutes>(TimePoint<Seconds>(Seconds(-30))).sinceEpoch().count() == -1);

    TEST_ENSURE(ceil<Minutes>(TimePoint<Seconds>(Seconds(90))).sinceEpoch().count() == 2);
    TEST_ENSURE(ceil<Minutes>(TimePoint<Seconds>(Seconds(-30))).sinceEpoch().count() == 0);

    TEST_ENSURE(round<Minutes>(TimePoint<Seconds>(Seconds(150))).sinceEpoch().count() == 2);
    TEST_ENSURE(round<Minutes>(TimePoint<Seconds>(Seconds(-90))).sinceEpoch().count() == -2);

    return 0;
}

constexpr int testArithmetic()
{
    TimePoint<Seconds> seconds(Seconds(90));
    TimePoint<Milliseconds> later(Milliseconds(90500));

    TEST_ENSURE((seconds + Milliseconds(500)).sinceEpoch().count() == 90500);
    TEST_ENSURE((Minutes(1) + seconds).sinceEpoch().count() == 150);
    TEST_ENSURE((seconds - Hours(1)).sinceEpoch().count() == -3510);

    TEST_ENSURE((later - seconds).count() == 500);
    TEST_ENSURE((seconds - later).count() == -500);

    return 0;
}

constexpr int testCompoundChain()
{
    TimePoint<Seconds> seconds(Seconds(10));

    TEST_ENSURE(((seconds += Seconds(5)) += Minutes(1)).sinceEpoch().count() == 75);
    TEST_ENSURE(seconds.sinceEpoch().count() == 75);
    TEST_ENSURE(((seconds -= Seconds(70)) -= Seconds(10)).sinceEpoch().count() == -5);
    TEST_ENSURE(seconds.sinceEpoch().count() == -5);

    return 0;
}

constexpr int testFloatMixed()
{
    TimePoint<FloatSeconds> floatSeconds(FloatSeconds(1.5));
    TimePoint<Milliseconds> milliseconds(Milliseconds(500));

    TEST_ENSURE((floatSeconds - milliseconds).count() == 1000.0);
    TEST_ENSURE((milliseconds - floatSeconds).count() == -1000.0);
    TEST_ENSURE((floatSeconds + Milliseconds(250)).sinceEpoch().count() == 1750.0);
    TEST_ENSURE((Milliseconds(250) + floatSeconds).sinceEpoch().count() == 1750.0);
    TEST_ENSURE((floatSeconds - Milliseconds(250)).sinceEpoch().count() == 1250.0);

    TEST_ENSURE(milliseconds < floatSeconds);
    TEST_ENSURE(TimePoint<FloatSeconds>(FloatSeconds(0.5)) == milliseconds);
    TEST_ENSURE((floatSeconds <=> TimePoint<Milliseconds>(Milliseconds(1500))) == 0);

    TEST_ENSURE(timePointCast<FloatMinutes>(TimePoint<Seconds>(Seconds(90))).sinceEpoch().count() == 1.5);

    return 0;
}

constexpr int testComparison()
{
    TEST_ENSURE(TimePoint<Seconds>(Seconds(90)) == TimePoint<Milliseconds>(Milliseconds(90000)));
    TEST_ENSURE(TimePoint<Hours>(Hours(24)) == TimePoint<Days>(Days(1)));
    TEST_ENSURE(TimePoint<Seconds>(Seconds(90)) != TimePoint<Milliseconds>(Milliseconds(90001)));
    TEST_ENSURE(TimePoint<Seconds>(Seconds(90)) < TimePoint<Milliseconds>(Milliseconds(90001)));
    TEST_ENSURE(TimePoint<Seconds>(Seconds(90)) > TimePoint<Minutes>(Minutes(1)));

    return 0;
}

int main()
{
    TEST_CONSTEXPR_TEMPLATE(testCtor, TimePoint<Nanoseconds>);
    TEST_CONSTEXPR_TEMPLATE(testCtor, TimePoint<Microseconds>);
    TEST_CONSTEXPR_TEMPLATE(testCtor, TimePoint<Milliseconds>);
    TEST_CONSTEXPR_TEMPLATE(testCtor, TimePoint<Seconds>);
    TEST_CONSTEXPR_TEMPLATE(testCtor, TimePoint<Minutes>);
    TEST_CONSTEXPR_TEMPLATE(testCtor, TimePoint<Hours>);
    TEST_CONSTEXPR_TEMPLATE(testCtor, TimePoint<Days>);

    TEST_CONSTEXPR_TEMPLATE(testLimits, TimePoint<Nanoseconds>);
    TEST_CONSTEXPR_TEMPLATE(testLimits, TimePoint<Microseconds>);
    TEST_CONSTEXPR_TEMPLATE(testLimits, TimePoint<Milliseconds>);
    TEST_CONSTEXPR_TEMPLATE(testLimits, TimePoint<Seconds>);
    TEST_CONSTEXPR_TEMPLATE(testLimits, TimePoint<Minutes>);
    TEST_CONSTEXPR_TEMPLATE(testLimits, TimePoint<Hours>);
    TEST_CONSTEXPR_TEMPLATE(testLimits, TimePoint<Days>);

    TEST_CONSTEXPR_TEMPLATE(testAdd, TimePoint<Nanoseconds>);
    TEST_CONSTEXPR_TEMPLATE(testAdd, TimePoint<Microseconds>);
    TEST_CONSTEXPR_TEMPLATE(testAdd, TimePoint<Milliseconds>);
    TEST_CONSTEXPR_TEMPLATE(testAdd, TimePoint<Seconds>);
    TEST_CONSTEXPR_TEMPLATE(testAdd, TimePoint<Minutes>);
    TEST_CONSTEXPR_TEMPLATE(testAdd, TimePoint<Hours>);
    TEST_CONSTEXPR_TEMPLATE(testAdd, TimePoint<Days>);

    TEST_CONSTEXPR_TEMPLATE(testSubtract, TimePoint<Nanoseconds>);
    TEST_CONSTEXPR_TEMPLATE(testSubtract, TimePoint<Microseconds>);
    TEST_CONSTEXPR_TEMPLATE(testSubtract, TimePoint<Milliseconds>);
    TEST_CONSTEXPR_TEMPLATE(testSubtract, TimePoint<Seconds>);
    TEST_CONSTEXPR_TEMPLATE(testSubtract, TimePoint<Minutes>);
    TEST_CONSTEXPR_TEMPLATE(testSubtract, TimePoint<Hours>);
    TEST_CONSTEXPR_TEMPLATE(testSubtract, TimePoint<Days>);

    TEST_CONSTEXPR_TEMPLATE(testDifference, TimePoint<Nanoseconds>);
    TEST_CONSTEXPR_TEMPLATE(testDifference, TimePoint<Microseconds>);
    TEST_CONSTEXPR_TEMPLATE(testDifference, TimePoint<Milliseconds>);
    TEST_CONSTEXPR_TEMPLATE(testDifference, TimePoint<Seconds>);
    TEST_CONSTEXPR_TEMPLATE(testDifference, TimePoint<Minutes>);
    TEST_CONSTEXPR_TEMPLATE(testDifference, TimePoint<Hours>);
    TEST_CONSTEXPR_TEMPLATE(testDifference, TimePoint<Days>);

    TEST_CONSTEXPR_TEMPLATE(testEqual, TimePoint<Nanoseconds>);
    TEST_CONSTEXPR_TEMPLATE(testEqual, TimePoint<Microseconds>);
    TEST_CONSTEXPR_TEMPLATE(testEqual, TimePoint<Milliseconds>);
    TEST_CONSTEXPR_TEMPLATE(testEqual, TimePoint<Seconds>);
    TEST_CONSTEXPR_TEMPLATE(testEqual, TimePoint<Minutes>);
    TEST_CONSTEXPR_TEMPLATE(testEqual, TimePoint<Hours>);
    TEST_CONSTEXPR_TEMPLATE(testEqual, TimePoint<Days>);

    TEST_CONSTEXPR_TEMPLATE(testLess, TimePoint<Nanoseconds>);
    TEST_CONSTEXPR_TEMPLATE(testLess, TimePoint<Microseconds>);
    TEST_CONSTEXPR_TEMPLATE(testLess, TimePoint<Milliseconds>);
    TEST_CONSTEXPR_TEMPLATE(testLess, TimePoint<Seconds>);
    TEST_CONSTEXPR_TEMPLATE(testLess, TimePoint<Minutes>);
    TEST_CONSTEXPR_TEMPLATE(testLess, TimePoint<Hours>);
    TEST_CONSTEXPR_TEMPLATE(testLess, TimePoint<Days>);

    TEST_CONSTEXPR_TEMPLATE(testFloatConvert, TimePoint<Nanoseconds>);
    TEST_CONSTEXPR_TEMPLATE(testFloatConvert, TimePoint<Microseconds>);
    TEST_CONSTEXPR_TEMPLATE(testFloatConvert, TimePoint<Milliseconds>);
    TEST_CONSTEXPR_TEMPLATE(testFloatConvert, TimePoint<Seconds>);
    TEST_CONSTEXPR_TEMPLATE(testFloatConvert, TimePoint<Minutes>);
    TEST_CONSTEXPR_TEMPLATE(testFloatConvert, TimePoint<Hours>);
    TEST_CONSTEXPR_TEMPLATE(testFloatConvert, TimePoint<Days>);

    TEST_CONSTEXPR_TEMPLATE(testTimePointCast, TimePoint<Nanoseconds>);
    TEST_CONSTEXPR_TEMPLATE(testTimePointCast, TimePoint<Microseconds>);
    TEST_CONSTEXPR_TEMPLATE(testTimePointCast, TimePoint<Milliseconds>);
    TEST_CONSTEXPR_TEMPLATE(testTimePointCast, TimePoint<Seconds>);
    TEST_CONSTEXPR_TEMPLATE(testTimePointCast, TimePoint<Minutes>);
    TEST_CONSTEXPR_TEMPLATE(testTimePointCast, TimePoint<Hours>);
    TEST_CONSTEXPR_TEMPLATE(testTimePointCast, TimePoint<Days>);

    TEST_CONSTEXPR_TEMPLATE(testFloor, TimePoint<Nanoseconds>);
    TEST_CONSTEXPR_TEMPLATE(testFloor, TimePoint<Microseconds>);
    TEST_CONSTEXPR_TEMPLATE(testFloor, TimePoint<Milliseconds>);
    TEST_CONSTEXPR_TEMPLATE(testFloor, TimePoint<Seconds>);
    TEST_CONSTEXPR_TEMPLATE(testFloor, TimePoint<Minutes>);
    TEST_CONSTEXPR_TEMPLATE(testFloor, TimePoint<Hours>);
    TEST_CONSTEXPR_TEMPLATE(testFloor, TimePoint<Days>);

    TEST_CONSTEXPR_TEMPLATE(testCeil, TimePoint<Nanoseconds>);
    TEST_CONSTEXPR_TEMPLATE(testCeil, TimePoint<Microseconds>);
    TEST_CONSTEXPR_TEMPLATE(testCeil, TimePoint<Milliseconds>);
    TEST_CONSTEXPR_TEMPLATE(testCeil, TimePoint<Seconds>);
    TEST_CONSTEXPR_TEMPLATE(testCeil, TimePoint<Minutes>);
    TEST_CONSTEXPR_TEMPLATE(testCeil, TimePoint<Hours>);
    TEST_CONSTEXPR_TEMPLATE(testCeil, TimePoint<Days>);

    TEST_CONSTEXPR_TEMPLATE(testRound, TimePoint<Nanoseconds>);
    TEST_CONSTEXPR_TEMPLATE(testRound, TimePoint<Microseconds>);
    TEST_CONSTEXPR_TEMPLATE(testRound, TimePoint<Milliseconds>);
    TEST_CONSTEXPR_TEMPLATE(testRound, TimePoint<Seconds>);
    TEST_CONSTEXPR_TEMPLATE(testRound, TimePoint<Minutes>);
    TEST_CONSTEXPR_TEMPLATE(testRound, TimePoint<Hours>);
    TEST_CONSTEXPR_TEMPLATE(testRound, TimePoint<Days>);

    TEST_CONSTEXPR(testConvert);
    TEST_CONSTEXPR(testLargeConvert);

    TEST_CONSTEXPR(testTimePointCastUnit);
    TEST_CONSTEXPR(testRoundingUnit);

    TEST_CONSTEXPR(testArithmetic);
    TEST_CONSTEXPR(testCompoundChain);
    TEST_CONSTEXPR(testFloatMixed);

    TEST_CONSTEXPR(testComparison);

    return 0;
}
