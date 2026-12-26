#pragma once

#include "Red/Shared/JobQueue.hpp"

namespace Red
{
struct PackageLayoutSaver
{
    virtual ~PackageLayoutSaver() = default;                    // 00
    virtual void OnWriteUserLayout(PackageStream& aStream) = 0; // 08
    virtual uint32_t OnGetUserLayoutSize() = 0;                 // 10

    void WriteLayout(const Package& aPackage, PackageStream& aStream);
};
RED4EXT_ASSERT_SIZE(PackageLayoutSaver, 0x8);

struct PackageDefaultSaver : PackageLayoutSaver
{
    void OnWriteUserLayout(PackageStream& aStream) override;
    uint32_t OnGetUserLayoutSize() override;
};
RED4EXT_ASSERT_SIZE(PackageDefaultSaver, 0x8);

struct EntityLayoutSaver : PackageLayoutSaver
{
    EntityLayoutSaver();
    EntityLayoutSaver(CRUID aRoot, const Span<CRUID>& aObjects);
    EntityLayoutSaver(int16_t aRootIndex, const Span<CRUID>& aObjects);

    void OnWriteUserLayout(PackageStream& aStream) override;
    uint32_t OnGetUserLayoutSize() override;

    int16_t entityIndex; // 08
    int16_t objectCount; // 0A
    Span<CRUID> cruids;  // 10
};
RED4EXT_ASSERT_SIZE(EntityLayoutSaver, 0x20);
RED4EXT_ASSERT_OFFSET(EntityLayoutSaver, entityIndex, 0x8);
RED4EXT_ASSERT_OFFSET(EntityLayoutSaver, objectCount, 0xA);
RED4EXT_ASSERT_OFFSET(EntityLayoutSaver, cruids, 0x10);

using ObjectPackageSaver = EntityLayoutSaver;

struct CompiledPackage
{
    Package package;                           // 00
    RawBuffer buffer;                          // 58
    UniquePtr<JobCompletionDeferral> deferral; // 78
};
RED4EXT_ASSERT_SIZE(CompiledPackage, 0x80);
RED4EXT_ASSERT_OFFSET(CompiledPackage, buffer, 0x58);
RED4EXT_ASSERT_OFFSET(CompiledPackage, deferral, 0x78);

struct PackageBuilderParameter
{
    static constexpr uint32_t DefaultFlags = 0xFFFFFFFF;
    static constexpr uint32_t PersistentOnlyFlag = 1 << 28; // Same bit as CProperty::Flags.isPersistent

    uint32_t flags{DefaultFlags};        // 00
    ECookingPlatform platform{};         // 04
    uint32_t bufferSize{0x1000};         // 08
    bool skipResourcePathStrings{false}; // 0C
    bool useArrayDiffSerializer{false};  // 0D - Usually true for entity packages
    uint8_t unk0E{1};                    // 0E
    uint8_t unk0F{0};                    // 0F
    uint64_t unk10{0};                   // 10
};
RED4EXT_ASSERT_SIZE(PackageBuilderParameter, 0x18);
RED4EXT_ASSERT_OFFSET(PackageBuilderParameter, flags, 0);
RED4EXT_ASSERT_OFFSET(PackageBuilderParameter, platform, 0x4);
RED4EXT_ASSERT_OFFSET(PackageBuilderParameter, bufferSize, 0x8);
RED4EXT_ASSERT_OFFSET(PackageBuilderParameter, skipResourcePathStrings, 0xC);
RED4EXT_ASSERT_OFFSET(PackageBuilderParameter, useArrayDiffSerializer, 0xD);

struct PackageTable
{
    DynArray<void*> resources;             // 00
    DynArray<CName> names;                 // 10
    HashMap<CName, uint32_t> nameMap;      // 20
    DynArray<int32_t> rootObjectMap;       // 50
    DynArray<void*> objects;               // 60
    HashMap<uint64_t, uint32_t> objectMap; // 70
    DynArray<int32_t> unkA0;               // A0
    DynArray<StringView> strings;          // B0
};
RED4EXT_ASSERT_SIZE(PackageTable, 0xC0);
RED4EXT_ASSERT_OFFSET(PackageTable, rootObjectMap, 0x50);

struct PackageBuilder
{
    using AllocatorType = Memory::EngineAllocator;

    PackageBuilder();
    ~PackageBuilder();

    void Initialize(const PackageBuilderParameter& aParams = {});

    void AppendPackage(const Package& aPackage);

