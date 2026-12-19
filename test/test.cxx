export module mini.test;

export import mini.core;
export import :log;

using namespace mini;

export struct TEST_API TrivialObject {
public:
    int32 x;
    int32 y;

    [[nodiscard]] constexpr bool operator==(TrivialObject const& other) const noexcept
    {
        return x == other.x && y == other.y;
    }
};

export struct TestCounter {
public:
    size_t ctor = 0;
    size_t dtor = 0;
    size_t copyCtor = 0;
    size_t moveCtor = 0;
    size_t copyAssign = 0;
    size_t moveAssign = 0;
    size_t alive = 0;

public:
    constexpr TestCounter() = default;
    constexpr ~TestCounter() { ASSERT(alive == 0, "{} objects undestroyed", alive); }

    constexpr void reset() noexcept
    {
        ctor = 0;
        dtor = 0;
        copyCtor = 0;
        moveCtor = 0;
        copyAssign = 0;
        moveAssign = 0;
    }

    TestCounter(TestCounter const&) = delete;
    TestCounter& operator=(TestCounter const&) = delete;
};

export struct AllocCounter {
public:
    size_t allocated = 0;

public:
    constexpr AllocCounter() = default;
    constexpr ~AllocCounter() { ASSERT(allocated == 0, "{} allocations not freed", allocated); }

    constexpr void reset() { allocated = 0; }

    AllocCounter(AllocCounter const&) = delete;
    AllocCounter& operator=(AllocCounter const&) = delete;
};

export template <typename T>
struct TestAllocator {
public:
    typedef T Value;
    typedef T* Pointer;
    typedef T const* ConstPointer;

private:
    AllocCounter* m_counter;

public:
    constexpr explicit TestAllocator(AllocCounter* counter) noexcept
        : m_counter(counter)
    {
        ASSERT(counter != nullptr, "test allocator requires counter object");
    }

    [[nodiscard]] constexpr AllocCounter* counter() const noexcept { return m_counter; }

    constexpr AllocationResult<T> allocate(size_t size) const noexcept;
    constexpr void deallocate(Pointer ptr, size_t size) const noexcept;
};

template <typename T>
constexpr AllocationResult<T> TestAllocator<T>::allocate(size_t size) const noexcept
{
    ++m_counter->allocated;
    return Allocator<T>{}.allocate(size);
}

template <typename T>
constexpr void TestAllocator<T>::deallocate(Pointer ptr, size_t size) const noexcept
{
    --m_counter->allocated;
    Allocator<T>{}.deallocate(ptr, size);
}

export template <typename T, typename U>
constexpr bool operator==(TestAllocator<T> const& lhs, TestAllocator<U> const& rhs) noexcept
{
    return lhs.counter() == rhs.counter();
}

export template <typename U, typename T>
constexpr TestAllocator<U> rebind(TestAllocator<T> const& alloc) noexcept
{
    return TestAllocator<U>(alloc.counter());
}

export struct TestObjectPolicy {
    bool copyable = true;
    bool defaultConstructible = true;
    size_t alignment = alignof(void*);
};

export template <TestObjectPolicy PolicyT>
struct TestObject;

template <typename T>
struct TestObjectTImpl : false_t { };

template <TestObjectPolicy PolicyT>
struct TestObjectTImpl<TestObject<PolicyT>> : true_t { };

export template <typename T>
concept TestObjectT = TestObjectTImpl<T>::value;

export using CopyableObject = TestObject<TestObjectPolicy{}>;
export using MoveOnlyObject = TestObject<TestObjectPolicy{.copyable = false}>;
export using NoDefaultObject = TestObject<TestObjectPolicy{.defaultConstructible = false}>;
export using OveralignedObject = TestObject<TestObjectPolicy{.alignment = 64}>;

template <TestObjectPolicy PolicyT>
struct alignas(PolicyT.alignment) TestObject {
public:
private:
    TestObject const* m_self;
    TestCounter* m_counter;
    int32* m_resource;

public:
    constexpr TestObject()
        requires(PolicyT.defaultConstructible); // NOLINT
    constexpr explicit TestObject(TestCounter* counter)
        requires(PolicyT.defaultConstructible); // NOLINT
    constexpr TestObject(TestObject const& other)
        requires(PolicyT.copyable); // NOLINT
    constexpr TestObject(TestObject&& other) noexcept;
    constexpr explicit TestObject(int32 value);
    constexpr TestObject(int32 value, TestCounter* counter);
    constexpr ~TestObject();

    [[nodiscard]] constexpr int32 value() const;
    [[nodiscard]] constexpr int32* resource() const noexcept { return m_resource; }

    constexpr TestObject& operator=(TestObject const& other)
        requires(PolicyT.copyable); // NOLINT
    constexpr TestObject& operator=(TestObject&& other) noexcept;

private:
    constexpr int32* release();
    constexpr void verifyLifetime() const;
};

