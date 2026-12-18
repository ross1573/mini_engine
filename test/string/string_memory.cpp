#include "string_define.h"

import mini.test;

template <typename T, typename CStr>
constexpr int testStrlen()
{
    T const one[] = {CStr::ch, T(0)};
    T const two[] = {CStr::ch, CStr::ch, T(0)};
    T const four[] = {CStr::ch, CStr::ch, CStr::ch, CStr::ch, T(0)};
    T const embedded[] = {CStr::ch, T(0), CStr::ch, T(0)};

    TEST_ENSURE(mini::memory::strlen(CStr::e) == 0);
    TEST_ENSURE(mini::memory::strlen(one) == 1);
    TEST_ENSURE(mini::memory::strlen(two) == 2);
    TEST_ENSURE(mini::memory::strlen(four) == 4);
    TEST_ENSURE(mini::memory::strlen(CStr::s) == 12);
    TEST_ENSURE(mini::memory::strlen(CStr::l) == 34);
    TEST_ENSURE(mini::memory::strlen(embedded) == 1);

    return 0;
}

template <typename T, typename CStr>
constexpr int testStrlenCount()
{
    T const padded[10] = {T('H'), T('i')};
    T const embedded[] = {CStr::ch, T(0), CStr::ch};

    TEST_ENSURE(mini::memory::strlen(CStr::s, 5) == 5);
    TEST_ENSURE(mini::memory::strlen(CStr::s, 3) == 3);
    TEST_ENSURE(mini::memory::strlen(CStr::s, 12) == 12);
    TEST_ENSURE(mini::memory::strlen(CStr::s, 13) == 12);
    TEST_ENSURE(mini::memory::strlen(CStr::s, 0) == 0);
    TEST_ENSURE(mini::memory::strlen(CStr::s_10, 10) == 10);
    TEST_ENSURE(mini::memory::strlen(CStr::e, 1) == 0);
    TEST_ENSURE(mini::memory::strlen(padded, 10) == 2);
    TEST_ENSURE(mini::memory::strlen(embedded, 3) == 1);

    return 0;
}

template <typename T, typename CStr>
constexpr int testStrfind()
{
    T const embedded[] = {CStr::ch, T(0), T('b'), T(0)};

    TEST_ENSURE(mini::memory::strfind(CStr::s, T('H')) == CStr::s);
    TEST_ENSURE(mini::memory::strfind(CStr::s, T('o')) == CStr::s + 4);
    TEST_ENSURE(mini::memory::strfind(CStr::s, T('!')) == CStr::s + 11);
    TEST_ENSURE(mini::memory::strfind(CStr::s, T(0)) == CStr::s + 12);
    TEST_ENSURE(mini::memory::strfind(CStr::s, T('z')) == nullptr);
    TEST_ENSURE(mini::memory::strfind(CStr::e, CStr::ch) == nullptr);
    TEST_ENSURE(mini::memory::strfind(CStr::e, T(0)) == CStr::e);
    TEST_ENSURE(mini::memory::strfind(embedded, T('b')) == nullptr);

    return 0;
}

template <typename T, typename CStr>
constexpr int testStrfindCount()
{
    T const embedded[] = {CStr::ch, T(0), T('b')};

    TEST_ENSURE(mini::memory::strfind(CStr::s, T('H'), 12) == CStr::s);
    TEST_ENSURE(mini::memory::strfind(CStr::s, T('e'), 12) == CStr::s + 1);
    TEST_ENSURE(mini::memory::strfind(CStr::s, T('o'), 12) == CStr::s + 4);
    TEST_ENSURE(mini::memory::strfind(CStr::s, T('!'), 12) == CStr::s + 11);
    TEST_ENSURE(mini::memory::strfind(CStr::s, T('z'), 12) == nullptr);
    TEST_ENSURE(mini::memory::strfind(CStr::s, T(0), 12) == nullptr);
    TEST_ENSURE(mini::memory::strfind(CStr::s, T(0), 13) == CStr::s + 12);
    TEST_ENSURE(mini::memory::strfind(CStr::s, T('o'), 4) == nullptr);
    TEST_ENSURE(mini::memory::strfind(CStr::s, T('o'), 5) == CStr::s + 4);
    TEST_ENSURE(mini::memory::strfind(CStr::s, T('H'), 0) == nullptr);
    TEST_ENSURE(mini::memory::strfind(embedded, T('b'), 3) == embedded + 2);
    TEST_ENSURE(mini::memory::strfind(static_cast<T const*>(nullptr), T(0), 0) == nullptr);

    return 0;
}

