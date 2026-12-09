#pragma once

namespace Red
{
struct LightMutex
{
    LightMutex()
        : ownerThreadId(0)
        , entrantCounter(0)
        , reentrantCounter(0)
    {
        spinLock.Lock();
    }

    LightMutex(const LightMutex&) = delete;
    LightMutex(LightMutex&&) = delete;
    LightMutex& operator=(const LightMutex&) = delete;
    LightMutex& operator=(LightMutex&&) = delete;

    void Acquire()
    {
        thread_local uint32_t s_currentThreadId = GetCurrentThreadId();

        if (entrantCounter.fetch_add(1, std::memory_order_relaxed) > 0 &&
            ownerThreadId.load(std::memory_order_relaxed) != s_currentThreadId)
        {
            spinLock.Lock();
        }

        ownerThreadId.store(s_currentThreadId, std::memory_order_relaxed);
        ++reentrantCounter;
    }

    void Release()
    {
        const auto reentrantLeft = --reentrantCounter;
        if (reentrantLeft == 0)
        {
            ownerThreadId.store(0, std::memory_order_relaxed);
        }

        const auto entrantLeft = entrantCounter.fetch_sub(1, std::memory_order_relaxed) - 1;
        if (entrantLeft > 0 && reentrantLeft == 0)
        {
            spinLock.Unlock();
        }
    }

#pragma region STL
    void lock()
    {
        Acquire();
    }

    void unlock()
    {
        Release();
    }
#pragma endregion

    std::atomic<uint32_t> ownerThreadId; // 00
    std::atomic<int16_t> entrantCounter; // 04
    uint8_t reentrantCounter;            // 06
    SharedSpinLock spinLock;             // 07
};
RED4EXT_ASSERT_SIZE(LightMutex, 0x8);
RED4EXT_ASSERT_OFFSET(LightMutex, spinLock, 0x7);
}