    uint32_t WriteObject(ISerializable* aObject);
    uint32_t WriteObject(ISerializable* aObject, void* aDefault);
    void OverrideObject(uint32_t aIndex, ISerializable* aObject);
    void OverrideObject(uint32_t aIndex, ISerializable* aObject, void* aDefault);
    void RemoveObject(uint32_t aIndex, bool a2);

    Handle<ISerializable> ReadRootObject(uint32_t aIndex);
    Handle<ISerializable> ReadObject(uint32_t aIndex);

    CompiledPackage BuildPackage(const PackageLayoutSaver& aSaver, uint32_t aBufferSize = 0x1000);
    CompiledPackage BuildPackage(uint32_t aBufferSize = 0x1000);

    PackageTable* table;        // 00 - UniquePtr<PackageTable>
    void* writer;               // 08 - UniquePtr<PackageWriter>
    void* tocBuilder;           // 10 - UniquePtr<PackageTableOfContentBuilder>
    void* stream;               // 18 - UniquePtr<PackageWriteStream>
    void* serializers;          // 20 - UniquePtr<PackageTypeSerializerDictionary>
    void* errorReporter;        // 28 - UniquePtr<PackageErrorReporter>
    void* unk30;                // 30 - PackageBuilderParameter::unk10
    DynArray<int16_t> unk38;    // 38
    ECookingPlatform platform;  // 48
    uint8_t unk49;              // 49 - PackageBuilderParameter::unk0C
    uint8_t pad4A[0x50 - 0x4A]; // 4A
};
RED4EXT_ASSERT_SIZE(PackageBuilder, 0x50);
RED4EXT_ASSERT_OFFSET(PackageBuilder, tocBuilder, 0x10);
RED4EXT_ASSERT_OFFSET(PackageBuilder, stream, 0x18);
RED4EXT_ASSERT_OFFSET(PackageBuilder, unk38, 0x38);
RED4EXT_ASSERT_OFFSET(PackageBuilder, platform, 0x48);
RED4EXT_ASSERT_OFFSET(PackageBuilder, unk49, 0x49);
}

namespace Raw::PackageLayoutSaver
{
constexpr auto WriteLayout = Core::RawFunc<
    /* addr = */ Red::AddressLib::PackageLayoutSaver_WriteLayout,
    /* type = */ void (*)(Red::PackageLayoutSaver* aSaver, const Red::Package* aPackage,
                          Red::PackageStream* aStream)>();
}

namespace Raw::PackageBuilder
{
constexpr auto Construct = Core::RawFunc<
    /* addr = */ Red::AddressLib::PackageBuilder_ctor,
    /* type = */ void (*)(Red::PackageBuilder* aBuilder)>();

constexpr auto Destruct = Core::RawFunc<
    /* addr = */ Red::AddressLib::PackageBuilder_dtor,
    /* type = */ void (*)(Red::PackageBuilder* aBuilder)>();

constexpr auto Initialize = Core::RawFunc<
    /* addr = */ Red::AddressLib::PackageBuilder_Initialize,
    /* type = */ void (*)(Red::PackageBuilder* aBuilder, const Red::PackageBuilderParameter& aParams)>();

constexpr auto AppendPackage = Core::RawFunc<
    /* addr = */ Red::AddressLib::PackageBuilder_AppendPackage,
    /* type = */ void (*)(Red::PackageBuilder* aBuilder, const Red::Package& aPackage)>();

constexpr auto WriteObjectWithDefault = Core::RawFunc<
    /* addr = */ Red::AddressLib::PackageBuilder_WriteObjectWithDefault,
    /* type = */ uint32_t (*)(Red::PackageBuilder* aBuilder, Red::ISerializable* aObject, void* aDefault)>();

constexpr auto OverrideObject = Core::RawFunc<
    /* addr = */ Red::AddressLib::PackageBuilder_OverrideObject,
    /* type = */ void (*)(Red::PackageBuilder* aBuilder, uint32_t aIndex, Red::ISerializable* aObject,
                          void* aDefault)>();

constexpr auto RemoveObject = Core::RawFunc<
    /* addr = */ Red::AddressLib::PackageBuilder_RemoveObject,
    /* type = */ void (*)(Red::PackageBuilder* aBuilder, uint32_t aIndex, bool a3)>();

constexpr auto ReadObject = Core::RawFunc<
    /* addr = */ Red::AddressLib::PackageBuilder_ReadObject,
    /* type = */ void (*)(Red::PackageBuilder* aBuilder, Red::Handle<Red::ISerializable>& aOut, uint32_t aIndex)>();

constexpr auto BuildPackage = Core::RawFunc<
    /* addr = */ Red::AddressLib::PackageBuilder_BuildPackage,
    /* type = */ void (*)(Red::PackageBuilder* aBuilder, Red::CompiledPackage& aOut,
                          const Red::PackageLayoutSaver& aSaver, uint32_t aBufferSize)>();
}

