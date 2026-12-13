#pragma once

namespace Red
{
struct PhysicsSceneID
{
    PhysicsSceneID(uint32_t aValue)
        : value(aValue)
    {
    }

    operator uint32_t() const
    {
        return value;
    }

    union
    {
        uint32_t value; // 00
        struct
        {
            uint16_t index;   // 00
            uint16_t version; // 02
        };
    };
};
RED4EXT_ASSERT_SIZE(PhysicsSceneID, 0x4);
RED4EXT_ASSERT_OFFSET(PhysicsSceneID, version, 0x2);

enum class PhysicsStateValue : int32_t
{
    Position = 1,
    Rotation = 2,
    Transform = 3,
    LinearVelocity = 4,
    AngularVelocity = 5,
    LinearSpeed = 6,
    TouchesGround = 10,
    TouchesWalls = 11,
    ImpulseAccumulator = 12,
    IsSleeping = 13,
    Mass = 16,
    Volume = 18,
    IsSimulated = 20,
    IsKinematic = 21,
    NumShapes = 25,
    TimeDeltaOverride = 27,
    Radius = 30,
    SimulationFilter = 32,
    Bounds = 35,
    CompoundBounds = 39,
};

struct PhysicsStateAllocator
{
    bool GetValue(uint32_t aProxyID, uint32_t aActorIndex, uint32_t aShapeIndex, PhysicsStateValue aStateID,
                  void* aData, uint64_t aDataSize) const;
};

struct PhysicsScene;

struct PhysicsSceneIDLookup
{
    bool IsAlive(PhysicsSceneID aSceneID) const;
    PhysicsScene* GetScene(PhysicsSceneID aSceneID) const;
    PhysicsStateAllocator* GetStateAllocator(PhysicsSceneID aSceneID) const;

    static PhysicsSceneIDLookup* Get();

    SharedSpinLock lock;                             // 00
    uint64_t freeMask[4];                            // 08
    uint32_t nextIndex;                              // 28
    uint32_t firstFree;                              // 2C
    uint32_t usedCount;                              // 30
    uint32_t unk34;                                  // 34
    StaticArray<uint8_t, 256> alive;                 // 38
    uint8_t unk13C[0x140 - 0x13C];                   // 13C
    StaticArray<PhysicsStateAllocator*, 256> states; // 140
    StaticArray<PhysicsScene*, 256> scenes;          // 948
};
RED4EXT_ASSERT_SIZE(PhysicsSceneIDLookup, 0x1150);
RED4EXT_ASSERT_OFFSET(PhysicsSceneIDLookup, lock, 0x00);
RED4EXT_ASSERT_OFFSET(PhysicsSceneIDLookup, freeMask, 0x08);
RED4EXT_ASSERT_OFFSET(PhysicsSceneIDLookup, nextIndex, 0x28);
RED4EXT_ASSERT_OFFSET(PhysicsSceneIDLookup, firstFree, 0x2C);
RED4EXT_ASSERT_OFFSET(PhysicsSceneIDLookup, usedCount, 0x30);
RED4EXT_ASSERT_OFFSET(PhysicsSceneIDLookup, alive, 0x38);
RED4EXT_ASSERT_OFFSET(PhysicsSceneIDLookup, states, 0x140);
RED4EXT_ASSERT_OFFSET(PhysicsSceneIDLookup, scenes, 0x948);

struct PhysicsProxyID
{
    PhysicsProxyID(uint32_t aValue)
        : value(aValue)
    {
    }

    operator uint32_t() const
    {
        return value;
    }

    union
    {
        uint32_t value; // 00
        struct
        {
            uint16_t index;   // 00
            uint16_t version; // 02
        };
    };
};
RED4EXT_ASSERT_SIZE(PhysicsProxyID, 0x4);
RED4EXT_ASSERT_OFFSET(PhysicsProxyID, index, 0x0);
RED4EXT_ASSERT_OFFSET(PhysicsProxyID, version, 0x2);

struct PhysicsProxy
{
    using AllocatorType = Memory::PhysicsProxiesAllocator;

