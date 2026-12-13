export module mini.core:swap;

import :type.construct;
import :type.assign;
import :move;

namespace mini {

export template <typename T>
constexpr void swap(T& lhs, T& rhs) noexcept(NoThrowMoveConstructibleT<T> && NoThrowMoveAssignableT<T>)
    requires(MoveConstructibleT<T> && MoveAssignableT<T>)
{
    T tmp(moveCast(lhs));
    lhs = moveCast(rhs);
    rhs = moveCast(tmp);
}

} // namespace mini