import mini.test;

using mini::ArrayView;
using mini::FixedArray;
using mini::InitializerList;

template <typename T, mini::size_t CapN>
constexpr int testArray(FixedArray<T, CapN> const& arr, InitializerList<mini::int32> expected, TestCounter* counter)
{
    TEST_ENSURE(arr.size() == expected.size());

    if (!arr.empty()) {
        TEST_ENSURE(arr.first() == makeObject<T>(*expected.begin(), counter));
        TEST_ENSURE(arr.last() == makeObject<T>(*(expected.end() - 1), counter));
    }

    for (mini::size_t i = 0; i < arr.size(); ++i) {
        TEST_ENSURE(arr[i] == makeObject<T>(expected.begin()[i], counter));
        TEST_ENSURE(arr.at(i) == makeObject<T>(expected.begin()[i], counter));
    }

    return 0;
}

template <typename T, mini::size_t CapN>
constexpr int testArraySequence(FixedArray<T, CapN> const& arr,
                                mini::int32 firstValue,
                                mini::size_t count,
                                TestCounter* counter)
{
    TEST_ENSURE(arr.size() == count);

    if (!arr.empty()) {
        TEST_ENSURE(arr.first() == makeObject<T>(firstValue, counter));
        TEST_ENSURE(arr.last() == makeObject<T>(firstValue + static_cast<mini::int32>(count - 1), counter));
    }

    for (mini::size_t i = 0; i < arr.size(); ++i) {
        TEST_ENSURE(arr[i] == makeObject<T>(firstValue + static_cast<mini::int32>(i), counter));
        TEST_ENSURE(arr.at(i) == makeObject<T>(firstValue + static_cast<mini::int32>(i), counter));
    }

    return 0;
}

template <typename T, mini::size_t CapN>
constexpr void fill(FixedArray<T, CapN>& arr, mini::size_t count, TestCounter* counter)
{
    int arrcount = 33;

    for (mini::size_t i = 0; i < count; ++i) {
        arr.pushBack(makeObject<T>(++arrcount, counter));
    }
}

template <typename T>
constexpr int testCtor()
{
    TEST_ENSURE((FixedArray<T, 1>{}.empty()));
    TEST_ENSURE((FixedArray<T, 1>{}.capacity() == 1));
    TEST_ENSURE((FixedArray<T, 16>().empty()));
    TEST_ENSURE((FixedArray<T, 16>().capacity() == 16));

    return 0;
}

template <typename T>
constexpr int testCopyCtor()
{
    TestCounter counter;
    FixedArray<T, 20> arr;
    fill<T, 20>(arr, 20, &counter);

    FixedArray<T, 20> copied(arr);
    TEST_ENSURE(copied == arr);
    TEST_ENSURE(testArraySequence(copied, 34, 20, &counter) == 0);

    return 0;
}

template <typename T>
constexpr int testMoveCtor()
{
    TestCounter counter;
    FixedArray<T, 20> arr;
    fill<T, 20>(arr, 20, &counter);

    FixedArray<T, 20> moved(mini::moveCast(arr));
    TEST_ENSURE(arr.empty());
    TEST_ENSURE(testArraySequence(moved, 34, 20, &counter) == 0);

    return 0;
}

template <typename T>
constexpr int testMoveIteratorCtor()
{
    TestCounter counter;
    FixedArray<T, 8> source;
    fill<T, 8>(source, 6, &counter);

    FixedArray<T, 8> arr(mini::MoveIterator(source.begin()), mini::MoveIterator(source.end()));
    TEST_ENSURE(testArraySequence(arr, 34, 6, &counter) == 0);
    TEST_ENSURE(source.size() == arr.size());

    FixedArray<T, 8> appended;
    appended.pushBack(makeObject<T>(5, &counter));
    appended.append(mini::MoveIterator(arr.begin() + 4), mini::MoveIterator(arr.end()));
    TEST_ENSURE(appended.size() == 3);
    TEST_ENSURE(appended.first() == makeObject<T>(5, &counter));
    TEST_ENSURE(appended[1] == makeObject<T>(38, &counter));
    TEST_ENSURE(appended.last() == makeObject<T>(39, &counter));

    FixedArray<T, 8> assigned;
    assigned.pushBack(makeObject<T>(7, &counter));
    assigned.assign(mini::MoveIterator(appended.begin()), mini::MoveIterator(appended.end()));
    TEST_ENSURE(assigned.size() == 3);
    TEST_ENSURE(assigned.first() == makeObject<T>(5, &counter));
    TEST_ENSURE(assigned[1] == makeObject<T>(38, &counter));
    TEST_ENSURE(assigned.last() == makeObject<T>(39, &counter));

    return 0;
}

template <typename T>
constexpr int testRangeCtor()
{
    TestCounter counter;
    FixedArray<T, 20> arr;
    fill<T, 20>(arr, 20, &counter);

    TEST_ENSURE((FixedArray<T, 20>(arr.begin(), arr.end()) == arr));
    TEST_ENSURE((FixedArray<T, 20>(arr.begin(), arr.begin()).empty()));

    return 0;
}

template <typename T>
constexpr int testInitializerListCtor()
{
    TestCounter counter;
    int count = 0;
    InitializerList list = {
        makeObject<T>(++count, &counter),
        makeObject<T>(++count, &counter),
        makeObject<T>(++count, &counter),
        makeObject<T>(++count, &counter),
    };

    TEST_ENSURE(testArray(FixedArray<T, 20>(list), {1, 2, 3, 4}, &counter) == 0);

    FixedArray<T, 8> larger(list, 6);
    TEST_ENSURE(testArray(larger, {1, 2, 3, 4}, &counter) == 0);

    FixedArray<T, 8> smaller(list, 2);
    TEST_ENSURE(testArray(smaller, {1, 2}, &counter) == 0);

    return 0;
}

template <typename T>
constexpr int testPushBack()
{
    TestCounter counter;
    FixedArray<T, 8> arr;
    int arrcount = 33;

    arr.pushBack(makeObject<T>(++arrcount, &counter));
    TEST_ENSURE(testArray(arr, {34}, &counter) == 0);

    arr.pushBack(makeObject<T>(++arrcount, &counter));
    TEST_ENSURE(testArray(arr, {34, 35}, &counter) == 0);

    return 0;
}

template <typename T>
constexpr int testAppend()
{
    TestCounter counter;
    FixedArray<T, 8> arr;
    fill<T, 8>(arr, 2, &counter);
    int count = 50;

    arr.append(arr.begin(), arr.end());
    TEST_ENSURE(testArray(arr, {34, 35, 34, 35}, &counter) == 0);

    arr.append(arr.begin(), arr.begin());
    TEST_ENSURE(testArray(arr, {34, 35, 34, 35}, &counter) == 0);

    arr.append(ArrayView<T>());
    TEST_ENSURE(testArray(arr, {34, 35, 34, 35}, &counter) == 0);

    InitializerList list = {
        makeObject<T>(++count, &counter),
        makeObject<T>(++count, &counter),
        makeObject<T>(++count, &counter),
        makeObject<T>(++count, &counter),
    };

    arr.append(list);
    TEST_ENSURE(testArray(arr, {34, 35, 34, 35, 51, 52, 53, 54}, &counter) == 0);
    TEST_ENSURE(arr.full());

    return 0;
}

template <typename T>
constexpr int testInsert()
{
    TestCounter counter;
    FixedArray<T, 16> arr;
    int arrcount = 33;

    arr.insert(0, makeObject<T>(++arrcount, &counter));
    TEST_ENSURE(testArray(arr, {34}, &counter) == 0);

    arr.insert(0, makeObject<T>(++arrcount, &counter));
    TEST_ENSURE(testArray(arr, {35, 34}, &counter) == 0);

    arr.insert(arr.begin(), makeObject<T>(++arrcount, &counter));
    TEST_ENSURE(testArray(arr, {36, 35, 34}, &counter) == 0);

    arr.insert(arr.begin(), makeObject<T>(++arrcount, &counter));
    TEST_ENSURE(testArray(arr, {37, 36, 35, 34}, &counter) == 0);

    return 0;
}

