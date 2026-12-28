import mini.test;

using mini::Array;
using mini::ArrayView;
using mini::InitializerList;

template <typename T, typename AllocT>
[[no_inline]] constexpr mini::int32 testArray(Array<T, AllocT> const& arr,
                                              InitializerList<mini::int32> expected,
                                              TestCounter* counter)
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

template <typename T>
constexpr void fill(Array<T>& arr, mini::int32 count, TestCounter* counter)
{
    for (mini::int32 i = 0; i < count; ++i) {
        arr.pushBack(makeObject<T>(i + 34, counter));
    }
}

constexpr Array<mini::int32> makeSequence(mini::int32 count)
{
    Array<mini::int32> arr;
    for (mini::int32 i = 0; i < count; ++i) {
        arr.pushBack(i);
    }

    return arr;
}

inline mini::size_t liveBufferCount = 0;

template <typename T>
struct BufferCountingAlloc {
    typedef T Value;
    typedef T* Pointer;
    typedef T const* ConstPointer;

    constexpr mini::AllocationResult<T> allocate(mini::size_t size) const noexcept
    {
        mini::AllocationResult<T> result = mini::Allocator<T>{}.allocate(size);
        if !consteval {
            if (result.pointer != nullptr) {
                ++liveBufferCount;
            }
        }

        return result;
    }

    constexpr void deallocate(Pointer ptr, mini::size_t size) const noexcept
    {
        if !consteval {
            if (ptr != nullptr) {
                --liveBufferCount;
            }
        }

        mini::Allocator<T>{}.deallocate(ptr, size);
    }
};

template <typename T>
[[no_inline]] constexpr mini::int32 testCtor()
{
    Array<T> arr;
    TEST_ENSURE(arr.empty());
    TEST_ENSURE(arr.capacity() == 0);

    return 0;
}

template <typename T>
[[no_inline]] constexpr mini::int32 testAllocCtor()
{
    mini::Allocator<T> alloc;

    Array<T> copied(alloc);
    TEST_ENSURE(copied.empty());
    TEST_ENSURE(copied.capacity() == 0);

    Array<T> moved(mini::moveCast(alloc));
    TEST_ENSURE(moved.empty());
    TEST_ENSURE(moved.capacity() == 0);

    return 0;
}

template <typename T>
[[no_inline]] constexpr mini::int32 testCapacityCtor()
{
    Array<T> arr(16);
    TEST_ENSURE(arr.empty());
    TEST_ENSURE(arr.capacity() == 16);

    Array<T> allocated(16, mini::Allocator<T>{});
    TEST_ENSURE(allocated.empty());
    TEST_ENSURE(allocated.capacity() == 16);

    return 0;
}

template <typename T>
[[no_inline]] constexpr mini::int32 testCopyCtor()
{
    TestCounter counter;
    Array<T> arr;
    fill<T>(arr, 20, &counter);

    Array<T> copied(arr);
    TEST_ENSURE(copied == arr);
    TEST_ENSURE(testArray(copied,
                          {34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53},
                          &counter) == 0);

    Array<T> allocated(arr, mini::Allocator<T>{});
    TEST_ENSURE(allocated == arr);
    TEST_ENSURE(testArray(allocated,
                          {34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53},
                          &counter) == 0);

    return 0;
}

template <typename T>
[[no_inline]] constexpr mini::int32 testMoveCtor()
{
    TestCounter counter;
    Array<T> arr;
    fill<T>(arr, 20, &counter);

    Array<T> moved(mini::moveCast(arr));
    TEST_ENSURE(testArray(moved,
                          {34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53},
                          &counter) == 0);
    TEST_ENSURE(arr.empty());

    Array<T> allocated(mini::moveCast(moved), mini::Allocator<T>{});
    TEST_ENSURE(testArray(allocated,
                          {34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53},
                          &counter) == 0);
    TEST_ENSURE(moved.empty());

    return 0;
}

template <typename T>
[[no_inline]] constexpr mini::int32 testRangeCtor()
{
    TestCounter counter;
    Array<T> arr;
    fill<T>(arr, 20, &counter);

    Array<T> ranged(arr.begin(), arr.end());
    TEST_ENSURE(testArray(ranged,
                          {34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53},
                          &counter) == 0);

    Array<T> allocated(arr.begin(), arr.end(), mini::Allocator<T>{});
    TEST_ENSURE(testArray(allocated,
                          {34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53},
                          &counter) == 0);

    Array<T> partial(arr.begin() + 1, arr.end() - 1);
    TEST_ENSURE(
        testArray(partial, {35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52}, &counter) == 0);

    return 0;
}

template <typename T>
[[no_inline]] constexpr mini::int32 testInitializerListCtor()
{
    TestCounter counter;
    InitializerList list = {
        makeObject<T>(101, &counter),
        makeObject<T>(102, &counter),
        makeObject<T>(103, &counter),
        makeObject<T>(104, &counter),
    };

    TEST_ENSURE(testArray(Array<T>(list), {101, 102, 103, 104}, &counter) == 0);

    return 0;
}

template <typename T>
[[no_inline]] constexpr mini::int32 testPushBack()
{
    TestCounter counter;
    Array<T> arr;

    arr.pushBack(makeObject<T>(34, &counter));
    TEST_ENSURE(testArray(arr, {34}, &counter) == 0);

    arr.pushBack(makeObject<T>(35, &counter));
    TEST_ENSURE(testArray(arr, {34, 35}, &counter) == 0);

    return 0;
}

template <typename T>
[[no_inline]] constexpr mini::int32 testAppendList()
{
    TestCounter counter;
    Array<T> arr;
    fill<T>(arr, 2, &counter);

    InitializerList list = {
        makeObject<T>(101, &counter),
        makeObject<T>(102, &counter),
        makeObject<T>(103, &counter),
        makeObject<T>(104, &counter),
    };

    arr.append(list);
    TEST_ENSURE(testArray(arr, {34, 35, 101, 102, 103, 104}, &counter) == 0);

    return 0;
}

template <typename T>
[[no_inline]] constexpr mini::int32 testInsertIndex()
{
    TestCounter counter;
    Array<T> arr;

    arr.insert(0, makeObject<T>(34, &counter));
    TEST_ENSURE(testArray(arr, {34}, &counter) == 0);

    arr.insert(0, makeObject<T>(35, &counter));
    TEST_ENSURE(testArray(arr, {35, 34}, &counter) == 0);

    arr.insert(1, makeObject<T>(36, &counter));
    TEST_ENSURE(testArray(arr, {35, 36, 34}, &counter) == 0);

    return 0;
}

template <typename T>
[[no_inline]] constexpr mini::int32 testInsertIterator()
{
    TestCounter counter;
    Array<T> arr;

    arr.insert(arr.begin(), makeObject<T>(34, &counter));
    TEST_ENSURE(testArray(arr, {34}, &counter) == 0);

    arr.insert(arr.begin(), makeObject<T>(35, &counter));
    TEST_ENSURE(testArray(arr, {35, 34}, &counter) == 0);

    arr.insert(arr.end(), makeObject<T>(36, &counter));
    TEST_ENSURE(testArray(arr, {35, 34, 36}, &counter) == 0);

    return 0;
}

template <typename T>
[[no_inline]] constexpr mini::int32 testInsertRangeIterator()
{
    TestCounter counter;
    Array<T> arr;
    fill<T>(arr, 4, &counter);

    Array<T> source(arr);

    arr.insertRange(0, source.end() - 2, source.end());
    TEST_ENSURE(testArray(arr, {36, 37, 34, 35, 36, 37}, &counter) == 0);

    arr.insertRange(1, source.begin(), source.begin() + 2);
    TEST_ENSURE(testArray(arr, {36, 34, 35, 37, 34, 35, 36, 37}, &counter) == 0);

    return 0;
}

template <typename T>
[[no_inline]] constexpr mini::int32 testInsertRangeList()
{
    TestCounter counter;
    Array<T> arr;
    fill<T>(arr, 4, &counter);

    InitializerList list = {
        makeObject<T>(101, &counter),
        makeObject<T>(102, &counter),
        makeObject<T>(103, &counter),
        makeObject<T>(104, &counter),
    };

    arr.insertRange(2, list);
    TEST_ENSURE(testArray(arr, {34, 35, 101, 102, 103, 104, 36, 37}, &counter) == 0);

    return 0;
}

template <typename T>
[[no_inline]] constexpr mini::int32 testInsertRangeIndexArray()
{
    TestCounter counter;
    Array<T> source;
    fill<T>(source, 4, &counter);

    Array<T> arr;
    arr.pushBack(makeObject<T>(1, &counter));
    arr.pushBack(makeObject<T>(2, &counter));

    arr.insertRange(1, source);
    TEST_ENSURE(testArray(arr, {1, 34, 35, 36, 37, 2}, &counter) == 0);
    TEST_ENSURE(testArray(source, {34, 35, 36, 37}, &counter) == 0);

    arr.insertRange(arr.size(), source);
    TEST_ENSURE(testArray(arr, {1, 34, 35, 36, 37, 2, 34, 35, 36, 37}, &counter) == 0);

    return 0;
}

template <typename T>
[[no_inline]] constexpr mini::int32 testPopBack()
{
    TestCounter counter;
    Array<T> arr;
    fill<T>(arr, 32, &counter);

    arr.popBack();
    TEST_ENSURE(testArray(arr,
                          {34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49,
                           50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64},
                          &counter) == 0);

    return 0;
}

template <typename T>
[[no_inline]] constexpr mini::int32 testPopLast()
{
    TestCounter counter;
    Array<T> arr;
    fill<T>(arr, 4, &counter);

    T popped = arr.popLast();
    TEST_ENSURE(popped == makeObject<T>(37, &counter));

    TEST_ENSURE(testArray(arr, {34, 35, 36}, &counter) == 0);

    return 0;
}

template <typename T>
[[no_inline]] constexpr mini::int32 testPopBackCount()
{
    TestCounter counter;
    Array<T> arr;
    fill<T>(arr, 32, &counter);

    arr.popBack(5);
    TEST_ENSURE(testArray(arr,
                          {34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47,
                           48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60},
                          &counter) == 0);

    return 0;
}

template <typename T>
[[no_inline]] constexpr mini::int32 testRemoveIndex()
{
    TestCounter counter;
    Array<T> arr;
    fill<T>(arr, 32, &counter);

    arr.remove(0);
    TEST_ENSURE(testArray(arr,
                          {35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50,
                           51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65},
                          &counter) == 0);

    arr.remove(5);
    TEST_ENSURE(testArray(arr,
                          {35, 36, 37, 38, 39, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50,
                           51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65},
                          &counter) == 0);

    return 0;
}

