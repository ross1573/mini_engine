import mini.test;

using mini::DefaultDeleter;

#if MSVC
#  undef TEST_CONSTEXPR
#  define TEST_CONSTEXPR(func) TEST_FUNCTION(func)
#endif

struct Base {
    mini::int32 value = 1;

    constexpr virtual ~Base() = default;
};

struct Derived : Base {
    CopyableObject member;

    constexpr explicit Derived(TestCounter* counter)
        : member(4, counter)
    {
    }
};

constexpr mini::int32 testDefaultDeleter()
{
    TestCounter counter;

    DefaultDeleter<CopyableObject> deleter;
    deleter(new CopyableObject(1, &counter));
    deleter(nullptr);

    DefaultDeleter<CopyableObject> copied = deleter;
    copied(new CopyableObject(2, &counter));

    TEST_ENSURE(counter.ctor == 2 && counter.dtor == 2);

    return 0;
}

constexpr mini::int32 testDefaultDeleterNull()
{
    DefaultDeleter<CopyableObject> deleter;
    deleter(static_cast<CopyableObject*>(nullptr));

    DefaultDeleter<Base> baseDeleter;
    baseDeleter(static_cast<Base*>(nullptr));
    baseDeleter(static_cast<Derived*>(nullptr));

    DefaultDeleter<CopyableObject const> constDeleter;
    constDeleter(static_cast<CopyableObject const*>(nullptr));

    DefaultDeleter<OveralignedObject> overalignedDeleter;
    overalignedDeleter(static_cast<OveralignedObject*>(nullptr));

    return 0;
}

constexpr mini::int32 testDefaultDeleterPolymorphic()
{
    TestCounter counter;

    DefaultDeleter<Base> deleter;
    deleter(new Derived(&counter));
    deleter(new Base());

    TEST_ENSURE(counter.ctor == 1 && counter.dtor == 1);

    return 0;
}

constexpr mini::int32 testDefaultDeleterConvert()
{
    TestCounter counter;

    DefaultDeleter<Derived> derivedDeleter;
    DefaultDeleter<Base> converted = derivedDeleter;
    converted(new Derived(&counter));

    DefaultDeleter<CopyableObject const> constDeleter = DefaultDeleter<CopyableObject>{};
    constDeleter(new CopyableObject const(1, &counter));

    TEST_ENSURE(counter.ctor == 2 && counter.dtor == 2);

    return 0;
}

constexpr mini::int32 testDefaultDeleterQualified()
{
    TestCounter counter;

    DefaultDeleter<CopyableObject const> constDeleter;
    constDeleter(new CopyableObject const(1, &counter));

    DefaultDeleter<OveralignedObject> overalignedDeleter;
    overalignedDeleter(new OveralignedObject(2, &counter));

    TEST_ENSURE(counter.ctor == 2 && counter.dtor == 2);

    return 0;
}

int main()
{
    TEST_CONSTEXPR(testDefaultDeleter);
    TEST_CONSTEXPR(testDefaultDeleterNull);
    TEST_CONSTEXPR(testDefaultDeleterPolymorphic);
    TEST_CONSTEXPR(testDefaultDeleterConvert);
    TEST_CONSTEXPR(testDefaultDeleterQualified);

    return 0;
}