template <TestObjectPolicy PolicyT>
constexpr TestObject<PolicyT>::TestObject()
    requires(PolicyT.defaultConstructible) // NOLINT
    : TestObject(0, nullptr)
{
}

template <TestObjectPolicy PolicyT>
constexpr TestObject<PolicyT>::TestObject(TestCounter* counter)
    requires(PolicyT.defaultConstructible) // NOLINT
    : TestObject(0, counter)
{
}

template <TestObjectPolicy PolicyT>
constexpr TestObject<PolicyT>::TestObject(int32 value)
    : TestObject(value, nullptr)
{
}

template <TestObjectPolicy PolicyT>
constexpr TestObject<PolicyT>::TestObject(int32 value, TestCounter* counter)
    : m_self(this)
    , m_counter(counter)
    , m_resource(new int32(value))
{
    if (m_counter != nullptr) {
        ++m_counter->ctor;
        ++m_counter->alive;
    }
}

template <TestObjectPolicy PolicyT>
constexpr TestObject<PolicyT>::TestObject(TestObject const& other)
    requires(PolicyT.copyable) // NOLINT
    : m_self(this)
    , m_counter(other.m_counter)
    , m_resource(new int32(other.value()))
{
    if (m_counter != nullptr) {
        ++m_counter->copyCtor;
        ++m_counter->alive;
    }
}

template <TestObjectPolicy PolicyT>
constexpr TestObject<PolicyT>::TestObject(TestObject&& other) noexcept
    : m_self(this)
    , m_counter(other.m_counter)
    , m_resource(other.release())
{
    if (m_counter != nullptr) {
        ++m_counter->moveCtor;
        ++m_counter->alive;
    }
}

template <TestObjectPolicy PolicyT>
constexpr TestObject<PolicyT>::~TestObject()
{
    verifyLifetime();

    delete m_resource;
    m_self = nullptr;
    m_resource = nullptr;

    if (m_counter != nullptr) {
        ++m_counter->dtor;
        --m_counter->alive;
        m_counter = nullptr;
    }
}

template <TestObjectPolicy PolicyT>
constexpr int32 TestObject<PolicyT>::value() const
{
    verifyLifetime();
    ASSERT(m_resource != nullptr, "read of moved-from object");
    return *m_resource;
}

template <TestObjectPolicy PolicyT>
constexpr int32* TestObject<PolicyT>::release()
{
    verifyLifetime();
    ASSERT(m_resource != nullptr, "release of moved-from object");
    return exchange(m_resource, nullptr);
}

template <TestObjectPolicy PolicyT>
constexpr void TestObject<PolicyT>::verifyLifetime() const
{
    // constant evaluation will reject access outside an object's lifetime
    if !consteval {
        ASSERT(m_self == this, "object accessed outside of its lifetime");
    }
}

template <TestObjectPolicy PolicyT>
constexpr TestObject<PolicyT>& TestObject<PolicyT>::operator=(TestObject const& other)
    requires(PolicyT.copyable) // NOLINT
{
    verifyLifetime();

    if (this != mini::addressof(other)) {
        int32 copied = other.value();
        delete m_resource;
        m_resource = new int32(copied);
    }

    if (m_counter != nullptr) {
        ++m_counter->copyAssign;
    }

    return *this;
}

template <TestObjectPolicy PolicyT>
constexpr TestObject<PolicyT>& TestObject<PolicyT>::operator=(TestObject&& other) noexcept
{
    verifyLifetime();

    if (this != mini::addressof(other)) {
        int32* released = other.release();
        delete m_resource;
        m_resource = released;
    }

    if (m_counter != nullptr) {
        ++m_counter->moveAssign;
    }

    return *this;
}

export template <TestObjectPolicy PolicyT>
constexpr bool operator==(TestObject<PolicyT> const& lhs, TestObject<PolicyT> const& rhs) noexcept
{
    return lhs.value() == rhs.value();
}

export template <typename T>
constexpr RemoveReferenceT<T>& makeLvalueReference(T&& value)
{
    return static_cast<RemoveReferenceT<T>&>(value);
}

export template <typename T>
constexpr RemoveReferenceT<T>&& makeRvalueReference(T&& value)
{
    return static_cast<RemoveReferenceT<T>&&>(value);
}

TEST_API inline int32 testPointerPool[256] = {};

export template <typename T>
constexpr T makeObject(int32 value)
{
    if constexpr (PointerT<T>) {
        return &testPointerPool[value];
    } else if constexpr (SameAsT<T, TrivialObject>) {
        return TrivialObject{.x = value, .y = value};
    } else {
        return T(value);
    }
}

export template <typename T>
constexpr T makeObject(int32 value, TestCounter* counter)
{
    if constexpr (TestObjectT<T>) {
        return T(value, counter);
    } else {
        return makeObject<T>(value);
    }
}
