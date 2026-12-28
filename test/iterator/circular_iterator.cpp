import mini.test;

using mini::CircularIterator;

template <typename T>
class MockCircular {
public:
    typedef CircularIterator<T, MockCircular> Iterator;
    typedef CircularIterator<T const, MockCircular const> ConstIterator;

private:
    T* m_buffer;
    mini::size_t m_capacity;
    mini::size_t m_begin;
    mini::size_t m_size;

public:
    constexpr MockCircular(T* buffer, mini::size_t capacity, mini::size_t begin, mini::size_t size)
        : m_buffer(buffer)
        , m_capacity(capacity)
        , m_begin(begin)
        , m_size(size)
    {
    }

    [[nodiscard]] constexpr Iterator begin() noexcept { return Iterator(m_begin, m_capacity, m_buffer, this); }
    [[nodiscard]] constexpr Iterator end() noexcept { return Iterator(m_begin + m_size, m_capacity, m_buffer, this); }

    [[nodiscard]] constexpr ConstIterator begin() const noexcept
    {
        return ConstIterator(m_begin, m_capacity, m_buffer, this);
    }

    [[nodiscard]] constexpr ConstIterator end() const noexcept
    {
        return ConstIterator(m_begin + m_size, m_capacity, m_buffer, this);
    }

    [[nodiscard]] constexpr Iterator at(mini::size_t index) noexcept
    {
        return Iterator(m_begin + index, m_capacity, m_buffer, this);
    }

    [[nodiscard]] constexpr bool valid(ConstIterator iter) const noexcept
    {
        return iter.m_begin == m_buffer && iter.m_offset >= m_begin && iter.m_offset < m_begin + m_size;
    }

    [[nodiscard]] constexpr bool validWith(ConstIterator first, ConstIterator last) const noexcept
    {
        return valid(first) && last.m_begin == m_buffer && last.m_offset >= m_begin &&
               last.m_offset <= m_begin + m_size;
    }
};

struct Base {
    mini::int32 value;
};

struct Derived : Base { };

template <typename T>
[[no_inline]] constexpr mini::int32 testAccess()
{
    TestCounter counter;

    T buffer[] = {
        makeObject<T>(3, &counter),
        makeObject<T>(4, &counter),
        makeObject<T>(9, &counter),
        makeObject<T>(1, &counter),
        makeObject<T>(2, &counter),
    };
    MockCircular<T> circular(buffer, 5, 3, 4);

    typename MockCircular<T>::Iterator iter = circular.begin();
    TEST_ENSURE(iter.address() == buffer + 3);
    TEST_ENSURE(iter.operator->() == buffer + 3);
    TEST_ENSURE(&*iter == buffer + 3);
    TEST_ENSURE(*iter == makeObject<T>(1, &counter));
    TEST_ENSURE(*(iter + 0) == makeObject<T>(1, &counter));
    TEST_ENSURE(*(iter + 1) == makeObject<T>(2, &counter));
    TEST_ENSURE(*(iter + 2) == makeObject<T>(3, &counter));
    TEST_ENSURE(*(iter + 3) == makeObject<T>(4, &counter));
    TEST_ENSURE(&*(iter + 2) == buffer);
    TEST_ENSURE(&*(iter + 3) == buffer + 1);

    typename MockCircular<T>::Iterator last = circular.at(3);
    TEST_ENSURE(last.address() == buffer + 1);
    TEST_ENSURE(*(last - 1) == makeObject<T>(3, &counter));
    TEST_ENSURE(*(last - 3) == makeObject<T>(1, &counter));
    TEST_ENSURE(&*(last - 2) == buffer + 4);

    *iter = makeObject<T>(5, &counter);
    TEST_ENSURE(buffer[3] == makeObject<T>(5, &counter));
    *(iter + 2) = makeObject<T>(6, &counter);
    TEST_ENSURE(buffer[0] == makeObject<T>(6, &counter));

    MockCircular<T> const& constCircular = circular;
    typename MockCircular<T>::ConstIterator citer = constCircular.begin();
    TEST_ENSURE(*citer == makeObject<T>(5, &counter));
    TEST_ENSURE(*(citer + 2) == makeObject<T>(6, &counter));

    return 0;
}

[[no_inline]] constexpr mini::int32 testDefault()
{
    MockCircular<mini::int32>::Iterator iter;
    TEST_ENSURE(!iter.valid());
    TEST_ENSURE(!iter.validWith(iter));
    iter.reset();
    TEST_ENSURE(iter == MockCircular<mini::int32>::Iterator());

    return 0;
}