template <typename T>
constexpr int testInsertRange()
{
    TestCounter counter;
    FixedArray<T, 16> arr;
    fill<T, 16>(arr, 4, &counter);
    FixedArray<T, 16> arr2(arr);
    int count = 50;

    arr.insertRange(0, arr2.end() - 2, arr2.end());
    TEST_ENSURE(testArray(arr, {36, 37, 34, 35, 36, 37}, &counter) == 0);

    arr.insertRange(1, arr2.begin(), arr2.begin() + 2);
    TEST_ENSURE(testArray(arr, {36, 34, 35, 37, 34, 35, 36, 37}, &counter) == 0);

    InitializerList list = {
        makeObject<T>(++count, &counter),
        makeObject<T>(++count, &counter),
        makeObject<T>(++count, &counter),
        makeObject<T>(++count, &counter),
    };

    arr.insertRange(2, list);
    TEST_ENSURE(testArray(arr, {36, 34, 51, 52, 53, 54, 35, 37, 34, 35, 36, 37}, &counter) == 0);

    return 0;
}

template <typename T>
constexpr int testInsertRangeMiddle()
{
    TestCounter counter;
    FixedArray<T, 32> arr;
    fill<T, 32>(arr, 6, &counter);
    FixedArray<T, 32> source(arr);

    arr.insertRange(3, source.begin(), source.begin() + 3);
    TEST_ENSURE(testArray(arr, {34, 35, 36, 34, 35, 36, 37, 38, 39}, &counter) == 0);

    arr.insertRange(arr.size() - 2, source.begin(), source.begin() + 5);
    TEST_ENSURE(testArray(arr, {34, 35, 36, 34, 35, 36, 37, 34, 35, 36, 37, 38, 38, 39}, &counter) == 0);

    arr.insertRange(1, source.begin() + 4, source.end());
    TEST_ENSURE(testArray(arr, {34, 38, 39, 35, 36, 34, 35, 36, 37, 34, 35, 36, 37, 38, 38, 39}, &counter) == 0);

    arr.insertRange(arr.size() - 1, source.begin(), source.begin());
    TEST_ENSURE(testArray(arr, {34, 38, 39, 35, 36, 34, 35, 36, 37, 34, 35, 36, 37, 38, 38, 39}, &counter) == 0);

    arr.insertRange(arr.size(), source.begin(), source.end());
    TEST_ENSURE(testArray(arr,
                          {34, 38, 39, 35, 36, 34, 35, 36, 37, 34, 35, 36, 37, 38, 38, 39, 34, 35, 36, 37, 38, 39},
                          &counter) == 0);
    TEST_ENSURE(testArraySequence(source, 34, 6, &counter) == 0);

    return 0;
}

template <typename T>
constexpr int testInsertRangeAtIterator()
{
    TestCounter counter;
    FixedArray<T, 32> arr;
    fill<T, 32>(arr, 4, &counter);
    FixedArray<T, 32> source(arr);
    int count = 60;

    InitializerList list = {
        makeObject<T>(++count, &counter),
        makeObject<T>(++count, &counter),
        makeObject<T>(++count, &counter),
    };

    arr.insertRange(arr.begin() + 2, list);
    TEST_ENSURE(testArray(arr, {34, 35, 61, 62, 63, 36, 37}, &counter) == 0);

    arr.insertRange(arr.end(), list);
    TEST_ENSURE(testArray(arr, {34, 35, 61, 62, 63, 36, 37, 61, 62, 63}, &counter) == 0);

    arr.insertRange(arr.begin(), list);
    TEST_ENSURE(testArray(arr, {61, 62, 63, 34, 35, 61, 62, 63, 36, 37, 61, 62, 63}, &counter) == 0);

    arr.insertRange(arr.begin() + 3, source.begin(), source.begin() + 3);
    TEST_ENSURE(testArray(arr, {61, 62, 63, 34, 35, 36, 34, 35, 61, 62, 63, 36, 37, 61, 62, 63}, &counter) == 0);

    arr.insertRange(arr.end(), source.begin(), source.end());
    TEST_ENSURE(testArray(arr,
                          {61, 62, 63, 34, 35, 36, 34, 35, 61, 62, 63, 36, 37, 61, 62, 63, 34, 35, 36, 37},
                          &counter) == 0);

    arr.insertRange(arr.begin(), source.begin() + 1, source.begin() + 3);
    TEST_ENSURE(testArray(arr,
                          {35, 36, 61, 62, 63, 34, 35, 36, 34, 35, 61, 62, 63, 36, 37, 61, 62, 63, 34, 35, 36, 37},
                          &counter) == 0);

    arr.insertRange(arr.begin() + 1, source.end() - 1, source.end());
    TEST_ENSURE(testArray(arr,
                          {35, 37, 36, 61, 62, 63, 34, 35, 36, 34, 35, 61, 62, 63, 36, 37, 61, 62, 63, 34, 35, 36, 37},
                          &counter) == 0);

    arr.insertRange(arr.begin() + 1, source.begin(), source.begin());
    TEST_ENSURE(testArray(arr,
                          {35, 37, 36, 61, 62, 63, 34, 35, 36, 34, 35, 61, 62, 63, 36, 37, 61, 62, 63, 34, 35, 36, 37},
                          &counter) == 0);

    return 0;
}

template <typename T>
constexpr int testInsertRangeMoveIterator()
{
    TestCounter counter;
    FixedArray<T, 8> source;
    fill<T, 8>(source, 5, &counter);

    FixedArray<T, 8> arr;
    arr.pushBack(makeObject<T>(6, &counter));
    arr.pushBack(makeObject<T>(7, &counter));

    arr.insertRange(1, mini::MoveIterator(source.begin()), mini::MoveIterator(source.begin() + 2));
    TEST_ENSURE(testArray(arr, {6, 34, 35, 7}, &counter) == 0);

    arr.insertRange(arr.begin(), mini::MoveIterator(source.begin() + 2), mini::MoveIterator(source.begin() + 3));
    TEST_ENSURE(testArray(arr, {36, 6, 34, 35, 7}, &counter) == 0);

    arr.insertRange(arr.end(), mini::MoveIterator(source.begin() + 3), mini::MoveIterator(source.end()));
    TEST_ENSURE(testArray(arr, {36, 6, 34, 35, 7, 37, 38}, &counter) == 0);

    TEST_ENSURE(source.size() == 5);
    if constexpr (TestObjectT<T>) {
        for (mini::size_t i = 0; i < source.size(); ++i) {
            TEST_ENSURE(source[i].resource() == nullptr);
        }
    }

    return 0;
}

template <typename T>
constexpr int testPopBack()
{
    TestCounter counter;
    FixedArray<T, 32> arr;
    fill<T, 32>(arr, 32, &counter);

    arr.popBack();
    TEST_ENSURE(testArraySequence(arr, 34, 31, &counter) == 0);

    arr.popBack(5);
    TEST_ENSURE(testArraySequence(arr, 34, 26, &counter) == 0);

    return 0;
}

template <typename T>
constexpr int testRemove()
{
    TestCounter counter;
    FixedArray<T, 32> arr;
    fill<T, 32>(arr, 32, &counter);

    arr.remove(0);
    TEST_ENSURE(testArraySequence(arr, 35, 31, &counter) == 0);

    arr.remove(arr.begin() + 5);
    TEST_ENSURE(testArray(arr,
                          {35, 36, 37, 38, 39, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50,
                           51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65},
                          &counter) == 0);

    return 0;
}

template <typename T>
constexpr int testRemoveRange()
{
    TestCounter counter;
    FixedArray<T, 32> arr;
    fill<T, 32>(arr, 32, &counter);

    arr.removeRange(arr.begin() + 2, arr.begin() + 5);
    TEST_ENSURE(testArray(arr,
                          {34, 35, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51,
                           52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65},
                          &counter) == 0);

    return 0;
}

