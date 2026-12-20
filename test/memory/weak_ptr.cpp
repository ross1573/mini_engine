import mini.test;

using mini::makeShared;
using mini::SharedPtr;
using mini::WeakPtr;

struct Base {
    mini::int32 value = 1;

    virtual ~Base() = default;
};

struct Derived : Base { };

struct Left {
    mini::int32 left = 3;
};

struct Right {
    mini::int32 right = 4;
};

struct Both // NOLINT
    : Left
    , Right { };

constexpr WeakPtr<CopyableObject> makeExpiredWeak(TestCounter* counter, AllocCounter* allocCounter)
{
    SharedPtr<CopyableObject> p(new CopyableObject(1, counter),
                                mini::DefaultDeleter<CopyableObject>{},
                                TestAllocator<CopyableObject>(allocCounter));
    return WeakPtr<CopyableObject>(p);
}

constexpr mini::int32 testSharedCtor()
{
    TestCounter counter;
    SharedPtr<CopyableObject> p = makeShared<CopyableObject>(1, &counter);
    WeakPtr<CopyableObject> w(p);
    TEST_ENSURE(w.ownerEquals(p));

    WeakPtr<CopyableObject> fromEmpty = SharedPtr<CopyableObject>();
    TEST_ENSURE(!fromEmpty.valid());
    TEST_ENSURE(fromEmpty.lock() == nullptr);
    TEST_ENSURE(fromEmpty.ownerEquals(WeakPtr<CopyableObject>()));

    SharedPtr<Derived> derived = makeShared<Derived>();
    WeakPtr<Base> fromDerived(derived);
    TEST_ENSURE(fromDerived.ownerEquals(derived));
    TEST_ENSURE(fromDerived.lock().get() == derived.get());

    return 0;
}

constexpr mini::int32 testCopyCtor()
{
    TestCounter counter;
    SharedPtr<CopyableObject> p = makeShared<CopyableObject>(1, &counter);
    WeakPtr<CopyableObject> w(p);

    WeakPtr<CopyableObject> copied(w);
    TEST_ENSURE(copied.ownerEquals(w));
    TEST_ENSURE(w.valid());

    return 0;
}

constexpr mini::int32 testMoveCtor()
{
    TestCounter counter;
    SharedPtr<CopyableObject> p = makeShared<CopyableObject>(1, &counter);
    WeakPtr<CopyableObject> w(p);
    WeakPtr<CopyableObject> w2(p);

    WeakPtr<CopyableObject> moved(mini::moveCast(w2));
    TEST_ENSURE(moved.ownerEquals(w));
    TEST_ENSURE(!w2.valid());

    return 0;
}

constexpr mini::int32 testConvertCtor()
{
    TestCounter counter;
    SharedPtr<CopyableObject> p = makeShared<CopyableObject>(1, &counter);
    WeakPtr<CopyableObject> w(p);
    WeakPtr<CopyableObject> w2(p);

    TEST_ENSURE(WeakPtr<CopyableObject const>(w).ownerEquals(w));
    TEST_ENSURE(WeakPtr<CopyableObject const>(mini::moveCast(w2)).ownerEquals(w));
    TEST_ENSURE(!w2.valid());

    SharedPtr<Derived> derived = makeShared<Derived>();
    WeakPtr<Derived> derivedWeak = derived;

    WeakPtr<Base> baseWeak = derivedWeak;
    TEST_ENSURE(baseWeak.ownerEquals(derived));
    TEST_ENSURE(baseWeak.lock()->value == 1);

    WeakPtr<Base> baseMoved(mini::moveCast(derivedWeak));
    TEST_ENSURE(baseMoved.ownerEquals(derived));
    TEST_ENSURE(!derivedWeak.valid());

    return 0;
}

constexpr mini::int32 testSharedAssign()
{
    TestCounter counter;
    SharedPtr<CopyableObject> p = makeShared<CopyableObject>(2, &counter);
    SharedPtr<CopyableObject> p2 = makeShared<CopyableObject>(3, &counter);

    WeakPtr<CopyableObject> w;
    w = p;
    TEST_ENSURE(w.ownerEquals(p));

    w = p2;
    TEST_ENSURE(w.ownerEquals(p2));
    TEST_ENSURE(!w.ownerEquals(p));

    SharedPtr<Derived> derived = makeShared<Derived>();
    WeakPtr<Base> baseWeak;
    baseWeak = derived;
    TEST_ENSURE(baseWeak.ownerEquals(derived));

    return 0;
}

