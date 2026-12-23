export module mini.core:move;

import :type.transform;

namespace mini {

export template <typename T>
[[nodiscard]] constexpr RemoveReferenceT<T>&& moveCast(T&& arg) noexcept
{
    return static_cast<RemoveReferenceT<T>&&>(arg);
}

} // namespace mini