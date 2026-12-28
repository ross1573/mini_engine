import mini.test;

using mini::MoveIterator;
using mini::PtrIterator;

template <typename T>
class ForwardIter {
public:
    typedef T Value;
    typedef T* Pointer;
    typedef T& Reference;

protected:
    T* m_ptr = nullptr;
    T* m_end = nullptr;

public:
    constexpr ForwardIter() noexcept = default;
    constexpr ForwardIter(T* ptr, T* end) noexcept
        : m_ptr(ptr)
        , m_end(end)
    {
    }

    template <typename U>
    constexpr ForwardIter(ForwardIter<U> const& other) noexcept
        requires(mini::ConvertibleToT<U*, T*>)
        : m_ptr(other.address())
        , m_end(other.last())
    {
    }

    [[nodiscard]] constexpr T* last() const noexcept { return m_end; }
    [[nodiscard]] constexpr bool valid() const noexcept { return m_ptr != m_end; }

    template <typename U>
    [[nodiscard]] constexpr bool validWith(ForwardIter<U> other) const noexcept
    {
        return m_end != nullptr && m_end == other.last();
    }

    [[nodiscard]] constexpr Pointer address() const noexcept { return m_ptr; }
    constexpr Pointer operator->() const noexcept { return m_ptr; }
    constexpr Reference operator*() const noexcept { return *m_ptr; }

    constexpr ForwardIter& operator++() noexcept
    {
        ++m_ptr;
        return *this;
    }

    constexpr ForwardIter operator++(mini::int32) noexcept
    {
        ForwardIter tmp(*this);
        ++m_ptr;
        return tmp;
    }
};

template <typename T, typename U>
constexpr bool operator==(ForwardIter<T> const& lhs, ForwardIter<U> const& rhs) noexcept
{
    return lhs.address() == rhs.address();
}

template <typename T>
class BidirectionalIter : public ForwardIter<T> {
public:
    constexpr BidirectionalIter() noexcept = default;
    constexpr BidirectionalIter(T* ptr, T* end) noexcept
        : ForwardIter<T>(ptr, end)
    {
    }

    constexpr BidirectionalIter& operator++() noexcept
    {
        ++this->m_ptr;
        return *this;
    }

    constexpr BidirectionalIter operator++(mini::int32) noexcept
    {
        BidirectionalIter tmp(*this);
        ++this->m_ptr;
        return tmp;
    }

    constexpr BidirectionalIter& operator--() noexcept
    {
        --this->m_ptr;
        return *this;
    }

    constexpr BidirectionalIter operator--(mini::int32) noexcept
    {
        BidirectionalIter tmp(*this);
        --this->m_ptr;
        return tmp;
    }
};

template <typename T>
constexpr bool operator==(BidirectionalIter<T> const& lhs, BidirectionalIter<T> const& rhs) noexcept
{
    return lhs.address() == rhs.address();
}

template <typename T>
[[no_inline]] constexpr mini::int32 testMoveAccess()
{
    TestCounter counter;

    T array[] = {
        makeObject<T>(1, &counter),
        makeObject<T>(2, &counter),
        makeObject<T>(3, &counter),
    };

    MoveIterator<PtrIterator<T*>> iter{PtrIterator<T*>(array)};
    TEST_ENSURE(iter.address() == array);
    TEST_ENSURE(iter.operator->() == array);
    TEST_ENSURE(iter.base().address() == array);

    T first = *iter;
    TEST_ENSURE(first == makeObject<T>(1, &counter));

    T third = iter[2];
    TEST_ENSURE(third == makeObject<T>(3, &counter));

    T second(*(iter + 1));
    TEST_ENSURE(second == makeObject<T>(2, &counter));

    if constexpr (TestObjectT<T>) {
        TEST_ENSURE(array[0].resource() == nullptr);
        TEST_ENSURE(array[1].resource() == nullptr);
        TEST_ENSURE(array[2].resource() == nullptr);
    }

    return 0;
}

