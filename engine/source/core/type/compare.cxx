module;

#include <compare>

export module mini.core:type.compare;

import :type.transform;
import :type.convert;
import :type.common;

namespace mini {

template <typename T, typename U>
concept WeaklyEqualityComparableWithT = //
    requires(RemoveReferenceT<T> const& lhs, RemoveReferenceT<U> const& rhs) {
        { lhs == rhs } -> BooleanTestableT;
        { lhs != rhs } -> BooleanTestableT;
        { rhs == lhs } -> BooleanTestableT;
        { rhs != lhs } -> BooleanTestableT;
    };

template <typename T, typename U>
concept PartiallyOrderedWithT = //
    requires(RemoveReferenceT<T> const& lhs, RemoveReferenceT<U> const& rhs) {
        { lhs < rhs } -> BooleanTestableT;
        { lhs > rhs } -> BooleanTestableT;
        { lhs <= rhs } -> BooleanTestableT;
        { lhs >= rhs } -> BooleanTestableT;
        { rhs < lhs } -> BooleanTestableT;
        { rhs > lhs } -> BooleanTestableT;
        { rhs <= lhs } -> BooleanTestableT;
        { rhs >= lhs } -> BooleanTestableT;
    };

template <typename T, typename U>
concept ComparisonCommonTypeWithT = CommonReferenceWithT<RemoveReferenceT<T>, RemoveReferenceT<U>>;

export template <typename T>
concept EqualityComparableT = WeaklyEqualityComparableWithT<T, T>;

export template <typename T, typename U>
concept EqualityComparableWithT =
    EqualityComparableT<T> &&                                                            //
    EqualityComparableT<U> &&                                                            //
    ComparisonCommonTypeWithT<T, U> &&                                                   //
    EqualityComparableT<CommonReferenceT<RemoveReferenceT<T>&, RemoveReferenceT<U>&>> && //
    WeaklyEqualityComparableWithT<T, U>;

export template <typename T>
concept ComparableT = EqualityComparableT<T> && PartiallyOrderedWithT<T, T>;

export template <typename T, typename U>
concept ComparableWithT =                                                                    //
    ComparableT<T> &&                                                                        //
    ComparableT<U> &&                                                                        //
    EqualityComparableWithT<T, U> &&                                                         //
    ComparableT<CommonReferenceT<RemoveReferenceT<T> const&, RemoveReferenceT<U> const&>> && //
    PartiallyOrderedWithT<T, U>;

export template <typename T>
concept ThreeWayComparableT = std::three_way_comparable<T>; // TODO

export template <typename T, typename U>
concept ThreeWayComparableWithT = std::three_way_comparable_with<T, U>; // TODO

} // namespace mini