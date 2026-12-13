export module mini.core:exchange;

import :type.construct;
import :type.convert;
import :forward;
import :move;

namespace mini {

export template <typename T, typename U = T>
constexpr T exchange(T& val, U&& newVal)
    requires(MoveConstructibleT<T> && ExplicitlyConvertibleToT<U, T>)
{
    T old(moveCast(val));
    val = static_cast<T>(forwardCast<U>(newVal));
    return old;
}

} // namespace mini