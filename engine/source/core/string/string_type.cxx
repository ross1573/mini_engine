export module mini.core:string_type;

import :type.config;
import :type.match;
import :type.transform;

namespace mini {

export template <typename T>
concept CharT = AnyOfT<RemoveConstVolatileT<T>, char, wchar, char8, char16, char32>;

} // namespace mini