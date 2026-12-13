module;

#include <intrin.h>

#if MSVC
#  if ARCH_ARM64
#    define PAUSE() __isb(_ARM64_BARRIER_SY)
#  elif ARCH_X86
#    define PAUSE() _mm_pause()
#  else
#    define PAUSE() __nop()
#  endif
#elif CLANG
#  if ARCH_ARM64
#    define PAUSE() asm volatile("isb")
#  elif ARCH_X86
#    define PAUSE() __builtin_ia32_pause();
#  else
#    define PAUSE() asm volatile("", , , "memory")
#  endif
#endif

export module mini.core:atomic_platform_wait;

import :type.config;

namespace mini {

#if ARCH_ARM64 || ARCH_X86_64
using AtomicContention = int64;
#endif

template <typename T>
struct AtomicWaitableT : false_t { };

template <typename T>
    requires(sizeof(T) == 1)
struct AtomicWaitableT<T> : true_t {
    typedef uint8 Type;
};

template <typename T>
    requires(sizeof(T) == 2)
struct AtomicWaitableT<T> : true_t {
    typedef uint16 Type;
};

template <typename T>
    requires(sizeof(T) == 4)
struct AtomicWaitableT<T> : true_t {
    typedef uint32 Type;
};

template <typename T>
    requires(sizeof(T) == 8)
struct AtomicWaitableT<T> : true_t {
    typedef uint64 Type;
};

CORE_API inline void atomicRelax()
{
    PAUSE();
}

CORE_API void waitOnAddress(AtomicContention const volatile*, AtomicContention, size_t);
CORE_API void notifyOnAddress(AtomicContention const volatile*, size_t);
CORE_API void notifyAllOnAddress(AtomicContention const volatile*, size_t);

} // namespace mini