template <typename T>
[[no_inline]] constexpr mini::int32 testRemoveIterator()
{
    TestCounter counter;
    Array<T> arr;
    fill<T>(arr, 32, &counter);

    arr.remove(arr.begin() + 5);
    TEST_ENSURE(testArray(arr,
                          {34, 35, 36, 37, 38, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50,
                           51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65},
                          &counter) == 0);

    arr.remove(arr.end() - 1);
    TEST_ENSURE(testArray(arr,
                          {34, 35, 36, 37, 38, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49,
                           50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64},
                          &counter) == 0);

    return 0;
}

template <typename T>
[[no_inline]] constexpr mini::int32 testRemoveRange()
{
    TestCounter counter;
    Array<T> arr;
    fill<T>(arr, 32, &counter);

    arr.removeRange(arr.begin() + 2, arr.begin() + 5);
    TEST_ENSURE(testArray(arr,
                          {34, 35, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51,
                           52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65},
                          &counter) == 0);

    return 0;
}

template <typename T>
[[no_inline]] constexpr mini::int32 testAssignRange()
{
    TestCounter counter;
    Array<T> arr;
    fill<T>(arr, 8, &counter);

    Array<T> assigned;
    assigned.assign(arr.begin(), arr.end());
    TEST_ENSURE(assigned == arr);
    TEST_ENSURE(testArray(assigned, {34, 35, 36, 37, 38, 39, 40, 41}, &counter) == 0);

    return 0;
}

template <typename T>
[[no_inline]] constexpr mini::int32 testResize()
{
    TestCounter counter;
    Array<T> arr;
    fill<T>(arr, 8, &counter);

    arr.resize(20, makeObject<T>(50, &counter));
    TEST_ENSURE(testArray(arr,
                          {34, 35, 36, 37, 38, 39, 40, 41, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50},
                          &counter) == 0);

    arr.resize(24, makeObject<T>(51, &counter));
    TEST_ENSURE(
        testArray(arr,
                  {34, 35, 36, 37, 38, 39, 40, 41, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 51, 51, 51, 51},
                  &counter) == 0);

    if constexpr (mini::DefaultConstructibleT<T>) {
        arr.resize(4);
        TEST_ENSURE(testArray(arr, {34, 35, 36, 37}, &counter) == 0);
    }

    return 0;
}

template <typename T>
[[no_inline]] constexpr mini::int32 testReserve()
{
    TestCounter counter;
    Array<T> arr;
    fill<T>(arr, 8, &counter);

    arr.reserve(24);
    TEST_ENSURE(arr.capacity() == 24);
    TEST_ENSURE(testArray(arr, {34, 35, 36, 37, 38, 39, 40, 41}, &counter) == 0);

    return 0;
}

template <typename T>
[[no_inline]] constexpr mini::int32 testShrink()
{
    TestCounter counter;
    Array<T> arr;
    fill<T>(arr, 8, &counter);

    arr.reserve(24);
    arr.shrink();
    TEST_ENSURE(arr.capacity() == arr.size());
    TEST_ENSURE(testArray(arr, {34, 35, 36, 37, 38, 39, 40, 41}, &counter) == 0);

    return 0;
}

template <typename T>
[[no_inline]] constexpr mini::int32 testSwap()
{
    TestCounter counter;
    Array<T> arr;
    fill<T>(arr, 8, &counter);

    Array<T> other;
    arr.swap(other);
    TEST_ENSURE(arr.empty());
    TEST_ENSURE(testArray(other, {34, 35, 36, 37, 38, 39, 40, 41}, &counter) == 0);

    arr.swap(other);
    TEST_ENSURE(other.empty());
    TEST_ENSURE(testArray(arr, {34, 35, 36, 37, 38, 39, 40, 41}, &counter) == 0);

    return 0;
}

template <typename T>
[[no_inline]] constexpr mini::int32 testClear()
{
    TestCounter counter;
    Array<T> arr;
    fill<T>(arr, 8, &counter);

    arr.clear();
    TEST_ENSURE(testArray(arr, {}, &counter) == 0);

    return 0;
}

template <typename T>
[[no_inline]] constexpr mini::int32 testCopyAssign()
{
    TestCounter counter;
    Array<T> source;
    fill<T>(source, 8, &counter);

    Array<T> copied;
    copied.pushBack(makeObject<T>(9, &counter));
    copied = source;
    TEST_ENSURE(testArray(copied, {34, 35, 36, 37, 38, 39, 40, 41}, &counter) == 0);
    TEST_ENSURE(testArray(source, {34, 35, 36, 37, 38, 39, 40, 41}, &counter) == 0);
    TEST_ENSURE(copied.data() != source.data());

    Array<T> larger;
    fill<T>(larger, 20, &counter);
    larger = source;
    TEST_ENSURE(testArray(larger, {34, 35, 36, 37, 38, 39, 40, 41}, &counter) == 0);

    Array<T> empty;
    larger = empty;
    TEST_ENSURE(larger.empty());

    return 0;
}

template <typename T>
[[no_inline]] constexpr mini::int32 testMoveAssign()
{
    TestCounter counter;
    Array<T> source;
    fill<T>(source, 8, &counter);

    T const* data = source.data();
    Array<T> moved;
    moved.pushBack(makeObject<T>(42, &counter));
    moved = mini::moveCast(source);

    TEST_ENSURE(testArray(moved, {34, 35, 36, 37, 38, 39, 40, 41}, &counter) == 0);
    TEST_ENSURE(moved.data() == data);
    TEST_ENSURE(source.empty());

    return 0;
}

[[no_inline]] constexpr mini::int32 testCapacity()
{
    Array<mini::int32> arr;
    TEST_ENSURE(arr.capacity() == 0);

    arr = makeSequence(100);
    TEST_ENSURE(arr.capacity() == 128);

    Array<mini::int32> reserved(100);
    reserved.append(makeSequence(100));
    TEST_ENSURE(reserved.size() == 100);
    TEST_ENSURE(reserved.capacity() == 100);

    reserved.pushBack(100);
    TEST_ENSURE(reserved.size() == 101);
    TEST_ENSURE(reserved.capacity() == 200);

    return 0;
}

[[no_inline]] constexpr mini::int32 testFirst()
{
    Array<mini::int32> arr = makeSequence(100);
    Array<mini::int32> const& carr = arr;

    TEST_ENSURE(arr.first() == 0);
    TEST_ENSURE(carr.first() == 0);

    arr.first() = -1;
    TEST_ENSURE(carr[0] == -1);

    return 0;
}

[[no_inline]] constexpr mini::int32 testLast()
{
    Array<mini::int32> arr = makeSequence(100);
    Array<mini::int32> const& carr = arr;

    TEST_ENSURE(arr.last() == 99);
    TEST_ENSURE(carr.last() == 99);

    arr.last() = -2;
    TEST_ENSURE(carr[99] == -2);

    return 0;
}

[[no_inline]] constexpr mini::int32 testAt()
{
    Array<mini::int32> arr = makeSequence(100);
    Array<mini::int32> const& carr = arr;

    TEST_ENSURE(arr.at(42) == 42);
    TEST_ENSURE(carr.at(42) == 42);

    arr.at(1) = -3;
    TEST_ENSURE(carr[1] == -3);

    return 0;
}

[[no_inline]] constexpr mini::int32 testSubscript()
{
    Array<mini::int32> arr = makeSequence(100);
    Array<mini::int32> const& carr = arr;

    TEST_ENSURE(arr[57] == 57);
    TEST_ENSURE(carr[57] == 57);

    arr[2] = -4;
    TEST_ENSURE(carr.at(2) == -4);

    return 0;
}

[[no_inline]] constexpr mini::int32 testData()
{
    Array<mini::int32> arr = makeSequence(100);
    Array<mini::int32> const& carr = arr;

    TEST_ENSURE(arr.data() == carr.data());
    TEST_ENSURE(carr.data()[13] == 13);

    arr.data()[50] = 100;
    TEST_ENSURE(carr[50] == 100);

    return 0;
}

[[no_inline]] constexpr mini::int32 testBeginEnd()
{
    Array<mini::int32> empty;
    Array<mini::int32> const& cempty = empty;
    TEST_ENSURE(empty.begin() == empty.end());
    TEST_ENSURE(cempty.begin() == cempty.end());

    Array<mini::int32> arr = makeSequence(100);
    Array<mini::int32> const& carr = arr;
    TEST_ENSURE(*arr.begin() == 0);
    TEST_ENSURE(*(carr.end() - 1) == 99);
    TEST_ENSURE(static_cast<mini::size_t>(arr.end() - arr.begin()) == arr.size());
    TEST_ENSURE(static_cast<mini::size_t>(carr.end() - carr.begin()) == carr.size());

    return 0;
}

[[no_inline]] constexpr mini::int32 testRangeFor()
{
    Array<mini::int32> arr = makeSequence(100);
    Array<mini::int32> const& carr = arr;

    mini::int32 sum = 0;
    for (mini::int32 value : carr) {
        sum += value;
    }
    TEST_ENSURE(sum == 4950);

    for (mini::int32& value : arr) {
        value *= 2;
    }
    TEST_ENSURE(arr[50] == 100);

    return 0;
}

[[no_inline]] constexpr mini::int32 testValidIndex()
{
    Array<mini::int32> empty;
    TEST_ENSURE(!empty.valid(0));

    Array<mini::int32> arr = makeSequence(100);
    TEST_ENSURE(arr.valid(0));
    TEST_ENSURE(arr.valid(99));
    TEST_ENSURE(!arr.valid(100));
    TEST_ENSURE(!arr.valid(110));

    return 0;
}

[[no_inline]] constexpr mini::int32 testValidIterator()
{
    Array<mini::int32> empty;
    TEST_ENSURE(!empty.valid(empty.begin()));

    Array<mini::int32> arr = makeSequence(100);
    TEST_ENSURE(arr.valid(arr.begin()));
    TEST_ENSURE(arr.valid(arr.end() - 1));
    TEST_ENSURE(!arr.valid(arr.end()));
    TEST_ENSURE(!arr.valid(arr.end() + 4));
    TEST_ENSURE(!arr.valid(Array<mini::int32>::ConstIterator()));

    return 0;
}

[[no_inline]] constexpr mini::int32 testValidWith()
{
    Array<mini::int32> arr = makeSequence(100);
    TEST_ENSURE(arr.validWith(arr.begin(), arr.end()));
    TEST_ENSURE(arr.validWith(arr.begin() + 10, arr.begin() + 20));
    TEST_ENSURE(arr.validWith(arr.begin() + 10, arr.begin() + 10));
    TEST_ENSURE(arr.validWith(arr.begin() + 20, arr.begin() + 10));
    TEST_ENSURE(arr.validWith(arr.end() - 1, arr.begin()));
    TEST_ENSURE(!arr.validWith(arr.end(), arr.begin()));
    TEST_ENSURE(!arr.validWith(arr.end(), arr.end()));
    TEST_ENSURE(!arr.validWith(arr.begin(), Array<mini::int32>::ConstIterator()));
    TEST_ENSURE(!arr.validWith(Array<mini::int32>::ConstIterator(), arr.end()));

    return 0;
}