[[no_inline]] constexpr mini::int32 testDefault()
{
    MoveIterator<PtrIterator<mini::int32*>> iter;
    TEST_ENSURE(iter.base() == PtrIterator<mini::int32*>());
    TEST_ENSURE(iter.address() == nullptr);
    TEST_ENSURE(iter == MoveIterator<PtrIterator<mini::int32*>>());

    return 0;
}

[[no_inline]] constexpr mini::int32 testConstMoveAccess()
{
    TestCounter counter;

    CopyableObject array[] = {
        CopyableObject(1, &counter),
        CopyableObject(2, &counter),
    };

    MoveIterator<PtrIterator<CopyableObject const*>> iter(PtrIterator<CopyableObject const*>(array + 0));
    CopyableObject copied = *iter;
    TEST_ENSURE(copied.value() == 1);
    TEST_ENSURE(array[0].resource() != nullptr);
    TEST_ENSURE(array[0].value() == 1);

    return 0;
}

[[no_inline]] constexpr mini::int32 testArrow()
{
    TrivialObject array[] = {
        {.x = 1, .y = 1},
        {.x = 2, .y = 2},
    };
    MoveIterator<PtrIterator<TrivialObject*>> iter(PtrIterator<TrivialObject*>(array + 0));
    TEST_ENSURE(iter->x == 1);

    iter->x = 3;
    TEST_ENSURE(array[0].x == 3);

    return 0;
}

[[no_inline]] constexpr mini::int32 testBase()
{
    mini::int32 array[] = {1, 2, 3};
    PtrIterator<mini::int32*> ptr(array + 1);
    MoveIterator<PtrIterator<mini::int32*>> iter(ptr);

    PtrIterator<mini::int32*> const& ref = iter.base();
    TEST_ENSURE(&ref == &iter.base());
    TEST_ENSURE(ref == ptr);

    PtrIterator<mini::int32*> moved = MoveIterator<PtrIterator<mini::int32*>>(ptr).base();
    TEST_ENSURE(moved == ptr);

    return 0;
}

[[no_inline]] constexpr mini::int32 testValid()
{
    mini::int32 array[] = {1, 2, 3};
    MoveIterator<ForwardIter<mini::int32>> const begin(ForwardIter<mini::int32>(array, array + 3));
    MoveIterator<ForwardIter<mini::int32>> const end(ForwardIter<mini::int32>(array + 3, array + 3));

    TEST_ENSURE(begin.valid());
    TEST_ENSURE(!end.valid());

    MoveIterator<PtrIterator<mini::int32*>> const ptr(PtrIterator<mini::int32*>(array + 0));
    TEST_ENSURE(ptr.valid());
    TEST_ENSURE(!MoveIterator<PtrIterator<mini::int32*>>().valid());

    return 0;
}

[[no_inline]] constexpr mini::int32 testValidWith()
{
    mini::int32 array[] = {1, 2, 3};
    mini::int32 other[] = {1, 2, 3};
    MoveIterator<ForwardIter<mini::int32>> const begin(ForwardIter<mini::int32>(array, array + 3));
    MoveIterator<ForwardIter<mini::int32>> const end(ForwardIter<mini::int32>(array + 3, array + 3));
    MoveIterator<ForwardIter<mini::int32>> const foreign(ForwardIter<mini::int32>(other, other + 3));

    TEST_ENSURE(begin.validWith(end));
    TEST_ENSURE(end.validWith(begin));
    TEST_ENSURE(begin.validWith(begin));
    TEST_ENSURE(!begin.validWith(foreign));
    TEST_ENSURE(!foreign.validWith(end));
    TEST_ENSURE(!begin.validWith(MoveIterator<ForwardIter<mini::int32>>()));

    MoveIterator<ForwardIter<mini::int32 const>> const cbegin(ForwardIter<mini::int32 const>(array, array + 3));
    TEST_ENSURE(cbegin.validWith(end));
    TEST_ENSURE(!cbegin.validWith(foreign));
    TEST_ENSURE(begin.validWith(cbegin));

    mini::ArrayView<mini::int32> view(array, 3);
    MoveIterator<mini::ArrayView<mini::int32>::ConstIterator> const first(view.begin());
    MoveIterator<mini::ArrayView<mini::int32>::ConstIterator> const middle(view.begin() + 1);
    MoveIterator<mini::ArrayView<mini::int32>::ConstIterator> const last(view.end());

    TEST_ENSURE(first.validWith(last));
    TEST_ENSURE(first.validWith(first));
    TEST_ENSURE(middle.validWith(last));
    TEST_ENSURE(middle.validWith(first));
    TEST_ENSURE(!last.validWith(first));
    TEST_ENSURE(!first.validWith(MoveIterator<mini::ArrayView<mini::int32>::ConstIterator>()));

    MoveIterator<PtrIterator<mini::int32*>> const ptrFirst(PtrIterator<mini::int32*>(array + 0));
    MoveIterator<PtrIterator<mini::int32*>> const ptrLast(PtrIterator<mini::int32*>(array + 3));
    TEST_ENSURE(ptrFirst.validWith(ptrLast));
    TEST_ENSURE(ptrLast.validWith(ptrFirst));
    TEST_ENSURE(!ptrFirst.validWith(MoveIterator<PtrIterator<mini::int32*>>()));

    return 0;
}