template <typename T>
constexpr int testAssign()
{
    TestCounter counter;
    FixedArray<T, 24> arr;
    fill<T, 24>(arr, 8, &counter);

    FixedArray<T, 8> arr2;
    arr2.assign(arr.begin(), arr.end());
    TEST_ENSURE(arr == arr2);
    TEST_ENSURE(testArraySequence(arr2, 34, 8, &counter) == 0);

    return 0;
}

template <typename T>
constexpr int testResize()
{
    TestCounter counter;
    FixedArray<T, 24> arr;
    fill<T, 24>(arr, 8, &counter);
    int arrcount = 50;

    arr.resize(20, makeObject<T>(++arrcount, &counter));
    TEST_ENSURE(testArray(arr,
                          {34, 35, 36, 37, 38, 39, 40, 41, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51},
                          &counter) == 0);

    arr.resize(24, makeObject<T>(++arrcount, &counter));
    TEST_ENSURE(
        testArray(arr,
                  {34, 35, 36, 37, 38, 39, 40, 41, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 52, 52, 52, 52},
                  &counter) == 0);
    TEST_ENSURE(arr.full());

    if constexpr (mini::DefaultConstructibleT<T>) {
        arr.resize(4);
        TEST_ENSURE(testArray(arr, {34, 35, 36, 37}, &counter) == 0);
    }

    return 0;
}

template <typename T>
constexpr int testCopyAssign()
{
    TestCounter counter;
    FixedArray<T, 16> source;
    fill<T, 16>(source, 8, &counter);

    FixedArray<T, 16> copied;
    copied.pushBack(makeObject<T>(9, &counter));
    copied = source;
    TEST_ENSURE(testArraySequence(copied, 34, 8, &counter) == 0);
    TEST_ENSURE(testArraySequence(source, 34, 8, &counter) == 0);

    FixedArray<T, 16> full;
    fill<T, 16>(full, 16, &counter);
    full = source;
    TEST_ENSURE(testArraySequence(full, 34, 8, &counter) == 0);

    FixedArray<T, 16> empty;
    full = empty;
    TEST_ENSURE(full.empty());

    return 0;
}

template <typename T>
constexpr int testMoveAssign()
{
    TestCounter counter;
    FixedArray<T, 16> source;
    fill<T, 16>(source, 8, &counter);

    FixedArray<T, 16> moved;
    moved.pushBack(makeObject<T>(42, &counter));
    moved = mini::moveCast(source);
    TEST_ENSURE(testArraySequence(moved, 34, 8, &counter) == 0);
    TEST_ENSURE(source.empty());

    FixedArray<T, 16> full;
    fill<T, 16>(full, 16, &counter);
    full = mini::moveCast(moved);
    TEST_ENSURE(testArraySequence(full, 34, 8, &counter) == 0);
    TEST_ENSURE(moved.empty());

    FixedArray<T, 16> emptySource;
    full = mini::moveCast(emptySource);
    TEST_ENSURE(full.empty());
    TEST_ENSURE(emptySource.empty());

    full.pushBack(makeObject<T>(43, &counter));
    TEST_ENSURE(full.size() == 1);
    TEST_ENSURE(full.first() == makeObject<T>(43, &counter));

    return 0;
}

template <typename T>
constexpr int testClear()
{
    TestCounter counter;
    FixedArray<T, 24> arr;
    fill<T, 24>(arr, 8, &counter);

    arr.clear();
    TEST_ENSURE(testArray(arr, {}, &counter) == 0);

    arr.clear();
    TEST_ENSURE(arr.empty());

    return 0;
}

constexpr int testEmpty()
{
    FixedArray<mini::int32, 8> arr;
    TEST_ENSURE(arr.empty());
    TEST_ENSURE(!arr.full());
    TEST_ENSURE(arr.size() == 0);
    TEST_ENSURE(arr.capacity() == 8);
    TEST_ENSURE(arr.begin() == arr.end());

    arr.popBack();
    arr.popBack(3);
    arr.clear();
    TEST_ENSURE(arr.empty());

    arr.pushBack(1);
    TEST_ENSURE(!arr.empty());

    return 0;
}

constexpr int testFull()
{
    FixedArray<mini::int32, 8> arr;
    for (mini::int32 i = 0; i < 8; ++i) {
        arr.pushBack(i);
    }

    TEST_ENSURE(arr.full());
    TEST_ENSURE(arr.size() == 8);
    TEST_ENSURE(arr.capacity() == 8);

    arr.popBack();
    TEST_ENSURE(!arr.full());

    FixedArray<mini::int32, 1> single;
    single.pushBack(1);
    TEST_ENSURE(single.full());
    TEST_ENSURE(single.first() == single.last());

    return 0;
}

constexpr int testValidIndex()
{
    FixedArray<mini::int32, 8> arr;
    TEST_ENSURE(!arr.valid(0));

    for (mini::int32 i = 0; i < 4; ++i) {
        arr.pushBack(i);
    }

    TEST_ENSURE(arr.valid(0));
    TEST_ENSURE(arr.valid(3));
    TEST_ENSURE(!arr.valid(4));

    return 0;
}

constexpr int testValidIterator()
{
    FixedArray<mini::int32, 8> arr;
    TEST_ENSURE(!arr.valid(arr.begin()));

    for (mini::int32 i = 0; i < 4; ++i) {
        arr.pushBack(i);
    }

    TEST_ENSURE(arr.valid(arr.begin()));
    TEST_ENSURE(arr.valid(arr.end() - 1));
    TEST_ENSURE(!arr.valid(arr.end()));
    TEST_ENSURE(!arr.valid(FixedArray<mini::int32, 8>::ConstIterator()));

    return 0;
}

constexpr int testValidWith()
{
    FixedArray<mini::int32, 8> arr;
    for (mini::int32 i = 0; i < 4; ++i) {
        arr.pushBack(i);
    }

    TEST_ENSURE(arr.validWith(arr.begin(), arr.end()));
    TEST_ENSURE(arr.validWith(arr.begin() + 1, arr.begin() + 2));
    TEST_ENSURE(!arr.validWith(arr.end(), arr.end()));
    TEST_ENSURE(arr.validWith(arr.begin() + 2, arr.begin() + 1));
    TEST_ENSURE(arr.validWith(arr.end() - 1, arr.begin()));
    TEST_ENSURE(!arr.validWith(arr.end(), arr.begin()));
    TEST_ENSURE(!arr.validWith(arr.begin(), arr.end() + 1));
    TEST_ENSURE(!arr.validWith(arr.begin(), FixedArray<mini::int32, 8>::ConstIterator()));
    TEST_ENSURE(!arr.validWith(FixedArray<mini::int32, 8>::ConstIterator(), arr.end()));

    return 0;
}

constexpr int testFirstLast()
{
    FixedArray<mini::int32, 8> arr;
    for (mini::int32 i = 0; i < 8; ++i) {
        arr.pushBack(i);
    }

    TEST_ENSURE(arr.first() == 0);
    TEST_ENSURE(arr.last() == 7);

    arr.first() = 100;
    arr.last() = 200;
    TEST_ENSURE(arr[0] == 100);
    TEST_ENSURE(arr[7] == 200);

    FixedArray<mini::int32, 8> const& carr = arr;
    TEST_ENSURE(carr.first() == 100);
    TEST_ENSURE(carr.last() == 200);

    return 0;
}

constexpr int testSubscript()
{
    FixedArray<mini::int32, 8> arr;
    for (mini::int32 i = 0; i < 8; ++i) {
        arr.pushBack(i);
    }

    TEST_ENSURE(arr[3] == 3);
    TEST_ENSURE(arr.at(5) == 5);

    arr[1] = 101;
    arr.at(2) = 102;
    TEST_ENSURE(arr.at(1) == 101);
    TEST_ENSURE(arr[2] == 102);

    FixedArray<mini::int32, 8> const& carr = arr;
    TEST_ENSURE(carr[1] == 101);
    TEST_ENSURE(carr.at(2) == 102);

    return 0;
}

