#pragma once

#include "Red/Shared/Common.hpp"

namespace Red
{
struct WorldNodeInstanceParallelJob
{
    worldRuntimeSystemNodeStreaming* system; // 00
    uint32_t startIndex;                     // 08
    uint32_t endIndex;                       // 0C
};
RED4EXT_ASSERT_SIZE(WorldNodeInstanceParallelJob, 0x10);
RED4EXT_ASSERT_OFFSET(WorldNodeInstanceParallelJob, system, 0x0);
RED4EXT_ASSERT_OFFSET(WorldNodeInstanceParallelJob, startIndex, 0x08);
RED4EXT_ASSERT_OFFSET(WorldNodeInstanceParallelJob, endIndex, 0x0C);

struct WorldNodeInstanceSerialJob
{
    worldRuntimeSystemNodeStreaming* system; // 00
    uint64_t unk08;                          // 08
};
RED4EXT_ASSERT_SIZE(WorldNodeInstanceSerialJob, 0x10);
RED4EXT_ASSERT_OFFSET(WorldNodeInstanceSerialJob, system, 0x0);

struct WorldResourceLoadJob
{
    worldRuntimeSystemWorldStreaming* system;                 // 00
    SharedPtr<ResourceToken<Red::worldStreamingWorld>> token; // 08
};

struct WorldPersistentContentWrapper
{
    Handle<worldStreamingSector> sector;                // 00
    DynArray<Handle<worldINodeInstance>> nodeInstances; // 10
    bool isAttached;                                    // 20
};
RED4EXT_ASSERT_SIZE(WorldPersistentContentWrapper, 0x28);
RED4EXT_ASSERT_OFFSET(WorldPersistentContentWrapper, sector, 0x0);
RED4EXT_ASSERT_OFFSET(WorldPersistentContentWrapper, nodeInstances, 0x10);
RED4EXT_ASSERT_OFFSET(WorldPersistentContentWrapper, isAttached, 0x20);

struct WorldPersistentContentJob
{
    worldRuntimeSystemWorldStreaming* system; // 00
};
RED4EXT_ASSERT_SIZE(WorldPersistentContentJob, 0x8);
}

namespace Raw::StreamingGrid
{
constexpr auto CollectNodeParallel = Core::RawFunc<
    /* addr = */ Red::AddressLib::StreamingGrid_CollectNodeParallel,
    /* type = */ void (*)(uint64_t a1, uint64_t a2, Red::Vector3* aPosition, uint64_t a4, uint32_t a5)>();
}

namespace Raw::RuntimeSystemNodeStreaming
{
using NodeInstances = Core::OffsetPtr<0xB0, Red::HashSet<Red::Handle<Red::worldINodeInstance>>>;
using PendingAttachParallel = Core::OffsetPtr<0x188, Red::DynArray<Red::Handle<Red::worldINodeInstance>>>;
using PendingAttachSerial = Core::OffsetPtr<0x198, Red::DynArray<Red::Handle<Red::worldINodeInstance>>>;
using PendingDetachParallel = Core::OffsetPtr<0x1A8, Red::DynArray<Red::Handle<Red::worldINodeInstance>>>;
using PendingDetachSerial = Core::OffsetPtr<0x1B8, Red::DynArray<Red::Handle<Red::worldINodeInstance>>>;

constexpr auto AttachNodesParallelJob = Core::RawFunc<
    /* addr = */ Red::AddressLib::RuntimeSystemNodeStreaming_AttachNodesParallelJob,
    /* type = */ void (*)(Red::WorldNodeInstanceParallelJob* aJob, const Red::JobGroup& aJobGroup)>();

constexpr auto DetachNodesParallelJob = Core::RawFunc<
    /* addr = */ Red::AddressLib::RuntimeSystemNodeStreaming_DetachNodesParallelJob,
    /* type = */ void (*)(Red::WorldNodeInstanceParallelJob* aJob, const Red::JobGroup& aJobGroup)>();

constexpr auto ProcessNodesSerialJob = Core::RawFunc<
    /* addr = */ Red::AddressLib::RuntimeSystemNodeStreaming_ProcessNodesSerialJob,
    /* type = */ void (*)(Red::WorldNodeInstanceSerialJob* aJob, const Red::JobGroup& aJobGroup)>();

constexpr auto CleanupNodes = Core::RawFunc<
    /* addr = */ Red::AddressLib::RuntimeSystemNodeStreaming_CleanupNodes,
    /* type = */ void (*)(Red::worldRuntimeSystemNodeStreaming* aSystem)>();
}

namespace Raw::RuntimeSystemWorldStreaming
{
using PersistentContent = Core::OffsetPtr<0x238, Red::DynArray<Red::UniquePtr<Red::WorldPersistentContentWrapper>>>;
using StreamingWorld = Core::OffsetPtr<0x270, Red::Handle<Red::worldStreamingWorld>>;

constexpr auto LoadWorldResourceJob = Core::RawFunc<
    /* addr = */ Red::AddressLib::RuntimeSystemWorldStreaming_LoadWorldResourceJob,
    /* type = */ void (*)(Red::WorldResourceLoadJob* aJob, const Red::JobGroup& aJobGroup)>();

constexpr auto UnmountWorld = Core::RawFunc<
    /* addr = */ Red::AddressLib::RuntimeSystemWorldStreaming_UnmountWorld,
    /* type = */ void (*)(Red::worldRuntimeSystemWorldStreaming* aSystem, Red::worldRuntimeScene* aScene)>();

constexpr auto AttachPersistentContentJob = Core::RawFunc<
    /* addr = */ Red::AddressLib::RuntimeSystemWorldStreaming_AttachPersistentContentJob,
    /* type = */ void (*)(Red::WorldPersistentContentJob* aJob, const Red::JobGroup& aJobGroup)>();
}
