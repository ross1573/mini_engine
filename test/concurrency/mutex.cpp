#include <chrono>
#include <thread>

import mini.test;

using mini::Atomic;
using mini::MemoryOrder;
using mini::Mutex;
using mini::RecursiveMutex;

template <typename MutexT>
bool tryLockFromOtherThread(MutexT& mutex)
{
    bool locked = false;

    std::thread thread([&mutex, &locked]() {
        locked = mutex.tryLock();
        if (locked) {
            mutex.unlock();
        }
    });
    thread.join();

    return locked;
}

mini::int32 testMutexCtor()
{
    Mutex mutex;
    TEST_ENSURE(mutex.tryLock() == true);
    mutex.unlock();

    return 0;
}

mini::int32 testMutexLock()
{
    Mutex mutex;
    mutex.lock();
    mutex.unlock();
    mutex.lock();
    mutex.unlock();

    Atomic<mini::int32> acquired(0);
    mutex.lock();

    std::thread thread([&mutex, &acquired]() {
        mutex.lock();
        acquired.store(1, MemoryOrder::release);
        mutex.unlock();
    });

    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    TEST_ENSURE(acquired.load(MemoryOrder::acquire) == 0);

    mutex.unlock();
    thread.join();
    TEST_ENSURE(acquired.load(MemoryOrder::acquire) == 1);

    TEST_ENSURE(mutex.tryLock() == true);
    mutex.unlock();

    return 0;
}

mini::int32 testMutexTryLock()
{
    Mutex mutex;
    TEST_ENSURE(mutex.tryLock() == true);
    TEST_ENSURE(tryLockFromOtherThread(mutex) == false);
    TEST_ENSURE(tryLockFromOtherThread(mutex) == false);

    mutex.unlock();
    TEST_ENSURE(tryLockFromOtherThread(mutex) == true);
    TEST_ENSURE(mutex.tryLock() == true);
    mutex.unlock();

    mutex.lock();
    TEST_ENSURE(tryLockFromOtherThread(mutex) == false);
    mutex.unlock();
    TEST_ENSURE(tryLockFromOtherThread(mutex) == true);

    Atomic<mini::int32> held(0);
    Atomic<mini::int32> released(0);
    std::thread owner([&mutex, &held, &released]() {
        mutex.lock();
        held.store(1, MemoryOrder::release);
        while (released.load(MemoryOrder::acquire) == 0) {
            std::this_thread::yield();
        }
        mutex.unlock();
    });

    while (held.load(MemoryOrder::acquire) == 0) {
        std::this_thread::yield();
    }
    TEST_ENSURE(mutex.tryLock() == false);
    released.store(1, MemoryOrder::release);
    owner.join();
    TEST_ENSURE(mutex.tryLock() == true);
    mutex.unlock();

    return 0;
}

mini::int32 testMutexNativeHandle()
{
    Mutex mutex;
    Mutex other;
    TEST_ENSURE(mutex.nativeHandle() != nullptr);
    TEST_ENSURE(mutex.nativeHandle() == mutex.nativeHandle());
    TEST_ENSURE(mutex.nativeHandle() != other.nativeHandle());

    return 0;
}

mini::int32 testRecursiveMutexCtor()
{
    RecursiveMutex mutex;
    TEST_ENSURE(mutex.tryLock() == true);
    mutex.unlock();

    return 0;
}

mini::int32 testRecursiveMutexLock()
{
    RecursiveMutex mutex;
    mutex.lock();
    mutex.lock();
    TEST_ENSURE(mutex.tryLock() == true);
    mutex.unlock();
    mutex.unlock();
    mutex.unlock();
    TEST_ENSURE(tryLockFromOtherThread(mutex) == true);

    Atomic<mini::int32> acquired(0);
    mutex.lock();
    mutex.lock();

    std::thread thread([&mutex, &acquired]() {
        mutex.lock();
        mutex.lock();
        acquired.store(1, MemoryOrder::release);
        mutex.unlock();
        mutex.unlock();
    });

    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    TEST_ENSURE(acquired.load(MemoryOrder::acquire) == 0);

    mutex.unlock();
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    TEST_ENSURE(acquired.load(MemoryOrder::acquire) == 0);

    mutex.unlock();
    thread.join();
    TEST_ENSURE(acquired.load(MemoryOrder::acquire) == 1);

    TEST_ENSURE(mutex.tryLock() == true);
    mutex.unlock();

    return 0;
}

