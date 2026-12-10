#pragma once

#include "Red/Shared/Serialization.hpp"

namespace Red
{
struct IBufferAsyncProxy
{
    virtual ~IBufferAsyncProxy() = 0;     // 00
    virtual uint32_t GetSize() = 0;       // 08
    virtual void sub_10(uint64_t a1) = 0; // 10
    virtual void sub_18(uint64_t a1) = 0; // 18
    virtual bool IsMemoryFile() = 0;      // 20

    static void Clone(void*& aDst, void* aSrc);
};
RED4EXT_ASSERT_SIZE(IBufferAsyncProxy, 0x8);

struct AsyncSourceBufferAsyncProxySetup
{
    IAsyncSourcePtr source; // 00
    uint32_t dataOffset{};  // 10
    uint32_t memorySize{};  // 14
    uint32_t diskSize{};    // 18
    uint32_t pad1C{};       // 1C
};
RED4EXT_ASSERT_SIZE(AsyncSourceBufferAsyncProxySetup, 0x20);

struct AsyncSourceBufferAsyncProxy : IBufferAsyncProxy
{
    AsyncSourceBufferAsyncProxy() = delete;

    static AsyncSourceBufferAsyncProxy* Create(const AsyncSourceBufferAsyncProxySetup& aSetup);

    AsyncSourceBufferAsyncProxySetup setup; // 08
};
RED4EXT_ASSERT_SIZE(AsyncSourceBufferAsyncProxy, 0x28);

struct MemoryFileBufferAsyncProxySetup
{
    IFile* file{nullptr};  // 00
    uint32_t dataOffset{}; // 08
    uint32_t memorySize{}; // 0C
    uint32_t diskSize{};   // 10
};
RED4EXT_ASSERT_SIZE(MemoryFileBufferAsyncProxySetup, 0x18);

struct MemoryFileBufferAsyncProxy : IBufferAsyncProxy
{
    MemoryFileBufferAsyncProxy() = delete;
    bool LoadData(const MemoryFileBufferAsyncProxySetup& aSetup);

    static MemoryFileBufferAsyncProxy* Create(const MemoryFileBufferAsyncProxySetup& aSetup);

    MemoryFileBufferAsyncProxySetup setup; // 08
    BufferHandleRO unk18;                  // 18
    BufferHandleRO unk28;                  // 28
};
RED4EXT_ASSERT_SIZE(MemoryFileBufferAsyncProxy, 0x40);
}

namespace Raw::AsyncSourceBufferAsyncProxy
{
using VFT = Core::RawPtr<Red::AddressLib::AsyncSourceBufferAsyncProxy_VFT, uintptr_t>;
}

namespace Raw::MemoryFileBufferAsyncProxy
{
using VFT = Core::RawPtr<Red::AddressLib::MemoryFileBufferAsyncProxy_VFT, uintptr_t>;

constexpr auto LoadData = Core::RawFunc<
    /* addr = */ Red::AddressLib::MemoryFileBufferAsyncProxy_LoadData,
    /* type = */ bool (*)(Red::MemoryFileBufferAsyncProxy* aProxy,
                          const Red::MemoryFileBufferAsyncProxySetup& aSetup)>();
}

namespace Red
{
inline void IBufferAsyncProxy::Clone(void*& aDst, void* aSrc)
{
    auto* sourceProxy = reinterpret_cast<AsyncSourceBufferAsyncProxy*>(aSrc);

    if (sourceProxy->IsMemoryFile())
    {
        auto* memoryProxy = reinterpret_cast<MemoryFileBufferAsyncProxy*>(aSrc);
        aDst = MemoryFileBufferAsyncProxy::Create(memoryProxy->setup);
    }
    else
    {
        aDst = AsyncSourceBufferAsyncProxy::Create(sourceProxy->setup);
    }
}

inline AsyncSourceBufferAsyncProxy* AsyncSourceBufferAsyncProxy::Create(const AsyncSourceBufferAsyncProxySetup& aSetup)
{
    auto* allocator = Memory::ResourceAllocator::Get();

    auto* instance = allocator->Alloc<AsyncSourceBufferAsyncProxy>();
    std::memset(reinterpret_cast<void*>(instance), 0, sizeof(AsyncSourceBufferAsyncProxy));
    *reinterpret_cast<uintptr_t*>(instance) = Raw::AsyncSourceBufferAsyncProxy::VFT::GetAddress();

    instance->setup = aSetup;

    return instance;
}

inline MemoryFileBufferAsyncProxy* MemoryFileBufferAsyncProxy::Create(const MemoryFileBufferAsyncProxySetup& aSetup)
{
    auto* allocator = Memory::ResourceAllocator::Get();

    auto* instance = allocator->Alloc<MemoryFileBufferAsyncProxy>();
    std::memset(reinterpret_cast<void*>(instance), 0, sizeof(AsyncSourceBufferAsyncProxy));
    *reinterpret_cast<uintptr_t*>(instance) = Raw::MemoryFileBufferAsyncProxy::VFT::GetAddress();

    instance->setup = aSetup;

    auto initialOffset = instance->setup.file->GetOffset();
    Raw::MemoryFileBufferAsyncProxy::LoadData(instance, instance->setup);
    instance->setup.file->Seek(static_cast<int64_t>(initialOffset));

    return instance;
}

inline bool MemoryFileBufferAsyncProxy::LoadData(const MemoryFileBufferAsyncProxySetup& aSetup)
{
    return Raw::MemoryFileBufferAsyncProxy::LoadData(this, aSetup);
}

inline void CopyBuffer(DataBuffer& aDst, const DataBuffer& aSrc)
{
    if (aSrc.buffer.data)
    {
        aDst.buffer.Initialize(aSrc.buffer.GetAllocator(), aSrc.buffer.size, aSrc.buffer.alignment);
        std::memcpy(aDst.buffer.data, aSrc.buffer.data, aSrc.buffer.size);
    }
}

inline void CopyBuffer(DeferredDataBuffer& aDst, const DeferredDataBuffer& aSrc)
{
    if (aSrc.unk30)
    {
        Red::IBufferAsyncProxy::Clone(aDst.unk30, aSrc.unk30);
    }
}
}