namespace Red
{
inline void PackageLayoutSaver::WriteLayout(const Package& aPackage, PackageStream& aStream)
{
    Raw::PackageLayoutSaver::WriteLayout(this, &aPackage, &aStream);
}

inline void PackageDefaultSaver::OnWriteUserLayout(PackageStream&)
{
}

inline uint32_t PackageDefaultSaver::OnGetUserLayoutSize()
{
    return 0;
}

inline EntityLayoutSaver::EntityLayoutSaver()
    : entityIndex(-1)
    , objectCount(0)
{
}

inline EntityLayoutSaver::EntityLayoutSaver(CRUID aRoot, const Span<CRUID>& aObjects)
    : entityIndex(-1)
    , objectCount(static_cast<int16_t>(aObjects.Size()))
    , cruids(aObjects)
{
    for (int16_t i = 0; i < objectCount; ++i)
    {
        if (cruids[i].unk00 == aRoot.unk00)
        {
            entityIndex = i;
            break;
        }
    }
}

inline EntityLayoutSaver::EntityLayoutSaver(int16_t aRootIndex, const Span<CRUID>& aObjects)
    : entityIndex(aRootIndex)
    , objectCount(static_cast<int16_t>(aObjects.Size()))
    , cruids(aObjects)
{
}

inline void EntityLayoutSaver::OnWriteUserLayout(PackageStream& aStream)
{
    aStream.Write(&entityIndex, sizeof(entityIndex));
    aStream.Write(&objectCount, sizeof(objectCount));
    aStream.Write(cruids.Data(), cruids.Size());
}

inline uint32_t EntityLayoutSaver::OnGetUserLayoutSize()
{
    return sizeof(entityIndex) + sizeof(objectCount) + (sizeof(CRUID) * objectCount);
}

inline PackageBuilder::PackageBuilder()
{
    Raw::PackageBuilder::Construct(this);
}

inline PackageBuilder::~PackageBuilder()
{
    Raw::PackageBuilder::Destruct(this);
}

inline void PackageBuilder::Initialize(const PackageBuilderParameter& aParams)
{
    Raw::PackageBuilder::Initialize(this, aParams);
}

inline void PackageBuilder::AppendPackage(const Package& aPackage)
{
    Raw::PackageBuilder::AppendPackage(this, aPackage);
}

inline uint32_t PackageBuilder::WriteObject(ISerializable* aObject)
{
    return WriteObject(aObject, aObject->GetType()->GetDefaultObject());
}

inline uint32_t PackageBuilder::WriteObject(ISerializable* aObject, void* aDefault)
{
    return Raw::PackageBuilder::WriteObjectWithDefault(this, aObject, aDefault);
}

inline void PackageBuilder::OverrideObject(uint32_t aIndex, ISerializable* aObject)
{
    Raw::PackageBuilder::OverrideObject(this, aIndex, aObject, aObject->GetType()->GetDefaultObject());
}

inline void PackageBuilder::OverrideObject(uint32_t aIndex, ISerializable* aObject, void* aDefault)
{
    Raw::PackageBuilder::OverrideObject(this, aIndex, aObject, aDefault);
}

inline void PackageBuilder::RemoveObject(uint32_t aIndex, bool a2)
{
    Raw::PackageBuilder::RemoveObject(this, aIndex, a2);
}

inline Handle<ISerializable> PackageBuilder::ReadRootObject(uint32_t aIndex)
{
    return ReadObject(table->rootObjectMap[aIndex]);
}

inline Handle<ISerializable> PackageBuilder::ReadObject(uint32_t aIndex)
{
    Handle<ISerializable> result;
    Raw::PackageBuilder::ReadObject(this, result, aIndex);
    return result;
}

inline CompiledPackage PackageBuilder::BuildPackage(const PackageLayoutSaver& aSaver, uint32_t aBufferSize)
{
    CompiledPackage result{};
    Raw::PackageBuilder::BuildPackage(this, result, aSaver, aBufferSize);
    return result;
}

inline CompiledPackage PackageBuilder::BuildPackage(uint32_t aBufferSize)
{
    CompiledPackage result{};
    PackageDefaultSaver saver{};
    Raw::PackageBuilder::BuildPackage(this, result, saver, aBufferSize);
    return result;
}
}