constexpr int testData()
{
    FixedArray<mini::int32, 8> arr;
    for (mini::int32 i = 0; i < 8; ++i) {
        arr.pushBack(i);
    }

    TEST_ENSURE(arr.data()[7] == 7);
    TEST_ENSURE(arr.data() == &arr.first());

    arr.data()[2] = 102;
    TEST_ENSURE(arr[2] == 102);

    FixedArray<mini::int32, 8> const& carr = arr;
    TEST_ENSURE(carr.data() == arr.data());
    TEST_ENSURE(carr.data()[2] == 102);

    return 0;
}

constexpr int testIteration()
{
    FixedArray<mini::int32, 8> arr;
    for (mini::int32 i = 0; i < 8; ++i) {
        arr.pushBack(i);
    }

    TEST_ENSURE(static_cast<mini::size_t>(arr.end() - arr.begin()) == arr.size());

    mini::int32 sum = 0;
    for (mini::int32 value : arr) {
        sum += value;
    }
    TEST_ENSURE(sum == 28);

    for (mini::int32& value : arr) {
        value += 10;
    }
    TEST_ENSURE(arr[0] == 10);
    TEST_ENSURE(arr[7] == 17);

    FixedArray<mini::int32, 8> const& carr = arr;
    TEST_ENSURE(*carr.begin() == 10);
    TEST_ENSURE(*(carr.end() - 1) == 17);
    TEST_ENSURE(static_cast<mini::size_t>(carr.end() - carr.begin()) == carr.size());

    sum = 0;
    for (mini::int32 const& value : carr) {
        sum += value;
    }
    TEST_ENSURE(sum == 108);

    return 0;
}

constexpr int testConvertToView()
{
    FixedArray<mini::int32, 8> arr;
    arr.pushBack(1);
    arr.pushBack(2);
    arr.pushBack(3);

    ArrayView<mini::int32> view = arr;
    TEST_ENSURE(view.size() == 3);
    TEST_ENSURE(view.data() == arr.data());
    TEST_ENSURE(view.first() == 1);
    TEST_ENSURE(view.last() == 3);

    FixedArray<mini::int32, 8> empty;
    TEST_ENSURE(ArrayView<mini::int32>(empty).empty());

    mini::int32 first = 1;
    mini::int32 second = 2;
    FixedArray<mini::int32*, 4> ptrs;
    ptrs.pushBack(&first);
    ptrs.pushBack(&second);

    ArrayView<mini::int32 const*> ptrView = ptrs;
    TEST_ENSURE(ptrView.size() == 2);
    TEST_ENSURE(ptrView.data() == ptrs.data());
    TEST_ENSURE(ptrView.first() == &first);
    TEST_ENSURE(*ptrView.last() == 2);

    return 0;
}

constexpr int testInsertRangeView()
{
    InitializerList first = {1, 2, 3, 4};
    InitializerList second = {5, 6, 7, 8};
    InitializerList third = {9, 10, 11, 12};
    mini::int32 const expected[] = {5, 6, 7, 8, 9, 10, 11, 12, 1, 2, 3, 4, 5, 6, 7, 8};

    FixedArray<mini::int32, 16> arr;
    arr.append(ArrayView<mini::int32>(first));
    arr.append(ArrayView<mini::int32>(second));
    arr.insertRange(0, ArrayView<mini::int32>(second));
    arr.insertRange(4, ArrayView<mini::int32>(third));
    TEST_ENSURE(arr.full());
    for (mini::size_t i = 0; i < 16; ++i) {
        TEST_ENSURE(arr[i] == expected[i]);
    }

    return 0;
}

constexpr int testAssignRange()
{
    InitializerList list = {1, 2, 3, 4};
    FixedArray<mini::int32, 8> source(list);

    FixedArray<mini::int32, 16> arr(list);
    arr.assign(ArrayView<mini::int32>());
    TEST_ENSURE(arr.empty());

    arr.assign(list);
    TEST_ENSURE(arr == source);

    arr.assign(source.begin(), source.begin());
    TEST_ENSURE(arr.empty());

    return 0;
}

constexpr int testViewAssign()
{
    InitializerList list = {1, 2, 3, 4};
    FixedArray<mini::int32, 8> source(list);

    FixedArray<mini::int32, 8> arr;
    arr = ArrayView<mini::int32>(list);
    TEST_ENSURE(arr == source);

    arr = ArrayView<mini::int32>(list).subFront(2);
    TEST_ENSURE(arr.size() == 2);
    TEST_ENSURE(arr.last() == 2);

    return 0;
}

constexpr int testEqual()
{
    InitializerList list = {1, 2, 3, 4};
    FixedArray<mini::int32, 4> lhs(list);
    FixedArray<mini::int32, 16> rhs(list);
    FixedArray<mini::int32, 4> empty1;
    FixedArray<mini::int32, 8> empty2;

    TEST_ENSURE(lhs == lhs);
    TEST_ENSURE(lhs == rhs);
    TEST_ENSURE(rhs == lhs);
    TEST_ENSURE(empty1 == empty2);

    FixedArray<mini::int64, 8> wide;
    for (mini::int64 i = 1; i <= 4; ++i) {
        wide.pushBack(i);
    }
    TEST_ENSURE(lhs == wide);
    TEST_ENSURE(wide == lhs);

    wide.last() = 5;
    TEST_ENSURE(lhs != wide);

    return 0;
}

constexpr int testNotEqual()
{
    InitializerList list = {1, 2, 3, 4};
    FixedArray<mini::int32, 4> lhs(list);
    FixedArray<mini::int32, 16> rhs(list);
    FixedArray<mini::int32, 4> empty;

    TEST_ENSURE(lhs != empty);

    rhs.popBack();
    TEST_ENSURE(lhs != rhs);

    rhs.pushBack(5);
    TEST_ENSURE(lhs != rhs);

    FixedArray<mini::int32, 4> modified(list);
    modified[0] = 100;
    TEST_ENSURE(modified != lhs);

    return 0;
}

template <typename T>
constexpr int testEmptyCopyMoveCtor()
{
    TestCounter counter;
    FixedArray<T, 8> empty;
    if constexpr (mini::CopyableT<T>) {
        FixedArray<T, 8> copied(empty);
        TEST_ENSURE(copied.empty());
        copied.pushBack(makeObject<T>(3, &counter));
        TEST_ENSURE(copied.size() == 1);
        TEST_ENSURE(copied.first() == makeObject<T>(3, &counter));
    }

    FixedArray<T, 8> moved(mini::moveCast(empty));
    TEST_ENSURE(moved.empty());
    TEST_ENSURE(empty.empty());

    FixedArray<T, 8> source;
    fill<T, 8>(source, 5, &counter);
    FixedArray<T, 8> target(mini::moveCast(source));
    TEST_ENSURE(testArraySequence(target, 34, 5, &counter) == 0);

    source.pushBack(makeObject<T>(4, &counter));
    TEST_ENSURE(source.size() == 1);
    TEST_ENSURE(source.first() == makeObject<T>(4, &counter));
    TEST_ENSURE(testArraySequence(target, 34, 5, &counter) == 0);

    return 0;
}

template <typename T>
constexpr int testSingleElementRangeKeepsSource()
{
    TestCounter counter;
    FixedArray<T, 8> source;
    fill<T, 8>(source, 4, &counter);

    FixedArray<T, 8> indexed;
    indexed.pushBack(makeObject<T>(9, &counter));
    indexed.insertRange(0, source.begin() + 1, source.begin() + 2);
    TEST_ENSURE(testArraySequence(source, 34, 4, &counter) == 0);
    TEST_ENSURE(indexed.size() == 2 && indexed.first() == makeObject<T>(35, &counter));

    FixedArray<T, 8> iterated;
    iterated.pushBack(makeObject<T>(9, &counter));
    iterated.insertRange(iterated.begin(), source.begin() + 3, source.end());
    TEST_ENSURE(testArraySequence(source, 34, 4, &counter) == 0);
    TEST_ENSURE(iterated.size() == 2 && iterated.first() == makeObject<T>(37, &counter));

    return 0;
}