[[no_inline]] constexpr mini::int32 testIncrementDecrement()
{
    mini::int32 array[] = {1, 2, 3, 4};
    MoveIterator<PtrIterator<mini::int32*>> iter(PtrIterator<mini::int32*>(array + 0));

    ++iter;
    TEST_ENSURE(iter.address() == array + 1);

    MoveIterator<PtrIterator<mini::int32*>> post = iter++;
    TEST_ENSURE(post.address() == array + 1);
    TEST_ENSURE(iter.address() == array + 2);

    --iter;
    TEST_ENSURE(iter.address() == array + 1);

    post = iter--;
    TEST_ENSURE(post.address() == array + 1);
    TEST_ENSURE(iter.address() == array);

    MoveIterator<ForwardIter<mini::int32>> forward(ForwardIter<mini::int32>(array, array + 4));
    MoveIterator<ForwardIter<mini::int32>> forwardPost = forward++;
    TEST_ENSURE(forwardPost.address() == array);
    TEST_ENSURE((++forward).address() == array + 2);

    MoveIterator<BidirectionalIter<mini::int32>> bidirectional(BidirectionalIter<mini::int32>(array + 3, array + 4));
    MoveIterator<BidirectionalIter<mini::int32>> bidirectionalPost = bidirectional--;
    TEST_ENSURE(bidirectionalPost.address() == array + 3);
    TEST_ENSURE((--bidirectional).address() == array + 1);

    return 0;
}

[[no_inline]] constexpr mini::int32 testArithmetic()
{
    mini::int32 array[] = {1, 2, 3, 4, 5};
    MoveIterator<PtrIterator<mini::int32*>> iter(PtrIterator<mini::int32*>(array + 0));

    TEST_ENSURE(&(iter += 3) == &iter);
    TEST_ENSURE(iter.address() == array + 3);
    TEST_ENSURE(&(iter -= 2) == &iter);
    TEST_ENSURE(iter.address() == array + 1);

    MoveIterator<PtrIterator<mini::int32*>> forward = iter + 2;
    TEST_ENSURE(forward.address() == array + 3);
    TEST_ENSURE(iter.address() == array + 1);

    MoveIterator<PtrIterator<mini::int32*>> backward = forward - 3;
    TEST_ENSURE(backward.address() == array);

    MoveIterator<PtrIterator<mini::int32*>> commuted = 3 + iter;
    TEST_ENSURE(commuted.address() == array + 4);

    TEST_ENSURE(forward - iter == 2);
    TEST_ENSURE(iter - forward == -2);

    MoveIterator<PtrIterator<mini::int32 const*>> citer(PtrIterator<mini::int32 const*>(array + 4));
    TEST_ENSURE(citer - iter == 3);
    TEST_ENSURE(iter - citer == -3);

    return 0;
}

