#pragma once

namespace Red
{
struct JobCompletionDeferral
{
    using AllocatorType = Memory::EngineAllocator;

    ~JobCompletionDeferral();

    const char* unk00;         // 00
    void* unk08;               // 08
    JobInternalHandle* handle; // 10
    uint32_t finished;         // 18
    uint32_t unk1C;            // 1C
};
RED4EXT_ASSERT_SIZE(JobCompletionDeferral, 0x20);
RED4EXT_ASSERT_OFFSET(JobCompletionDeferral, handle, 0x10);
RED4EXT_ASSERT_OFFSET(JobCompletionDeferral, finished, 0x18);

void WaitForJob(JobHandle& aJob);
}

namespace Raw::JobDispatcher
{
using Instance = Core::RawPtr<Red::AddressLib::JobDispatcher_Instance, void*>;

constexpr auto Wait = Core::RawFunc<
    /* addr = */ Red::AddressLib::JobDispatcher_Wait,
    /* type = */ bool (*)(void* aDispatcher, Red::JobInternalHandle* aJob, bool a3, uint32_t aTimeout, bool a5)>();
}

namespace Raw::JobCompletionDeferral
{
constexpr auto TryFinish = Core::RawFunc<
    /* addr = */ Red::AddressLib::JobCompletionDeferral_TryFinish,
    /* type = */ bool (*)(Red::JobCompletionDeferral* aDeferral)>();
}

namespace Red
{
inline JobCompletionDeferral::~JobCompletionDeferral()
{
    Raw::JobCompletionDeferral::TryFinish(this);
}
}

namespace Red
{
inline void WaitForJob(JobHandle& aJob)
{
    Raw::JobDispatcher::Wait(Raw::JobDispatcher::Instance::Ref(), aJob.internal, true, 0xFFFFFFFF, true);
}
}