constexpr mini::int32 testCopyAssign()
{
    TestCounter counter;
    SharedPtr<CopyableObject> p = makeShared<CopyableObject>(2, &counter);
    WeakPtr<CopyableObject> w = p;

    WeakPtr<CopyableObject> w2;
    w2 = w;
    TEST_ENSURE(w2.ownerEquals(p));
    TEST_ENSURE(w.ownerEquals(p));

    w2 = makeLvalueReference(w2);
    TEST_ENSURE(w2.ownerEquals(p));

    return 0;
}

constexpr mini::int32 testMoveAssign()
{
    TestCounter counter;
    SharedPtr<CopyableObject> p = makeShared<CopyableObject>(2, &counter);
    WeakPtr<CopyableObject> w = p;

    WeakPtr<CopyableObject> w2;
    w2 = mini::moveCast(w);
    TEST_ENSURE(w2.ownerEquals(p));
    TEST_ENSURE(!w.valid());

    WeakPtr<CopyableObject> empty;
    w2 = mini::moveCast(empty);
    TEST_ENSURE(!w2.valid());
    TEST_ENSURE(w2.ownerEquals(WeakPtr<CopyableObject>()));

    return 0;
}

constexpr mini::int32 testConvertAssign()
{
    TestCounter counter;
    SharedPtr<CopyableObject> p = makeShared<CopyableObject>(2, &counter);
    SharedPtr<CopyableObject> p2 = makeShared<CopyableObject>(3, &counter);
    WeakPtr<CopyableObject> w = p;
    WeakPtr<CopyableObject> w2 = p2;

    WeakPtr<CopyableObject const> constWeak;
    constWeak = w;
    TEST_ENSURE(constWeak.ownerEquals(p));

    constWeak = mini::moveCast(w2);
    TEST_ENSURE(constWeak.ownerEquals(p2));
    TEST_ENSURE(!w2.valid());

    constWeak = p;
    TEST_ENSURE(constWeak.ownerEquals(p));
    TEST_ENSURE(constWeak.lock()->value() == 2);

    return 0;
}

constexpr mini::int32 testLock()
{
    TestCounter counter;
    SharedPtr<CopyableObject> p = makeShared<CopyableObject>(1, &counter);
    WeakPtr<CopyableObject> w(p);

    TEST_ENSURE(w.lock().equals(p));
    TEST_ENSURE(w.lock()->value() == 1);
    {
        [[maybe_unused]] auto locked = w.lock();
    }
    TEST_ENSURE(p.valid());

    p.reset();
    TEST_ENSURE(w.lock() == nullptr);

    return 0;
}

constexpr mini::int32 testValid()
{
    TestCounter counter;
    SharedPtr<CopyableObject> p = makeShared<CopyableObject>(1, &counter);
    WeakPtr<CopyableObject> w(p);
    TEST_ENSURE(w.valid());

    p.reset();
    TEST_ENSURE(!w.valid());

    WeakPtr<CopyableObject> w2(w);
    TEST_ENSURE(!w2.valid());

    return 0;
}

constexpr mini::int32 testExpire()
{
    TestCounter counter;
    {
        WeakPtr<CopyableObject> w;
        {
            SharedPtr<CopyableObject> p = makeShared<CopyableObject>(1, &counter);
            w = p;
            TEST_ENSURE(w.valid());
            TEST_ENSURE(counter.destruct() == 0);
        }
        TEST_ENSURE(counter.destruct() == 1);
        TEST_ENSURE(!w.valid());
        TEST_ENSURE(w.lock() == nullptr);
    }
    TEST_ENSURE(counter.construct() == 1 && counter.destruct() == 1);

    return 0;
}