    virtual ~PhysicsProxy();                                                // 00
    virtual void InitializeProxy(const void* aDesc) = 0;                    // 08
    virtual void OnAttach(PhysicsSceneID aSceneID) = 0;                     // 10
    virtual void OnDetach(PhysicsSceneID aSceneID) = 0;                     // 18
    virtual void OnPreStep(PhysicsSceneID aSceneID, float aDeltaTime) = 0;  // 20
    virtual void OnSubStep() = 0;                                           // 28
    virtual void OnPostStep(PhysicsSceneID aSceneID, float aDeltaTime) = 0; // 30
    virtual void PostWrite() = 0;                                           // 38
    virtual void OnStepWhileLoading(PhysicsSceneID aSceneID) = 0;           // 40
    virtual uint32_t GetNumSubObjects() const = 0;                          // 48
    virtual bool Get(uint32_t aActorIndex, uint32_t aShapeIndex, PhysicsStateValue aValue, void* aData,
                     uint32_t aDataSize) const = 0; // 50
    virtual bool Set(uint32_t aActorIndex, uint32_t aShapeIndex, PhysicsStateValue aValue, const void* aData,
                     uint32_t aDataSize, uint8_t aFlags) = 0;                                // 58
    virtual bool SerializeToDataBuffer(DataBuffer& aBuffer, ECookingPlatform aPlatform) = 0; // 60
};

using PhysicsProxyPtr = SharedPtr<PhysicsProxy>;

struct PhysicsProxyIDLookup
{
    PhysicsProxyPtr GetProxy(PhysicsProxyID aProxyID) const;
    PhysicsStateAllocator* GetStateAllocator(PhysicsProxyID aProxyID) const;

    static PhysicsProxyIDLookup* Get();
};

enum class PhysicsGeometryType : int32_t
{
    Invalid = -1,
    Sphere,
    Plane,
    Capsule,
    Box,
    ConvexMesh,
    TriangleMesh,
    HeightField,
};

struct PhysicsGeometryWrapper
{
    PhysicsGeometryType type{PhysicsGeometryType::Invalid}; // 00
    uint8_t data[0x2C]{};                                   // 04 physx::PxGeometryHolder
};
RED4EXT_ASSERT_SIZE(PhysicsGeometryWrapper, 0x30);

enum class PhysicsSyncResult : uint8_t
{
    None = 0,
    Invalid = 1,
    Success = 2,
};
RED4EXT_ASSERT_SIZE(PhysicsSyncResult, 0x1);

struct PhysicsRaycastParams
{
    Vector3 position;            // 00
    Vector3 direction;           // 0C
    float distance;              // 18
    physics::QueryFilter filter; // 20
    uint64_t unk28;              // 30
    uint8_t flags;               // 38
};
RED4EXT_ASSERT_SIZE(PhysicsRaycastParams, 0x40);
RED4EXT_ASSERT_OFFSET(PhysicsRaycastParams, position, 0x0);
RED4EXT_ASSERT_OFFSET(PhysicsRaycastParams, direction, 0xC);
RED4EXT_ASSERT_OFFSET(PhysicsRaycastParams, distance, 0x18);
RED4EXT_ASSERT_OFFSET(PhysicsRaycastParams, filter, 0x20);

struct PhysicsTraceResultCollector
{
    uint32_t size{};            // 00
    uint32_t unk04{};           // 04
    physicsTraceResult* data{}; // 08
    uint32_t capacity{};        // 10
    uint32_t unk14{};           // 14
};
RED4EXT_ASSERT_SIZE(PhysicsTraceResultCollector, 0x18);
RED4EXT_ASSERT_OFFSET(PhysicsTraceResultCollector, size, 0x0);
RED4EXT_ASSERT_OFFSET(PhysicsTraceResultCollector, data, 0x8);
RED4EXT_ASSERT_OFFSET(PhysicsTraceResultCollector, capacity, 0x10);

using PhysicsTraceResultArray = StaticArray<physicsTraceResult, 32>;
}

namespace Raw::PhysicsSceneIdLookup
{
constexpr auto Instance = Core::RawPtr<
    /* addr = */ Red::AddressLib::PhysicsSceneIdLookup_Instance,
    /* type = */ Red::PhysicsSceneIDLookup*>();
}