[[no_inline]] constexpr mini::int32 testArrow()
{
    Base buffer[] = {{1}, {2}, {3}};
    MockCircular<Base> circular(buffer, 3, 2, 2);

    MockCircular<Base>::Iterator iter = circular.begin();
    TEST_ENSURE(iter->value == 3);
    iter->value = 4;
    TEST_ENSURE(buffer[2].value == 4);

    MockCircular<Base> const& constCircular = circular;
    TEST_ENSURE((constCircular.begin() + 1)->value == 1);

    return 0;
}

[[no_inline]] constexpr mini::int32 testValid()
{
    mini::int32 buffer[4] = {};
    MockCircular<mini::int32> circular(buffer, 4, 2, 3);

    TEST_ENSURE(circular.begin().valid());
    TEST_ENSURE(circular.at(2).valid());
    TEST_ENSURE(!circular.end().valid());
    TEST_ENSURE(!(circular.begin() - 1).valid());

    MockCircular<mini::int32> const& constCircular = circular;
    TEST_ENSURE(constCircular.begin().valid());
    TEST_ENSURE((constCircular.begin() + 2).valid());
    TEST_ENSURE(!constCircular.end().valid());
    TEST_ENSURE(!(constCircular.begin() - 1).valid());

    return 0;
}

[[no_inline]] constexpr mini::int32 testValidWith()
{
    mini::int32 buffer[4] = {};
    MockCircular<mini::int32> circular(buffer, 4, 2, 3);

    TEST_ENSURE(circular.begin().validWith(circular.end()));
    TEST_ENSURE(circular.begin().validWith(circular.begin()));
    TEST_ENSURE(circular.at(1).validWith(circular.at(2)));
    TEST_ENSURE(circular.at(2).validWith(circular.end()));
    TEST_ENSURE(circular.at(2).validWith(circular.at(1)));
    TEST_ENSURE(circular.at(2).validWith(circular.begin()));
    TEST_ENSURE(!circular.end().validWith(circular.begin()));
    TEST_ENSURE(!circular.end().validWith(circular.end()));
    TEST_ENSURE(!circular.begin().validWith(circular.end() + 1));
    TEST_ENSURE(!circular.begin().validWith(circular.begin() - 1));
    TEST_ENSURE(!(circular.begin() - 1).validWith(circular.end()));

    TEST_ENSURE(!circular.begin().validWith(MockCircular<mini::int32>::Iterator()));
    TEST_ENSURE(!MockCircular<mini::int32>::Iterator().validWith(circular.end()));
    TEST_ENSURE(!MockCircular<mini::int32>::Iterator().validWith(MockCircular<mini::int32>::Iterator()));

    MockCircular<mini::int32> const& constCircular = circular;
    TEST_ENSURE(constCircular.begin().validWith(constCircular.end()));
    TEST_ENSURE((constCircular.begin() + 1).validWith(constCircular.begin() + 2));
    TEST_ENSURE((constCircular.begin() + 2).validWith(constCircular.begin() + 1));
    TEST_ENSURE(!constCircular.end().validWith(constCircular.begin()));
    TEST_ENSURE(!constCircular.begin().validWith(constCircular.end() + 1));
    TEST_ENSURE(!MockCircular<mini::int32>::ConstIterator().validWith(constCircular.end()));

    TEST_ENSURE(constCircular.begin().validWith(circular.end()));
    TEST_ENSURE(circular.begin().validWith(constCircular.end()));
    TEST_ENSURE((constCircular.begin() + 2).validWith(circular.at(1)));
    TEST_ENSURE(!constCircular.end().validWith(circular.begin()));
    TEST_ENSURE(!circular.end().validWith(constCircular.begin()));

    return 0;
}

[[no_inline]] constexpr mini::int32 testReset()
{
    mini::int32 buffer[4] = {};
    MockCircular<mini::int32> circular(buffer, 4, 3, 3);

    MockCircular<mini::int32>::Iterator iter = circular.at(2);
    iter.reset();
    TEST_ENSURE(iter == circular.begin());
    TEST_ENSURE(iter.address() == buffer + 3);

    iter = circular.end();
    iter.reset();
    TEST_ENSURE(iter == circular.begin());

    MockCircular<mini::int32> const& constCircular = circular;
    MockCircular<mini::int32>::ConstIterator citer = constCircular.end();
    citer.reset();
    TEST_ENSURE(citer == constCircular.begin());
    TEST_ENSURE(citer.address() == buffer + 3);

    return 0;
}