[[no_inline]] constexpr mini::int32 testEqual()
{
    Array<mini::int32> lhs;
    Array<mini::int32> rhs;
    TEST_ENSURE(lhs == rhs);

    lhs.pushBack(1);
    TEST_ENSURE(lhs != rhs);

    rhs.pushBack(2);
    TEST_ENSURE(lhs != rhs);

    rhs[0] = 1;
    TEST_ENSURE(lhs == rhs);
    TEST_ENSURE(lhs == lhs);

    return 0;
}

[[no_inline]] constexpr mini::int32 testEqualDifferentType()
{
    Array<mini::int32> narrow(InitializerList<mini::int32>{1, 2, 3, 4});
    Array<mini::int64> wide(InitializerList<mini::int64>{1, 2, 3, 4});
    TEST_ENSURE(narrow == wide);
    TEST_ENSURE(wide == narrow);

    wide[3] = 5;
    TEST_ENSURE(narrow != wide);
    TEST_ENSURE(wide != narrow);

    wide.popBack();
    TEST_ENSURE(narrow != wide);

    Array<mini::int32> emptyNarrow;
    Array<mini::int64> emptyWide;
    TEST_ENSURE(emptyNarrow == emptyWide);
    TEST_ENSURE(narrow != emptyWide);

    return 0;
}

[[no_inline]] constexpr mini::int32 testAssignList()
{
    Array<mini::int32> arr;
    arr.pushBack(9);
    arr.assign(InitializerList<mini::int32>{1, 2, 3, 4});

    TEST_ENSURE(arr.size() == 4);
    TEST_ENSURE(arr.first() == 1);
    TEST_ENSURE(arr.last() == 4);

    return 0;
}

[[no_inline]] constexpr mini::int32 testFreeSwap()
{
    Array<mini::int32> lhs(InitializerList<mini::int32>{1, 2});
    Array<mini::int32> rhs(InitializerList<mini::int32>{3, 4, 5, 6});
    mini::int32 const* lhsData = lhs.data();
    mini::int32 const* rhsData = rhs.data();

    swap(lhs, rhs);
    TEST_ENSURE(lhs.size() == 4 && lhs.first() == 3);
    TEST_ENSURE(rhs.size() == 2 && rhs.first() == 1);
    TEST_ENSURE(lhs.data() == rhsData);
    TEST_ENSURE(rhs.data() == lhsData);

    return 0;
}

[[no_inline]] constexpr mini::int32 testConvertToView()
{
    Array<mini::int32> arr(InitializerList<mini::int32>{1, 2, 3, 4});
    ArrayView<mini::int32> view = arr;

    TEST_ENSURE(view.size() == 4);
    TEST_ENSURE(view.data() == arr.data());

    return 0;
}

[[no_inline]] constexpr mini::int32 testViewCtor()
{
    Array<mini::int32> arr(InitializerList<mini::int32>{1, 2, 3, 4});
    ArrayView<mini::int32> view = arr;

    Array<mini::int32> fromView(view);
    TEST_ENSURE(fromView == arr);

    Array<mini::int32> allocated(view, mini::Allocator<mini::int32>{});
    TEST_ENSURE(allocated == arr);

    return 0;
}

[[no_inline]] constexpr mini::int32 testViewCountCtor()
{
    Array<mini::int32> arr(InitializerList<mini::int32>{1, 2, 3, 4});
    ArrayView<mini::int32> view = arr;

    Array<mini::int32> counted(view, 2);
    TEST_ENSURE(counted.size() == 2);
    TEST_ENSURE(counted.last() == 2);

    Array<mini::int32> allocated(view, 3, mini::Allocator<mini::int32>{});
    TEST_ENSURE(allocated.size() == 3);
    TEST_ENSURE(allocated.last() == 3);

    return 0;
}

[[no_inline]] constexpr mini::int32 testConvertPointerView()
{
    mini::int32 values[] = {1, 2, 3};
    Array<mini::int32*> arr;
    arr.pushBack(values);
    arr.pushBack(values + 1);
    arr.pushBack(values + 2);

    ArrayView<mini::int32 const*> view = arr;
    TEST_ENSURE(view.size() == 3);
    TEST_ENSURE(static_cast<void const*>(view.data()) == static_cast<void const*>(arr.data()));
    TEST_ENSURE(view.first() == values);
    TEST_ENSURE(*view.last() == 3);

    arr[1] = values + 2;
    TEST_ENSURE(*view[1] == 3);

    return 0;
}

[[no_inline]] constexpr mini::int32 testBoolArray()
{
    Array<bool> arr(InitializerList<bool>{true, false, true});
    arr.pushBack(false);
    arr.insert(1, true);
    TEST_ENSURE(arr.size() == 5);
    TEST_ENSURE(arr[0] && arr[1] && !arr[2] && arr[3] && !arr[4]);

    ArrayView<bool> view = arr;
    TEST_ENSURE(view.size() == 5);
    TEST_ENSURE(view.data() == arr.data());

    ArrayView<bool> front = view.subFront(2);
    TEST_ENSURE(front.size() == 2);
    TEST_ENSURE(front.first() && front.last());

    ArrayView<bool> sub = view.subView(2, 2);
    TEST_ENSURE(sub.size() == 2);
    TEST_ENSURE(!sub.first() && sub.last());

    Array<bool> copied(view.subBack(3));
    TEST_ENSURE(copied.size() == 3);
    TEST_ENSURE(!copied.first() && copied[1] && !copied.last());
    TEST_ENSURE(copied == Array<bool>(InitializerList<bool>{false, true, false}));

    return 0;
}

[[no_inline]] constexpr mini::int32 testInsertRangeIteratorView()
{
    Array<mini::int32> source(InitializerList<mini::int32>{1, 2, 3, 4});
    Array<mini::int32> arr(InitializerList<mini::int32>{9, 9});
    ArrayView<mini::int32> view = source;

    arr.insertRange(arr.end(), view);
    TEST_ENSURE(arr.size() == 6);
    TEST_ENSURE(arr[2] == 1 && arr.last() == 4);

    arr.insertRange(arr.begin(), view);
    TEST_ENSURE(arr.size() == 10);
    TEST_ENSURE(arr.first() == 1 && arr[4] == 9);

    return 0;
}

[[no_inline]] constexpr mini::int32 testInsertRangeIteratorPosition()
{
    Array<mini::int32> source(InitializerList<mini::int32>{1, 2, 3, 4});
    Array<mini::int32> arr(InitializerList<mini::int32>{9, 9});

    arr.insertRange(arr.begin() + 1, source.begin(), source.begin() + 2);
    TEST_ENSURE(arr.size() == 4);
    TEST_ENSURE(arr[0] == 9 && arr[1] == 1 && arr[2] == 2 && arr[3] == 9);

    return 0;
}

template <typename T>
[[no_inline]] constexpr mini::int32 testAppendAliased()
{
    TestCounter counter;
    Array<T> arr;
    fill<T>(arr, 4, &counter);

    arr.reserve(32);

    arr.append(arr.begin(), arr.end());
    TEST_ENSURE(testArray(arr, {34, 35, 36, 37, 34, 35, 36, 37}, &counter) == 0);

    arr.append(arr);
    TEST_ENSURE(testArray(arr, {34, 35, 36, 37, 34, 35, 36, 37, 34, 35, 36, 37, 34, 35, 36, 37}, &counter) == 0);

    arr.shrink();
    TEST_ENSURE(arr.capacity() == arr.size());

    arr.append(arr.begin(), arr.end());
    TEST_ENSURE(testArray(arr,
                          {34, 35, 36, 37, 34, 35, 36, 37, 34, 35, 36, 37, 34, 35, 36, 37,
                           34, 35, 36, 37, 34, 35, 36, 37, 34, 35, 36, 37, 34, 35, 36, 37},
                          &counter) == 0);

    arr.shrink();
    TEST_ENSURE(arr.capacity() == arr.size());

    arr.append(arr);
    TEST_ENSURE(testArray(arr,
                          {34, 35, 36, 37, 34, 35, 36, 37, 34, 35, 36, 37, 34, 35, 36, 37, 34, 35, 36, 37, 34, 35,
                           36, 37, 34, 35, 36, 37, 34, 35, 36, 37, 34, 35, 36, 37, 34, 35, 36, 37, 34, 35, 36, 37,
                           34, 35, 36, 37, 34, 35, 36, 37, 34, 35, 36, 37, 34, 35, 36, 37, 34, 35, 36, 37},
                          &counter) == 0);

    return 0;
}

template <typename T>
[[no_inline]] constexpr mini::int32 testInsertAliased()
{
    TestCounter counter;
    Array<T> arr;
    fill<T>(arr, 2, &counter);

    arr.reserve(4);

    arr.insert(0, arr.first());
    TEST_ENSURE(testArray(arr, {34, 34, 35}, &counter) == 0);

    arr.insert(arr.begin(), arr.last());
    TEST_ENSURE(testArray(arr, {35, 34, 34, 35}, &counter) == 0);

    return 0;
}

template <typename T>
[[no_inline]] constexpr mini::int32 testInsertAliasedGrowth()
{
    TestCounter counter;
    Array<T> arr;
    fill<T>(arr, 4, &counter);

    arr.shrink();
    TEST_ENSURE(arr.size() == arr.capacity());
    arr.insert(1, arr[3]);
    TEST_ENSURE(testArray(arr, {34, 37, 35, 36, 37}, &counter) == 0);

    arr.shrink();
    TEST_ENSURE(arr.size() == arr.capacity());
    arr.insert(arr.begin(), arr.last());
    TEST_ENSURE(testArray(arr, {37, 34, 37, 35, 36, 37}, &counter) == 0);

    arr.shrink();
    TEST_ENSURE(arr.size() == arr.capacity());
    arr.insert(arr.end() - 1, arr.first());
    TEST_ENSURE(testArray(arr, {37, 34, 37, 35, 36, 37, 37}, &counter) == 0);

    arr.shrink();
    TEST_ENSURE(arr.size() == arr.capacity());
    arr.pushBack(arr[0]);
    TEST_ENSURE(testArray(arr, {37, 34, 37, 35, 36, 37, 37, 37}, &counter) == 0);

    arr.shrink();
    TEST_ENSURE(arr.size() == arr.capacity());
    arr.pushBack(arr.last());
    TEST_ENSURE(testArray(arr, {37, 34, 37, 35, 36, 37, 37, 37, 37}, &counter) == 0);

    arr.shrink();
    TEST_ENSURE(arr.size() == arr.capacity());
    arr.insertRange(2, arr.begin() + 1, arr.begin() + 2);
    TEST_ENSURE(testArray(arr, {37, 34, 34, 37, 35, 36, 37, 37, 37, 37}, &counter) == 0);

    return 0;
}

