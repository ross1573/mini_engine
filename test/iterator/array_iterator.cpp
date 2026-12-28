import mini.test;

using mini::ArrayIterator;

template <typename T>
class MockArray {
public:
    typedef ArrayIterator<T, MockArray> Iterator;
    typedef ArrayIterator<T const, MockArray const> ConstIterator;

private:
    T* m_data;
    mini::size_t m_size;

public:
    constexpr MockArray(T* data, mini::size_t size)
        : m_data(data)
        , m_size(size)
    {
    }

    [[nodiscard]] constexpr ConstIterator begin() const noexcept { return ConstIterator(m_data, this); }
    [[nodiscard]] constexpr ConstIterator end() const noexcept { return ConstIterator(m_data + m_size, this); }
    [[nodiscard]] constexpr Iterator begin() noexcept { return Iterator(m_data, this); }
    [[nodiscard]] constexpr Iterator end() noexcept { return Iterator(m_data + m_size, this); }
    [[nodiscard]] constexpr Iterator at(mini::size_t index) noexcept { return Iterator(m_data + index, this); }

    [[nodiscard]] constexpr bool valid(ConstIterator iter) const noexcept
    {
        return iter.address() != nullptr && iter.address() >= m_data && iter.address() < m_data + m_size;
    }

    [[nodiscard]] constexpr bool validWith(ConstIterator first, ConstIterator last) const noexcept
    {
        if (!valid(first) || last.address() == nullptr) {
            return false;
        }

        return last.address() >= m_data && last.address() <= m_data + m_size;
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

    T data[] = {
        makeObject<T>(1, &counter),
        makeObject<T>(2, &counter),
        makeObject<T>(3, &counter),
        makeObject<T>(4, &counter),
    };
    MockArray<T> array(data, 4);

    typename MockArray<T>::Iterator iter = array.begin();
    TEST_ENSURE(iter.address() == data);
    TEST_ENSURE(iter.operator->() == data);
    TEST_ENSURE(&*iter == data);
    TEST_ENSURE(*iter == makeObject<T>(1, &counter));
    TEST_ENSURE(iter[0] == makeObject<T>(1, &counter));
    TEST_ENSURE(iter[3] == makeObject<T>(4, &counter));
    TEST_ENSURE(&iter[2] == data + 2);

    typename MockArray<T>::Iterator last = array.at(3);
    TEST_ENSURE(last[-3] == makeObject<T>(1, &counter));
    TEST_ENSURE(&last[-1] == data + 2);

    *iter = makeObject<T>(5, &counter);
    TEST_ENSURE(data[0] == makeObject<T>(5, &counter));
    iter[1] = makeObject<T>(6, &counter);
    TEST_ENSURE(data[1] == makeObject<T>(6, &counter));

    MockArray<T> const& constArray = array;
    typename MockArray<T>::ConstIterator citer = constArray.begin();
    TEST_ENSURE(*citer == makeObject<T>(5, &counter));
    TEST_ENSURE(citer[3] == makeObject<T>(4, &counter));

    return 0;
}

[[no_inline]] constexpr mini::int32 testDefault()
{
    MockArray<mini::int32>::Iterator iter;

    TEST_ENSURE(iter.address() == nullptr);
    TEST_ENSURE(!iter.valid());
    TEST_ENSURE(!iter.validWith(iter));
    iter.reset();
    TEST_ENSURE(iter.address() == nullptr);
    TEST_ENSURE(iter == MockArray<mini::int32>::Iterator());

    return 0;
}

[[no_inline]] constexpr mini::int32 testArrow()
{
    Base data[] = {{1}, {2}};
    MockArray<Base> array(data, 2);
    MockArray<Base>::Iterator iter = array.begin();

    TEST_ENSURE(iter->value == 1);
    iter->value = 3;
    TEST_ENSURE(data[0].value == 3);

    MockArray<Base> const& constArray = array;
    TEST_ENSURE((constArray.begin() + 1)->value == 2);

    return 0;
}

[[no_inline]] constexpr mini::int32 testValid()
{
    mini::int32 data[] = {0, 1, 2, 3, 0};
    MockArray<mini::int32> array(data + 1, 3);

    TEST_ENSURE(array.begin().valid());
    TEST_ENSURE(array.at(2).valid());
    TEST_ENSURE(!array.end().valid());
    TEST_ENSURE(!(array.begin() - 1).valid());

    MockArray<mini::int32> const& constArray = array;
    TEST_ENSURE(constArray.begin().valid());
    TEST_ENSURE((constArray.begin() + 2).valid());
    TEST_ENSURE(!constArray.end().valid());
    TEST_ENSURE(!(constArray.begin() - 1).valid());

    return 0;
}

[[no_inline]] constexpr mini::int32 testValidWith()
{
    mini::int32 data[] = {0, 1, 2, 3, 0};
    MockArray<mini::int32> array(data + 1, 3);

    TEST_ENSURE(array.begin().validWith(array.end()));
    TEST_ENSURE(array.begin().validWith(array.begin()));
    TEST_ENSURE(array.at(1).validWith(array.at(2)));
    TEST_ENSURE(array.at(2).validWith(array.end()));
    TEST_ENSURE(array.at(2).validWith(array.at(1)));
    TEST_ENSURE(array.at(2).validWith(array.begin()));
    TEST_ENSURE(!array.end().validWith(array.begin()));
    TEST_ENSURE(!array.end().validWith(array.end()));
    TEST_ENSURE(!array.begin().validWith(array.end() + 1));
    TEST_ENSURE(!array.begin().validWith(array.begin() - 1));
    TEST_ENSURE(!(array.begin() - 1).validWith(array.end()));

    TEST_ENSURE(!array.begin().validWith(MockArray<mini::int32>::Iterator()));
    TEST_ENSURE(!MockArray<mini::int32>::Iterator().validWith(array.end()));
    TEST_ENSURE(!MockArray<mini::int32>::Iterator().validWith(MockArray<mini::int32>::Iterator()));

    MockArray<mini::int32> const& constArray = array;
    TEST_ENSURE(constArray.begin().validWith(constArray.end()));
    TEST_ENSURE((constArray.begin() + 1).validWith(constArray.begin() + 2));
    TEST_ENSURE((constArray.begin() + 2).validWith(constArray.begin() + 1));
    TEST_ENSURE(!constArray.end().validWith(constArray.begin()));
    TEST_ENSURE(!constArray.begin().validWith(constArray.end() + 1));
    TEST_ENSURE(!MockArray<mini::int32>::ConstIterator().validWith(constArray.end()));

    TEST_ENSURE(constArray.begin().validWith(array.end()));
    TEST_ENSURE(array.begin().validWith(constArray.end()));
    TEST_ENSURE((constArray.begin() + 2).validWith(array.at(1)));
    TEST_ENSURE(!constArray.end().validWith(array.begin()));
    TEST_ENSURE(!array.end().validWith(constArray.begin()));

    return 0;
}

[[no_inline]] constexpr mini::int32 testReset()
{
    mini::int32 data[] = {1, 2, 3};
    MockArray<mini::int32> array(data, 3);
    MockArray<mini::int32>::Iterator iter = array.at(2);

    iter.reset();
    TEST_ENSURE(iter == array.begin());
    TEST_ENSURE(*iter == 1);

    iter = array.end();
    iter.reset();
    TEST_ENSURE(iter == array.begin());

    MockArray<mini::int32> const& constArray = array;
    MockArray<mini::int32>::ConstIterator citer = constArray.end();

    citer.reset();
    TEST_ENSURE(citer == constArray.begin());
    TEST_ENSURE(*citer == 1);

    return 0;
}

[[no_inline]] constexpr mini::int32 testIncrementDecrement()
{
    mini::int32 data[] = {1, 2, 3, 4};
    MockArray<mini::int32> array(data, 4);
    MockArray<mini::int32>::Iterator iter = array.begin();

    ++iter;
    TEST_ENSURE(*iter == 2);

    MockArray<mini::int32>::Iterator post = iter++;
    TEST_ENSURE(*post == 2);
    TEST_ENSURE(*iter == 3);

    --iter;
    TEST_ENSURE(*iter == 2);

    post = iter--;
    TEST_ENSURE(*post == 2);
    TEST_ENSURE(*iter == 1);

    ++iter;
    ++iter;
    ++iter;
    ++iter;
    TEST_ENSURE(iter == array.end());

    return 0;
}

[[no_inline]] constexpr mini::int32 testArithmetic()
{
    mini::int32 data[] = {1, 2, 3, 4, 5};
    MockArray<mini::int32> array(data, 5);
    MockArray<mini::int32>::Iterator iter = array.begin();

    TEST_ENSURE(&(iter += 3) == &iter);
    TEST_ENSURE(*iter == 4);
    TEST_ENSURE(&(iter -= 2) == &iter);
    TEST_ENSURE(*iter == 2);
    TEST_ENSURE(*(iter += -1) == 1);
    TEST_ENSURE(*(iter -= -4) == 5);

    iter = array.at(1);
    MockArray<mini::int32>::Iterator forward = iter + 2;
    TEST_ENSURE(*forward == 4);
    TEST_ENSURE(*iter == 2);

    MockArray<mini::int32>::Iterator backward = forward - 3;
    TEST_ENSURE(*backward == 1);

    MockArray<mini::int32>::Iterator commuted = 3 + iter;
    TEST_ENSURE(*commuted == 5);
    TEST_ENSURE(iter + 4 == array.end());
    TEST_ENSURE(array.end() - 5 == array.begin());

    TEST_ENSURE(forward - iter == 2);
    TEST_ENSURE(iter - forward == -2);
    TEST_ENSURE(array.end() - array.begin() == 5);

    MockArray<mini::int32> const& constArray = array;
    TEST_ENSURE(constArray.end() - iter == 4);
    TEST_ENSURE(iter - constArray.end() == -4);

    return 0;
}

[[no_inline]] constexpr mini::int32 testCompare()
{
    mini::int32 data[] = {1, 2, 3};
    MockArray<mini::int32> array(data, 3);
    MockArray<mini::int32> const& constArray = array;

    MockArray<mini::int32>::Iterator first = array.begin();
    MockArray<mini::int32>::Iterator second = array.at(1);
    MockArray<mini::int32>::ConstIterator cfirst = constArray.begin();

    TEST_ENSURE(first == cfirst);
    TEST_ENSURE(cfirst == first);
    TEST_ENSURE(first != second);
    TEST_ENSURE(second != cfirst);

    TEST_ENSURE(first < second);
    TEST_ENSURE(first <= second);
    TEST_ENSURE(second > first);
    TEST_ENSURE(second >= cfirst);
    TEST_ENSURE(cfirst < second);

    TEST_ENSURE((first <=> second) < 0);
    TEST_ENSURE((second <=> first) > 0);
    TEST_ENSURE((first <=> cfirst) == 0);

    return 0;
}

[[no_inline]] constexpr mini::int32 testConversion()
{
    mini::int32 data[] = {1, 2, 3};
    MockArray<mini::int32> array(data, 3);
    MockArray<mini::int32>::Iterator iter = array.at(1);
    MockArray<mini::int32>::ConstIterator citer(iter);

    TEST_ENSURE(citer.address() == data + 1);
    TEST_ENSURE(*citer == 2);
    TEST_ENSURE(citer.valid());
    TEST_ENSURE(citer.validWith(iter));
    TEST_ENSURE(citer.validWith(array.end()));

    MockArray<mini::int32>::ConstIterator implicit = iter;
    TEST_ENSURE(implicit == iter);
    TEST_ENSURE(implicit.validWith(array.begin()));

    MockArray<mini::int32>::ConstIterator assigned;
    TEST_ENSURE(!assigned.valid());
    TEST_ENSURE(!assigned.validWith(iter));
    TEST_ENSURE(&(assigned = iter) == &assigned);
    TEST_ENSURE(assigned == iter);
    TEST_ENSURE(assigned.valid());
    TEST_ENSURE(assigned.validWith(iter));

    Derived derived[2] = {};
    MockArray<Derived> derivedArray(derived, 2);
    ArrayIterator<Base, MockArray<Derived>> base = derivedArray.at(1);
    TEST_ENSURE(base.address() == derived + 1);

    return 0;
}

[[no_inline]] constexpr mini::int32 testEmpty()
{
    mini::int32 data[] = {1, 2, 3};
    MockArray<mini::int32> array(data + 1, 0);
    MockArray<mini::int32>::Iterator iter = array.begin();

    TEST_ENSURE(iter == array.end());
    TEST_ENSURE(!iter.valid());
    TEST_ENSURE(!iter.validWith(array.end()));
    TEST_ENSURE(iter.address() == data + 1);
    iter.reset();
    TEST_ENSURE(iter == array.begin());
    TEST_ENSURE(iter == array.end());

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

    TEST_CONSTEXPR(testEmpty);

    return 0;
}