[[no_inline]] constexpr mini::int32 testIncrementDecrement()
{
    mini::int32 buffer[] = {3, 4, 0, 1, 2};
    MockCircular<mini::int32> circular(buffer, 5, 3, 4);
    MockCircular<mini::int32>::Iterator iter = circular.begin();

    ++iter;
    TEST_ENSURE(*iter == 2);

    MockCircular<mini::int32>::Iterator post = iter++;
    TEST_ENSURE(*post == 2);
    TEST_ENSURE(*iter == 3);
    TEST_ENSURE(iter.address() == buffer);

    --iter;
    TEST_ENSURE(*iter == 2);

    post = iter--;
    TEST_ENSURE(*post == 2);
    TEST_ENSURE(*iter == 1);

    ++iter;
    ++iter;
    ++iter;
    ++iter;
    TEST_ENSURE(iter == circular.end());
    TEST_ENSURE(iter.address() == buffer + 2);

    return 0;
}

[[no_inline]] constexpr mini::int32 testArithmetic()
{
    mini::int32 buffer[] = {4, 5, 1, 2, 3};
    MockCircular<mini::int32> circular(buffer, 5, 2, 5);
    MockCircular<mini::int32>::Iterator iter = circular.begin();

    TEST_ENSURE(&(iter += 3) == &iter);
    TEST_ENSURE(*iter == 4);
    TEST_ENSURE(&(iter -= 2) == &iter);
    TEST_ENSURE(*iter == 2);
    TEST_ENSURE(*(iter += -1) == 1);
    TEST_ENSURE(*(iter -= -4) == 5);

    iter = circular.at(1);
    MockCircular<mini::int32>::Iterator forward = iter + 2;
    TEST_ENSURE(*forward == 4);
    TEST_ENSURE(*iter == 2);

    MockCircular<mini::int32>::Iterator backward = forward - 3;
    TEST_ENSURE(*backward == 1);

    MockCircular<mini::int32>::Iterator commuted = 3 + iter;
    TEST_ENSURE(*commuted == 5);
    TEST_ENSURE(iter + 4 == circular.end());
    TEST_ENSURE(circular.end() - 5 == circular.begin());
    TEST_ENSURE(circular.end().address() == circular.begin().address());
    TEST_ENSURE(circular.end() != circular.begin());

    TEST_ENSURE(forward - iter == 2);
    TEST_ENSURE(iter - forward == -2);
    TEST_ENSURE(circular.end() - circular.begin() == 5);

    MockCircular<mini::int32> const& constCircular = circular;
    TEST_ENSURE(constCircular.end() - iter == 4);
    TEST_ENSURE(iter - constCircular.end() == -4);

    return 0;
}

[[no_inline]] constexpr mini::int32 testCompare()
{
    mini::int32 buffer[] = {3, 1, 2};
    MockCircular<mini::int32> circular(buffer, 3, 1, 3);
    MockCircular<mini::int32> const& constCircular = circular;

    MockCircular<mini::int32>::Iterator first = circular.begin();
    MockCircular<mini::int32>::Iterator third = circular.at(2);
    MockCircular<mini::int32>::ConstIterator cfirst = constCircular.begin();

    TEST_ENSURE(first == cfirst);
    TEST_ENSURE(cfirst == first);
    TEST_ENSURE(first != third);
    TEST_ENSURE(third != cfirst);

    TEST_ENSURE(third.address() < first.address());
    TEST_ENSURE(first < third);
    TEST_ENSURE(first <= third);
    TEST_ENSURE(third > first);
    TEST_ENSURE(third >= cfirst);
    TEST_ENSURE(cfirst < third);

    TEST_ENSURE((first <=> third) < 0);
    TEST_ENSURE((third <=> first) > 0);
    TEST_ENSURE((first <=> cfirst) == 0);

    return 0;
}

[[no_inline]] constexpr mini::int32 testConversion()
{
    mini::int32 buffer[] = {3, 1, 2};
    MockCircular<mini::int32> circular(buffer, 3, 1, 3);
    MockCircular<mini::int32>::Iterator iter = circular.at(1);
    MockCircular<mini::int32>::ConstIterator citer(iter);

    TEST_ENSURE(citer.address() == buffer + 2);
    TEST_ENSURE(*citer == 2);
    TEST_ENSURE(citer.valid());
    TEST_ENSURE(citer.validWith(iter));
    TEST_ENSURE(citer.validWith(circular.end()));

    MockCircular<mini::int32>::ConstIterator implicit = iter;
    TEST_ENSURE(implicit == iter);
    TEST_ENSURE(implicit.validWith(circular.begin()));

    MockCircular<mini::int32>::ConstIterator assigned;
    TEST_ENSURE(!assigned.valid());
    TEST_ENSURE(!assigned.validWith(iter));
    TEST_ENSURE(&(assigned = iter) == &assigned);
    TEST_ENSURE(assigned == iter);
    TEST_ENSURE(assigned.valid());
    TEST_ENSURE(assigned.validWith(iter));

    Derived derived[2] = {};
    MockCircular<Derived> derivedCircular(derived, 2, 1, 2);
    CircularIterator<Base, MockCircular<Derived>> base = derivedCircular.at(1);
    TEST_ENSURE(base.address() == derived);

    return 0;
}