template <typename T>
constexpr int testInsertAliased()
{
    TestCounter counter;
    FixedArray<T, 16> arr;
    fill<T, 16>(arr, 2, &counter);

    arr.insert(0, arr.first());
    TEST_ENSURE(testArray(arr, {34, 34, 35}, &counter) == 0);

    arr.insert(arr.begin(), arr.last());
    TEST_ENSURE(testArray(arr, {35, 34, 34, 35}, &counter) == 0);

    return 0;
}

template <typename T>
constexpr int testInsertRangeAliasedInPlace()
{
    TestCounter counter;
    FixedArray<T, 64> arr;
    fill<T, 64>(arr, 4, &counter);

    arr.insertRange(1, arr.begin(), arr.begin() + 2);
    TEST_ENSURE(testArray(arr, {34, 34, 35, 35, 36, 37}, &counter) == 0);

    arr.insertRange(arr.size() - 1, arr.begin(), arr.begin() + 3);
    TEST_ENSURE(testArray(arr, {34, 34, 35, 35, 36, 34, 34, 35, 37}, &counter) == 0);

    arr.insertRange(arr.begin() + 2, arr.end() - 3, arr.end());
    TEST_ENSURE(testArray(arr, {34, 34, 34, 35, 37, 35, 35, 36, 34, 34, 35, 37}, &counter) == 0);

    arr.insertRange(0, arr.begin() + 3, arr.begin() + 4);
    TEST_ENSURE(testArray(arr, {35, 34, 34, 34, 35, 37, 35, 35, 36, 34, 34, 35, 37}, &counter) == 0);

    arr.insertRange(3, ArrayView<T>(arr).subView(1, 4));
    TEST_ENSURE(testArray(arr, {35, 34, 34, 34, 34, 34, 35, 34, 35, 37, 35, 35, 36, 34, 34, 35, 37}, &counter) == 0);

    arr.insertRange(arr.end() - 1, ArrayView<T>(arr).subBack(2));
    TEST_ENSURE(
        testArray(arr, {35, 34, 34, 34, 34, 34, 35, 34, 35, 37, 35, 35, 36, 34, 34, 35, 35, 37, 37}, &counter) == 0);

    arr.insertRange(1, arr);
    TEST_ENSURE(testArray(arr,
                          {35, 35, 34, 34, 34, 34, 34, 35, 34, 35, 37, 35, 35, 36, 34, 34, 35, 35, 37,
                           37, 34, 34, 34, 34, 34, 35, 34, 35, 37, 35, 35, 36, 34, 34, 35, 35, 37, 37},
                          &counter) == 0);

    return 0;
}

template <typename T>
constexpr int testAssignOverExisting()
{
    TestCounter counter;
    FixedArray<T, 16> source;
    fill<T, 16>(source, 8, &counter);

    FixedArray<T, 16> arr;
    arr.pushBack(makeObject<T>(90, &counter));
    arr.pushBack(makeObject<T>(91, &counter));
    arr.pushBack(makeObject<T>(92, &counter));

    arr.assign(source.begin(), source.begin() + 6);
    TEST_ENSURE(testArraySequence(arr, 34, 6, &counter) == 0);

    arr.assign(source.begin() + 5, source.end());
    TEST_ENSURE(testArraySequence(arr, 39, 3, &counter) == 0);

    arr.assign(source.begin(), source.end());
    TEST_ENSURE(testArraySequence(arr, 34, 8, &counter) == 0);

    InitializerList list = {
        makeObject<T>(70, &counter),
        makeObject<T>(71, &counter),
        makeObject<T>(72, &counter),
        makeObject<T>(73, &counter),
    };

    arr.assign(list);
    TEST_ENSURE(testArray(arr, {70, 71, 72, 73}, &counter) == 0);

    FixedArray<T, 16> small;
    small.pushBack(makeObject<T>(80, &counter));
    small.assign(list);
    TEST_ENSURE(testArray(small, {70, 71, 72, 73}, &counter) == 0);

    small.pushBack(makeObject<T>(81, &counter));
    TEST_ENSURE(small.size() == 5);
    TEST_ENSURE(small.last() == makeObject<T>(81, &counter));
    TEST_ENSURE(testArraySequence(source, 34, 8, &counter) == 0);

    return 0;
}

template <typename T>
constexpr int testAssignAliased()
{
    TestCounter counter;
    FixedArray<T, 16> arr;
    fill<T, 16>(arr, 8, &counter);

    arr.assign(arr.begin() + 2, arr.end() - 1);
    TEST_ENSURE(testArray(arr, {36, 37, 38, 39, 40}, &counter) == 0);

    arr.assign(ArrayView<T>(arr).subView(1, 3));
    TEST_ENSURE(testArray(arr, {37, 38, 39}, &counter) == 0);

    arr.assign(arr);
    TEST_ENSURE(testArray(arr, {37, 38, 39}, &counter) == 0);

    arr.assign(arr.begin(), arr.end());
    TEST_ENSURE(testArray(arr, {37, 38, 39}, &counter) == 0);

    arr.assign(arr.begin() + 1, arr.end());
    TEST_ENSURE(testArray(arr, {38, 39}, &counter) == 0);

    return 0;
}

template <typename T>
constexpr int testCopyAssignSelf()
{
    TestCounter counter;
    FixedArray<T, 16> arr;
    fill<T, 16>(arr, 8, &counter);

    arr = makeLvalueReference(arr);
    TEST_ENSURE(testArraySequence(arr, 34, 8, &counter) == 0);

    return 0;
}

template <typename T>
constexpr int testMoveAssignSelf()
{
    TestCounter counter;
    FixedArray<T, 16> arr;
    fill<T, 16>(arr, 8, &counter);

    arr = mini::moveCast(makeLvalueReference(arr));
    TEST_ENSURE(testArraySequence(arr, 34, 8, &counter) == 0);

    arr.pushBack(makeObject<T>(90, &counter));
    TEST_ENSURE(testArray(arr, {34, 35, 36, 37, 38, 39, 40, 41, 90}, &counter) == 0);

    FixedArray<T, 4> full;
    fill<T, 4>(full, 4, &counter);
    full = mini::moveCast(makeLvalueReference(full));
    TEST_ENSURE(full.full());
    TEST_ENSURE(testArraySequence(full, 34, 4, &counter) == 0);

    FixedArray<T, 4> empty;
    empty = mini::moveCast(makeLvalueReference(empty));
    TEST_ENSURE(empty.empty());
    empty.pushBack(makeObject<T>(7, &counter));
    TEST_ENSURE(empty.size() == 1);

    return 0;
}

constexpr int testPopBackEdge()
{
    FixedArray<mini::int32, 8> arr;
    for (mini::int32 i = 0; i < 8; ++i) {
        arr.pushBack(i);
    }

    arr.popBack(3);
    TEST_ENSURE(arr.size() == 5);
    TEST_ENSURE(arr.last() == 4);

    arr.popBack(0);
    TEST_ENSURE(arr.size() == 5);

    arr.popBack(arr.size());
    TEST_ENSURE(arr.empty());

    arr.pushBack(1);
    arr.pushBack(2);
    arr.popBack(100);
    TEST_ENSURE(arr.empty());
    TEST_ENSURE(arr.size() == 0);

    arr.pushBack(3);
    TEST_ENSURE(arr.size() == 1);
    TEST_ENSURE(arr.last() == 3);

    return 0;
}

constexpr int testInsertEdge()
{
    FixedArray<mini::int32, 8> arr;

    arr.insert(0, 1);
    arr.insert(arr.size(), 3);
    arr.insert(1, 2);
    arr.insert(arr.end(), 4);
    arr.insert(arr.begin(), 0);
    TEST_ENSURE(arr.size() == 5);
    for (mini::int32 i = 0; i < 5; ++i) {
        TEST_ENSURE(arr[static_cast<mini::size_t>(i)] == i);
    }

    return 0;
}