constexpr mini::int32 testExpireAllocator()
{
    TestCounter counter;
    AllocCounter allocCounter;
    {
        WeakPtr<CopyableObject> w;
        WeakPtr<CopyableObject> inplace;
        {
            TestAllocator<CopyableObject> alloc(&allocCounter);
            SharedPtr<CopyableObject> p(new CopyableObject(1, &counter), mini::DefaultDeleter<CopyableObject>{}, alloc);
            SharedPtr<CopyableObject> q = mini::allocateShared<CopyableObject>(alloc, 2, &counter);

            w = p;
            inplace = q;
            TEST_ENSURE(allocCounter.allocated() == 2);
        }
        TEST_ENSURE(!w.valid());
        TEST_ENSURE(!inplace.valid());
        TEST_ENSURE(w.lock() == nullptr);
        TEST_ENSURE(inplace.lock() == nullptr);
        TEST_ENSURE(counter.destruct() == 2);
        TEST_ENSURE(allocCounter.allocated() == 2);

        w.reset();
        TEST_ENSURE(allocCounter.allocated() == 1);
    }
    TEST_ENSURE(counter.construct() == 2 && counter.destruct() == 2);
    TEST_ENSURE(allocCounter.allocated() == 0);

    return 0;
}

constexpr mini::int32 testReset()
{
    TestCounter counter;
    SharedPtr<CopyableObject> p = makeShared<CopyableObject>(1, &counter);
    WeakPtr<CopyableObject> w(p);

    w.reset();
    TEST_ENSURE(!w.valid());
    TEST_ENSURE(w.lock() == nullptr);
    TEST_ENSURE(p.valid());

    return 0;
}

constexpr mini::int32 testSwap()
{
    TestCounter counter;
    SharedPtr<CopyableObject> p = makeShared<CopyableObject>(1, &counter);
    WeakPtr<CopyableObject> w(p);
    WeakPtr<CopyableObject> w2;

    w.swap(w2);
    TEST_ENSURE(w.lock() == nullptr);
    TEST_ENSURE(w2.lock().ownerEquals(p));

    SharedPtr<CopyableObject> p2 = makeShared<CopyableObject>(4, &counter);
    w = p2;
    w.swap(w2);
    TEST_ENSURE(w.ownerEquals(p));
    TEST_ENSURE(w2.ownerEquals(p2));

    return 0;
}

constexpr mini::int32 testOwnerEquals()
{
    TestCounter counter;
    SharedPtr<CopyableObject> p = makeShared<CopyableObject>(1, &counter);
    WeakPtr<CopyableObject> w = p;
    WeakPtr<CopyableObject> w2 = p;
    WeakPtr<CopyableObject> empty;
    WeakPtr<CopyableObject> empty2;

    TEST_ENSURE(w.ownerEquals(w2));
    TEST_ENSURE(w.ownerEquals(p));
    TEST_ENSURE(empty.ownerEquals(empty2));
    TEST_ENSURE(!empty.ownerEquals(w));
    TEST_ENSURE(empty.ownerEquals(SharedPtr<CopyableObject>()));

    SharedPtr<Derived> derived = makeShared<Derived>();
    SharedPtr<Base> base = derived;
    WeakPtr<Derived> derivedWeak = derived;
    WeakPtr<Base> baseWeak = derived;
    WeakPtr<Base> otherWeak = makeShared<Derived>();

    TEST_ENSURE(baseWeak.ownerEquals(derivedWeak));
    TEST_ENSURE(derivedWeak.ownerEquals(baseWeak));
    TEST_ENSURE(derivedWeak.ownerEquals(base));
    TEST_ENSURE(baseWeak.ownerEquals(derived));
    TEST_ENSURE(!otherWeak.ownerEquals(derivedWeak));

    return 0;
}