template <typename T>
[[no_inline]] constexpr mini::int32 testInsertRangeAliased()
{
    TestCounter counter;
    Array<T> arr;
    fill<T>(arr, 4, &counter);

    arr.reserve(16);

    arr.insertRange(arr.size(), arr.begin(), arr.end());
    TEST_ENSURE(testArray(arr, {34, 35, 36, 37, 34, 35, 36, 37}, &counter) == 0);

    arr.shrink();
    TEST_ENSURE(arr.capacity() == arr.size());

    arr.insertRange(arr.end(), arr.begin(), arr.end());
    TEST_ENSURE(testArray(arr, {34, 35, 36, 37, 34, 35, 36, 37, 34, 35, 36, 37, 34, 35, 36, 37}, &counter) == 0);

    arr.shrink();
    TEST_ENSURE(arr.capacity() == arr.size());

    arr.insertRange(0, arr.begin(), arr.begin() + 3);
    TEST_ENSURE(
        testArray(arr, {34, 35, 36, 34, 35, 36, 37, 34, 35, 36, 37, 34, 35, 36, 37, 34, 35, 36, 37}, &counter) == 0);

    arr.shrink();
    TEST_ENSURE(arr.capacity() == arr.size());

    arr.insertRange(arr.begin() + 5, arr.begin() + 2, arr.end() - 2);
    TEST_ENSURE(testArray(arr,
                          {34, 35, 36, 34, 35, 36, 34, 35, 36, 37, 34, 35, 36, 37, 34, 35, 36,
                           37, 34, 35, 36, 37, 34, 35, 36, 37, 34, 35, 36, 37, 34, 35, 36, 37},
                          &counter) == 0);

    arr.shrink();
    TEST_ENSURE(arr.capacity() == arr.size());

    arr.insertRange(arr.begin() + 1, arr);
    TEST_ENSURE(testArray(arr,
                          {34, 34, 35, 36, 34, 35, 36, 34, 35, 36, 37, 34, 35, 36, 37, 34, 35, 36, 37, 34, 35, 36, 37,
                           34, 35, 36, 37, 34, 35, 36, 37, 34, 35, 36, 37, 35, 36, 34, 35, 36, 34, 35, 36, 37, 34, 35,
                           36, 37, 34, 35, 36, 37, 34, 35, 36, 37, 34, 35, 36, 37, 34, 35, 36, 37, 34, 35, 36, 37},
                          &counter) == 0);

    return 0;
}

template <typename T>
[[no_inline]] constexpr mini::int32 testInsertRangeAliasedInPlace()
{
    TestCounter counter;
    Array<T> arr;
    fill<T>(arr, 4, &counter);

    arr.reserve(32);
    TEST_ENSURE(arr.capacity() == 32);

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
    TEST_ENSURE(arr.capacity() == 64);

    return 0;
}

template <typename T>
[[no_inline]] constexpr mini::int32 testAssignAliased()
{
    TestCounter counter;
    Array<T> arr;
    fill<T>(arr, 8, &counter);

    arr.reserve(16);

    arr.assign(arr.begin() + 2, arr.end() - 1);
    TEST_ENSURE(testArray(arr, {36, 37, 38, 39, 40}, &counter) == 0);

    arr.assign(ArrayView<T>(arr).subView(1, 3));
    TEST_ENSURE(testArray(arr, {37, 38, 39}, &counter) == 0);

    arr.assign(arr);
    TEST_ENSURE(testArray(arr, {37, 38, 39}, &counter) == 0);

    arr.shrink();
    TEST_ENSURE(arr.size() == arr.capacity());
    arr.assign(arr.begin(), arr.end());
    TEST_ENSURE(testArray(arr, {37, 38, 39}, &counter) == 0);

    arr.assign(arr.begin() + 1, arr.end());
    TEST_ENSURE(testArray(arr, {38, 39}, &counter) == 0);

    return 0;
}

template <typename T>
[[no_inline]] constexpr mini::int32 testInsertInPlace()
{
    TestCounter counter;
    Array<T> arr;
    fill<T>(arr, 4, &counter);

    arr.reserve(16);
    T const* data = arr.data();

    arr.insert(1, makeObject<T>(70, &counter));
    TEST_ENSURE(testArray(arr, {34, 70, 35, 36, 37}, &counter) == 0);

    arr.insert(arr.begin() + 3, makeObject<T>(71, &counter));
    TEST_ENSURE(testArray(arr, {34, 70, 35, 71, 36, 37}, &counter) == 0);

    arr.insert(arr.end() - 1, makeObject<T>(72, &counter));
    TEST_ENSURE(testArray(arr, {34, 70, 35, 71, 36, 72, 37}, &counter) == 0);

    arr.insert(0, makeObject<T>(73, &counter));
    TEST_ENSURE(testArray(arr, {73, 34, 70, 35, 71, 36, 72, 37}, &counter) == 0);

    TEST_ENSURE(arr.data() == data);
    TEST_ENSURE(arr.capacity() == 16);

    return 0;
}

template <typename T>
[[no_inline]] constexpr mini::int32 testInsertRangeInPlace()
{
    TestCounter counter;
    Array<T> arr;
    fill<T>(arr, 6, &counter);

    Array<T> source;
    for (mini::int32 i = 0; i < 3; ++i) {
        source.pushBack(makeObject<T>(80 + i, &counter));
    }

    arr.reserve(32);
    T const* data = arr.data();

    arr.insertRange(1, source.begin(), source.end());
    TEST_ENSURE(testArray(arr, {34, 80, 81, 82, 35, 36, 37, 38, 39}, &counter) == 0);

    arr.insertRange(arr.end() - 1, source.begin(), source.end());
    TEST_ENSURE(testArray(arr, {34, 80, 81, 82, 35, 36, 37, 38, 80, 81, 82, 39}, &counter) == 0);

    arr.insertRange(arr.size() - 3, ArrayView<T>(source));
    TEST_ENSURE(testArray(arr, {34, 80, 81, 82, 35, 36, 37, 38, 80, 80, 81, 82, 81, 82, 39}, &counter) == 0);

    arr.insertRange(arr.begin() + 2, ArrayView<T>(source).subFront(2));
    TEST_ENSURE(testArray(arr, {34, 80, 80, 81, 81, 82, 35, 36, 37, 38, 80, 80, 81, 82, 81, 82, 39}, &counter) == 0);

    TEST_ENSURE(arr.data() == data);
    TEST_ENSURE(arr.capacity() == 32);
    TEST_ENSURE(source.size() == 3);
    TEST_ENSURE(source.first() == makeObject<T>(80, &counter));
    TEST_ENSURE(source.last() == makeObject<T>(82, &counter));

    return 0;
}

template <typename T>
[[no_inline]] constexpr mini::int32 testAssignInPlace()
{
    TestCounter counter;
    Array<T> source;
    for (mini::int32 i = 0; i < 8; ++i) {
        source.pushBack(makeObject<T>(50 + i, &counter));
    }

    Array<T> arr;
    fill<T>(arr, 2, &counter);
    arr.reserve(16);
    T const* data = arr.data();

    arr.assign(source.begin(), source.end());
    TEST_ENSURE(testArray(arr, {50, 51, 52, 53, 54, 55, 56, 57}, &counter) == 0);
    TEST_ENSURE(arr.data() == data);

    arr.assign(ArrayView<T>(source).subFront(3));
    TEST_ENSURE(testArray(arr, {50, 51, 52}, &counter) == 0);
    TEST_ENSURE(arr.data() == data);

    arr.assign(source);
    TEST_ENSURE(testArray(arr, {50, 51, 52, 53, 54, 55, 56, 57}, &counter) == 0);
    TEST_ENSURE(arr.data() == data);

    arr.assign(ArrayView<T>{});
    TEST_ENSURE(arr.empty());
    TEST_ENSURE(arr.capacity() == 16);

    arr.assign(source.begin() + 2, source.begin() + 5);
    TEST_ENSURE(testArray(arr, {52, 53, 54}, &counter) == 0);

    arr.assign(source.begin(), source.begin());
    TEST_ENSURE(arr.empty());
    TEST_ENSURE(arr.capacity() == 16);

    TEST_ENSURE(testArray(source, {50, 51, 52, 53, 54, 55, 56, 57}, &counter) == 0);

    return 0;
}

template <typename T>
[[no_inline]] constexpr mini::int32 testCopyAssignInPlace()
{
    TestCounter counter;
    Array<T> source;
    for (mini::int32 i = 0; i < 8; ++i) {
        source.pushBack(makeObject<T>(50 + i, &counter));
    }

    Array<T> arr;
    fill<T>(arr, 3, &counter);
    arr.reserve(16);
    T const* data = arr.data();

    arr = source;
    TEST_ENSURE(testArray(arr, {50, 51, 52, 53, 54, 55, 56, 57}, &counter) == 0);
    TEST_ENSURE(arr.data() == data);
    TEST_ENSURE(arr.data() != source.data());

    arr = ArrayView<T>(source).subBack(2);
    TEST_ENSURE(testArray(arr, {56, 57}, &counter) == 0);
    TEST_ENSURE(arr.data() == data);

    return 0;
}

template <typename T>
[[no_inline]] constexpr mini::int32 testAssignExactCapacity()
{
    TestCounter counter;
    Array<T> source;
    for (mini::int32 i = 0; i < 8; ++i) {
        source.pushBack(makeObject<T>(50 + i, &counter));
    }

    Array<T> arr;
    fill<T>(arr, 2, &counter);
    arr.reserve(8);
    TEST_ENSURE(arr.capacity() == 8);
    T const* data = arr.data();

    arr.assign(source.begin(), source.end());
    TEST_ENSURE(testArray(arr, {50, 51, 52, 53, 54, 55, 56, 57}, &counter) == 0);
    TEST_ENSURE(arr.data() == data);
    TEST_ENSURE(arr.capacity() == 8);

    arr.assign(source.begin(), source.end());
    TEST_ENSURE(testArray(arr, {50, 51, 52, 53, 54, 55, 56, 57}, &counter) == 0);
    TEST_ENSURE(arr.data() == data);
    TEST_ENSURE(arr.capacity() == 8);

    arr.popBack(5);
    arr.assign(source);
    TEST_ENSURE(testArray(arr, {50, 51, 52, 53, 54, 55, 56, 57}, &counter) == 0);
    TEST_ENSURE(arr.data() == data);
    TEST_ENSURE(arr.capacity() == 8);

    arr.assign(ArrayView<T>(source).subFront(3));
    arr = source;
    TEST_ENSURE(testArray(arr, {50, 51, 52, 53, 54, 55, 56, 57}, &counter) == 0);
    TEST_ENSURE(arr.data() == data);
    TEST_ENSURE(arr.capacity() == 8);

    arr.clear();
    arr = ArrayView<T>(source);
    TEST_ENSURE(testArray(arr, {50, 51, 52, 53, 54, 55, 56, 57}, &counter) == 0);
    TEST_ENSURE(arr.data() == data);
    TEST_ENSURE(arr.capacity() == 8);

    TEST_ENSURE(testArray(source, {50, 51, 52, 53, 54, 55, 56, 57}, &counter) == 0);

    return 0;
}