[[no_inline]] constexpr mini::int32 testCompare()
{
    mini::int32 array[] = {1, 2, 3};
    MoveIterator<PtrIterator<mini::int32*>> first(PtrIterator<mini::int32*>(array + 0));
    MoveIterator<PtrIterator<mini::int32*>> second(PtrIterator<mini::int32*>(array + 1));
    MoveIterator<PtrIterator<mini::int32 const*>> cfirst(PtrIterator<mini::int32 const*>(array + 0));

    TEST_ENSURE(first == cfirst);
    TEST_ENSURE(cfirst == first);
    TEST_ENSURE(first != second);
    TEST_ENSURE(second != cfirst);

    TEST_ENSURE(first < second);
    TEST_ENSURE(!(second < first));
    TEST_ENSURE(second > first);
    TEST_ENSURE(!(first > second));
    TEST_ENSURE(first <= second);
    TEST_ENSURE(first <= cfirst);
    TEST_ENSURE(!(second <= first));
    TEST_ENSURE(second >= first);
    TEST_ENSURE(first >= cfirst);
    TEST_ENSURE(!(first >= second));
    TEST_ENSURE(cfirst < second);

    TEST_ENSURE((first <=> second) < 0);
    TEST_ENSURE((second <=> first) > 0);
    TEST_ENSURE((first <=> cfirst) == 0);

    MoveIterator<ForwardIter<mini::int32>> forward(ForwardIter<mini::int32>(array, array + 3));
    MoveIterator<ForwardIter<mini::int32 const>> cforward(ForwardIter<mini::int32 const>(array, array + 3));
    TEST_ENSURE(forward == cforward);
    TEST_ENSURE(++forward != cforward);

    return 0;
}

[[no_inline]] constexpr mini::int32 testConversion()
{
    mini::int32 array[] = {1, 2, 3};
    MoveIterator<PtrIterator<mini::int32*>> iter(PtrIterator<mini::int32*>(array + 1));

    MoveIterator<PtrIterator<mini::int32 const*>> citer(iter);
    TEST_ENSURE(citer.address() == array + 1);
    TEST_ENSURE(*citer == 2);

    MoveIterator<PtrIterator<mini::int32 const*>> implicit = iter;
    TEST_ENSURE(implicit == iter);

    MoveIterator<PtrIterator<mini::int32 const*>> assigned;
    TEST_ENSURE(&(assigned = iter) == &assigned);
    TEST_ENSURE(assigned.address() == array + 1);

    MoveIterator<ForwardIter<mini::int32>> forward(ForwardIter<mini::int32>(array, array + 3));
    MoveIterator<ForwardIter<mini::int32 const>> cforward = forward;
    TEST_ENSURE(cforward.address() == array);
    TEST_ENSURE(cforward.validWith(
        MoveIterator<ForwardIter<mini::int32 const>>(ForwardIter<mini::int32 const>(array + 3, array + 3))));
    TEST_ENSURE(cforward.validWith(forward));

    return 0;
}

[[no_inline]] constexpr mini::int32 testCheckedBounds()
{
    mini::int32 array[] = {0, 1, 2, 3, 0};
    mini::ArrayView<mini::int32> view(array + 1, 3);
    MoveIterator<mini::ArrayView<mini::int32>::ConstIterator> iter(view.begin());

    TEST_ENSURE(iter.valid());
    TEST_ENSURE(!(iter - 1).valid());
    TEST_ENSURE((iter + 2).valid());
    TEST_ENSURE(!(iter + 3).valid());

    TEST_ENSURE(iter.validWith(iter + 3));
    TEST_ENSURE((iter + 2).validWith(iter));
    TEST_ENSURE(!(iter - 1).validWith(iter + 3));
    TEST_ENSURE(!iter.validWith(iter - 1));
    TEST_ENSURE(!iter.validWith(iter + 4));
    TEST_ENSURE(!(iter + 3).validWith(iter + 3));

    return 0;
}

