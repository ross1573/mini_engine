module;

#if HAS_BUILTIN(__builtin_unreachable)
#  define BUILTIN_UNREACHABLE() __builtin_unreachable()
#elif MSVC
#  define BUILTIN_UNREACHABLE() __assume(false)
#else
#  define BUILTIN_UNREACHABLE()
#endif // BUILTIN_UNREACHABLE

export module mini.core:unreachable;

namespace mini {

export constexpr void unreachable()
{
    BUILTIN_UNREACHABLE();
}

} // namespace mini