constexpr mini::int32 testOwnerEqualsUnrelated()
{
    SharedPtr<Both> both = makeShared<Both>();
    SharedPtr<Right> right = both;
    SharedPtr<mini::int32> member(both, &both->left);
    WeakPtr<Left> leftWeak = both;
    WeakPtr<Right> rightWeak = both;
    WeakPtr<mini::int32> memberWeak = member;
    WeakPtr<Right> otherWeak = makeShared<Both>();

    TEST_ENSURE(leftWeak.ownerEquals(rightWeak));
    TEST_ENSURE(rightWeak.ownerEquals(leftWeak));
    TEST_ENSURE(memberWeak.ownerEquals(leftWeak));
    TEST_ENSURE(leftWeak.ownerEquals(memberWeak));
    TEST_ENSURE(leftWeak.ownerEquals(right));
    TEST_ENSURE(memberWeak.ownerEquals(both));
    TEST_ENSURE(rightWeak.ownerEquals(member));
    TEST_ENSURE(!leftWeak.ownerEquals(otherWeak));
    TEST_ENSURE(!memberWeak.ownerEquals(otherWeak));
    TEST_ENSURE(WeakPtr<Left>().ownerEquals(WeakPtr<Right>()));
    TEST_ENSURE(WeakPtr<Left>().ownerEquals(SharedPtr<Right>()));

    both.reset();
    right.reset();
    member.reset();
    TEST_ENSURE(!leftWeak.valid());
    TEST_ENSURE(leftWeak.ownerEquals(rightWeak));
    TEST_ENSURE(memberWeak.ownerEquals(rightWeak));
    TEST_ENSURE(!leftWeak.ownerEquals(WeakPtr<Right>()));

    return 0;
}

constexpr mini::int32 testMoveAssignSelf()
{
    TestCounter counter;
    AllocCounter allocCounter;
    {
        SharedPtr<CopyableObject> p(new CopyableObject(2, &counter),
                                    mini::DefaultDeleter<CopyableObject>{},
                                    TestAllocator<CopyableObject>(&allocCounter));
        WeakPtr<CopyableObject> w = p;

        w = makeRvalueReference(w);
        TEST_ENSURE(w.valid());
        TEST_ENSURE(w.ownerEquals(p));
        TEST_ENSURE(w.lock()->value() == 2);

        p.reset();
        TEST_ENSURE(!w.valid());
        TEST_ENSURE(counter.destruct() == 1);
        TEST_ENSURE(allocCounter.allocated() == 1);

        w = makeRvalueReference(w);
        TEST_ENSURE(!w.valid());
        TEST_ENSURE(!w.ownerEquals(WeakPtr<CopyableObject>()));
        TEST_ENSURE(allocCounter.allocated() == 1);

        w.reset();
        TEST_ENSURE(allocCounter.allocated() == 0);
    }
    TEST_ENSURE(counter.construct() == 1 && counter.destruct() == 1);

    return 0;
}

constexpr mini::int32 testConvertAssignSameOwner()
{
    SharedPtr<Derived> derived = makeShared<Derived>();
    WeakPtr<Derived> derivedWeak = derived;
    WeakPtr<Base> baseWeak = derived;

    baseWeak = derivedWeak;
    TEST_ENSURE(baseWeak.ownerEquals(derived));
    TEST_ENSURE(derivedWeak.valid());

    baseWeak = mini::moveCast(derivedWeak);
    TEST_ENSURE(!derivedWeak.valid());
    TEST_ENSURE(baseWeak.lock().get() == derived.get());

    derived.reset();
    TEST_ENSURE(!baseWeak.valid());

    return 0;
}

constexpr mini::int32 testAliasOwnership()
{
    TestCounter counter;
    SharedPtr<CopyableObject> p = makeShared<CopyableObject>(1, &counter);
    SharedPtr<mini::int32> alias(p, p->resource());
    WeakPtr<CopyableObject> w = p;
    WeakPtr<mini::int32> aliasWeak = alias;

    TEST_ENSURE(aliasWeak.lock().ownerEquals(p));
    TEST_ENSURE(w.lock().ownerEquals(aliasWeak.lock()));
    TEST_ENSURE(aliasWeak.lock().get() == p->resource());

    p.reset();
    TEST_ENSURE(w.valid());
    TEST_ENSURE(aliasWeak.valid());
    TEST_ENSURE(*aliasWeak.lock() == 1);

    alias.reset();
    TEST_ENSURE(!w.valid());
    TEST_ENSURE(!aliasWeak.valid());

    return 0;
}

