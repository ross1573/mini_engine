module;

#include <os/lock.h>
#include <pthread.h>

#if DEBUG
#  define DEBUG_UNFAIR_LOCK_OWNER(x)     os_unfair_lock_assert_owner(x)
#  define DEBUG_UNFAIR_LOCK_NOT_OWNER(x) os_unfair_lock_assert_not_owner(x);
#else
#  define DEBUG_UNFAIR_LOCK_OWNER(x)
#  define DEBUG_UNFAIR_LOCK_NOT_OWNER(x)
#endif

export module mini.core:mutex_platform;

import :type.config;
import :assert;

namespace mini {

using PlatformMutex = os_unfair_lock;
using PlatformRecursiveMutex = pthread_mutex_t;

inline void mutexInitialize(PlatformMutex& mutex)
{
    // this macro just zero initialize the mutex value
    mutex = OS_UNFAIR_LOCK_INIT;
}

inline void mutexLock(PlatformMutex& mutex)
{
    DEBUG_UNFAIR_LOCK_NOT_OWNER(&mutex);
    os_unfair_lock_lock(&mutex);
}

inline void mutexUnlock(PlatformMutex& mutex)
{
    DEBUG_UNFAIR_LOCK_OWNER(&mutex);
    os_unfair_lock_unlock(&mutex);
}

inline bool mutexTryLock(PlatformMutex& mutex)
{
    return os_unfair_lock_trylock(&mutex);
}

inline void recursiveMutexInitialize(PlatformRecursiveMutex& mutex)
{
    pthread_mutexattr_t attr;
    int32 error = pthread_mutexattr_init(&attr);
    if (error != 0) {
        goto init_error;
    }

    error = pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE);
    if (error != 0) {
        pthread_mutexattr_destroy(&attr);
        goto init_error;
    }

    error = pthread_mutex_init(&mutex, &attr);
    if (error != 0) {
        pthread_mutexattr_destroy(&attr);
        goto init_error;
    }

    error = pthread_mutexattr_destroy(&attr);
    if (error != 0) {
        pthread_mutex_destroy(&mutex);
        goto init_error;
    }

    return;

init_error:
    ASSERT(error, "failed to initialize mutex. error: {}", error);
}

inline void recursiveMutexLock(PlatformRecursiveMutex& mutex)
{
    [[maybe_unused]] int32 error = pthread_mutex_lock(&mutex);
    ASSERT(error == 0, "failed to lock pthread_mutex. error: {}", error);
}

inline void recursiveMutexUnlock(PlatformRecursiveMutex& mutex)
{
    [[maybe_unused]] int32 error = pthread_mutex_unlock(&mutex);
    ASSERT(error == 0, "failed to unlock pthread_mutex. error: {}", error);
}

inline bool recursiveMutexTryLock(PlatformRecursiveMutex& mutex)
{
    return pthread_mutex_trylock(&mutex) == 0;
}

inline void recursiveMutexDestroy(PlatformRecursiveMutex& mutex)
{
    [[maybe_unused]] int32 error = pthread_mutex_destroy(&mutex);
    ASSERT(error == 0, "failed to destroy pthread_mutex. error: {}", error);
}

} // namespace mini