template <typename T, typename CStr>
constexpr int testStrfill()
{
    T buffer[5] = {T('x'), T('x'), T('x'), T('x'), T('x')};

    TEST_ENSURE(mini::memory::strfill(buffer, CStr::ch, 3) == buffer);
    TEST_ENSURE(buffer[0] == CStr::ch && buffer[1] == CStr::ch && buffer[2] == CStr::ch);
    TEST_ENSURE(buffer[3] == T('x') && buffer[4] == T('x'));

    TEST_ENSURE(mini::memory::strfill(buffer, T('b'), 5) == buffer);
    TEST_ENSURE(buffer[0] == T('b') && buffer[1] == T('b') && buffer[2] == T('b'));
    TEST_ENSURE(buffer[3] == T('b') && buffer[4] == T('b'));

    TEST_ENSURE(mini::memory::strfill(buffer + 1, T(0), 2) == buffer + 1);
    TEST_ENSURE(buffer[0] == T('b') && buffer[1] == T(0) && buffer[2] == T(0));
    TEST_ENSURE(buffer[3] == T('b') && buffer[4] == T('b'));

    TEST_ENSURE(mini::memory::strfill(buffer, CStr::ch, 0) == buffer);
    TEST_ENSURE(buffer[0] == T('b'));

    TEST_ENSURE(mini::memory::strfill(static_cast<T*>(nullptr), CStr::ch, 0) == nullptr);

    return 0;
}

template <typename T, typename CStr>
constexpr int testStrcomp()
{
    T const s12[] = {T('1'), T('2'), T(0)};
    T const s123[] = {T('1'), T('2'), T('3'), T(0)};
    T const s124[] = {T('1'), T('2'), T('4'), T(0)};
    T const s133[] = {T('1'), T('3'), T('3'), T(0)};
    T const s223[] = {T('2'), T('2'), T('3'), T(0)};
    T const same[] = {T('1'), T('2'), T('3'), T(0)};

    TEST_ENSURE(mini::memory::strcomp(CStr::e, CStr::e) == 0);
    TEST_ENSURE(mini::memory::strcomp(s123, same) == 0);
    TEST_ENSURE(mini::memory::strcomp(s123, s124) < 0);
    TEST_ENSURE(mini::memory::strcomp(s124, s123) > 0);
    TEST_ENSURE(mini::memory::strcomp(s123, s133) < 0);
    TEST_ENSURE(mini::memory::strcomp(s133, s123) > 0);
    TEST_ENSURE(mini::memory::strcomp(s123, s223) < 0);
    TEST_ENSURE(mini::memory::strcomp(s223, s123) > 0);
    TEST_ENSURE(mini::memory::strcomp(s12, s123) < 0);
    TEST_ENSURE(mini::memory::strcomp(s123, s12) > 0);
    TEST_ENSURE(mini::memory::strcomp(CStr::e, s123) < 0);
    TEST_ENSURE(mini::memory::strcomp(s123, CStr::e) > 0);

    TEST_ENSURE(mini::memory::strcomp(CStr::s, CStr::l) < 0);
    TEST_ENSURE(mini::memory::strcomp(CStr::l, CStr::s) > 0);
    TEST_ENSURE(mini::memory::strcomp(CStr::s_10, CStr::s) < 0);
    TEST_ENSURE(mini::memory::strcomp(CStr::l_30, CStr::l) < 0);

    return 0;
}