constexpr mini::int32 testAliasConvertLock()
{
    SharedPtr<Derived> owner = makeShared<Derived>();
    Derived other;
    SharedPtr<Derived> alias(owner, &other);
    WeakPtr<Derived> aliasWeak = alias;

    WeakPtr<Base> baseWeak = aliasWeak;
    SharedPtr<Base> locked = baseWeak.lock();
    TEST_ENSURE(locked.get() == &other);
    TEST_ENSURE(locked.ownerEquals(owner));

    WeakPtr<Base> movedWeak(mini::moveCast(aliasWeak));
    TEST_ENSURE(movedWeak.lock().get() == &other);
    TEST_ENSURE(movedWeak.ownerEquals(owner));

    WeakPtr<Base> assigned;
    assigned = movedWeak;
    TEST_ENSURE(assigned.lock().get() == &other);

    return 0;
}

constexpr mini::int32 testLockExpiredAlias()
{
    SharedPtr<Derived> owner = makeShared<Derived>();
    Derived other;
    SharedPtr<Base> alias(owner, &other);
    WeakPtr<Base> aliasWeak = alias;

    owner.reset();
    alias.reset();

    SharedPtr<Base> locked = aliasWeak.lock();
    TEST_ENSURE(locked.get() == nullptr);
    TEST_ENSURE(locked.ownerEquals(SharedPtr<Base>()));
    TEST_ENSURE(!aliasWeak.valid());

    return 0;
}

constexpr mini::int32 testLockKeepsAlive()
{
    TestCounter counter;
    {
        SharedPtr<CopyableObject> p = makeShared<CopyableObject>(1, &counter);
        WeakPtr<CopyableObject> w = p;

        SharedPtr<CopyableObject> locked = w.lock();
        p.reset();
        TEST_ENSURE(counter.destruct() == 0);
        TEST_ENSURE(w.valid());
        TEST_ENSURE(locked->value() == 1);

        locked.reset();
        TEST_ENSURE(counter.destruct() == 1);
        TEST_ENSURE(!w.valid());
    }
    TEST_ENSURE(counter.construct() == 1 && counter.destruct() == 1);

    return 0;
}

constexpr mini::int32 testEmpty()
{
    WeakPtr<CopyableObject> empty;
    TEST_ENSURE(!empty.valid());
    TEST_ENSURE(empty.lock() == nullptr);

    WeakPtr<CopyableObject> copied(empty);
    TEST_ENSURE(!copied.valid());
    TEST_ENSURE(copied.ownerEquals(empty));

    WeakPtr<CopyableObject> moved(mini::moveCast(copied));
    TEST_ENSURE(!moved.valid());
    TEST_ENSURE(moved.ownerEquals(empty));

    WeakPtr<CopyableObject const> converted(empty);
    TEST_ENSURE(!converted.valid());
    TEST_ENSURE(converted.lock() == nullptr);

    moved.reset();
    TEST_ENSURE(!moved.valid());

    moved.swap(copied);
    TEST_ENSURE(!moved.valid());
    TEST_ENSURE(!copied.valid());

    copied = empty;
    TEST_ENSURE(!copied.valid());
    converted = SharedPtr<CopyableObject>();
    TEST_ENSURE(!converted.valid());

    return 0;
}

