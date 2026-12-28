#include <iterator>

import mini.test;

using mini::PtrIterator;

template <typename T>
class ForwardIter {
public:
    typedef T Value;
    typedef T* Pointer;
    typedef T& Reference;

protected:
    T* m_ptr = nullptr;

public:
    constexpr ForwardIter() noexcept = default;
    explicit constexpr ForwardIter(T* ptr) noexcept
        : m_ptr(ptr)
    {
    }

    [[nodiscard]] constexpr bool valid() const noexcept { return m_ptr != nullptr; }
    [[nodiscard]] constexpr bool validWith(ForwardIter other) const noexcept
    {
        return m_ptr != nullptr && other.m_ptr != nullptr;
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

    constexpr bool operator==(ForwardIter const&) const noexcept = default;
};

template <typename T>
class BidirectionalIter : public ForwardIter<T> {
public:
    constexpr BidirectionalIter() noexcept = default;
    explicit constexpr BidirectionalIter(T* ptr) noexcept
        : ForwardIter<T>(ptr)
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

    constexpr bool operator==(BidirectionalIter const&) const noexcept = default;
};

template <typename T>
class Container {
public:
    typedef ForwardIter<T> Iterator;
    typedef ForwardIter<T const> ConstIterator;

    T m_data[3];

    [[nodiscard]] constexpr Iterator begin() noexcept { return Iterator(m_data); }
    [[nodiscard]] constexpr Iterator end() noexcept { return Iterator(m_data + 3); }
    [[nodiscard]] constexpr ConstIterator begin() const noexcept { return ConstIterator(m_data); }
    [[nodiscard]] constexpr ConstIterator end() const noexcept { return ConstIterator(m_data + 3); }
};

template <typename T>
class ConstContainer {
public:
    typedef ForwardIter<T const> ConstIterator;

    T m_data[2];