constexpr int testRemoveRangeEdge()
{
    FixedArray<mini::int32, 8> arr;
    for (mini::int32 i = 0; i < 5; ++i) {
        arr.pushBack(i);
    }

    arr.removeRange(arr.begin() + 1, arr.begin() + 1);
    TEST_ENSURE(arr.size() == 5);

    arr.removeRange(arr.begin() + 1, arr.begin() + 2);
    TEST_ENSURE(arr.size() == 4);
    TEST_ENSURE(arr[1] == 2);

    arr.removeRange(arr.begin(), arr.end());
    TEST_ENSURE(arr.empty());

    return 0;
}

constexpr int testRemoveRangeEmptyEnds()
{
    FixedArray<mini::int32, 8> arr;
    for (mini::int32 i = 0; i < 5; ++i) {
        arr.pushBack(i);
    }

    arr.removeRange(arr.end(), arr.end());
    TEST_ENSURE(arr.size() == 5);
    TEST_ENSURE(arr.first() == 0 && arr.last() == 4);

    arr.removeRange(arr.begin(), arr.begin());
    TEST_ENSURE(arr.size() == 5);
    TEST_ENSURE(arr.first() == 0 && arr.last() == 4);

    arr.clear();
    arr.removeRange(arr.end(), arr.end());
    arr.removeRange(arr.begin(), arr.end());
    TEST_ENSURE(arr.empty());

    arr.pushBack(9);
    TEST_ENSURE(arr.size() == 1 && arr.first() == 9);

    return 0;
}

constexpr int testResizeEdge()
{
    FixedArray<mini::int32, 8> arr;

    arr.resize(8, 5);
    TEST_ENSURE(arr.full());
    TEST_ENSURE(arr.first() == 5 && arr.last() == 5);

    arr.resize(8, 9);
    TEST_ENSURE(arr.last() == 5);

    arr.resize(2);
    TEST_ENSURE(arr.size() == 2);

    arr.resize(4);
    TEST_ENSURE(arr[1] == 5);
    TEST_ENSURE(arr[3] == 0);

    arr.resize(0);
    TEST_ENSURE(arr.empty());

    return 0;
}

constexpr int testSizeTypeBoundary()
{
    FixedArray<mini::int32, 255> narrow;
    for (mini::int32 i = 0; i < 255; ++i) {
        narrow.pushBack(i);
    }
    TEST_ENSURE(narrow.size() == 255);
    TEST_ENSURE(narrow.full());
    TEST_ENSURE(narrow.last() == 254);

    FixedArray<mini::int32, 256> wide;
    for (mini::int32 i = 0; i < 256; ++i) {
        wide.pushBack(i);
    }
    TEST_ENSURE(wide.size() == 256);
    TEST_ENSURE(wide.full());
    TEST_ENSURE(wide.first() == 0);
    TEST_ENSURE(wide.last() == 255);
    TEST_ENSURE(static_cast<mini::size_t>(wide.end() - wide.begin()) == 256);
    TEST_ENSURE(wide.valid(255));
    TEST_ENSURE(!wide.valid(256));

    wide.removeRange(wide.begin(), wide.begin() + 128);
    TEST_ENSURE(wide.size() == 128);
    TEST_ENSURE(wide.first() == 128);
    TEST_ENSURE(wide.last() == 255);

    wide.resize(256, 7);
    TEST_ENSURE(wide.full());
    TEST_ENSURE(wide[127] == 255);
    TEST_ENSURE(wide.last() == 7);

    wide.popBack(256);
    TEST_ENSURE(wide.empty());

    return 0;
}

int testRemoveLast()
{
    TestCounter counter;
    {
        FixedArray<CopyableObject, 4> arr;
        arr.pushBack(1, &counter);
        arr.pushBack(2, &counter);
        arr.pushBack(3, &counter);

        counter.reset();
        mini::size_t alive = counter.alive();

        arr.remove(arr.size() - 1);
        TEST_ENSURE(counter.destruct() == 1);
        TEST_ENSURE(counter.alive() == alive - 1);
        TEST_ENSURE(arr.size() == 2);
        TEST_ENSURE(arr.last() == CopyableObject(2, &counter));

        arr.remove(arr.end() - 1);
        TEST_ENSURE(counter.destruct() == 3);
        TEST_ENSURE(counter.alive() == alive - 2);
        TEST_ENSURE(arr.size() == 1);
        TEST_ENSURE(arr.last() == CopyableObject(1, &counter));
        TEST_ENSURE(counter.construct() + counter.copyConstruct() + counter.moveConstruct() + 2 == counter.destruct());
    }

    return 0;
}

int testPopBackLifetime()
{
    TestCounter counter;
    {
        FixedArray<CopyableObject, 8> arr;
        for (mini::int32 i = 0; i < 5; ++i) {
            arr.pushBack(i, &counter);
        }

        counter.reset();
        mini::size_t alive = counter.alive();

        arr.popBack(2);
        TEST_ENSURE(counter.destruct() == 2);
        TEST_ENSURE(counter.alive() == alive - 2);
        TEST_ENSURE(arr.size() == 3);

        arr.popBack(100);
        TEST_ENSURE(counter.destruct() == 5);
        TEST_ENSURE(counter.alive() == alive - 5);
        TEST_ENSURE(arr.empty());

        arr.pushBack(7, &counter);
        TEST_ENSURE(arr.size() == 1);
        TEST_ENSURE(arr.first() == CopyableObject(7, &counter));
    }

    return 0;
}

int testRemoveLifetime()
{
    TestCounter counter;
    {
        FixedArray<CopyableObject, 8> arr;
        for (mini::int32 i = 0; i < 8; ++i) {
            arr.pushBack(i, &counter);
        }

        counter.reset();
        mini::size_t alive = counter.alive();

        arr.removeRange(arr.begin() + 1, arr.begin() + 4);
        TEST_ENSURE(counter.alive() == alive - 3);
        TEST_ENSURE(arr.size() == 5);
        TEST_ENSURE(arr[0] == CopyableObject(0, &counter));
        TEST_ENSURE(arr[1] == CopyableObject(4, &counter));
        TEST_ENSURE(arr.last() == CopyableObject(7, &counter));

        arr.removeRange(arr.end() - 2, arr.end());
        TEST_ENSURE(counter.alive() == alive - 5);
        TEST_ENSURE(arr.size() == 3);
        TEST_ENSURE(arr.last() == CopyableObject(5, &counter));

        arr.remove(1);
        TEST_ENSURE(counter.alive() == alive - 6);
        TEST_ENSURE(arr.size() == 2);
        TEST_ENSURE(arr[1] == CopyableObject(5, &counter));

        arr.insert(1, 9, &counter);
        TEST_ENSURE(counter.alive() == alive - 5);
        TEST_ENSURE(arr.size() == 3);
        TEST_ENSURE(arr[1] == CopyableObject(9, &counter));
        TEST_ENSURE(arr.last() == CopyableObject(5, &counter));

        TEST_ENSURE(counter.copyConstruct() == 0);
        TEST_ENSURE(counter.copyAssign() == 0);
    }

    return 0;
}