constexpr mini::int32 testReleaseBlock()
{
    TestCounter counter;
    AllocCounter allocCounter;
    {
        SharedPtr<CopyableObject> other = makeShared<CopyableObject>(2, &counter);
        WeakPtr<CopyableObject> otherWeak = other;

        WeakPtr<CopyableObject> w = makeExpiredWeak(&counter, &allocCounter);
        TEST_ENSURE(!w.valid());
        TEST_ENSURE(w.lock() == nullptr);
        TEST_ENSURE(counter.destruct() == 1);
        TEST_ENSURE(allocCounter.allocated() == 1);

        w = other;
        TEST_ENSURE(w.ownerEquals(other));
        TEST_ENSURE(allocCounter.allocated() == 0);

        w = makeExpiredWeak(&counter, &allocCounter);
        TEST_ENSURE(allocCounter.allocated() == 1);
        w = otherWeak;
        TEST_ENSURE(w.ownerEquals(other));
        TEST_ENSURE(allocCounter.allocated() == 0);

        w = makeExpiredWeak(&counter, &allocCounter);
        w = WeakPtr<CopyableObject>();
        TEST_ENSURE(!w.valid());
        TEST_ENSURE(allocCounter.allocated() == 0);

        WeakPtr<CopyableObject const> constWeak = makeExpiredWeak(&counter, &allocCounter);
        TEST_ENSURE(allocCounter.allocated() == 1);
        constWeak = otherWeak;
        TEST_ENSURE(constWeak.ownerEquals(other));
        TEST_ENSURE(allocCounter.allocated() == 0);

        constWeak = makeExpiredWeak(&counter, &allocCounter);
        TEST_ENSURE(allocCounter.allocated() == 1);
        constWeak = WeakPtr<CopyableObject>(other);
        TEST_ENSURE(constWeak.ownerEquals(other));
        TEST_ENSURE(allocCounter.allocated() == 0);

        constWeak = makeExpiredWeak(&counter, &allocCounter);
        constWeak.reset();
        TEST_ENSURE(allocCounter.allocated() == 0);

        {
            WeakPtr<CopyableObject> scoped = makeExpiredWeak(&counter, &allocCounter);
            TEST_ENSURE(allocCounter.allocated() == 1);
        }
        TEST_ENSURE(allocCounter.allocated() == 0);

        TEST_ENSURE(other->value() == 2);
        TEST_ENSURE(otherWeak.valid());
    }
    TEST_ENSURE(counter.construct() == 8 && counter.destruct() == 8);
    TEST_ENSURE(allocCounter.allocated() == 0);

    return 0;
}

constexpr mini::int32 testMultipleInheritance()
{
    SharedPtr<Both> both = makeShared<Both>();
    WeakPtr<Both> bothWeak = both;

    WeakPtr<Right> right = both;
    TEST_ENSURE(right.lock().get() == static_cast<Right*>(both.get()));
    TEST_ENSURE(right.lock()->right == 4);
    TEST_ENSURE(right.ownerEquals(both));

    WeakPtr<Right> fromWeak = bothWeak;
    TEST_ENSURE(fromWeak.lock().get() == static_cast<Right*>(both.get()));

    WeakPtr<Right> assigned;
    assigned = bothWeak;
    TEST_ENSURE(assigned.lock().get() == static_cast<Right*>(both.get()));

    assigned = both;
    TEST_ENSURE(assigned.lock().get() == static_cast<Right*>(both.get()));

    WeakPtr<Right> moved(mini::moveCast(bothWeak));
    TEST_ENSURE(moved.lock().get() == static_cast<Right*>(both.get()));
    TEST_ENSURE(!bothWeak.valid());

    both.reset();
    TEST_ENSURE(!right.valid());
    TEST_ENSURE(right.lock() == nullptr);

    return 0;
}

int main()
{
    TEST_CONSTEXPR(testSharedCtor);
    TEST_CONSTEXPR(testCopyCtor);
    TEST_CONSTEXPR(testMoveCtor);
    TEST_CONSTEXPR(testConvertCtor);

    TEST_CONSTEXPR(testSharedAssign);
    TEST_CONSTEXPR(testCopyAssign);
    TEST_CONSTEXPR(testMoveAssign);
    TEST_CONSTEXPR(testConvertAssign);

    TEST_CONSTEXPR(testLock);
    TEST_CONSTEXPR(testValid);
    TEST_CONSTEXPR(testExpire);
    TEST_CONSTEXPR(testExpireAllocator);
    TEST_CONSTEXPR(testReset);
    TEST_CONSTEXPR(testSwap);

    TEST_CONSTEXPR(testOwnerEquals);
    TEST_CONSTEXPR(testOwnerEqualsUnrelated);

    TEST_CONSTEXPR(testMoveAssignSelf);
    TEST_CONSTEXPR(testConvertAssignSameOwner);

    TEST_CONSTEXPR(testAliasOwnership);
    TEST_CONSTEXPR(testAliasConvertLock);
    TEST_CONSTEXPR(testLockExpiredAlias);

    TEST_CONSTEXPR(testLockKeepsAlive);
    TEST_CONSTEXPR(testEmpty);
    TEST_CONSTEXPR(testReleaseBlock);
    TEST_CONSTEXPR(testMultipleInheritance);

    return 0;
}