mini::int32 testRecursiveMutexTryLock()
{
    RecursiveMutex mutex;
    TEST_ENSURE(mutex.tryLock() == true);
    TEST_ENSURE(mutex.tryLock() == true);
    mutex.lock();
    TEST_ENSURE(mutex.tryLock() == true);
    TEST_ENSURE(tryLockFromOtherThread(mutex) == false);

    mutex.unlock();
    TEST_ENSURE(tryLockFromOtherThread(mutex) == false);
    mutex.unlock();
    TEST_ENSURE(tryLockFromOtherThread(mutex) == false);
    mutex.unlock();
    TEST_ENSURE(tryLockFromOtherThread(mutex) == false);
    mutex.unlock();
    TEST_ENSURE(tryLockFromOtherThread(mutex) == true);

    Atomic<mini::int32> held(0);
    Atomic<mini::int32> released(0);
    bool ownerRelocked = false;
    std::thread owner([&mutex, &held, &released, &ownerRelocked]() {
        mutex.lock();
        ownerRelocked = mutex.tryLock();
        held.store(1, MemoryOrder::release);
        while (released.load(MemoryOrder::acquire) == 0) {
            std::this_thread::yield();
        }
        if (ownerRelocked) {
            mutex.unlock();
        }
        mutex.unlock();
    });

    while (held.load(MemoryOrder::acquire) == 0) {
        std::this_thread::yield();
    }
    TEST_ENSURE(mutex.tryLock() == false);
    released.store(1, MemoryOrder::release);
    owner.join();
    TEST_ENSURE(ownerRelocked == true);
    TEST_ENSURE(mutex.tryLock() == true);
    mutex.unlock();

    return 0;
}

mini::int32 testRecursiveMutexNativeHandle()
{
    RecursiveMutex mutex;
    RecursiveMutex other;
    TEST_ENSURE(mutex.nativeHandle() != nullptr);
    TEST_ENSURE(mutex.nativeHandle() == mutex.nativeHandle());
    TEST_ENSURE(mutex.nativeHandle() != other.nativeHandle());

    return 0;
}

mini::int32 testMutexExclusion()
{
    constexpr mini::int32 threadCount = 4;
    constexpr mini::int32 iteration = 10000;

    Mutex mutex;
    mini::int32 counter = 0;

    auto worker = [&mutex, &counter]() {
        for (mini::int32 i = 0; i < iteration; ++i) {
            mutex.lock();
            ++counter;
            mutex.unlock();
        }
    };

    std::thread threads[threadCount];
    for (std::thread& thread : threads) {
        thread = std::thread(worker);
    }
    for (std::thread& thread : threads) {
        thread.join();
    }

    TEST_ENSURE(counter == threadCount * iteration);
    TEST_ENSURE(mutex.tryLock() == true);
    mutex.unlock();

    return 0;
}

mini::int32 testMutexTryLockExclusion()
{
    constexpr mini::int32 threadCount = 4;
    constexpr mini::int32 iteration = 10000;

    Mutex mutex;
    mini::int32 counter = 0;

    auto worker = [&mutex, &counter]() {
        for (mini::int32 i = 0; i < iteration; ++i) {
            while (!mutex.tryLock()) {
                std::this_thread::yield();
            }
            ++counter;
            mutex.unlock();
        }
    };

    std::thread threads[threadCount];
    for (std::thread& thread : threads) {
        thread = std::thread(worker);
    }
    for (std::thread& thread : threads) {
        thread.join();
    }

    TEST_ENSURE(counter == threadCount * iteration);

    return 0;
}

mini::int32 testRecursiveMutexExclusion()
{
    constexpr mini::int32 threadCount = 4;
    constexpr mini::int32 iteration = 10000;

    RecursiveMutex mutex;
    mini::int32 counter = 0;

    auto worker = [&mutex, &counter]() {
        for (mini::int32 i = 0; i < iteration; ++i) {
            mutex.lock();
            mutex.lock();
            ++counter;
            mutex.unlock();
            if (mutex.tryLock()) {
                ++counter;
                mutex.unlock();
            }
            mutex.unlock();
        }
    };

    std::thread threads[threadCount];
    for (std::thread& thread : threads) {
        thread = std::thread(worker);
    }
    for (std::thread& thread : threads) {
        thread.join();
    }

    TEST_ENSURE(counter == threadCount * iteration * 2);
    TEST_ENSURE(tryLockFromOtherThread(mutex) == true);

    return 0;
}

int main()
{
    TEST_FUNCTION(testMutexCtor);
    TEST_FUNCTION(testMutexLock);
    TEST_FUNCTION(testMutexTryLock);
    TEST_FUNCTION(testMutexNativeHandle);

    TEST_FUNCTION(testRecursiveMutexCtor);
    TEST_FUNCTION(testRecursiveMutexLock);
    TEST_FUNCTION(testRecursiveMutexTryLock);
    TEST_FUNCTION(testRecursiveMutexNativeHandle);

    TEST_FUNCTION(testMutexExclusion);
    TEST_FUNCTION(testMutexTryLockExclusion);
    TEST_FUNCTION(testRecursiveMutexExclusion);

    return 0;
}
