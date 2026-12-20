export module mini.test;

export import mini.core;
export import :log;

using namespace mini;

export struct TEST_API ValidatableObject {
public:
    bool validFlag = true;

public:
    [[nodiscard]] constexpr bool valid() const noexcept { return validFlag; }
};

export struct TEST_API TrivialObject {
public:
    int32 x;
    int32 y;
};

export constexpr bool operator==(TrivialObject const& lhs, TrivialObject const& rhs) noexcept
{
    return lhs.x == rhs.x && lhs.y == rhs.y;
}

export struct TEST_API TestPolicy {
    bool copyable = true;
    bool defaultConstructible = true;
    size_t alignment = alignof(void*);
};

export struct TEST_API TestCounter {
private:
    size_t m_alive = 0;
    size_t m_construct = 0;
    size_t m_destruct = 0;
    size_t m_copyConstruct = 0;
    size_t m_moveConstruct = 0;
    size_t m_copyAssign = 0;
    size_t m_moveAssign = 0;

    template <TestPolicy PolicyT>
    friend class TestObject;

public:
    constexpr TestCounter() noexcept = default;
    constexpr ~TestCounter() noexcept { ASSERT(m_alive == 0, "{} objects undestroyed", m_alive); }

    constexpr void reset() noexcept
    {
        m_construct = 0;
        m_destruct = 0;
        m_copyConstruct = 0;
        m_moveConstruct = 0;
        m_copyAssign = 0;
        m_moveAssign = 0;
    }

    [[nodiscard]] constexpr size_t alive() const noexcept { return m_alive; }
    [[nodiscard]] constexpr size_t construct() const noexcept { return m_construct; }
    [[nodiscard]] constexpr size_t destruct() const noexcept { return m_destruct; }
    [[nodiscard]] constexpr size_t copyConstruct() const noexcept { return m_copyConstruct; }
    [[nodiscard]] constexpr size_t moveConstruct() const noexcept { return m_moveConstruct; }
    [[nodiscard]] constexpr size_t copyAssign() const noexcept { return m_copyAssign; }
    [[nodiscard]] constexpr size_t moveAssign() const noexcept { return m_moveAssign; }

    TestCounter(TestCounter const&) = delete;
    TestCounter& operator=(TestCounter const&) = delete;
};

export struct TEST_API AllocCounter {
private:
    size_t m_allocated = 0;

    template <typename T>
    friend class TestAllocator;

public:
    constexpr AllocCounter() noexcept = default;
    constexpr ~AllocCounter() noexcept { ASSERT(m_allocated == 0, "{} allocations not freed", m_allocated); }

    constexpr void reset() noexcept { m_allocated = 0; }

    [[nodiscard]] constexpr size_t allocated() const noexcept { return m_allocated; }

    AllocCounter(AllocCounter const&) = delete;
    AllocCounter& operator=(AllocCounter const&) = delete;
};

export struct TEST_API DeleteCounter {
private:
    size_t m_deleted = 0;

    template <typename T>
    friend class TestDeleter;

public:
    constexpr DeleteCounter() noexcept = default;

    constexpr void reset() noexcept { m_deleted = 0; }

    [[nodiscard]] constexpr size_t deleted() const noexcept { return m_deleted; }

    DeleteCounter(AllocCounter const&) = delete;
    DeleteCounter& operator=(AllocCounter const&) = delete;
};

export template <typename T>
class TestAllocator {
public:
    typedef T Value;
    typedef T* Pointer;
    typedef T const* ConstPointer;

private:
    AllocCounter* m_counter;

public:
    constexpr explicit TestAllocator(AllocCounter* counter) noexcept;

    constexpr AllocationResult<T> allocate(size_t size) const noexcept;
    constexpr void deallocate(Pointer ptr, size_t size) const noexcept;

    [[nodiscard]] constexpr AllocCounter* counter() const noexcept { return m_counter; }
};

template <typename T>
constexpr TestAllocator<T>::TestAllocator(AllocCounter* counter) noexcept
    : m_counter(counter)
{
    ASSERT(counter != nullptr, "test allocator requires counter object");
}

template <typename T>
constexpr AllocationResult<T> TestAllocator<T>::allocate(size_t size) const noexcept
{
    ++m_counter->m_allocated;
    return Allocator<T>{}.allocate(size);
}

