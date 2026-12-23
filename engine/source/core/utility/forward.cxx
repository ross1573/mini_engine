export module mini.core:forward;

import :type.transform;

namespace mini {

export template <typename T>
[[nodiscard]] constexpr T&& forwardCast(RemoveReferenceT<T>& arg) noexcept
{
    return static_cast<T&&>(arg);
};

export template <typename T>
[[nodiscard]] constexpr T&& forwardCast(RemoveReferenceT<T>&& arg) noexcept
{
    return static_cast<T&&>(arg);
};

} // namespace mini