namespace Raw::PhysicsStateAllocator
{
constexpr auto GetStateValue = Core::RawFunc<
    /* addr = */ Red::AddressLib::PhysicsStateAllocator_GetStateValue,
    /* type = */ bool (*)(const Red::PhysicsStateAllocator* aState, uint32_t aProxyID, uint32_t aActorIndex,
                          uint32_t aShapeIndex, Red::PhysicsStateValue aStateID, void* aData, uint64_t aDataSize)>();
}

namespace Raw::PhysicsProxyIDLookup
{
constexpr auto Instance = Core::RawPtr<
    /* addr = */ Red::AddressLib::PhysicsProxyIDLookup_Instance,
    /* type = */ Red::PhysicsProxyIDLookup*>();

constexpr auto GetProxy = Core::RawFunc<
    /* addr = */ Red::AddressLib::PhysicsProxyIDLookup_GetProxy,
    /* type = */ void (*)(const Red::PhysicsProxyIDLookup* aLookup, Red::PhysicsProxyPtr& aOut,
                          Red::PhysicsProxyID aProxyID)>();

constexpr auto GetStateAllocator = Core::RawFunc<
    /* addr = */ Red::AddressLib::PhysicsProxyIDLookup_GetStateAllocator,
    /* type = */ Red::PhysicsStateAllocator* (*)(const Red::PhysicsProxyIDLookup* aLookup,
                                                 Red::PhysicsProxyID aProxyID)>();
}

namespace Raw::PhysicsProxy
{
constexpr auto GetActorPhysxPtr = Core::RawFunc<
    /* addr = */ Red::AddressLib::PhysicsProxy_GetActorPhysxPtr,
    /* type = */ void* (*)(uint32_t aProxyID, uint32_t aActorIndex)>();

constexpr auto GetActorWorldTransform = Core::RawFunc<
    /* addr = */ Red::AddressLib::PhysicsProxy_GetActorWorldTransform,
    /* type = */ void (*)(Red::Transform& aOut, uint32_t aProxyID, uint32_t aActorIndex)>();

constexpr auto GetShapeGeometry = Core::RawFunc<
    /* addr = */ Red::AddressLib::PhysicsProxy_GetShapeGeometry,
    /* type = */ void (*)(Red::PhysicsGeometryWrapper& aOut, uint32_t aProxyID, uint32_t aActorIndex, uint32_t aShapeIndex)>();

constexpr auto GetShapeLocalTransform = Core::RawFunc<
    /* addr = */ Red::AddressLib::PhysicsProxy_GetShapeLocalTransform,
    /* type = */ void (*)(Red::Transform& aOut, uint32_t aProxyID, uint32_t aActorIndex, uint32_t aShapeIndex)>();

constexpr auto GetHitObject = Core::RawFunc<
    /* addr = */ Red::AddressLib::PhysicsProxy_GetHitObject,
    /* type = */ Red::Handle<Red::ISerializable> (*)(uint32_t aProxyID, uint32_t aIndex)>();
}

namespace Raw::PhysicsGeometry
{
constexpr auto Destruct = Core::RawFunc<
    /* addr = */ Red::AddressLib::PhysicsGeometry_Destruct,
    /* type = */ void* (*)(const Red::PhysicsGeometryWrapper& aGeometry)>();

constexpr auto GetBoundingBox = Core::RawFunc<
    /* addr = */ Red::AddressLib::PhysicsGeometry_GetBoundingBox,
    /* type = */ void (*)(Red::Box& aOut, const Red::PhysicsGeometryWrapper& aGeometry, const Red::Transform& aWorldTransform)>();
}

namespace Raw::PhysicsScene
{
constexpr auto SyncRaycastMultiple = Core::RawFunc<
    /* addr = */ Red::AddressLib::PhysicsScene_SyncRaycastMultiple,
    /* type = */ Red::PhysicsSyncResult (*)(Red::PhysicsScene* aScene, const Red::PhysicsRaycastParams& aRequest,
                                            Red::PhysicsTraceResultCollector& aResults)>();
}

namespace Raw::RuntimeSystemPhysics
{
using SceneProxyID = Core::OffsetPtr<0x58, uint32_t>;
}