[[no_inline]] constexpr mini::int32 testDefaultAddress()
{
    MockCircular<mini::int32>::Iterator iter;
    TEST_ENSURE(iter.address() == nullptr);

    return 0;
}

[[no_inline]] constexpr mini::int32 testLargeOffset()
{
    mini::int32 buffer[] = {3, 4, 0, 1, 2};
    MockCircular<mini::int32> circular(buffer, 5, 13, 4);
    MockCircular<mini::int32>::Iterator iter = circular.begin();

    TEST_ENSURE(iter.address() == buffer + 3);
    TEST_ENSURE(*iter == 1);
    TEST_ENSURE(*(iter + 2) == 3);
    TEST_ENSURE((iter + 2).address() == buffer);
    TEST_ENSURE(!(iter - 1).valid());

    iter += 3;
    TEST_ENSURE(iter.valid());
    TEST_ENSURE(*iter == 4);
    TEST_ENSURE(iter.address() == buffer + 1);
    TEST_ENSURE(!(iter + 1).valid());

    TEST_ENSURE(circular.end().address() == buffer + 2);
    TEST_ENSURE(circular.end() - circular.begin() == 4);
    TEST_ENSURE(circular.begin().validWith(circular.end()));

    return 0;
}

[[no_inline]] constexpr mini::int32 testBeyondCapacity()
{
    mini::int32 buffer[] = {3, 4, 5, 1, 2};
    MockCircular<mini::int32> circular(buffer, 5, 13, 5);
    MockCircular<mini::int32>::Iterator iter = circular.begin();

    TEST_ENSURE((iter + 5) == circular.end());
    TEST_ENSURE((iter + 5).address() == iter.address());
    TEST_ENSURE((iter + 5) != iter);
    TEST_ENSURE(!(iter + 5).valid());
    TEST_ENSURE(!(iter + 6).valid());
    TEST_ENSURE(!iter.validWith(iter + 6));

    iter = circular.at(4);
    TEST_ENSURE(*iter == 5);
    TEST_ENSURE(!(iter - 5).valid());
    TEST_ENSURE(!(iter - 6).valid());
    TEST_ENSURE((iter - 5).address() == iter.address());
    TEST_ENSURE(!(iter - 5).validWith(iter));

    iter -= 4;
    TEST_ENSURE(iter == circular.begin());
    TEST_ENSURE(*iter == 1);

    return 0;
}

[[no_inline]] constexpr mini::int32 testZeroBegin()
{
    mini::int32 buffer[] = {1, 2, 3};
    MockCircular<mini::int32> circular(buffer, 3, 0, 3);
    MockCircular<mini::int32>::Iterator iter = circular.begin();

    TEST_ENSURE(*iter == 1);

    TEST_ENSURE(!(iter + 3).valid());
    iter += 2;
    TEST_ENSURE(iter.valid());
    TEST_ENSURE(*iter == 3);

    TEST_ENSURE(circular.end().address() == buffer);
    TEST_ENSURE(circular.end() != circular.begin());
    TEST_ENSURE(circular.begin() < circular.end());

    return 0;
}

[[no_inline]] constexpr mini::int32 testEmpty()
{
    mini::int32 buffer[] = {1, 2, 3};
    MockCircular<mini::int32> circular(buffer, 3, 2, 0);
    MockCircular<mini::int32>::Iterator iter = circular.begin();

    TEST_ENSURE(iter == circular.end());
    TEST_ENSURE(!iter.valid());
    TEST_ENSURE(!iter.validWith(circular.end()));
    iter.reset();
    TEST_ENSURE(iter == circular.begin());
    TEST_ENSURE(iter == circular.end());

    return 0;
}

[[no_inline]] constexpr mini::int32 testDifferentBuffer()
{
    mini::int32 buffer[] = {1, 2, 3};
    mini::int32 other[] = {1, 2, 3};
    MockCircular<mini::int32> circular(buffer, 3, 1, 2);
    MockCircular<mini::int32> otherCircular(other, 3, 1, 2);

    TEST_ENSURE(circular.begin() != otherCircular.begin());
    TEST_ENSURE(circular.end() != otherCircular.end());
    TEST_ENSURE(!circular.begin().validWith(otherCircular.begin()));
    TEST_ENSURE(!circular.begin().validWith(otherCircular.end()));
    TEST_ENSURE(!otherCircular.begin().validWith(circular.end()));

    return 0;
}

