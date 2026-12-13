export module mini.core:declval;

import :type.config;
import :type.operation;

namespace mini {

export template <typename T>
AddRValueReferenceT<T> declval() noexcept
{
    UNSUPPORTED("declval should not be evaluated");
}

} // namespace mini