namespace Red
{
inline PhysicsSceneIDLookup* PhysicsSceneIDLookup::Get()
{
    return Raw::PhysicsSceneIdLookup::Instance;
}

inline bool PhysicsStateAllocator::GetValue(uint32_t aProxyID, uint32_t aActorIndex, uint32_t aShapeIndex,
                                            PhysicsStateValue aStateID, void* aData, uint64_t aDataSize) const
{
    return Raw::PhysicsStateAllocator::GetStateValue(this, aProxyID, aActorIndex, aShapeIndex, aStateID, aData, aDataSize);
}

inline bool PhysicsSceneIDLookup::IsAlive(PhysicsSceneID aSceneID) const
{
    return aSceneID.index < alive.Size() && alive[aSceneID.index] == aSceneID.version;
}

inline PhysicsScene* PhysicsSceneIDLookup::GetScene(PhysicsSceneID aSceneID) const
{
    return IsAlive(aSceneID) ? scenes[aSceneID.index] : nullptr;
}

inline PhysicsStateAllocator* PhysicsSceneIDLookup::GetStateAllocator(PhysicsSceneID aSceneID) const
{
    return IsAlive(aSceneID) ? states[aSceneID.index] : nullptr;
}

inline PhysicsProxyIDLookup* PhysicsProxyIDLookup::Get()
{
    return Raw::PhysicsProxyIDLookup::Instance;
}

inline PhysicsProxyPtr PhysicsProxyIDLookup::GetProxy(PhysicsProxyID aProxyID) const
{
    PhysicsProxyPtr proxy;
    Raw::PhysicsProxyIDLookup::GetProxy(this, proxy, aProxyID);

    return proxy;
}

inline PhysicsStateAllocator* PhysicsProxyIDLookup::GetStateAllocator(PhysicsProxyID aProxyID) const
{
    return Raw::PhysicsProxyIDLookup::GetStateAllocator(this, aProxyID);;
}
}

namespace Red::Physics
{
template<typename T>
static T GetStateValue(uint32_t aProxyID, uint32_t aActorIndex, uint32_t aShapeIndex, PhysicsStateValue aStateID)
{
    T value;
    const auto state = PhysicsProxyIDLookup::Get()->GetStateAllocator(aProxyID);
    state->GetValue(aProxyID, aActorIndex, aShapeIndex, aStateID, &value, sizeof(T));
    return value;
}

inline uint32_t GetNumActors(uint32_t aProxyID)
{
    auto proxy = PhysicsProxyIDLookup::Get()->GetProxy(aProxyID);
    return proxy ? proxy->GetNumSubObjects() : 0;
}

inline uint32_t GetNumShapes(uint32_t aProxyID, uint32_t aActorIndex)
{
    return GetStateValue<uint32_t>(aProxyID, aActorIndex, 0, PhysicsStateValue::NumShapes);
}

inline Transform GetTransform(uint32_t aProxyID, uint32_t aActorIndex)
{
    return GetStateValue<Transform>(aProxyID, aActorIndex, 0, PhysicsStateValue::Transform);
}

inline Box GetBounds(uint32_t aProxyID, uint32_t aActorIndex)
{
    return GetStateValue<Box>(aProxyID, aActorIndex, 0, PhysicsStateValue::Bounds);
}

inline Box CompoundBounds(uint32_t aProxyID)
{
    return GetStateValue<Box>(aProxyID, 0, 0, PhysicsStateValue::CompoundBounds);
}

inline DynArray<physicsTraceResult> SyncRaycastMultiple(PhysicsSceneID aSceneID, const PhysicsRaycastParams& aRequest)
{
    static constexpr uint32_t MaxResults = 32;

    auto scene = PhysicsSceneIDLookup::Get()->GetScene(aSceneID);

    if (!scene)
    {
        return {};
    }

    DynArray<physicsTraceResult> results;
    results.Resize(MaxResults);

    PhysicsTraceResultCollector collector;
    collector.data = results.Data();
    collector.capacity = results.MaxSize();

    auto status = Raw::PhysicsScene::SyncRaycastMultiple(scene, aRequest, collector);

    if (status != PhysicsSyncResult::Success)
    {
        return {};
    }

    results.Resize(collector.size);

    return results;
}
}