int testLifetime()
{
    TestCounter counter;
    {
        FixedArray<CopyableObject, 16> arr;
        TEST_ENSURE(counter.construct() == 0);

        CopyableObject object(5, &counter);
        arr.pushBack(object);
        TEST_ENSURE(counter.copyConstruct() == 1);

        arr.pushBack(CopyableObject(1, &counter));
        arr.pushBack(4, &counter);
        TEST_ENSURE(counter.copyConstruct() == 1);
        TEST_ENSURE(arr[0] == object);

        arr.insert(0, object);
        arr.insert(arr.begin() + 2, 2, &counter);
        TEST_ENSURE(arr.size() == 5);
        TEST_ENSURE(arr[2] == CopyableObject(2, &counter));

        arr.resize(16, 3, &counter);
        TEST_ENSURE(arr.full());
        TEST_ENSURE(arr.last() == CopyableObject(3, &counter));

        arr.remove(1);
        arr.removeRange(arr.begin(), arr.begin() + 3);
        arr.popBack(2);
        TEST_ENSURE(arr.size() == 10);

        FixedArray<CopyableObject, 16> copied(arr);
        TEST_ENSURE(copied == arr);

        FixedArray<CopyableObject, 16> moved(mini::moveCast(copied));
        TEST_ENSURE(moved == arr);

        FixedArray<CopyableObject, 16> assigned;
        assigned.assign(arr.begin(), arr.end());
        TEST_ENSURE(assigned == arr);
        assigned.assign(arr.begin() + 2, arr.end());
        TEST_ENSURE(assigned.size() == arr.size() - 2);

        arr.clear();
        TEST_ENSURE(arr.empty());
    }
    TEST_ENSURE(counter.construct() + counter.copyConstruct() + counter.moveConstruct() == counter.destruct());

    return 0;
}