template <typename T>
[[no_inline]] constexpr mini::int32 testResizeInPlace()
{
    TestCounter counter;
    Array<T> arr;
    fill<T>(arr, 4, &counter);

    arr.reserve(16);
    T const* data = arr.data();

    arr.resize(10, makeObject<T>(60, &counter));
    TEST_ENSURE(testArray(arr, {34, 35, 36, 37, 60, 60, 60, 60, 60, 60}, &counter) == 0);
    TEST_ENSURE(arr.data() == data);

    arr.resize(12, arr.first());
    TEST_ENSURE(testArray(arr, {34, 35, 36, 37, 60, 60, 60, 60, 60, 60, 34, 34}, &counter) == 0);
    TEST_ENSURE(arr.data() == data);

    arr.resize(3, makeObject<T>(61, &counter));
    TEST_ENSURE(testArray(arr, {34, 35, 36}, &counter) == 0);
    TEST_ENSURE(arr.capacity() == 16);

    arr.shrink();
    arr.resize(6, arr.last());
    TEST_ENSURE(testArray(arr, {34, 35, 36, 36, 36, 36}, &counter) == 0);

    return 0;
}

template <typename T>
[[no_inline]] constexpr mini::int32 testInsertRangeLargeGrowth()
{
    TestCounter counter;
    Array<T> arr;
    fill<T>(arr, 2, &counter);
    arr.shrink();

    Array<T> source;
    for (mini::int32 i = 0; i < 20; ++i) {
        source.pushBack(makeObject<T>(60 + i, &counter));
    }

    arr.insertRange(1, source.begin(), source.end());
    TEST_ENSURE(testArray(arr,
                          {34, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 35},
                          &counter) == 0);
    TEST_ENSURE(arr.capacity() == 22);

    arr.shrink();
    arr.insertRange(arr.begin() + 1, ArrayView<T>(source));
    TEST_ENSURE(testArray(arr,
                          {34, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79,
                           60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 35},
                          &counter) == 0);
    TEST_ENSURE(arr.capacity() == 44);

    arr.shrink();
    arr.append(source.begin(), source.end());
    TEST_ENSURE(testArray(arr,
                          {34, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79,
                           60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 35,
                           60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79},
                          &counter) == 0);
    TEST_ENSURE(arr.capacity() == 84);

    return 0;
}

template <typename T>
[[no_inline]] constexpr mini::int32 testInsertRangeViewEdge()
{
    TestCounter counter;
    Array<T> arr;
    fill<T>(arr, 4, &counter);

    Array<T> source;
    source.pushBack(makeObject<T>(90, &counter));
    source.pushBack(makeObject<T>(91, &counter));

    arr.insertRange(1, ArrayView<T>{});
    arr.insertRange(arr.begin() + 2, ArrayView<T>{});
    arr.insertRange(arr.size(), ArrayView<T>{});
    arr.insertRange(arr.end(), ArrayView<T>{});
    arr.insertRange(1, source.begin(), source.begin());
    arr.insertRange(arr.begin() + 1, source.end(), source.end());
    TEST_ENSURE(testArray(arr, {34, 35, 36, 37}, &counter) == 0);

    arr.insertRange(1, ArrayView<T>(source).subFront(1));
    TEST_ENSURE(testArray(arr, {34, 90, 35, 36, 37}, &counter) == 0);

    arr.insertRange(arr.begin() + 3, ArrayView<T>(source).subBack(1));
    TEST_ENSURE(testArray(arr, {34, 90, 35, 91, 36, 37}, &counter) == 0);

    arr.insertRange(arr.size(), ArrayView<T>(source).subBack(1));
    TEST_ENSURE(testArray(arr, {34, 90, 35, 91, 36, 37, 91}, &counter) == 0);

    TEST_ENSURE(source.size() == 2);
    TEST_ENSURE(source.first() == makeObject<T>(90, &counter));
    TEST_ENSURE(source.last() == makeObject<T>(91, &counter));

    return 0;
}

template <typename T>
[[no_inline]] constexpr mini::int32 testAppendEdge()
{
    TestCounter counter;
    Array<T> arr;
    fill<T>(arr, 4, &counter);

    Array<T> source;
    source.pushBack(makeObject<T>(90, &counter));
    source.pushBack(makeObject<T>(91, &counter));

    arr.append(ArrayView<T>{});
    arr.append(Array<T>{});
    arr.append(source.begin(), source.begin());
    TEST_ENSURE(testArray(arr, {34, 35, 36, 37}, &counter) == 0);

    arr.reserve(16);
    T const* data = arr.data();

    arr.append(ArrayView<T>(source).subFront(1));
    TEST_ENSURE(testArray(arr, {34, 35, 36, 37, 90}, &counter) == 0);

    arr.append(source);
    TEST_ENSURE(testArray(arr, {34, 35, 36, 37, 90, 90, 91}, &counter) == 0);

    arr.append(source.begin(), source.end());
    TEST_ENSURE(testArray(arr, {34, 35, 36, 37, 90, 90, 91, 90, 91}, &counter) == 0);

    TEST_ENSURE(arr.data() == data);
    TEST_ENSURE(source.size() == 2);
    TEST_ENSURE(source.first() == makeObject<T>(90, &counter));
    TEST_ENSURE(source.last() == makeObject<T>(91, &counter));

    return 0;
}

template <typename T>
[[no_inline]] constexpr mini::int32 testCopyAssignSelf()
{
    TestCounter counter;
    Array<T> arr;
    fill<T>(arr, 8, &counter);

    arr = makeLvalueReference(arr);
    TEST_ENSURE(testArray(arr, {34, 35, 36, 37, 38, 39, 40, 41}, &counter) == 0);

    return 0;
}

template <typename T>
[[no_inline]] constexpr mini::int32 testMoveAssignSelf()
{
    TestCounter counter;
    Array<T> arr;
    fill<T>(arr, 8, &counter);

    T const* data = arr.data();
    arr = mini::moveCast(makeLvalueReference(arr));
    TEST_ENSURE(arr.data() == data);
    TEST_ENSURE(testArray(arr, {34, 35, 36, 37, 38, 39, 40, 41}, &counter) == 0);

    Array<T> empty;
    empty = mini::moveCast(makeLvalueReference(empty));
    TEST_ENSURE(empty.empty());
    TEST_ENSURE(empty.capacity() == 0);

    empty.pushBack(makeObject<T>(7, &counter));
    TEST_ENSURE(empty.size() == 1);

    return 0;
}

template <typename T>
[[no_inline]] constexpr mini::int32 testMoveIterator()
{
    TestCounter counter;
    Array<T> source;
    fill<T>(source, 6, &counter);

    Array<T> arr(mini::MoveIterator(source.begin()), mini::MoveIterator(source.end()));
    TEST_ENSURE(testArray(arr, {34, 35, 36, 37, 38, 39}, &counter) == 0);
    TEST_ENSURE(source.size() == arr.size());

    Array<T> appended;
    appended.pushBack(makeObject<T>(5, &counter));
    appended.append(mini::MoveIterator(arr.begin() + 4), mini::MoveIterator(arr.end()));
    TEST_ENSURE(appended.size() == 3);
    TEST_ENSURE(appended.first() == makeObject<T>(5, &counter));
    TEST_ENSURE(appended[1] == makeObject<T>(38, &counter));
    TEST_ENSURE(appended.last() == makeObject<T>(39, &counter));

    Array<T> inserted;
    inserted.pushBack(makeObject<T>(6, &counter));
    inserted.pushBack(makeObject<T>(7, &counter));
    inserted.insertRange(1, mini::MoveIterator(arr.begin()), mini::MoveIterator(arr.begin() + 2));
    inserted.insertRange(inserted.begin(), mini::MoveIterator(arr.begin() + 2), mini::MoveIterator(arr.begin() + 3));
    TEST_ENSURE(inserted.size() == 5);
    TEST_ENSURE(inserted[0] == makeObject<T>(36, &counter));
    TEST_ENSURE(inserted[1] == makeObject<T>(6, &counter));
    TEST_ENSURE(inserted[2] == makeObject<T>(34, &counter));
    TEST_ENSURE(inserted[3] == makeObject<T>(35, &counter));
    TEST_ENSURE(inserted[4] == makeObject<T>(7, &counter));

    Array<T> assigned;
    assigned.pushBack(makeObject<T>(8, &counter));
    assigned.assign(mini::MoveIterator(appended.begin()), mini::MoveIterator(appended.end()));
    TEST_ENSURE(assigned.size() == 3);
    TEST_ENSURE(assigned.first() == makeObject<T>(5, &counter));
    TEST_ENSURE(assigned[1] == makeObject<T>(38, &counter));
    TEST_ENSURE(assigned.last() == makeObject<T>(39, &counter));

    return 0;
}

template <typename T>
[[no_inline]] constexpr mini::int32 testSingleElementRangeKeepsSource()
{
    TestCounter counter;
    Array<T> source;
    fill<T>(source, 4, &counter);

    Array<T> appended;
    appended.append(source.begin() + 1, source.begin() + 2);
    TEST_ENSURE(testArray(source, {34, 35, 36, 37}, &counter) == 0);
    TEST_ENSURE(appended.size() == 1 && appended.first() == makeObject<T>(35, &counter));

    Array<T> indexed;
    indexed.pushBack(makeObject<T>(9, &counter));
    indexed.insertRange(0, source.begin() + 2, source.begin() + 3);
    TEST_ENSURE(testArray(source, {34, 35, 36, 37}, &counter) == 0);
    TEST_ENSURE(indexed.size() == 2 && indexed.first() == makeObject<T>(36, &counter));

    Array<T> iterated;
    iterated.pushBack(makeObject<T>(9, &counter));
    iterated.insertRange(iterated.begin(), source.begin() + 3, source.end());
    TEST_ENSURE(testArray(source, {34, 35, 36, 37}, &counter) == 0);
    TEST_ENSURE(iterated.size() == 2 && iterated.first() == makeObject<T>(37, &counter));

    return 0;
}

