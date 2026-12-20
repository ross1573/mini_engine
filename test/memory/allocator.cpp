import mini.test;

using mini::AllocationResult;
using mini::Allocator;
using mini::rebind;
using mini::UnboundAllocator;

struct RebindTag { };

template <typename T>
struct StatefulAlloc : Allocator<T> {
    mini::int32 id = 0;
};

template <typename U>
constexpr StatefulAlloc<U> rebind([[maybe_unused]] Allocator<RebindTag> const& alloc)
{
    return StatefulAlloc<U>{{}, 42};
}

constexpr mini::int32 testAllocate()
{
    constexpr mini::size_t size = 16;

    Allocator<mini::int32> const alloc;
    AllocationResult<mini::int32> result = alloc.allocate(size);
    AllocationResult<mini::int32> other = alloc.allocate(1);
    TEST_ENSURE(result.pointer != nullptr);
    TEST_ENSURE(result.capacity == size);
    TEST_ENSURE(other.pointer != nullptr);
    TEST_ENSURE(other.pointer != result.pointer);

    for (mini::size_t i = 0; i < size; ++i) {
        mini::memory::constructAt(result.pointer + i, static_cast<mini::int32>(i * 2));
    }

    mini::int32 sum = 0;
    for (mini::size_t i = 0; i < size; ++i) {
        sum += result.pointer[i];
    }
    TEST_ENSURE(sum == 240);

    alloc.deallocate(result.pointer, result.capacity);
    alloc.deallocate(other.pointer, other.capacity);

    return 0;
}

mini::int32 testAllocateAlign()
{
    Allocator<mini::int32> const intAlloc;
    AllocationResult<mini::int32> intResult = intAlloc.allocate(16);
    TEST_ENSURE(reinterpret_cast<mini::size_t>(intResult.pointer) % alignof(mini::int32) == 0);

    Allocator<CopyableObject> const objectAlloc;
    AllocationResult<CopyableObject> objectResult = objectAlloc.allocate(4);
    TEST_ENSURE(reinterpret_cast<mini::size_t>(objectResult.pointer) % alignof(CopyableObject) == 0);

    Allocator<OveralignedObject> const overalignedAlloc;
    AllocationResult<OveralignedObject> overalignedResult = overalignedAlloc.allocate(3);
    TEST_ENSURE(reinterpret_cast<mini::size_t>(overalignedResult.pointer) % alignof(OveralignedObject) == 0);

    return 0;
}

constexpr mini::int32 testAllocateObject()
{
    TestCounter counter;

    Allocator<CopyableObject> alloc;
    AllocationResult<CopyableObject> result = alloc.allocate(4);
    TEST_ENSURE(result.pointer != nullptr);
    TEST_ENSURE(result.capacity == 4);
    TEST_ENSURE(counter.construct() == 0);

    for (mini::size_t i = 0; i < result.capacity; ++i) {
        mini::memory::constructAt(result.pointer + i, static_cast<mini::int32>(i), &counter);
    }
    TEST_ENSURE(counter.construct() == 4);
    TEST_ENSURE(result.pointer[0].value() == 0);
    TEST_ENSURE(result.pointer[3].value() == 3);

    for (mini::size_t i = 0; i < result.capacity; ++i) {
        mini::memory::destructAt(result.pointer + i);
    }
    TEST_ENSURE(counter.destruct() == 4);

    alloc.deallocate(result.pointer, result.capacity);

    return 0;
}

mini::int32 testAllocateOveraligned()
{
    Allocator<OveralignedObject> alloc;
    AllocationResult<OveralignedObject> results[4] = {
        alloc.allocate(1),
        alloc.allocate(2),
        alloc.allocate(3),
        alloc.allocate(4),
    };

    for (AllocationResult<OveralignedObject> const& result : results) {
        TEST_ENSURE(result.pointer != nullptr);
        TEST_ENSURE(reinterpret_cast<mini::size_t>(result.pointer) % alignof(OveralignedObject) == 0);
    }

    for (AllocationResult<OveralignedObject> const& result : results) {
        alloc.deallocate(result.pointer, result.capacity);
    }

    return 0;
}

