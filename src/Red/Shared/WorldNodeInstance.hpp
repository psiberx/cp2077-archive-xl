#pragma once

#include "Red/Shared/Rendering.hpp"

namespace Red
{
#pragma pack(push, 4)
struct WorldNodeRegistryEntry
{
    uint64_t id;
    WeakHandle<worldINodeInstance> node;
    uint32_t next;
};
#pragma pack(pop)

struct WorldNodeInstanceNodeState
{
    uint16_t isInitializing : 1; // 00
    uint16_t isInitialized : 1;  // 01
    uint16_t isAttaching : 1;    // 02
    uint16_t isDetaching : 1;    // 03
    uint16_t b04 : 1;            // 04
    uint16_t isAttached : 1;     // 05
    uint16_t b06 : 1;            // 06
    uint16_t b07 : 1;            // 07
    uint16_t b09 : 1;            // 08
    uint16_t isVisible : 1;      // 09
    uint16_t isDestructing : 1;  // 0A
};
}

namespace Raw::WorldNodeInstance
{
using Transform = Core::OffsetPtr<0x30, Red::Transform>;
using Scale = Core::OffsetPtr<0x50, Red::Vector3>;
using Node = Core::OffsetPtr<0x60, Red::Handle<Red::worldNode>>;
using Setup = Core::OffsetPtr<0x70, Red::worldCompiledNodeInstanceSetupInfo**>;
using NodeID = Core::OffsetPtr<0x80, uint64_t>;
using State = Core::OffsetPtr<0x8C, Red::WorldNodeInstanceNodeState>;

inline bool IsAttached(Red::worldINodeInstance* aNodeInstance)
{
    return State::Ref(aNodeInstance).isAttached;
}

inline bool IsVisible(Red::worldINodeInstance* aNodeInstance)
{
    return State::Ref(aNodeInstance).isVisible;
}

inline bool IsDestructing(Red::worldINodeInstance* aNodeInstance)
{
    return State::Ref(aNodeInstance).isDestructing;
}

constexpr auto Initialize = Core::RawFunc<
    /* addr = */ Red::AddressLib::WorldNodeInstance_Initialize,
    /* type = */ bool (*)(Red::worldINodeInstance*, Red::worldCompiledNodeInstanceSetupInfo*, void*)>();

// constexpr auto Attach = Core::RawFunc<
//     /* addr = */ Red::AddressLib::WorldNodeInstance_Attach,
//     /* type = */ bool (*)(Red::worldINodeInstance*, void*)>();
//
// constexpr auto Detach = Core::RawFunc<
//     /* addr = */ Red::AddressLib::WorldNodeInstance_Detach,
//     /* type = */ bool (*)(Red::worldINodeInstance*, void*)>();

constexpr auto SetVisibility = Core::RawFunc<
    /* addr = */ Red::AddressLib::WorldNodeInstance_SetVisibility,
    /* type = */ void (*)(Red::worldINodeInstance*, bool aVisible)>();

constexpr auto UpdateVisibility = Core::RawVFunc<
    /* addr = */ 0xF8,
    /* type = */ void (Red::worldINodeInstance::*)(bool aVisible)>();
}

namespace Raw::WorldMeshNodeInstance
{
using Mesh = Core::OffsetPtr<0x98, Red::Handle<Red::CMesh>>;
using RenderProxy = Core::OffsetPtr<0xC8, Red::RenderProxyPtr>;
}

namespace Raw::WorldBendedMeshNodeInstance
{
using Mesh = Core::OffsetPtr<0xA0, Red::Handle<Red::CMesh>>;
using RenderProxy = Core::OffsetPtr<0xE0, Red::RenderProxyPtr>;
}

namespace Raw::WorldStaticDecalNodeInstance
{
using Material = Core::OffsetPtr<0xA0, Red::Handle<Red::IMaterial>>;
using RenderProxy = Core::OffsetPtr<0xB0, Red::RenderProxyPtr>;
}

namespace Raw::WorldPhysicalDestructionNodeInstance
{
using RenderProxy = Core::OffsetPtr<0x1D8, Red::RenderProxyPtr>;
}

namespace Raw::WorldInstancedDestructibleMeshNodeInstance
{
using Mesh = Core::OffsetPtr<0x170, Red::Handle<Red::CMesh>>;
using RenderProxy = Core::OffsetPtr<0x190, Red::RenderProxyPtr>;
}

namespace Raw::WorldInstancedMeshNodeInstance
{
using Mesh = Core::OffsetPtr<0xB8, Red::Handle<Red::CMesh>>;
using RenderProxies = Core::OffsetPtr<0xE8, Red::DynArray<Red::RenderProxyPtr>>;
}

namespace Raw::WorldInstancedOccluderNodeInstance
{
using Mesh = Core::OffsetPtr<0xA0, Red::Handle<Red::CMesh>>;
}

namespace Raw::WorldTerrainMeshNodeInstance
{
using Mesh = Core::OffsetPtr<0xB0, Red::Handle<Red::CMesh>>;
using RenderProxies = Core::OffsetPtr<0xC0, Red::DynArray<Red::RenderProxyPtr>>;
}

namespace Raw::WorldTerrainCollisionNodeInstance
{
using PhysicsProxyID = Core::OffsetPtr<0x90, int32_t>;
}

namespace Raw::WorldFoliageNodeInstance
{
using Mesh = Core::OffsetPtr<0xB8, Red::Handle<Red::CMesh>>;
using Foliage = Core::OffsetPtr<0xD8, Red::Handle<Red::worldFoliageCompiledResource>>;
using RenderProxies = Core::OffsetPtr<0xF8, Red::DynArray<Red::RenderProxyPtr>>;
using BoundingBoxes = Core::OffsetPtr<0x108, Red::DynArray<Red::Box>>;
}

namespace Raw::WorldEntityNodeInstance
{
using Entity = Core::OffsetPtr<0xA0, Red::Handle<Red::Entity>>;
}

namespace Raw::WorldStaticLightNodeInstance
{
using RenderProxy = Core::OffsetPtr<0xB0, Red::RenderProxyPtr>;
}

namespace Raw::WorldStaticParticleNodeInstance
{
using ParticleSystem = Core::OffsetPtr<0xA0, Red::Handle<Red::CParticleSystem>>;
using RenderProxy = Core::OffsetPtr<0xB0, Red::RenderProxyPtr>;
}

namespace Raw::WorldCollisionNodeInstance
{
using Node = Core::OffsetPtr<0x60, Red::Handle<Red::worldNode>>;
using PrimaryProxyID = Core::OffsetPtr<0x90, uint32_t>;
using SecondaryProxyID = Core::OffsetPtr<0x94, uint32_t>;
}

namespace Raw::WorldNodeRegistry
{
using EntriesLock = Core::OffsetPtr<0x48, Red::SharedSpinLock>;
using Entries = Core::OffsetPtr<0x50, Red::WorldNodeRegistryEntry*>;
using EntriesCount = Core::OffsetPtr<0x58, uint32_t>;

constexpr auto FindNode = Core::RawVFunc<
    /* addr = */ 0x190,
    /* type = */ void (Red::worldNodeInstanceRegistry::*)(Red::Handle<Red::worldINodeInstance>& aOut,
                                                          uint64_t aNodeID)>();
}