template <typename T>
[[no_inline]] constexpr mini::int32 testSubscript()
{
    TestCounter counter;

    T buffer[] = {
        makeObject<T>(3, &counter),
        makeObject<T>(4, &counter),
        makeObject<T>(9, &counter),
        makeObject<T>(1, &counter),
        makeObject<T>(2, &counter),
    };
    MockCircular<T> circular(buffer, 5, 3, 4);

    typename MockCircular<T>::Iterator iter = circular.begin();
    TEST_ENSURE(iter[0] == makeObject<T>(1, &counter));
    TEST_ENSURE(iter[1] == makeObject<T>(2, &counter));
    TEST_ENSURE(iter[2] == makeObject<T>(3, &counter));
    TEST_ENSURE(iter[3] == makeObject<T>(4, &counter));
    TEST_ENSURE(&iter[2] == buffer);
    TEST_ENSURE(&iter[3] == buffer + 1);

    typename MockCircular<T>::Iterator last = circular.at(3);
    TEST_ENSURE(last[-1] == makeObject<T>(3, &counter));
    TEST_ENSURE(last[-3] == makeObject<T>(1, &counter));
    TEST_ENSURE(&last[-2] == buffer + 4);

    iter[2] = makeObject<T>(6, &counter);
    TEST_ENSURE(buffer[0] == makeObject<T>(6, &counter));

    MockCircular<T> const& constCircular = circular;
    typename MockCircular<T>::ConstIterator citer = constCircular.begin();
    TEST_ENSURE(citer[2] == makeObject<T>(6, &counter));
    TEST_ENSURE(&citer[3] == buffer + 1);

    return 0;
}

[[no_inline]] constexpr mini::int32 testSubscriptWrap()
{
    mini::int32 buffer[] = {3, 4, 0, 1, 2};
    MockCircular<mini::int32> circular(buffer, 5, 13, 4);

    MockCircular<mini::int32>::Iterator iter = circular.begin();
    TEST_ENSURE(iter[0] == 1);
    TEST_ENSURE(iter[1] == 2);
    TEST_ENSURE(iter[2] == 3);
    TEST_ENSURE(iter[3] == 4);
    TEST_ENSURE(&iter[2] == buffer);

    MockCircular<mini::int32>::Iterator last = circular.end() - 1;
    TEST_ENSURE(last[0] == 4);
    TEST_ENSURE(last[-1] == 3);
    TEST_ENSURE(last[-3] == 1);
    TEST_ENSURE(&last[-3] == buffer + 3);

    mini::int32 zero[] = {1, 2, 3};
    MockCircular<mini::int32> zeroCircular(zero, 3, 0, 3);
    MockCircular<mini::int32>::Iterator zeroLast = zeroCircular.at(2);
    TEST_ENSURE(zeroLast[-2] == 1);
    TEST_ENSURE(&zeroLast[-2] == zero);
    TEST_ENSURE(zeroLast[-1] == 2);

    return 0;
}

int main()
{
    TEST_CONSTEXPR_TEMPLATE(testAccess, mini::int32);
    TEST_CONSTEXPR_TEMPLATE(testAccess, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testAccess, MoveOnlyObject);

    TEST_CONSTEXPR(testDefault);
    TEST_CONSTEXPR(testArrow);
    TEST_CONSTEXPR(testValid);
    TEST_CONSTEXPR(testValidWith);
    TEST_CONSTEXPR(testReset);
    TEST_CONSTEXPR(testIncrementDecrement);
    TEST_CONSTEXPR(testArithmetic);
    TEST_CONSTEXPR(testCompare);
    TEST_CONSTEXPR(testConversion);

    TEST_CONSTEXPR(testDefaultAddress);
    TEST_CONSTEXPR(testLargeOffset);
    TEST_CONSTEXPR(testBeyondCapacity);
    TEST_CONSTEXPR(testZeroBegin);
    TEST_CONSTEXPR(testEmpty);
    TEST_CONSTEXPR(testDifferentBuffer);

    TEST_CONSTEXPR_TEMPLATE(testSubscript, mini::int32);
    TEST_CONSTEXPR_TEMPLATE(testSubscript, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testSubscript, MoveOnlyObject);
    TEST_CONSTEXPR(testSubscriptWrap);

    return 0;
}