template <typename T>
[[no_inline]] constexpr mini::int32 testMovedFromReuse()
{
    TestCounter counter;
    Array<T> arr;
    fill<T>(arr, 8, &counter);

    Array<T> moved(mini::moveCast(arr));
    TEST_ENSURE(arr.empty());
    arr.pushBack(makeObject<T>(1, &counter));
    arr.pushBack(makeObject<T>(2, &counter));
    TEST_ENSURE(arr.size() == 2);
    TEST_ENSURE(arr.first() == makeObject<T>(1, &counter));
    TEST_ENSURE(arr.last() == makeObject<T>(2, &counter));
    TEST_ENSURE(testArray(moved, {34, 35, 36, 37, 38, 39, 40, 41}, &counter) == 0);

    Array<T> assigned;
    assigned.pushBack(makeObject<T>(3, &counter));
    assigned = mini::moveCast(moved);
    TEST_ENSURE(moved.empty());
    TEST_ENSURE(testArray(assigned, {34, 35, 36, 37, 38, 39, 40, 41}, &counter) == 0);

    moved.pushBack(makeObject<T>(4, &counter));
    TEST_ENSURE(moved.size() == 1);
    TEST_ENSURE(moved.first() == makeObject<T>(4, &counter));

    return 0;
}

template <typename T>
[[no_inline]] constexpr mini::int32 testCopyEmpty()
{
    Array<T> empty;

    Array<T> copied(empty);
    TEST_ENSURE(copied.empty());
    TEST_ENSURE(copied == empty);

    Array<T> allocated(empty, mini::Allocator<T>{});
    TEST_ENSURE(allocated.empty());

    return 0;
}

[[no_inline]] constexpr mini::int32 testPopBackEmpty()
{
    Array<mini::int32> arr;
    arr.popBack();
    arr.popBack(3);
    TEST_ENSURE(arr.empty());

    return 0;
}

[[no_inline]] constexpr mini::int32 testPopBackOverflow()
{
    Array<mini::int32> arr = makeSequence(100);
    arr.popBack(1000);
    TEST_ENSURE(arr.empty());
    TEST_ENSURE(arr.capacity() == 128);

    return 0;
}

[[no_inline]] constexpr mini::int32 testPopBackCountEdge()
{
    Array<mini::int32> arr = makeSequence(10);

    arr.popBack(0);
    TEST_ENSURE(arr == makeSequence(10));

    arr.popBack(10);
    TEST_ENSURE(arr.empty());
    TEST_ENSURE(arr.capacity() == 16);

    arr.pushBack(7);
    TEST_ENSURE(arr.size() == 1 && arr.first() == 7);

    return 0;
}

[[no_inline]] constexpr mini::int32 testRemoveRangeBoundary()
{
    Array<mini::int32> arr = makeSequence(100);

    arr.removeRange(arr.begin() + 3, arr.begin() + 3);
    TEST_ENSURE(arr.size() == 100);

    arr.removeRange(arr.begin() + 3, arr.begin() + 4);
    TEST_ENSURE(arr.size() == 99);
    TEST_ENSURE(arr[3] == 4);

    arr.removeRange(arr.end() - 3, arr.end());
    TEST_ENSURE(arr.size() == 96);
    TEST_ENSURE(arr.last() == 96);

    arr.removeRange(arr.begin(), arr.end());
    TEST_ENSURE(arr.empty());

    return 0;
}

[[no_inline]] constexpr mini::int32 testRemoveRangeEmptyEnds()
{
    Array<mini::int32> arr = makeSequence(8);
    mini::int32 const* data = arr.data();

    arr.removeRange(arr.end(), arr.end());
    TEST_ENSURE(arr == makeSequence(8));

    arr.removeRange(arr.begin(), arr.begin());
    TEST_ENSURE(arr == makeSequence(8));
    TEST_ENSURE(arr.data() == data);
    TEST_ENSURE(arr.capacity() == 8);

    Array<mini::int32> empty;
    empty.removeRange(empty.end(), empty.end());
    empty.removeRange(empty.begin(), empty.end());
    TEST_ENSURE(empty.empty());
    TEST_ENSURE(empty.capacity() == 0);

    return 0;
}

[[no_inline]] constexpr mini::int32 testValidWithInvalid()
{
    Array<mini::int32> arr = makeSequence(8);
    arr.reserve(16);

    TEST_ENSURE(!arr.validWith(arr.begin(), arr.end() + 1));
    TEST_ENSURE(!arr.validWith(arr.end() + 1, arr.end() + 2));
    TEST_ENSURE(!arr.validWith(arr.end() + 1, arr.begin()));
    TEST_ENSURE(!arr.validWith(arr.begin() + 5, arr.end() + 1));

    return 0;
}

[[no_inline]] constexpr mini::int32 testResizeDefault()
{
    Array<mini::int32> arr;

    arr.resize(10, 7);
    TEST_ENSURE(arr.size() == 10);
    TEST_ENSURE(arr.first() == 7 && arr.last() == 7);

    arr.resize(4);
    TEST_ENSURE(arr.size() == 4);

    arr.resize(6);
    TEST_ENSURE(arr.size() == 6);
    TEST_ENSURE(arr[3] == 7);
    TEST_ENSURE(arr[5] == 0);

    arr.resize(0);
    TEST_ENSURE(arr.empty());

    return 0;
}

[[no_inline]] constexpr mini::int32 testResizeSame()
{
    Array<mini::int32> arr = makeSequence(8);
    mini::int32 const* data = arr.data();
    mini::size_t capacity = arr.capacity();

    arr.resize(8, 99);
    TEST_ENSURE(arr.size() == 8);
    TEST_ENSURE(arr.capacity() == capacity);
    TEST_ENSURE(arr.data() == data);
    TEST_ENSURE(arr == makeSequence(8));

    arr.resize(8);
    TEST_ENSURE(arr == makeSequence(8));

    return 0;
}

[[no_inline]] constexpr mini::int32 testResizeMoveOnly()
{
    TestCounter counter;
    Array<MoveOnlyObject> arr;

    arr.resize(4, &counter);
    TEST_ENSURE(arr.size() == 4);

    arr.resize(8, 5, &counter);
    TEST_ENSURE(arr.size() == 8);
    TEST_ENSURE(arr[3] == MoveOnlyObject(&counter));
    TEST_ENSURE(arr[4] == MoveOnlyObject(5, &counter));
    TEST_ENSURE(arr.last() == MoveOnlyObject(5, &counter));

    arr.resize(2, 6, &counter);
    TEST_ENSURE(arr.size() == 2);

    return 0;
}

[[no_inline]] constexpr mini::int32 testReserveSmaller()
{
    Array<mini::int32> arr;

    arr.reserve(256);
    TEST_ENSURE(arr.capacity() == 256);

    arr.reserve(8);
    TEST_ENSURE(arr.capacity() == 256);

    return 0;
}

[[no_inline]] constexpr mini::int32 testReserveCurrentCapacity()
{
    Array<mini::int32> arr = makeSequence(10);
    TEST_ENSURE(arr.capacity() == 16);
    mini::int32 const* data = arr.data();

    arr.reserve(16);
    TEST_ENSURE(arr.capacity() == 16);
    TEST_ENSURE(arr.data() == data);
    TEST_ENSURE(arr == makeSequence(10));

    arr.reserve(10);
    TEST_ENSURE(arr.capacity() == 16);
    TEST_ENSURE(arr.data() == data);

    arr.reserve(0);
    TEST_ENSURE(arr.capacity() == 16);
    TEST_ENSURE(arr.data() == data);
    TEST_ENSURE(arr == makeSequence(10));

    Array<mini::int32> empty;
    empty.reserve(0);
    TEST_ENSURE(empty.capacity() == 0);
    TEST_ENSURE(empty.data() == nullptr);

    return 0;
}

[[no_inline]] constexpr mini::int32 testShrinkEmpty()
{
    Array<mini::int32> empty;
    empty.shrink();
    TEST_ENSURE(empty.empty());
    TEST_ENSURE(empty.capacity() == 0);

    Array<mini::int32> arr = makeSequence(10);
    arr.clear();
    arr.shrink();
    TEST_ENSURE(arr.empty());
    TEST_ENSURE(arr.capacity() == 0);

    arr.pushBack(3);
    arr.pushBack(4);
    TEST_ENSURE(arr.size() == 2);
    TEST_ENSURE(arr.first() == 3 && arr.last() == 4);

    return 0;
}

[[no_inline]] constexpr mini::int32 testClearCapacity()
{
    Array<mini::int32> empty;
    empty.clear();
    TEST_ENSURE(empty.empty());

    Array<mini::int32> arr = makeSequence(100);
    mini::size_t capacity = arr.capacity();
    arr.clear();
    TEST_ENSURE(arr.empty());
    TEST_ENSURE(arr.capacity() == capacity);

    return 0;
}

[[no_inline]] constexpr mini::int32 testViewCountCtorOverflow()
{
    Array<mini::int32> arr(InitializerList<mini::int32>{1, 2, 3, 4});
    ArrayView<mini::int32> view = arr;

    Array<mini::int32> counted(view, 10);
    TEST_ENSURE(counted.size() == 4);
    TEST_ENSURE(counted.capacity() == 10);
    TEST_ENSURE(counted == arr);

    counted.pushBack(5);
    TEST_ENSURE(counted.capacity() == 10);
    TEST_ENSURE(counted.last() == 5);

    Array<mini::int32> zero(view, 0);
    TEST_ENSURE(zero.empty());
    TEST_ENSURE(zero.capacity() == 0);

    return 0;
}

[[no_inline]] constexpr mini::int32 testEmptySourceCtor()
{
    Array<mini::int32> fromView(ArrayView<mini::int32>{});
    TEST_ENSURE(fromView.empty());
    TEST_ENSURE(fromView.capacity() == 0);

    Array<mini::int32> fromCountedView(ArrayView<mini::int32>{}, 4);
    TEST_ENSURE(fromCountedView.empty());
    TEST_ENSURE(fromCountedView.capacity() == 4);

    Array<mini::int32> source = makeSequence(4);
    Array<mini::int32> fromRange(source.begin() + 2, source.begin() + 2);
    TEST_ENSURE(fromRange.empty());
    TEST_ENSURE(fromRange.capacity() == 0);

    return 0;
}

mini::int32 testLifetimePush()
{
    TestCounter counter;
    {
        Array<CopyableObject> arr;
        CopyableObject object(1, &counter);

        arr.pushBack(object);
        TEST_ENSURE(counter.copyConstruct() == 1);

        arr.pushBack(CopyableObject(2, &counter));
        TEST_ENSURE(counter.copyConstruct() == 1);

        arr.pushBack(6, &counter);
        TEST_ENSURE(counter.copyConstruct() == 1);

        for (mini::int32 i = 0; i < 64; ++i) {
            arr.pushBack(4, &counter);
        }

        TEST_ENSURE(counter.copyConstruct() == 1);
        TEST_ENSURE(arr.size() == 67);
        TEST_ENSURE(arr[0] == object);
        TEST_ENSURE(arr[1] == CopyableObject(2, &counter));
    }
    TEST_ENSURE(counter.construct() + counter.copyConstruct() + counter.moveConstruct() == counter.destruct());

    return 0;
}