int main()
{
    TEST_CONSTEXPR_TEMPLATE(testCtor, mini::int32);
    TEST_CONSTEXPR_TEMPLATE(testCtor, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testCtor, TrivialObject);
    TEST_CONSTEXPR_TEMPLATE(testCtor, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testCtor, MoveOnlyObject);
    TEST_CONSTEXPR_TEMPLATE(testCtor, NoDefaultObject);
    TEST_CONSTEXPR_TEMPLATE(testCtor, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testCopyCtor, mini::int32);
    TEST_CONSTEXPR_TEMPLATE(testCopyCtor, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testCopyCtor, TrivialObject);
    TEST_FUNCTION_TEMPLATE(testCopyCtor, CopyableObject);
    TEST_FUNCTION_TEMPLATE(testCopyCtor, NoDefaultObject);
    TEST_FUNCTION_TEMPLATE(testCopyCtor, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testMoveCtor, mini::int32);
    TEST_CONSTEXPR_TEMPLATE(testMoveCtor, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testMoveCtor, TrivialObject);
    TEST_FUNCTION_TEMPLATE(testMoveCtor, CopyableObject);
    TEST_FUNCTION_TEMPLATE(testMoveCtor, MoveOnlyObject);
    TEST_FUNCTION_TEMPLATE(testMoveCtor, NoDefaultObject);
    TEST_FUNCTION_TEMPLATE(testMoveCtor, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testMoveIteratorCtor, mini::int32);
    TEST_CONSTEXPR_TEMPLATE(testMoveIteratorCtor, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testMoveIteratorCtor, TrivialObject);
    TEST_FUNCTION_TEMPLATE(testMoveIteratorCtor, CopyableObject);
    TEST_FUNCTION_TEMPLATE(testMoveIteratorCtor, MoveOnlyObject);
    TEST_FUNCTION_TEMPLATE(testMoveIteratorCtor, NoDefaultObject);
    TEST_FUNCTION_TEMPLATE(testMoveIteratorCtor, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testRangeCtor, mini::int32);
    TEST_CONSTEXPR_TEMPLATE(testRangeCtor, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testRangeCtor, TrivialObject);
    TEST_FUNCTION_TEMPLATE(testRangeCtor, CopyableObject);
    TEST_FUNCTION_TEMPLATE(testRangeCtor, NoDefaultObject);
    TEST_FUNCTION_TEMPLATE(testRangeCtor, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testInitializerListCtor, mini::int32);
    TEST_CONSTEXPR_TEMPLATE(testInitializerListCtor, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testInitializerListCtor, TrivialObject);
    TEST_FUNCTION_TEMPLATE(testInitializerListCtor, CopyableObject);
    TEST_FUNCTION_TEMPLATE(testInitializerListCtor, NoDefaultObject);
    TEST_FUNCTION_TEMPLATE(testInitializerListCtor, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testPushBack, mini::int32);
    TEST_CONSTEXPR_TEMPLATE(testPushBack, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testPushBack, TrivialObject);
    TEST_FUNCTION_TEMPLATE(testPushBack, CopyableObject);
    TEST_FUNCTION_TEMPLATE(testPushBack, MoveOnlyObject);
    TEST_FUNCTION_TEMPLATE(testPushBack, NoDefaultObject);
    TEST_FUNCTION_TEMPLATE(testPushBack, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testAppend, mini::int32);
    TEST_CONSTEXPR_TEMPLATE(testAppend, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testAppend, TrivialObject);
    TEST_FUNCTION_TEMPLATE(testAppend, CopyableObject);
    TEST_FUNCTION_TEMPLATE(testAppend, NoDefaultObject);
    TEST_FUNCTION_TEMPLATE(testAppend, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testInsert, mini::int32);
    TEST_CONSTEXPR_TEMPLATE(testInsert, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testInsert, TrivialObject);
    TEST_FUNCTION_TEMPLATE(testInsert, CopyableObject);
    TEST_FUNCTION_TEMPLATE(testInsert, MoveOnlyObject);
    TEST_FUNCTION_TEMPLATE(testInsert, NoDefaultObject);
    TEST_FUNCTION_TEMPLATE(testInsert, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testInsertRange, mini::int32);
    TEST_CONSTEXPR_TEMPLATE(testInsertRange, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testInsertRange, TrivialObject);
    TEST_FUNCTION_TEMPLATE(testInsertRange, CopyableObject);
    TEST_FUNCTION_TEMPLATE(testInsertRange, NoDefaultObject);
    TEST_FUNCTION_TEMPLATE(testInsertRange, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testInsertRangeMiddle, mini::int32);
    TEST_CONSTEXPR_TEMPLATE(testInsertRangeMiddle, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testInsertRangeMiddle, TrivialObject);
    TEST_FUNCTION_TEMPLATE(testInsertRangeMiddle, CopyableObject);
    TEST_FUNCTION_TEMPLATE(testInsertRangeMiddle, NoDefaultObject);
    TEST_FUNCTION_TEMPLATE(testInsertRangeMiddle, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testInsertRangeAtIterator, mini::int32);
    TEST_CONSTEXPR_TEMPLATE(testInsertRangeAtIterator, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testInsertRangeAtIterator, TrivialObject);
    TEST_FUNCTION_TEMPLATE(testInsertRangeAtIterator, CopyableObject);
    TEST_FUNCTION_TEMPLATE(testInsertRangeAtIterator, NoDefaultObject);
    TEST_FUNCTION_TEMPLATE(testInsertRangeAtIterator, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testInsertRangeMoveIterator, mini::int32);
    TEST_CONSTEXPR_TEMPLATE(testInsertRangeMoveIterator, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testInsertRangeMoveIterator, TrivialObject);
    TEST_FUNCTION_TEMPLATE(testInsertRangeMoveIterator, CopyableObject);
    TEST_FUNCTION_TEMPLATE(testInsertRangeMoveIterator, MoveOnlyObject);
    TEST_FUNCTION_TEMPLATE(testInsertRangeMoveIterator, NoDefaultObject);
    TEST_FUNCTION_TEMPLATE(testInsertRangeMoveIterator, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testPopBack, mini::int32);
    TEST_CONSTEXPR_TEMPLATE(testPopBack, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testPopBack, TrivialObject);
    TEST_FUNCTION_TEMPLATE(testPopBack, CopyableObject);
    TEST_FUNCTION_TEMPLATE(testPopBack, MoveOnlyObject);
    TEST_FUNCTION_TEMPLATE(testPopBack, NoDefaultObject);
    TEST_FUNCTION_TEMPLATE(testPopBack, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testRemove, mini::int32);
    TEST_CONSTEXPR_TEMPLATE(testRemove, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testRemove, TrivialObject);
    TEST_FUNCTION_TEMPLATE(testRemove, CopyableObject);
    TEST_FUNCTION_TEMPLATE(testRemove, MoveOnlyObject);
    TEST_FUNCTION_TEMPLATE(testRemove, NoDefaultObject);
    TEST_FUNCTION_TEMPLATE(testRemove, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testRemoveRange, mini::int32);
    TEST_CONSTEXPR_TEMPLATE(testRemoveRange, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testRemoveRange, TrivialObject);
    TEST_FUNCTION_TEMPLATE(testRemoveRange, CopyableObject);
    TEST_FUNCTION_TEMPLATE(testRemoveRange, MoveOnlyObject);
    TEST_FUNCTION_TEMPLATE(testRemoveRange, NoDefaultObject);
    TEST_FUNCTION_TEMPLATE(testRemoveRange, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testAssign, mini::int32);
    TEST_CONSTEXPR_TEMPLATE(testAssign, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testAssign, TrivialObject);
    TEST_FUNCTION_TEMPLATE(testAssign, CopyableObject);
    TEST_FUNCTION_TEMPLATE(testAssign, NoDefaultObject);
    TEST_FUNCTION_TEMPLATE(testAssign, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testResize, mini::int32);
    TEST_CONSTEXPR_TEMPLATE(testResize, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testResize, TrivialObject);
    TEST_FUNCTION_TEMPLATE(testResize, CopyableObject);
    TEST_FUNCTION_TEMPLATE(testResize, NoDefaultObject);
    TEST_FUNCTION_TEMPLATE(testResize, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testCopyAssign, mini::int32);
    TEST_CONSTEXPR_TEMPLATE(testCopyAssign, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testCopyAssign, TrivialObject);
    TEST_FUNCTION_TEMPLATE(testCopyAssign, CopyableObject);
    TEST_FUNCTION_TEMPLATE(testCopyAssign, NoDefaultObject);
    TEST_FUNCTION_TEMPLATE(testCopyAssign, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testMoveAssign, mini::int32);
    TEST_CONSTEXPR_TEMPLATE(testMoveAssign, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testMoveAssign, TrivialObject);
    TEST_FUNCTION_TEMPLATE(testMoveAssign, CopyableObject);
    TEST_FUNCTION_TEMPLATE(testMoveAssign, MoveOnlyObject);
    TEST_FUNCTION_TEMPLATE(testMoveAssign, NoDefaultObject);
    TEST_FUNCTION_TEMPLATE(testMoveAssign, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testClear, mini::int32);
    TEST_CONSTEXPR_TEMPLATE(testClear, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testClear, TrivialObject);
    TEST_FUNCTION_TEMPLATE(testClear, CopyableObject);
    TEST_FUNCTION_TEMPLATE(testClear, MoveOnlyObject);
    TEST_FUNCTION_TEMPLATE(testClear, NoDefaultObject);
    TEST_FUNCTION_TEMPLATE(testClear, OveralignedObject);

    TEST_CONSTEXPR(testEmpty);
    TEST_CONSTEXPR(testFull);

    TEST_CONSTEXPR(testValidIndex);
    TEST_CONSTEXPR(testValidIterator);
    TEST_CONSTEXPR(testValidWith);

    TEST_CONSTEXPR(testFirstLast);
    TEST_CONSTEXPR(testSubscript);
    TEST_CONSTEXPR(testData);
    TEST_CONSTEXPR(testIteration);

    TEST_CONSTEXPR(testConvertToView);
    TEST_CONSTEXPR(testInsertRangeView);
    TEST_CONSTEXPR(testAssignRange);
    TEST_CONSTEXPR(testViewAssign);

    TEST_CONSTEXPR(testEqual);
    TEST_CONSTEXPR(testNotEqual);

    TEST_CONSTEXPR_TEMPLATE(testEmptyCopyMoveCtor, mini::int32);
    TEST_CONSTEXPR_TEMPLATE(testEmptyCopyMoveCtor, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testEmptyCopyMoveCtor, TrivialObject);
    TEST_FUNCTION_TEMPLATE(testEmptyCopyMoveCtor, CopyableObject);
    TEST_FUNCTION_TEMPLATE(testEmptyCopyMoveCtor, MoveOnlyObject);
    TEST_FUNCTION_TEMPLATE(testEmptyCopyMoveCtor, NoDefaultObject);
    TEST_FUNCTION_TEMPLATE(testEmptyCopyMoveCtor, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testSingleElementRangeKeepsSource, mini::int32);
    TEST_CONSTEXPR_TEMPLATE(testSingleElementRangeKeepsSource, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testSingleElementRangeKeepsSource, TrivialObject);
    TEST_FUNCTION_TEMPLATE(testSingleElementRangeKeepsSource, CopyableObject);
    TEST_FUNCTION_TEMPLATE(testSingleElementRangeKeepsSource, NoDefaultObject);
    TEST_FUNCTION_TEMPLATE(testSingleElementRangeKeepsSource, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testInsertAliased, mini::int32);
    TEST_CONSTEXPR_TEMPLATE(testInsertAliased, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testInsertAliased, TrivialObject);
    TEST_FUNCTION_TEMPLATE(testInsertAliased, CopyableObject);
    TEST_FUNCTION_TEMPLATE(testInsertAliased, NoDefaultObject);
    TEST_FUNCTION_TEMPLATE(testInsertAliased, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testInsertRangeAliasedInPlace, mini::int32);
    TEST_CONSTEXPR_TEMPLATE(testInsertRangeAliasedInPlace, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testInsertRangeAliasedInPlace, TrivialObject);
    TEST_FUNCTION_TEMPLATE(testInsertRangeAliasedInPlace, CopyableObject);
    TEST_FUNCTION_TEMPLATE(testInsertRangeAliasedInPlace, NoDefaultObject);
    TEST_FUNCTION_TEMPLATE(testInsertRangeAliasedInPlace, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testAssignOverExisting, mini::int32);
    TEST_CONSTEXPR_TEMPLATE(testAssignOverExisting, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testAssignOverExisting, TrivialObject);
    TEST_FUNCTION_TEMPLATE(testAssignOverExisting, CopyableObject);
    TEST_FUNCTION_TEMPLATE(testAssignOverExisting, NoDefaultObject);
    TEST_FUNCTION_TEMPLATE(testAssignOverExisting, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testAssignAliased, mini::int32);
    TEST_CONSTEXPR_TEMPLATE(testAssignAliased, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testAssignAliased, TrivialObject);
    TEST_FUNCTION_TEMPLATE(testAssignAliased, CopyableObject);
    TEST_FUNCTION_TEMPLATE(testAssignAliased, NoDefaultObject);
    TEST_FUNCTION_TEMPLATE(testAssignAliased, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testCopyAssignSelf, mini::int32);
    TEST_CONSTEXPR_TEMPLATE(testCopyAssignSelf, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testCopyAssignSelf, TrivialObject);
    TEST_FUNCTION_TEMPLATE(testCopyAssignSelf, CopyableObject);
    TEST_FUNCTION_TEMPLATE(testCopyAssignSelf, NoDefaultObject);
    TEST_FUNCTION_TEMPLATE(testCopyAssignSelf, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testMoveAssignSelf, mini::int32);
    TEST_CONSTEXPR_TEMPLATE(testMoveAssignSelf, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testMoveAssignSelf, TrivialObject);
    TEST_FUNCTION_TEMPLATE(testMoveAssignSelf, CopyableObject);
    TEST_FUNCTION_TEMPLATE(testMoveAssignSelf, MoveOnlyObject);
    TEST_FUNCTION_TEMPLATE(testMoveAssignSelf, NoDefaultObject);
    TEST_FUNCTION_TEMPLATE(testMoveAssignSelf, OveralignedObject);

    TEST_CONSTEXPR(testPopBackEdge);
    TEST_CONSTEXPR(testInsertEdge);
    TEST_CONSTEXPR(testRemoveRangeEdge);
    TEST_CONSTEXPR(testRemoveRangeEmptyEnds);
    TEST_CONSTEXPR(testResizeEdge);
    TEST_CONSTEXPR(testSizeTypeBoundary);

    TEST_FUNCTION(testRemoveLast);
    TEST_FUNCTION(testPopBackLifetime);
    TEST_FUNCTION(testRemoveLifetime);
    TEST_FUNCTION(testLifetime);

    return 0;
}