[[no_inline]] constexpr mini::int32 testDereferenceWithoutMove()
{
    TestCounter counter;

    MoveOnlyObject array[] = {
        MoveOnlyObject(1, &counter),
        MoveOnlyObject(2, &counter),
        MoveOnlyObject(3, &counter),
    };

    MoveIterator<PtrIterator<MoveOnlyObject*>> iter{PtrIterator<MoveOnlyObject*>(array + 1)};
    MoveOnlyObject&& ref = *iter;
    TEST_ENSURE(&ref == array + 1);
    TEST_ENSURE(ref.value() == 2);
    TEST_ENSURE(array[1].resource() != nullptr);

    MoveOnlyObject&& prev = iter[-1];
    TEST_ENSURE(&prev == array);
    TEST_ENSURE(array[0].resource() != nullptr);

    MoveOnlyObject moved = iter[-1];
    TEST_ENSURE(moved.value() == 1);
    TEST_ENSURE(array[0].resource() == nullptr);
    TEST_ENSURE(array[1].resource() != nullptr);
    TEST_ENSURE(array[2].resource() != nullptr);

    return 0;
}

[[no_inline]] constexpr mini::int32 testForwardMove()
{
    TestCounter counter;

    MoveOnlyObject source[] = {
        MoveOnlyObject(1, &counter),
        MoveOnlyObject(2, &counter),
        MoveOnlyObject(3, &counter),
    };
    MoveOnlyObject dest[] = {
        MoveOnlyObject(0, &counter),
        MoveOnlyObject(0, &counter),
        MoveOnlyObject(0, &counter),
    };

    MoveIterator<ForwardIter<MoveOnlyObject>> iter(ForwardIter<MoveOnlyObject>(source, source + 3));
    MoveIterator<ForwardIter<MoveOnlyObject>> end(ForwardIter<MoveOnlyObject>(source + 3, source + 3));

    MoveOnlyObject* out = dest;
    while (iter != end) {
        *out++ = *iter++;
    }

    TEST_ENSURE(out == dest + 3);
    TEST_ENSURE(dest[0].value() == 1);
    TEST_ENSURE(dest[1].value() == 2);
    TEST_ENSURE(dest[2].value() == 3);
    TEST_ENSURE(source[0].resource() == nullptr);
    TEST_ENSURE(source[1].resource() == nullptr);
    TEST_ENSURE(source[2].resource() == nullptr);

    return 0;
}

[[no_inline]] constexpr mini::int32 testReverseMove()
{
    TestCounter counter;

    MoveOnlyObject source[] = {
        MoveOnlyObject(1, &counter),
        MoveOnlyObject(2, &counter),
        MoveOnlyObject(3, &counter),
    };
    MoveOnlyObject dest[] = {
        MoveOnlyObject(0, &counter),
        MoveOnlyObject(0, &counter),
        MoveOnlyObject(0, &counter),
    };

    MoveIterator<PtrIterator<MoveOnlyObject*>> begin{PtrIterator<MoveOnlyObject*>(source)};
    MoveIterator<PtrIterator<MoveOnlyObject*>> iter{PtrIterator<MoveOnlyObject*>(source + 3)};

    MoveOnlyObject* out = dest;
    while (iter != begin) {
        *out++ = *--iter;
    }

    TEST_ENSURE(dest[0].value() == 3);
    TEST_ENSURE(dest[1].value() == 2);
    TEST_ENSURE(dest[2].value() == 1);
    TEST_ENSURE(source[0].resource() == nullptr);
    TEST_ENSURE(source[1].resource() == nullptr);
    TEST_ENSURE(source[2].resource() == nullptr);

    return 0;
}

int main()
{
    TEST_CONSTEXPR_TEMPLATE(testMoveAccess, CopyableObject);
    TEST_CONSTEXPR_TEMPLATE(testMoveAccess, MoveOnlyObject);

    TEST_CONSTEXPR(testDefault);
    TEST_CONSTEXPR(testConstMoveAccess);
    TEST_CONSTEXPR(testArrow);
    TEST_CONSTEXPR(testBase);
    TEST_CONSTEXPR(testValid);
    TEST_CONSTEXPR(testValidWith);
    TEST_CONSTEXPR(testIncrementDecrement);
    TEST_CONSTEXPR(testArithmetic);
    TEST_CONSTEXPR(testCompare);
    TEST_CONSTEXPR(testConversion);

    TEST_CONSTEXPR(testCheckedBounds);
    TEST_CONSTEXPR(testDereferenceWithoutMove);
    TEST_CONSTEXPR(testForwardMove);
    TEST_CONSTEXPR(testReverseMove);

    return 0;
}