mini::int32 testLifetimeBalance()
{
    TestCounter counter;
    {
        Array<CopyableObject> arr;
        CopyableObject object(1, &counter);

        for (mini::int32 i = 0; i < 64; ++i) {
            arr.pushBack(4, &counter);
        }

        arr.insert(0, object);
        arr.insert(arr.begin() + 10, 3, &counter);
        TEST_ENSURE(arr.first() == object);
        TEST_ENSURE(arr[10] == CopyableObject(3, &counter));

        CopyableObject last = arr.popLast();
        TEST_ENSURE(last == CopyableObject(4, &counter));

        arr.remove(5);
        arr.removeRange(arr.begin(), arr.begin() + 10);
        arr.popBack(3);
        arr.resize(80, 5, &counter);
        TEST_ENSURE(arr.last() == CopyableObject(5, &counter));
        arr.resize(5);
        arr.shrink();
        TEST_ENSURE(arr.capacity() == 5);

        Array<CopyableObject> copied(arr);
        TEST_ENSURE(copied == arr);

        Array<CopyableObject> moved(mini::moveCast(copied));
        TEST_ENSURE(moved == arr);

        moved.clear();
        TEST_ENSURE(moved.empty());

        Array<CopyableObject> assigned;
        assigned = arr;
        assigned = mini::moveCast(arr);
        TEST_ENSURE(arr.empty());
    }
    TEST_ENSURE(counter.construct() + counter.copyConstruct() + counter.moveConstruct() == counter.destruct());

    return 0;
}

mini::int32 testLifetimeGrowth()
{
    TestCounter counter;
    {
        Array<CopyableObject> arr(4);
        arr.pushBack(7, &counter);
        arr.pushBack(8, &counter);
        arr.pushBack(9, &counter);
        TEST_ENSURE(counter.construct() == 3);
        TEST_ENSURE(counter.copyConstruct() == 0);
        TEST_ENSURE(counter.moveConstruct() == 0);

        arr.pushBack(10, &counter);
        arr.pushBack(11, &counter);
        TEST_ENSURE(counter.construct() == 5);
        TEST_ENSURE(counter.copyConstruct() == 0);
        TEST_ENSURE(counter.moveConstruct() == 4);
        TEST_ENSURE(arr.capacity() == 8);
    }
    TEST_ENSURE(counter.construct() + counter.copyConstruct() + counter.moveConstruct() == counter.destruct());

    return 0;
}

mini::int32 testLifetimeRange()
{
    TestCounter counter;
    {
        Array<CopyableObject> source;
        for (mini::int32 i = 0; i < 4; ++i) {
            source.pushBack(10 + i, &counter);
        }

        Array<CopyableObject> arr(32);
        for (mini::int32 i = 0; i < 6; ++i) {
            arr.pushBack(i, &counter);
        }

        mini::size_t copies = counter.copyConstruct();
        arr.insertRange(1, source.begin(), source.end());
        TEST_ENSURE(counter.copyConstruct() == copies + 4);

        copies = counter.copyConstruct();
        arr.insertRange(arr.end() - 1, ArrayView<CopyableObject>(source));
        TEST_ENSURE(counter.copyConstruct() == copies + 4);

        copies = counter.copyConstruct();
        arr.append(source);
        TEST_ENSURE(counter.copyConstruct() == copies + 4);
        TEST_ENSURE(arr.size() == 18);
        TEST_ENSURE(arr.capacity() == 32);

        arr.removeRange(arr.begin() + 2, arr.begin() + 7);
        arr.remove(0);
        TEST_ENSURE(arr.size() == 12);

        arr.shrink();
        arr.insertRange(3, source.begin(), source.end());
        arr.append(source.begin(), source.end());
        TEST_ENSURE(arr.size() == 20);

        arr.assign(source.begin(), source.begin() + 2);
        TEST_ENSURE(arr.size() == 2);

        arr.assign(source);
        TEST_ENSURE(arr == source);

        arr.popBack(10);
        TEST_ENSURE(arr.empty());

        arr.assign(source.begin(), source.end());
        TEST_ENSURE(arr == source);
    }
    TEST_ENSURE(counter.construct() + counter.copyConstruct() + counter.moveConstruct() == counter.destruct());

    return 0;
}

mini::int32 testCountingAlloc()
{
    TestCounter counter;
    using CountingArray = Array<CopyableObject, BufferCountingAlloc<CopyableObject>>;

    liveBufferCount = 0;
    {
        CountingArray arr(8);
        for (mini::int32 i = 0; i < 8; ++i) {
            arr.pushBack(i, &counter);
        }
        TEST_ENSURE(liveBufferCount == 1);

        CountingArray copied(arr);
        TEST_ENSURE(copied == arr);
        TEST_ENSURE(liveBufferCount == 2);

        CountingArray copiedAlloc(arr, BufferCountingAlloc<CopyableObject>{});
        TEST_ENSURE(copiedAlloc == arr);
        TEST_ENSURE(liveBufferCount == 3);

        CountingArray moved(mini::moveCast(copied));
        TEST_ENSURE(moved == arr);
        TEST_ENSURE(copied.empty());
        TEST_ENSURE(copied.capacity() == 0);
        TEST_ENSURE(liveBufferCount == 3);

        CountingArray movedAlloc(mini::moveCast(copiedAlloc), BufferCountingAlloc<CopyableObject>{});
        TEST_ENSURE(movedAlloc == arr);
        TEST_ENSURE(copiedAlloc.empty());
        TEST_ENSURE(liveBufferCount == 3);

        CountingArray assigned(2);
        assigned.pushBack(100, &counter);
        TEST_ENSURE(liveBufferCount == 4);

        assigned = mini::moveCast(moved);
        TEST_ENSURE(assigned == arr);
        TEST_ENSURE(moved.empty());
        TEST_ENSURE(liveBufferCount == 4);

        CountingArray swapped;
        swapped.swap(assigned);
        TEST_ENSURE(swapped == arr);
        TEST_ENSURE(assigned.empty());
        TEST_ENSURE(liveBufferCount == 4);

        Array<CopyableObject> plain(arr.begin(), arr.end());
        TEST_ENSURE(plain == arr);
        TEST_ENSURE(arr == plain);
        TEST_ENSURE(liveBufferCount == 4);

        plain.pushBack(8, &counter);
        TEST_ENSURE(plain != arr);
        TEST_ENSURE(arr != plain);
    }
    TEST_ENSURE(liveBufferCount == 0);

    return 0;
}

mini::int32 testCountingAllocBuffer()
{
    TestCounter counter;
    using CountingArray = Array<CopyableObject, BufferCountingAlloc<CopyableObject>>;

    liveBufferCount = 0;
    {
        CountingArray arr;
        TEST_ENSURE(liveBufferCount == 0);

        for (mini::int32 i = 0; i < 20; ++i) {
            arr.pushBack(i, &counter);
        }
        TEST_ENSURE(liveBufferCount == 1);

        arr.reserve(64);
        TEST_ENSURE(liveBufferCount == 1);

        arr.shrink();
        TEST_ENSURE(liveBufferCount == 1);
        TEST_ENSURE(arr.capacity() == 20);

        arr.insert(3, 100, &counter);
        TEST_ENSURE(liveBufferCount == 1);

        CountingArray source(arr);
        TEST_ENSURE(liveBufferCount == 2);

        arr.shrink();
        arr.insertRange(1, source.begin(), source.end());
        TEST_ENSURE(liveBufferCount == 2);

        arr.shrink();
        arr.append(source);
        TEST_ENSURE(liveBufferCount == 2);

        arr.resize(arr.capacity() + 10, 7, &counter);
        TEST_ENSURE(liveBufferCount == 2);

        arr.assign(source.begin(), source.end());
        TEST_ENSURE(liveBufferCount == 2);
        TEST_ENSURE(arr == source);

        arr.clear();
        TEST_ENSURE(liveBufferCount == 2);

        source = mini::moveCast(arr);
        TEST_ENSURE(liveBufferCount == 2);
    }
    TEST_ENSURE(liveBufferCount == 0);

    return 0;
}