    [[nodiscard]] constexpr ConstIterator begin() const noexcept { return ConstIterator(m_data); }
    [[nodiscard]] constexpr ConstIterator end() const noexcept { return ConstIterator(m_data + 2); }
};

[[no_inline]] constexpr mini::int32 testBeginEnd()
{
    Container<mini::int32> container{
        .m_data = {1, 2, 3},
    };
    Container<mini::int32> const& constContainer = container;

    TEST_ENSURE(mini::begin(container).address() == container.m_data);
    TEST_ENSURE(mini::end(container).address() == container.m_data + 3);
    TEST_ENSURE(mini::begin(constContainer).address() == container.m_data);
    TEST_ENSURE(mini::end(constContainer).address() == container.m_data + 3);
    TEST_ENSURE(mini::cbegin(container).address() == container.m_data);
    TEST_ENSURE(mini::cend(container).address() == container.m_data + 3);

    *mini::begin(container) = 10;
    TEST_ENSURE(container.m_data[0] == 10);

    ConstContainer<mini::int32> constOnly{
        .m_data = {4, 5},
    };
    TEST_ENSURE(mini::begin(constOnly).address() == constOnly.m_data);
    TEST_ENSURE(mini::end(constOnly).address() == constOnly.m_data + 2);
    TEST_ENSURE(mini::cbegin(constOnly).address() == constOnly.m_data);
    TEST_ENSURE(mini::cend(constOnly).address() == constOnly.m_data + 2);

    return 0;
}

[[no_inline]] constexpr mini::int32 testStdIteratorOperations()
{
    mini::int32 data[] = {1, 2, 3, 4};

    ForwardIter<mini::int32> first(data);
    ForwardIter<mini::int32> last(data + 4);
    TEST_ENSURE(std::distance(first, last) == 4);

    std::advance(first, 3);
    TEST_ENSURE(*first == 4);

    BidirectionalIter<mini::int32> bidirectional(data + 3);
    std::advance(bidirectional, -2);
    TEST_ENSURE(*bidirectional == 2);
    TEST_ENSURE(std::prev(bidirectional).address() == data);

    PtrIterator<mini::int32*> ptrFirst(data);
    PtrIterator<mini::int32*> ptrLast(data + 4);
    TEST_ENSURE(std::distance(ptrFirst, ptrLast) == 4);
    TEST_ENSURE(std::distance(ptrLast, ptrFirst) == -4); // NOLINT

    return 0;
}

[[no_inline]] constexpr mini::int32 testValidForward()
{
    mini::int32 data[] = {0, 1, 2, 3, 4, 5, 0};
    mini::ArrayView<mini::int32> view(data + 1, 5);

    TEST_ENSURE(mini::validForward(view.begin(), view.end()));
    TEST_ENSURE(mini::validForward(view.begin() + 1, view.begin() + 3));
    TEST_ENSURE(mini::validForward(view.begin() + 4, view.end()));
    TEST_ENSURE(mini::validForward(view.begin(), view.begin()));
    TEST_ENSURE(mini::validForward(view.begin() + 2, view.begin() + 2));
    TEST_ENSURE(mini::validForward(view.end(), view.end()));

    TEST_ENSURE(!mini::validForward(view.begin() + 3, view.begin() + 1));
    TEST_ENSURE(!mini::validForward(view.end(), view.begin()));
    TEST_ENSURE(!mini::validForward(view.begin(), view.end() + 1));
    TEST_ENSURE(!mini::validForward(view.begin() - 1, view.end()));
    TEST_ENSURE(!mini::validForward(view.begin(), mini::ArrayView<mini::int32>::ConstIterator()));

    PtrIterator<mini::int32*> first(data);
    PtrIterator<mini::int32*> last(data + 7);
    TEST_ENSURE(mini::validForward(first, last));
    TEST_ENSURE(mini::validForward(first, first));
    TEST_ENSURE(!mini::validForward(last, first));
    TEST_ENSURE(!mini::validForward(first, PtrIterator<mini::int32*>()));

    return 0;
}

[[no_inline]] constexpr mini::int32 testValidBackward()
{
    mini::int32 data[] = {0, 1, 2, 3, 4, 5, 0};
    mini::ArrayView<mini::int32> view(data + 1, 5);

    TEST_ENSURE(mini::validBackward(view.begin() + 3, view.begin() + 1));
    TEST_ENSURE(mini::validBackward(view.begin() + 4, view.begin()));
    TEST_ENSURE(mini::validBackward(view.begin(), view.begin()));
    TEST_ENSURE(mini::validBackward(view.begin() + 2, view.begin() + 2));
    TEST_ENSURE(mini::validBackward(view.end(), view.end()));

    TEST_ENSURE(!mini::validBackward(view.begin() + 1, view.begin() + 3));
    TEST_ENSURE(!mini::validBackward(view.begin(), view.begin() + 4));
    TEST_ENSURE(!mini::validBackward(view.end(), view.begin()));
    TEST_ENSURE(!mini::validBackward(view.begin() + 2, view.end() + 1));
    TEST_ENSURE(!mini::validBackward(view.begin() - 1, view.begin()));
    TEST_ENSURE(!mini::validBackward(view.begin() + 2, mini::ArrayView<mini::int32>::ConstIterator()));

    PtrIterator<mini::int32*> first(data);
    PtrIterator<mini::int32*> last(data + 6);
    TEST_ENSURE(mini::validBackward(last, first));
    TEST_ENSURE(mini::validBackward(last, last));
    TEST_ENSURE(!mini::validBackward(first, last));
    TEST_ENSURE(!mini::validBackward(last, PtrIterator<mini::int32*>()));

    return 0;
}

int main()
{
    TEST_CONSTEXPR(testBeginEnd);
    TEST_CONSTEXPR(testStdIteratorOperations);
    TEST_CONSTEXPR(testValidForward);
    TEST_CONSTEXPR(testValidBackward);

    return 0;
}