template <typename T>
constexpr void TestAllocator<T>::deallocate(Pointer ptr, size_t size) const noexcept
{
    --m_counter->m_allocated;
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

export template <typename T>
class TestDeleter {
private:
    DeleteCounter* m_counter;

public:
    constexpr explicit TestDeleter(DeleteCounter* counter) noexcept;

    [[nodiscard]] constexpr DeleteCounter* counter() const noexcept { return m_counter; }

    constexpr void operator()(T* ptr) noexcept;
};

template <typename T>
constexpr TestDeleter<T>::TestDeleter(DeleteCounter* counter) noexcept
    : m_counter(counter)
{
    ASSERT(counter != nullptr, "test deleter requires counter object");
}

template <typename T>
constexpr void TestDeleter<T>::operator()(T* ptr) noexcept
{
    ++m_counter->m_deleted;
    delete ptr;
}

export template <TestPolicy PolicyT>
class TestObject;

template <typename T>
struct TestObjectTImpl : false_t { };

template <TestPolicy PolicyT>
struct TestObjectTImpl<TestObject<PolicyT>> : true_t { };

export template <typename T>
concept TestObjectT = TestObjectTImpl<T>::value;

export using CopyableObject = TestObject<TestPolicy{}>;
export using MoveOnlyObject = TestObject<TestPolicy{.copyable = false}>;
export using NoDefaultObject = TestObject<TestPolicy{.defaultConstructible = false}>;
export using OveralignedObject = TestObject<TestPolicy{.alignment = 64}>;

template <TestPolicy PolicyT>
class alignas(PolicyT.alignment) TestObject {
private:
    TestObject const* m_self;
    TestCounter* m_counter;
    int32* m_resource;

public:
    // NOLINTBEGIN(readability-redundant-parentheses)
    constexpr TestObject()
        requires(PolicyT.defaultConstructible);
    constexpr TestObject(TestObject const& other)
        requires(PolicyT.copyable);
    // NOLINTEND(readability-redundant-parentheses)
    constexpr TestObject(TestObject&& other) noexcept;
    constexpr explicit TestObject(int32 value);
    constexpr explicit TestObject(TestCounter* counter);
    constexpr TestObject(int32 value, TestCounter* counter);
    constexpr ~TestObject();

    [[nodiscard]] constexpr int32 value() const noexcept;
    [[nodiscard]] constexpr int32* resource() const noexcept { return m_resource; }

    constexpr TestObject& operator=(TestObject const& other)
        requires(PolicyT.copyable); // NOLINT
    constexpr TestObject& operator=(TestObject&& other) noexcept;

private:
    constexpr int32* release() noexcept;
    constexpr void verifyLifetime() const noexcept;
};

// NOLINTBEGIN(readability-redundant-parentheses)
template <TestPolicy PolicyT>
constexpr TestObject<PolicyT>::TestObject()
    requires(PolicyT.defaultConstructible)
    : TestObject(0, nullptr)
{
}

template <TestPolicy PolicyT>
constexpr TestObject<PolicyT>::TestObject(TestObject const& other)
    requires(PolicyT.copyable) // NOLINT
    : m_self(this)
    , m_counter(other.m_counter)
    , m_resource(new int32(other.value()))
{
    if (m_counter != nullptr) {
        ++m_counter->m_copyConstruct;
        ++m_counter->m_alive;
    }
}
// NOLINTEND(readability-redundant-parentheses)

template <TestPolicy PolicyT>
constexpr TestObject<PolicyT>::TestObject(int32 value)
    : TestObject(value, nullptr)
{
}

template <TestPolicy PolicyT>
constexpr TestObject<PolicyT>::TestObject(TestCounter* counter)
    : TestObject(0, counter)
{
}

template <TestPolicy PolicyT>
constexpr TestObject<PolicyT>::TestObject(int32 value, TestCounter* counter)
    : m_self(this)
    , m_counter(counter)
    , m_resource(new int32(value))
{
    if (m_counter != nullptr) {
        ++m_counter->m_construct;
        ++m_counter->m_alive;
    }
}

template <TestPolicy PolicyT>
constexpr TestObject<PolicyT>::TestObject(TestObject&& other) noexcept
    : m_self(this)
    , m_counter(other.m_counter)
    , m_resource(other.release())
{
    if (m_counter != nullptr) {
        ++m_counter->m_moveConstruct;
        ++m_counter->m_alive;
    }
}

template <TestPolicy PolicyT>
constexpr TestObject<PolicyT>::~TestObject()
{
    verifyLifetime();

    delete m_resource;
    m_self = nullptr;
    m_resource = nullptr;

    if (m_counter != nullptr) {
        ++m_counter->m_destruct;
        --m_counter->m_alive;
        m_counter = nullptr;
    }
}

template <TestPolicy PolicyT>
constexpr int32 TestObject<PolicyT>::value() const noexcept
{
    verifyLifetime();
    ASSERT(m_resource != nullptr, "read of moved-from object");
    return *m_resource;
}

template <TestPolicy PolicyT>
constexpr int32* TestObject<PolicyT>::release() noexcept
{
    verifyLifetime();
    ASSERT(m_resource != nullptr, "release of moved-from object");
    return exchange(m_resource, nullptr);
}

template <TestPolicy PolicyT>
constexpr void TestObject<PolicyT>::verifyLifetime() const noexcept
{
    // constant evaluation will reject access outside an object's lifetime
    if !consteval {
        ASSERT(m_self == this, "object accessed outside of its lifetime");
    }
}

template <TestPolicy PolicyT>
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
        ++m_counter->m_copyAssign;
    }

    return *this;
}

template <TestPolicy PolicyT>
constexpr TestObject<PolicyT>& TestObject<PolicyT>::operator=(TestObject&& other) noexcept
{
    verifyLifetime();

    if (this != mini::addressof(other)) {
        int32* released = other.release();
        delete m_resource;
        m_resource = released;
    }

    if (m_counter != nullptr) {
        ++m_counter->m_moveAssign;
    }

    return *this;
}

export template <TestPolicy PolicyT>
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