constexpr mini::int32 testAllocateOveralignedObject()
{
    TestCounter counter;

    Allocator<OveralignedObject> const alloc;
    AllocationResult<OveralignedObject> result = alloc.allocate(3);
    TEST_ENSURE(result.pointer != nullptr);
    TEST_ENSURE(result.capacity == 3);

    for (mini::size_t i = 0; i < result.capacity; ++i) {
        mini::memory::constructAt(result.pointer + i, static_cast<mini::int32>(i + 5), &counter);
    }
    TEST_ENSURE(counter.construct() == 3);
    TEST_ENSURE(result.pointer[0].value() == 5);
    TEST_ENSURE(result.pointer[2].value() == 7);

    for (mini::size_t i = 0; i < result.capacity; ++i) {
        mini::memory::destructAt(result.pointer + i);
    }
    TEST_ENSURE(counter.destruct() == 3);

    alloc.deallocate(result.pointer, result.capacity);

    return 0;
}

constexpr mini::int32 testAllocateZero()
{
    Allocator<mini::int32> const alloc;
    AllocationResult<mini::int32> result = alloc.allocate(0);
    TEST_ENSURE(result.capacity == 0);
    alloc.deallocate(result.pointer, result.capacity);

    Allocator<OveralignedObject> const overaligned;
    AllocationResult<OveralignedObject> aligned = overaligned.allocate(0);
    TEST_ENSURE(aligned.capacity == 0);
    overaligned.deallocate(aligned.pointer, aligned.capacity);

    return 0;
}

constexpr mini::int32 testRebindAllocator()
{
    TestCounter counter;

    Allocator<CopyableObject> rebounds[] = {
        rebind<CopyableObject>(Allocator<mini::int32>{}),
        rebind<CopyableObject>(UnboundAllocator{}),
        rebind<CopyableObject>(Allocator<CopyableObject>{}),
    };

    for (Allocator<CopyableObject> const& rebound : rebounds) {
        AllocationResult<CopyableObject> result = rebound.allocate(1);

        mini::memory::constructAt(result.pointer, 4, &counter);
        TEST_ENSURE(*result.pointer == CopyableObject(4, &counter));

        mini::memory::destructAt(result.pointer);
        rebound.deallocate(result.pointer, result.capacity);
    }

    return 0;
}

constexpr mini::int32 testRebindOverride()
{
    auto&& rebound = rebind<mini::int32>(Allocator<RebindTag>{});
    TEST_ENSURE(rebound.id == 42);

    return 0;
}

constexpr mini::int32 testEqual()
{
    TEST_ENSURE(Allocator<mini::int32>{} == Allocator<mini::int32>{});
    TEST_ENSURE(Allocator<CopyableObject>{} == Allocator<mini::int32>{});
    TEST_ENSURE(UnboundAllocator{} == UnboundAllocator{});

    return 0;
}

constexpr mini::int32 testInterchangeable()
{
    Allocator<mini::int32> const alloc;
    Allocator<mini::int32> const other = rebind<mini::int32>(Allocator<CopyableObject>{});
    Allocator<mini::int32> const unbound = rebind<mini::int32>(UnboundAllocator{});

    AllocationResult<mini::int32> first = alloc.allocate(3);
    AllocationResult<mini::int32> second = other.allocate(5);
    mini::memory::constructAt(first.pointer, 1);
    mini::memory::constructAt(second.pointer, 2);
    TEST_ENSURE(*first.pointer == 1);
    TEST_ENSURE(*second.pointer == 2);

    other.deallocate(first.pointer, first.capacity);
    unbound.deallocate(second.pointer, second.capacity);

    return 0;
}

constexpr mini::int32 testDeallocateNull()
{
    Allocator<mini::int32> const alloc;
    alloc.deallocate(nullptr, 0);

    Allocator<OveralignedObject>{}.deallocate(nullptr, 0);

    return 0;
}

int main()
{
    TEST_CONSTEXPR(testAllocate);
    TEST_FUNCTION(testAllocateAlign);
    TEST_CONSTEXPR(testAllocateObject);
    TEST_FUNCTION(testAllocateOveraligned);
    TEST_CONSTEXPR(testAllocateOveralignedObject);
    TEST_CONSTEXPR(testAllocateZero);

    TEST_CONSTEXPR(testRebindAllocator);
    TEST_CONSTEXPR(testRebindOverride);

    TEST_CONSTEXPR(testEqual);
    TEST_CONSTEXPR(testInterchangeable);
    TEST_CONSTEXPR(testDeallocateNull);

    return 0;
}