template <typename T, typename CStr>
constexpr int testStrcompCount()
{
    T const s123[] = {T('1'), T('2'), T('3'), T(0)};
    T const s124[] = {T('1'), T('2'), T('4'), T(0)};
    T const s133[] = {T('1'), T('3'), T('3'), T(0)};
    T const s223[] = {T('2'), T('2'), T('3'), T(0)};
    T const embedded[] = {CStr::ch, T(0), T('b')};
    T const differentTail[] = {CStr::ch, T(0), T('c')};

    TEST_ENSURE(mini::memory::strcomp(CStr::e, CStr::e, 0) == 0);
    TEST_ENSURE(mini::memory::strcomp(static_cast<T const*>(nullptr), static_cast<T const*>(nullptr), 0) == 0);

    TEST_ENSURE(mini::memory::strcomp(s123, s124, 1) == 0);
    TEST_ENSURE(mini::memory::strcomp(s123, s223, 1) < 0);
    TEST_ENSURE(mini::memory::strcomp(s223, s123, 1) > 0);

    TEST_ENSURE(mini::memory::strcomp(s123, s124, 2) == 0);
    TEST_ENSURE(mini::memory::strcomp(s123, s133, 2) < 0);
    TEST_ENSURE(mini::memory::strcomp(s133, s123, 2) > 0);
    TEST_ENSURE(mini::memory::strcomp(s123, s223, 2) < 0);
    TEST_ENSURE(mini::memory::strcomp(s223, s123, 2) > 0);

    TEST_ENSURE(mini::memory::strcomp(s123, s123, 3) == 0);
    TEST_ENSURE(mini::memory::strcomp(s123, s124, 3) < 0);
    TEST_ENSURE(mini::memory::strcomp(s124, s123, 3) > 0);
    TEST_ENSURE(mini::memory::strcomp(s123, s133, 3) < 0);
    TEST_ENSURE(mini::memory::strcomp(s133, s123, 3) > 0);
    TEST_ENSURE(mini::memory::strcomp(s123, s223, 3) < 0);
    TEST_ENSURE(mini::memory::strcomp(s223, s123, 3) > 0);

    TEST_ENSURE(mini::memory::strcomp(CStr::s, CStr::l, 12) == 0);
    TEST_ENSURE(mini::memory::strcomp(CStr::s, CStr::s_10, 10) == 0);
    TEST_ENSURE(mini::memory::strcomp(CStr::s, CStr::l, 13) < 0);
    TEST_ENSURE(mini::memory::strcomp(CStr::l, CStr::s, 13) > 0);

    TEST_ENSURE(mini::memory::strcomp(embedded, differentTail, 3) < 0);
    TEST_ENSURE(mini::memory::strcomp(differentTail, embedded, 3) > 0);
    TEST_ENSURE(mini::memory::strcomp(embedded, differentTail, 2) == 0);

    return 0;
}

constexpr int testStrcompHighBit()
{
    char const high[] = "\x80";
    char const low[] = "a";

    TEST_ENSURE(mini::memory::strcomp(high, low) > 0);
    TEST_ENSURE(mini::memory::strcomp(low, high) < 0);
    TEST_ENSURE(mini::memory::strcomp(high, low, 1) > 0);
    TEST_ENSURE(mini::memory::strcomp(low, high, 1) < 0);

    return 0;
}

int main()
{
    TEST_STRING(testStrlen, char);
    TEST_STRING(testStrlen, mini::wchar);
    TEST_STRING(testStrlen, mini::char8);
    TEST_STRING(testStrlen, mini::char16);
    TEST_STRING(testStrlen, mini::char32);

    TEST_STRING(testStrlenCount, char);
    TEST_STRING(testStrlenCount, mini::wchar);
    TEST_STRING(testStrlenCount, mini::char8);
    TEST_STRING(testStrlenCount, mini::char16);
    TEST_STRING(testStrlenCount, mini::char32);

    TEST_STRING(testStrfind, char);
    TEST_STRING(testStrfind, mini::wchar);
    TEST_STRING(testStrfind, mini::char8);
    TEST_STRING(testStrfind, mini::char16);
    TEST_STRING(testStrfind, mini::char32);

    TEST_STRING(testStrfindCount, char);
    TEST_STRING(testStrfindCount, mini::wchar);
    TEST_STRING(testStrfindCount, mini::char8);
    TEST_STRING(testStrfindCount, mini::char16);
    TEST_STRING(testStrfindCount, mini::char32);

    TEST_STRING(testStrfill, char);
    TEST_STRING(testStrfill, mini::wchar);
    TEST_STRING(testStrfill, mini::char8);
    TEST_STRING(testStrfill, mini::char16);
    TEST_STRING(testStrfill, mini::char32);

    TEST_STRING(testStrcomp, char);
    TEST_STRING(testStrcomp, mini::wchar);
    TEST_STRING(testStrcomp, mini::char8);
    TEST_STRING(testStrcomp, mini::char16);
    TEST_STRING(testStrcomp, mini::char32);

    TEST_STRING(testStrcompCount, char);
    TEST_STRING(testStrcompCount, mini::wchar);
    TEST_STRING(testStrcompCount, mini::char8);
    TEST_STRING(testStrcompCount, mini::char16);
    TEST_STRING(testStrcompCount, mini::char32);

    TEST_CONSTEXPR(testStrcompHighBit);

    return 0;
}