mini::int32 main()
{
    TEST_CONSTEXPR_TEMPLATE(testCtor, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testCtor, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testCtor, MoveOnlyObject);
    TEST_CONSTEXPR_TEMPLATE(testCtor, NoDefaultObject);
    TEST_CONSTEXPR_TEMPLATE(testCtor, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testAllocCtor, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testAllocCtor, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testAllocCtor, MoveOnlyObject);
    TEST_CONSTEXPR_TEMPLATE(testAllocCtor, NoDefaultObject);
    TEST_CONSTEXPR_TEMPLATE(testAllocCtor, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testCapacityCtor, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testCapacityCtor, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testCapacityCtor, MoveOnlyObject);
    TEST_CONSTEXPR_TEMPLATE(testCapacityCtor, NoDefaultObject);
    TEST_CONSTEXPR_TEMPLATE(testCapacityCtor, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testCopyCtor, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testCopyCtor, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testCopyCtor, NoDefaultObject);
    TEST_CONSTEXPR_TEMPLATE(testCopyCtor, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testMoveCtor, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testMoveCtor, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testMoveCtor, MoveOnlyObject);
    TEST_CONSTEXPR_TEMPLATE(testMoveCtor, NoDefaultObject);
    TEST_CONSTEXPR_TEMPLATE(testMoveCtor, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testRangeCtor, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testRangeCtor, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testRangeCtor, NoDefaultObject);
    TEST_CONSTEXPR_TEMPLATE(testRangeCtor, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testInitializerListCtor, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testInitializerListCtor, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testInitializerListCtor, NoDefaultObject);
    TEST_CONSTEXPR_TEMPLATE(testInitializerListCtor, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testPushBack, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testPushBack, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testPushBack, MoveOnlyObject);
    TEST_CONSTEXPR_TEMPLATE(testPushBack, NoDefaultObject);
    TEST_CONSTEXPR_TEMPLATE(testPushBack, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testAppendList, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testAppendList, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testAppendList, NoDefaultObject);
    TEST_CONSTEXPR_TEMPLATE(testAppendList, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testInsertIndex, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testInsertIndex, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testInsertIndex, MoveOnlyObject);
    TEST_CONSTEXPR_TEMPLATE(testInsertIndex, NoDefaultObject);
    TEST_CONSTEXPR_TEMPLATE(testInsertIndex, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testInsertIterator, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testInsertIterator, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testInsertIterator, MoveOnlyObject);
    TEST_CONSTEXPR_TEMPLATE(testInsertIterator, NoDefaultObject);
    TEST_CONSTEXPR_TEMPLATE(testInsertIterator, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testInsertRangeIterator, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testInsertRangeIterator, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testInsertRangeIterator, NoDefaultObject);
    TEST_CONSTEXPR_TEMPLATE(testInsertRangeIterator, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testInsertRangeList, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testInsertRangeList, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testInsertRangeList, NoDefaultObject);
    TEST_CONSTEXPR_TEMPLATE(testInsertRangeList, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testInsertRangeIndexArray, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testInsertRangeIndexArray, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testInsertRangeIndexArray, NoDefaultObject);
    TEST_CONSTEXPR_TEMPLATE(testInsertRangeIndexArray, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testPopBack, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testPopBack, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testPopBack, MoveOnlyObject);
    TEST_CONSTEXPR_TEMPLATE(testPopBack, NoDefaultObject);
    TEST_CONSTEXPR_TEMPLATE(testPopBack, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testPopLast, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testPopLast, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testPopLast, MoveOnlyObject);
    TEST_CONSTEXPR_TEMPLATE(testPopLast, NoDefaultObject);
    TEST_CONSTEXPR_TEMPLATE(testPopLast, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testPopBackCount, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testPopBackCount, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testPopBackCount, MoveOnlyObject);
    TEST_CONSTEXPR_TEMPLATE(testPopBackCount, NoDefaultObject);
    TEST_CONSTEXPR_TEMPLATE(testPopBackCount, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testRemoveIndex, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testRemoveIndex, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testRemoveIndex, MoveOnlyObject);
    TEST_CONSTEXPR_TEMPLATE(testRemoveIndex, NoDefaultObject);
    TEST_CONSTEXPR_TEMPLATE(testRemoveIndex, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testRemoveIterator, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testRemoveIterator, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testRemoveIterator, MoveOnlyObject);
    TEST_CONSTEXPR_TEMPLATE(testRemoveIterator, NoDefaultObject);
    TEST_CONSTEXPR_TEMPLATE(testRemoveIterator, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testRemoveRange, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testRemoveRange, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testRemoveRange, MoveOnlyObject);
    TEST_CONSTEXPR_TEMPLATE(testRemoveRange, NoDefaultObject);
    TEST_CONSTEXPR_TEMPLATE(testRemoveRange, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testAssignRange, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testAssignRange, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testAssignRange, NoDefaultObject);
    TEST_CONSTEXPR_TEMPLATE(testAssignRange, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testResize, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testResize, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testResize, NoDefaultObject);
    TEST_CONSTEXPR_TEMPLATE(testResize, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testReserve, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testReserve, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testReserve, MoveOnlyObject);
    TEST_CONSTEXPR_TEMPLATE(testReserve, NoDefaultObject);
    TEST_CONSTEXPR_TEMPLATE(testReserve, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testShrink, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testShrink, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testShrink, MoveOnlyObject);
    TEST_CONSTEXPR_TEMPLATE(testShrink, NoDefaultObject);
    TEST_CONSTEXPR_TEMPLATE(testShrink, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testSwap, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testSwap, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testSwap, MoveOnlyObject);
    TEST_CONSTEXPR_TEMPLATE(testSwap, NoDefaultObject);
    TEST_CONSTEXPR_TEMPLATE(testSwap, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testClear, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testClear, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testClear, MoveOnlyObject);
    TEST_CONSTEXPR_TEMPLATE(testClear, NoDefaultObject);
    TEST_CONSTEXPR_TEMPLATE(testClear, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testCopyAssign, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testCopyAssign, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testCopyAssign, NoDefaultObject);
    TEST_CONSTEXPR_TEMPLATE(testCopyAssign, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testMoveAssign, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testMoveAssign, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testMoveAssign, MoveOnlyObject);
    TEST_CONSTEXPR_TEMPLATE(testMoveAssign, NoDefaultObject);
    TEST_CONSTEXPR_TEMPLATE(testMoveAssign, OveralignedObject);

    TEST_CONSTEXPR(testCapacity);
    TEST_CONSTEXPR(testFirst);
    TEST_CONSTEXPR(testLast);
    TEST_CONSTEXPR(testAt);
    TEST_CONSTEXPR(testSubscript);
    TEST_CONSTEXPR(testData);
    TEST_CONSTEXPR(testBeginEnd);
    TEST_CONSTEXPR(testRangeFor);
    TEST_CONSTEXPR(testValidIndex);
    TEST_CONSTEXPR(testValidIterator);
    TEST_CONSTEXPR(testValidWith);

    TEST_CONSTEXPR(testEqual);
    TEST_CONSTEXPR(testEqualDifferentType);
    TEST_CONSTEXPR(testAssignList);
    TEST_CONSTEXPR(testFreeSwap);

    TEST_CONSTEXPR(testConvertToView);
    TEST_CONSTEXPR(testViewCtor);
    TEST_CONSTEXPR(testViewCountCtor);
    TEST_CONSTEXPR(testConvertPointerView);
    TEST_CONSTEXPR(testBoolArray);
    TEST_CONSTEXPR(testInsertRangeIteratorView);
    TEST_CONSTEXPR(testInsertRangeIteratorPosition);

    TEST_CONSTEXPR_TEMPLATE(testAppendAliased, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testAppendAliased, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testAppendAliased, NoDefaultObject);
    TEST_CONSTEXPR_TEMPLATE(testAppendAliased, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testInsertAliased, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testInsertAliased, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testInsertAliased, NoDefaultObject);
    TEST_CONSTEXPR_TEMPLATE(testInsertAliased, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testInsertAliasedGrowth, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testInsertAliasedGrowth, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testInsertAliasedGrowth, NoDefaultObject);
    TEST_CONSTEXPR_TEMPLATE(testInsertAliasedGrowth, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testInsertRangeAliased, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testInsertRangeAliased, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testInsertRangeAliased, NoDefaultObject);
    TEST_CONSTEXPR_TEMPLATE(testInsertRangeAliased, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testInsertRangeAliasedInPlace, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testInsertRangeAliasedInPlace, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testInsertRangeAliasedInPlace, NoDefaultObject);
    TEST_CONSTEXPR_TEMPLATE(testInsertRangeAliasedInPlace, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testAssignAliased, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testAssignAliased, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testAssignAliased, NoDefaultObject);
    TEST_CONSTEXPR_TEMPLATE(testAssignAliased, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testInsertInPlace, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testInsertInPlace, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testInsertInPlace, MoveOnlyObject);
    TEST_CONSTEXPR_TEMPLATE(testInsertInPlace, NoDefaultObject);
    TEST_CONSTEXPR_TEMPLATE(testInsertInPlace, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testInsertRangeInPlace, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testInsertRangeInPlace, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testInsertRangeInPlace, NoDefaultObject);
    TEST_CONSTEXPR_TEMPLATE(testInsertRangeInPlace, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testAssignInPlace, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testAssignInPlace, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testAssignInPlace, NoDefaultObject);
    TEST_CONSTEXPR_TEMPLATE(testAssignInPlace, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testCopyAssignInPlace, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testCopyAssignInPlace, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testCopyAssignInPlace, NoDefaultObject);
    TEST_CONSTEXPR_TEMPLATE(testCopyAssignInPlace, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testAssignExactCapacity, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testAssignExactCapacity, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testAssignExactCapacity, NoDefaultObject);
    TEST_CONSTEXPR_TEMPLATE(testAssignExactCapacity, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testResizeInPlace, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testResizeInPlace, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testResizeInPlace, NoDefaultObject);
    TEST_CONSTEXPR_TEMPLATE(testResizeInPlace, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testInsertRangeLargeGrowth, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testInsertRangeLargeGrowth, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testInsertRangeLargeGrowth, NoDefaultObject);
    TEST_CONSTEXPR_TEMPLATE(testInsertRangeLargeGrowth, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testInsertRangeViewEdge, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testInsertRangeViewEdge, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testInsertRangeViewEdge, NoDefaultObject);
    TEST_CONSTEXPR_TEMPLATE(testInsertRangeViewEdge, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testAppendEdge, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testAppendEdge, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testAppendEdge, NoDefaultObject);
    TEST_CONSTEXPR_TEMPLATE(testAppendEdge, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testCopyAssignSelf, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testCopyAssignSelf, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testCopyAssignSelf, NoDefaultObject);
    TEST_CONSTEXPR_TEMPLATE(testCopyAssignSelf, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testMoveAssignSelf, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testMoveAssignSelf, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testMoveAssignSelf, MoveOnlyObject);
    TEST_CONSTEXPR_TEMPLATE(testMoveAssignSelf, NoDefaultObject);
    TEST_CONSTEXPR_TEMPLATE(testMoveAssignSelf, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testMoveIterator, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testMoveIterator, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testMoveIterator, MoveOnlyObject);
    TEST_CONSTEXPR_TEMPLATE(testMoveIterator, NoDefaultObject);
    TEST_CONSTEXPR_TEMPLATE(testMoveIterator, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testSingleElementRangeKeepsSource, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testSingleElementRangeKeepsSource, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testSingleElementRangeKeepsSource, NoDefaultObject);
    TEST_CONSTEXPR_TEMPLATE(testSingleElementRangeKeepsSource, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testMovedFromReuse, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testMovedFromReuse, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testMovedFromReuse, MoveOnlyObject);
    TEST_CONSTEXPR_TEMPLATE(testMovedFromReuse, NoDefaultObject);
    TEST_CONSTEXPR_TEMPLATE(testMovedFromReuse, OveralignedObject);

    TEST_CONSTEXPR_TEMPLATE(testCopyEmpty, mini::int32*);
    TEST_CONSTEXPR_TEMPLATE(testCopyEmpty, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testCopyEmpty, NoDefaultObject);
    TEST_CONSTEXPR_TEMPLATE(testCopyEmpty, OveralignedObject);

    TEST_CONSTEXPR(testPopBackEmpty);
    TEST_CONSTEXPR(testPopBackOverflow);
    TEST_CONSTEXPR(testPopBackCountEdge);

    TEST_CONSTEXPR(testRemoveRangeBoundary);
    TEST_CONSTEXPR(testRemoveRangeEmptyEnds);
    TEST_CONSTEXPR(testValidWithInvalid);

    TEST_CONSTEXPR(testResizeDefault);
    TEST_CONSTEXPR(testResizeSame);
    TEST_CONSTEXPR(testResizeMoveOnly);
    TEST_CONSTEXPR(testReserveSmaller);
    TEST_CONSTEXPR(testReserveCurrentCapacity);
    TEST_CONSTEXPR(testShrinkEmpty);
    TEST_CONSTEXPR(testClearCapacity);

    TEST_CONSTEXPR(testViewCountCtorOverflow);
    TEST_CONSTEXPR(testEmptySourceCtor);

    TEST_FUNCTION(testLifetimePush);
    TEST_FUNCTION(testLifetimeBalance);
    TEST_FUNCTION(testLifetimeGrowth);
    TEST_FUNCTION(testLifetimeRange);
    TEST_FUNCTION(testCountingAlloc);
    TEST_FUNCTION(testCountingAllocBuffer);

    return 0;
}
