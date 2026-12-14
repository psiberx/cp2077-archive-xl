#pragma once

#include "Core/Facades/Hook.hpp"
#include "Red/Shared/FileSystem.hpp"
#include "Red/Shared/JobQueue.hpp"

namespace Red
{
static constexpr uint32_t CR2WMagic = 0x57325243;
static constexpr uint32_t CR2WVersion = 195;
static constexpr size_t CR2WMinSize = 160;

struct ObjectSerializerParams
{
    uint32_t flags;           // 00
    ECookingPlatform cooking; // 04
    uint32_t sizeLimit;       // 08
    bool unk0C;               // 0C
    bool unk0D;               // 0D
    bool unk0E;               // 0E
    bool unk0F;               // 0F
};
RED4EXT_ASSERT_SIZE(ObjectSerializerParams, 0x10);
RED4EXT_ASSERT_OFFSET(ObjectSerializerParams, flags, 0x0);
RED4EXT_ASSERT_OFFSET(ObjectSerializerParams, sizeLimit, 0x8);

struct SavingContext
{
    explicit SavingContext(const Handle<ISerializable>& aRoot);

    DynArray<Handle<ISerializable>> objects; // 00
    uint32_t unk10;                          // 10
    uint8_t compression;                     // 14
    bool cooking;                            // 15
    bool deepCopy;                           // 16
    bool unk17;                              // 17
    bool unk18;                              // 18
    bool unk19;                              // 19
    bool unk1A;                              // 1A
    uint8_t unk1B[0x20 - 0x1B]{};            // 1B
};
RED4EXT_ASSERT_SIZE(SavingContext, 0x20);
RED4EXT_ASSERT_OFFSET(SavingContext, objects, 0x0);
RED4EXT_ASSERT_OFFSET(SavingContext, compression, 0x14);
RED4EXT_ASSERT_OFFSET(SavingContext, cooking, 0x15);

struct BufferHandleRO
{
    SharedPtr<RawBuffer> data; // 00
};
RED4EXT_ASSERT_SIZE(BufferHandleRO, 0x10);
RED4EXT_ASSERT_OFFSET(BufferHandleRO, data, 0x0);

struct IMapper
{
    struct MapBufferParam
    {
        BufferHandleRO* uncompressed{}; // 00
        BufferHandleRO* compressed{};   // 08
        bool enableCompression{false};  // 10
        uint8_t flags[0x18 - 0x11]{};   // 11
    };
    RED4EXT_ASSERT_SIZE(MapBufferParam, 0x18);

    virtual ~IMapper() = default;                                                          // 00
    virtual void MapName(CName aName, uint16_t& aIndex) = 0;                               // 08
    virtual void MapType(IType* aType, uint16_t& aIndex) = 0;                              // 10
    virtual void MapPointer(const Handle<ISerializable>& aHandle, int32_t& aIndex) = 0;    // 18
    virtual void MapResourceReference(ResourcePath aPath, uint16_t& aIndex) = 0;           // 20
    virtual void MapResourceDeferredReference(ResourcePath aPath, uint16_t& aIndex) = 0;   // 28
    virtual void MapBuffer(const MapBufferParam& aParam, uint16_t& aIndex) = 0;            // 30
    virtual void UnmapName(uint16_t aIndex, CName& aName) = 0;                             // 38
    virtual void UnmapType(uint16_t aIndex, IType*& aType) = 0;                            // 40
    virtual void UnmapPointer(int32_t aIndex, Handle<ISerializable>& aObject) = 0;         // 48
    virtual void UnmapResourceReference(uint16_t aIndex, ResourcePath& aPath) = 0;         // 50
    virtual void UnmapResourceDeferredReference(uint16_t aIndex, ResourcePath& aPath) = 0; // 58
    virtual void UnmapBuffer(uint16_t aIndex, void* aToken, void* aProxy) = 0;             // 60
    virtual bool IsRelinking() const = 0;                                                  // 68
    virtual ResourcePath RelinkPath(ResourcePath aPath) const = 0;                         // 70
};
RED4EXT_ASSERT_SIZE(IMapper, 0x8);

struct IFile
{
    static constexpr uint32_t WriterFlag = 1 << 0;
    static constexpr uint32_t ReaderFlag = 1 << 1;
    static constexpr uint32_t MemoryFlag = 1 << 4;
    static constexpr uint32_t NullFlag = 1 << 5;
    static constexpr uint32_t CookingFlag = 1 << 9;
    static constexpr uint32_t MapperFlag = 1 << 10;
    static constexpr uint32_t DeepCopyFlag = 1 << 12;
    static constexpr uint32_t ErrorFlag = 1 << 19;

    IFile(uint32_t aFlags, uint32_t aVersion, IMapper* aMapper = nullptr, Memory::IAllocator* aAllocator = nullptr);

    virtual Memory::IAllocator* GetAllocator();              // 00
    virtual ~IFile() = default;                              // 08
    virtual void Serialize(void* aData, uint64_t aSize) = 0; // 10
    virtual uint64_t GetOffset() const = 0;                  // 18
    virtual uint64_t GetSize() const = 0;                    // 20
    virtual void Seek(int64_t aOffset) = 0;                  // 28
    virtual void sub_30() = 0;                               // 30
    virtual void ClearError() = 0;                           // 38
    virtual const char* GetFileNameForDebug() const = 0;     // 40

    bool IsWriter() const;
    bool IsReader() const;
    bool IsMemory() const;
    bool IsNull() const;
    bool IsCooking() const;
    bool IsMapper() const;
    bool IsDeepCopy() const;
    bool HasError() const;

    uint32_t flags;                // 08
    uint32_t version;              // 0C
    IMapper* mapper;               // 10
    Memory::IAllocator* allocator; // 18
};
RED4EXT_ASSERT_SIZE(IFile, 0x20);
RED4EXT_ASSERT_OFFSET(IFile, flags, 0x08);
RED4EXT_ASSERT_OFFSET(IFile, version, 0x0C);
RED4EXT_ASSERT_OFFSET(IFile, mapper, 0x10);
RED4EXT_ASSERT_OFFSET(IFile, allocator, 0x18);

struct MemoryFileWriter : IFile
{
    MemoryFileWriter(DynArray<uint8_t>& aBuffer);

    void Serialize(void* aData, uint64_t aSize) override; // 10
    uint64_t GetOffset() const override;                  // 18
    uint64_t GetSize() const override;                    // 20
    void Seek(int64_t aOffset) override;                  // 28
    void sub_30() override;                               // 30
    void ClearError() override;                           // 38
    const char* GetFileNameForDebug() const override;     // 40

    DynArray<uint8_t>* buffer; // 20
    uint32_t position;         // 28
    uint32_t unk2C;            // 2C
    CString debugName;         // 30
};
RED4EXT_ASSERT_SIZE(MemoryFileWriter, 0x50);
RED4EXT_ASSERT_OFFSET(MemoryFileWriter, buffer, 0x20);
RED4EXT_ASSERT_OFFSET(MemoryFileWriter, position, 0x28);
RED4EXT_ASSERT_OFFSET(MemoryFileWriter, debugName, 0x30);

struct MemoryFileReader : IFile
{
    MemoryFileReader(const uint8_t* aBuffer, uint32_t aSize, uint64_t aOffset = 0);

    void Serialize(void* aData, uint64_t aSize) override; // 10
    uint64_t GetOffset() const override;                  // 18
    uint64_t GetSize() const override;                    // 20
    void Seek(int64_t aOffset) override;                  // 28
    void sub_30() override;                               // 30
    void ClearError() override;                           // 38
    const char* GetFileNameForDebug() const override;     // 40

    const uint8_t* data; // 20
    uint32_t size;       // 28
    uint64_t position;   // 30
};
RED4EXT_ASSERT_SIZE(MemoryFileReader, 0x38);
RED4EXT_ASSERT_OFFSET(MemoryFileReader, data, 0x20);
RED4EXT_ASSERT_OFFSET(MemoryFileReader, size, 0x28);
RED4EXT_ASSERT_OFFSET(MemoryFileReader, position, 0x30);

struct RawFileReader : IFile
{
    static UniquePtr<RawFileReader> Create(const CString& aPath);

    HANDLE handle;              // 20
    uint8_t flag;               // 28
    uint8_t unk29[0x30 - 0x29]; // 29
    CString path;               // 30
};
RED4EXT_ASSERT_SIZE(RawFileReader, 0x50);
RED4EXT_ASSERT_OFFSET(RawFileReader, path, 0x30);

struct FileTables
{
    static constexpr uint32_t DefaultImportFlag = 1 << 0;
    static constexpr uint32_t SoftImportFlag = 1 << 2;
    static constexpr uint32_t InplaceImportFlag = 1 << 3;

    struct Name
    {
        uint32_t offset; // 00
        uint32_t hash;   // 04
    };
    RED4EXT_ASSERT_SIZE(Name, 0x08);
    RED4EXT_ASSERT_OFFSET(Name, offset, 0x0);
    RED4EXT_ASSERT_OFFSET(Name, hash, 0x4);

    struct Import
    {
        uint32_t offset;    // 00
        uint16_t className; // 04
        uint16_t flags;     // 06
    };
    RED4EXT_ASSERT_SIZE(Import, 0x08);
    RED4EXT_ASSERT_OFFSET(Import, offset, 0x0);
    RED4EXT_ASSERT_OFFSET(Import, className, 0x4);
    RED4EXT_ASSERT_OFFSET(Import, flags, 0x6);

    struct Export
    {
        uint16_t className; // 00
        uint16_t flags;     // 02
        uint32_t parent;    // 04
        uint32_t size;      // 08
        uint32_t offset;    // 0C
        uint32_t template_; // 10
        uint32_t crc32;     // 14
    };
    RED4EXT_ASSERT_SIZE(Export, 0x18);
    RED4EXT_ASSERT_OFFSET(Export, className, 0x0);
    RED4EXT_ASSERT_OFFSET(Export, flags, 0x2);
    RED4EXT_ASSERT_OFFSET(Export, parent, 0x4);
    RED4EXT_ASSERT_OFFSET(Export, size, 0x8);
    RED4EXT_ASSERT_OFFSET(Export, offset, 0xC);
    RED4EXT_ASSERT_OFFSET(Export, template_, 0x10);
    RED4EXT_ASSERT_OFFSET(Export, crc32, 0x14);

    struct Property
    {
        uint16_t className;     // 00
        uint16_t classFlags;    // 02
        uint16_t propertyName;  // 04
        uint16_t propertyFlags; // 06
        uint64_t hash;          // 08
    };
    RED4EXT_ASSERT_SIZE(Property, 0x10);
    RED4EXT_ASSERT_OFFSET(Property, className, 0x0);
    RED4EXT_ASSERT_OFFSET(Property, classFlags, 0x2);
    RED4EXT_ASSERT_OFFSET(Property, propertyName, 0x4);
    RED4EXT_ASSERT_OFFSET(Property, propertyFlags, 0x6);
    RED4EXT_ASSERT_OFFSET(Property, hash, 0x8);

    struct Buffer
    {
        uint16_t index;      // 00
        uint16_t flags;      // 02
        uint32_t unk04;      // 04
        uint32_t offset;     // 08
        uint32_t diskSize;   // 0C
        uint32_t memorySize; // 10
        uint32_t crc32;      // 14
    };
    RED4EXT_ASSERT_SIZE(Buffer, 0x18);
    RED4EXT_ASSERT_OFFSET(Buffer, index, 0x0);
    RED4EXT_ASSERT_OFFSET(Buffer, flags, 0x2);
    RED4EXT_ASSERT_OFFSET(Buffer, offset, 0x8);
    RED4EXT_ASSERT_OFFSET(Buffer, diskSize, 0xC);
    RED4EXT_ASSERT_OFFSET(Buffer, memorySize, 0x10);
    RED4EXT_ASSERT_OFFSET(Buffer, crc32, 0x14);

    struct InplaceResource
    {
        uint32_t importIndex; // 00
        uint32_t chunkIndex;  // 04
        uint64_t partHash;    // 08
    };
    RED4EXT_ASSERT_SIZE(InplaceResource, 0x10);
    RED4EXT_ASSERT_OFFSET(InplaceResource, importIndex, 0x0);
    RED4EXT_ASSERT_OFFSET(InplaceResource, chunkIndex, 0x4);
    RED4EXT_ASSERT_OFFSET(InplaceResource, partHash, 0x8);

    FileTables();

    void Save(IFile& aStream, uint64_t aPosition) const;

    DynArray<uint8_t> strings;                  // 00
    DynArray<Name> names;                       // 10
    DynArray<Import> imports;                   // 20
    DynArray<Export> exports;                   // 30
    DynArray<Property> properties;              // 40
    DynArray<Buffer> buffers;                   // 50
    DynArray<InplaceResource> inplaceResources; // 60
    uint32_t unk70;                             // 70
    uint32_t unk74;                             // 74
};
RED4EXT_ASSERT_SIZE(FileTables, 0x78);
RED4EXT_ASSERT_OFFSET(FileTables, strings, 0x0);
RED4EXT_ASSERT_OFFSET(FileTables, names, 0x10);
RED4EXT_ASSERT_OFFSET(FileTables, imports, 0x20);
RED4EXT_ASSERT_OFFSET(FileTables, exports, 0x30);
RED4EXT_ASSERT_OFFSET(FileTables, properties, 0x40);
RED4EXT_ASSERT_OFFSET(FileTables, buffers, 0x50);
RED4EXT_ASSERT_OFFSET(FileTables, inplaceResources, 0x60);
RED4EXT_ASSERT_OFFSET(FileTables, unk70, 0x70);

struct StructureMapper;

struct FileTablesBuilder
{
    struct BufferInfo
    {
        uint32_t unk00;             // 00
        uint32_t unk04;             // 04
        uint8_t unk08;              // 08
        uint8_t unk09;              // 09
        uint8_t unk0A;              // 0A
        uint8_t unk0B;              // 0B
        uint8_t unk0C;              // 0C
        uint8_t unk0D[0x10 - 0x0D]; // 0D
    };
    RED4EXT_ASSERT_SIZE(BufferInfo, 0x10);

    FileTablesBuilder(FileTables& aTables, const StructureMapper& aMapper);

    uint16_t AddName(CName aName);
    uint32_t AddBuffer(const BufferInfo& aBuffer);
    uint32_t MapString(const StringView& aView);
    uint16_t MapName(CName aName) const;

    FileTables* tables;                  // 00
    HashMap<CString, int32_t> stringMap; // 08
    HashMap<CName, int16_t> nameMap;     // 38
};
RED4EXT_ASSERT_SIZE(FileTablesBuilder, 0x68);
RED4EXT_ASSERT_OFFSET(FileTablesBuilder, tables, 0x0);
RED4EXT_ASSERT_OFFSET(FileTablesBuilder, stringMap, 0x8);
RED4EXT_ASSERT_OFFSET(FileTablesBuilder, nameMap, 0x38);

struct StructureMapper : IMapper
{
    struct ImportInfo
    {
        uint64_t hash;              // 00
        bool isSoft;                // 08
        uint8_t unk08[0x10 - 0x09]; // 09
    };
    RED4EXT_ASSERT_SIZE(ImportInfo, 0x10);

    struct BufferInfo
    {
        BufferHandleRO uncompressed;          // 00
        BufferHandleRO compressed;            // 10
        uint32_t unk20{};                     // 20
        FileTablesBuilder::BufferInfo info{}; // 24
        uint32_t unk34{};                     // 34
    };
    RED4EXT_ASSERT_SIZE(BufferInfo, 0x38);
    RED4EXT_ASSERT_OFFSET(BufferInfo, uncompressed, 0x0);
    RED4EXT_ASSERT_OFFSET(BufferInfo, compressed, 0x10);
    RED4EXT_ASSERT_OFFSET(BufferInfo, info, 0x24);

    struct InplaceResourceInfo
    {
        uint16_t importIndex; // 00
        uint16_t unk02;       // 02
        uint32_t chunkIndex;  // 04
    };
    RED4EXT_ASSERT_SIZE(InplaceResourceInfo, 0x08);
    RED4EXT_ASSERT_OFFSET(InplaceResourceInfo, importIndex, 0x0);
    RED4EXT_ASSERT_OFFSET(InplaceResourceInfo, chunkIndex, 0x4);

    StructureMapper();

    void MapObjects(const SavingContext& aContext);

    void MapName(CName aName, uint16_t& aIndex) override;                               // 08
    void MapType(IType* aType, uint16_t& aIndex) override;                              // 10
    void MapPointer(const Handle<ISerializable>& aHandle, int32_t& aIndex) override;    // 18
    void MapResourceReference(ResourcePath aPath, uint16_t& aIndex) override;           // 20
    void MapResourceDeferredReference(ResourcePath aPath, uint16_t& aIndex) override;   // 28
    void MapBuffer(const MapBufferParam& aParam, uint16_t& aIndex) override;            // 30
    void UnmapName(uint16_t aIndex, CName& aName) override;                             // 38
    void UnmapType(uint16_t aIndex, IType*& aType) override;                            // 40
    void UnmapPointer(int32_t aIndex, Handle<ISerializable>& aObject) override;         // 48
    void UnmapResourceReference(uint16_t aIndex, ResourcePath& aPath) override;         // 50
    void UnmapResourceDeferredReference(uint16_t aIndex, ResourcePath& aPath) override; // 58
    void UnmapBuffer(uint16_t aIndex, void* aToken, void* aProxy) override;             // 60
    bool IsRelinking() const override;                                                  // 68
    ResourcePath RelinkPath(ResourcePath aPath) const override;                         // 70

    DynArray<Handle<ISerializable>> objects;        // 08
    DynArray<ImportInfo> imports;                   // 18
    DynArray<CName> names;                          // 28
    DynArray<void*> unk38;                          // 38
    DynArray<BufferInfo> buffers;                   // 48
    DynArray<InplaceResourceInfo> inplaceResources; // 58
    SavingContext* context;                         // 68
    HashMap<ISerializable*, int32_t> objectMap;     // 70
    HashMap<CName, int32_t> nameMap;                // A0
    HashMap<uint32_t, int32_t> bufferMap;           // D0
    HashMap<uint64_t, int32_t> unk100;              // 100
    HashMap<uint64_t, int32_t> importMap;           // 130
    DynArray<Handle<ISerializable>> results;        // 160
    HashMap<ISerializable*, int32_t> resultMap;     // 170
};
RED4EXT_ASSERT_SIZE(StructureMapper, 0x1A0);
RED4EXT_ASSERT_OFFSET(StructureMapper, imports, 0x18);
RED4EXT_ASSERT_OFFSET(StructureMapper, names, 0x28);
RED4EXT_ASSERT_OFFSET(StructureMapper, buffers, 0x48);
RED4EXT_ASSERT_OFFSET(StructureMapper, inplaceResources, 0x58);
RED4EXT_ASSERT_OFFSET(StructureMapper, context, 0x68);
RED4EXT_ASSERT_OFFSET(StructureMapper, importMap, 0x130);
RED4EXT_ASSERT_OFFSET(StructureMapper, results, 0x160);

struct SavingMapper : IMapper
{
    SavingMapper(const StructureMapper* aMapper, FileTablesBuilder* aBuilder);

    void MapName(CName aName, uint16_t& aIndex) override;                               // 08
    void MapType(IType* aType, uint16_t& aIndex) override;                              // 10
    void MapPointer(const Handle<ISerializable>& aHandle, int32_t& aIndex) override;    // 18
    void MapResourceReference(ResourcePath aPath, uint16_t& aIndex) override;           // 20
    void MapResourceDeferredReference(ResourcePath aPath, uint16_t& aIndex) override;   // 28
    void MapBuffer(const MapBufferParam& aParam, uint16_t& aIndex) override;            // 30
    void UnmapName(uint16_t aIndex, CName& aName) override;                             // 38
    void UnmapType(uint16_t aIndex, IType*& aType) override;                            // 40
    void UnmapPointer(int32_t aIndex, Handle<ISerializable>& aObject) override;         // 48
    void UnmapResourceReference(uint16_t aIndex, ResourcePath& aPath) override;         // 50
    void UnmapResourceDeferredReference(uint16_t aIndex, ResourcePath& aPath) override; // 58
    void UnmapBuffer(uint16_t aIndex, void* aToken, void* aProxy) override;             // 60
    bool IsRelinking() const override;                                                  // 68
    ResourcePath RelinkPath(ResourcePath aPath) const override;                         // 70

    const StructureMapper* mapper; // 08
    FileTablesBuilder* builder;    // 10
};
RED4EXT_ASSERT_SIZE(SavingMapper, 0x18);
RED4EXT_ASSERT_OFFSET(SavingMapper, mapper, 0x8);
RED4EXT_ASSERT_OFFSET(SavingMapper, builder, 0x10);

struct LoadingContext
{
    struct Flags
    {
        uint16_t collectAllObjects : 1;
        uint16_t skipPostLoad : 1;
        uint16_t skipImports : 1;
        uint16_t skipBuffers : 1;
        uint16_t skipBackendData : 1;
        uint16_t onlyClassTypes : 1;
        uint16_t b6 : 1;
        uint16_t b7 : 1;
        uint16_t b8 : 1;
        uint16_t b9 : 7;
    };

    LoadingContext();

    Handle<ISerializable> parent;    // 00
    ResourceLoader* loader;          // 10
    uint32_t unk18{};                // 18
    void* unk20{};                   // 20
    ResourcePath path;               // 28
    ResourcePath unk30;              // 30
    uint8_t unk38{};                 // 38
    PostLoadParams postLoadParams{}; // 39
    uint8_t unk3A{};                 // 3A
    IType* typeFilter{};             // 40
    RawDiskPosition diskPosition{};  // 48 - From request
    Flags flags{};                   // 58
    uint8_t unk5A[0x60 - 0x5A]{};    // 5A
};
RED4EXT_ASSERT_SIZE(LoadingContext, 0x60);
RED4EXT_ASSERT_OFFSET(LoadingContext, parent, 0x0);
RED4EXT_ASSERT_OFFSET(LoadingContext, loader, 0x10);
RED4EXT_ASSERT_OFFSET(LoadingContext, path, 0x28);
RED4EXT_ASSERT_OFFSET(LoadingContext, postLoadParams, 0x39);
RED4EXT_ASSERT_OFFSET(LoadingContext, typeFilter, 0x40);
RED4EXT_ASSERT_OFFSET(LoadingContext, diskPosition, 0x48);
RED4EXT_ASSERT_OFFSET(LoadingContext, flags, 0x58);

struct LoadingResult
{
    LoadingResult();

    DynArray<Handle<ISerializable>> roots;   // 00
    DynArray<Handle<ISerializable>> objects; // 10
    EAsyncResult status;                     // 20
    uint32_t unk2C;                          // 2C
};
RED4EXT_ASSERT_SIZE(LoadingResult, 0x28);
RED4EXT_ASSERT_OFFSET(LoadingResult, roots, 0x0);
RED4EXT_ASSERT_OFFSET(LoadingResult, objects, 0x10);
RED4EXT_ASSERT_OFFSET(LoadingResult, status, 0x20);

struct RuntimeTables : IMapper
{
    struct ResolvedImport
    {
        ResourcePath path;          // 00
        ResourceTokenPtr<> token;   // 08
        uint8_t unk18;              // 18
        bool waitForToken;          // 19
        uint8_t unk1A[0x20 - 0x1A]; // 1A
    };
    RED4EXT_ASSERT_SIZE(ResolvedImport, 0x20);
    RED4EXT_ASSERT_OFFSET(ResolvedImport, path, 0x0);
    RED4EXT_ASSERT_OFFSET(ResolvedImport, token, 0x8);
    RED4EXT_ASSERT_OFFSET(ResolvedImport, waitForToken, 0x19);

    struct ResolvedExport
    {
        IType* type;                  // 00
        Handle<ISerializable> object; // 08
        bool flags;                   // 18
        uint8_t unk19[0x20 - 0x19];   // 19
        uint32_t parentIndex;         // 20
        uint8_t unk24[0x28 - 0x24];   // 24
    };
    RED4EXT_ASSERT_SIZE(ResolvedExport, 0x28);
    RED4EXT_ASSERT_OFFSET(ResolvedExport, type, 0x0);
    RED4EXT_ASSERT_OFFSET(ResolvedExport, object, 0x8);
    RED4EXT_ASSERT_OFFSET(ResolvedExport, flags, 0x18);
    RED4EXT_ASSERT_OFFSET(ResolvedExport, parentIndex, 0x20);

    struct ResolvedBuffer
    {
        uint32_t offset;     // 00
        uint32_t diskSize;   // 04
        uint32_t memorySize; // 08
    };
    RED4EXT_ASSERT_SIZE(ResolvedBuffer, 0xC);
    RED4EXT_ASSERT_OFFSET(ResolvedBuffer, offset, 0x0);
    RED4EXT_ASSERT_OFFSET(ResolvedBuffer, diskSize, 0x4);
    RED4EXT_ASSERT_OFFSET(ResolvedBuffer, memorySize, 0x8);

    struct ResolvedInplaceResource
    {
        ResourceTokenPtr<> token;       // 00
        JobCompletionDeferral deferral; // 10
        uint32_t exportIndex;           // 30
        uint32_t flags;                 // 34
    };
    RED4EXT_ASSERT_SIZE(ResolvedInplaceResource, 0x38);

    void MapName(CName aName, uint16_t& aIndex) override;                               // 08
    void MapType(IType* aType, uint16_t& aIndex) override;                              // 10
    void MapPointer(const Handle<ISerializable>& aHandle, int32_t& aIndex) override;    // 18
    void MapResourceReference(ResourcePath aPath, uint16_t& aIndex) override;           // 20
    void MapResourceDeferredReference(ResourcePath aPath, uint16_t& aIndex) override;   // 28
    void MapBuffer(const MapBufferParam& aParam, uint16_t& aIndex) override;            // 30
    void UnmapName(uint16_t aIndex, CName& aName) override;                             // 38
    void UnmapType(uint16_t aIndex, IType*& aType) override;                            // 40
    void UnmapPointer(int32_t aIndex, Handle<ISerializable>& aObject) override;         // 48
    void UnmapResourceReference(uint16_t aIndex, ResourcePath& aPath) override;         // 50
    void UnmapResourceDeferredReference(uint16_t aIndex, ResourcePath& aPath) override; // 58
    void UnmapBuffer(uint16_t aIndex, void* aToken, void* aProxy) override;             // 60
    bool IsRelinking() const override;                                                  // 68
    ResourcePath RelinkPath(ResourcePath aPath) const override;                         // 70

    DynArray<CName> names;                              // 08
    DynArray<IType*> types;                             // 18
    DynArray<ResolvedImport> imports;                   // 28
    DynArray<ResolvedExport> exports;                   // 38
    DynArray<ResolvedBuffer> buffers;                   // 48
    DynArray<ResolvedInplaceResource> inplaceResources; // 58
    SharedPtr<IAsyncSource> source;                     // 68
    AsyncSourceReadBuffer currentBuffer;                // 78
    IFile* currentStream;                               // C0
    JobHandle* currentJob;                              // C8
    void* currentLoader;                                // D0
    uint8_t unkD8[0xE0 - 0xDB];                         // DB
};
RED4EXT_ASSERT_SIZE(RuntimeTables, 0xE0);
RED4EXT_ASSERT_OFFSET(RuntimeTables, names, 0x8);
RED4EXT_ASSERT_OFFSET(RuntimeTables, types, 0x18);
RED4EXT_ASSERT_OFFSET(RuntimeTables, imports, 0x28);
RED4EXT_ASSERT_OFFSET(RuntimeTables, exports, 0x38);
RED4EXT_ASSERT_OFFSET(RuntimeTables, buffers, 0x48);
RED4EXT_ASSERT_OFFSET(RuntimeTables, inplaceResources, 0x58);
RED4EXT_ASSERT_OFFSET(RuntimeTables, source, 0x68);
RED4EXT_ASSERT_OFFSET(RuntimeTables, currentBuffer, 0x78);
RED4EXT_ASSERT_OFFSET(RuntimeTables, currentStream, 0xC0);
RED4EXT_ASSERT_OFFSET(RuntimeTables, currentJob, 0xC8);

struct LoaderCallbackContext
{
    using Callback = void (*)(const LoadingResult& aResult, const WeakPtr<ResourceToken<>>& aUserToken,
                              const LoadingContext& aContext, JobCompletionDeferral&& aDeferral, void* aUserData);

    Callback callback;                // 00
    void* userData;                   // 08
    ResourceTokenWeakPtr<> userToken; // 10
};
RED4EXT_ASSERT_SIZE(LoaderCallbackContext, 0x20);
RED4EXT_ASSERT_OFFSET(LoaderCallbackContext, callback, 0x0);
RED4EXT_ASSERT_OFFSET(LoaderCallbackContext, userData, 0x8);
RED4EXT_ASSERT_OFFSET(LoaderCallbackContext, userToken, 0x10);

struct BinaryLoaderAsyncContext
{
    LoaderCallbackContext callback;   // 00
    JobCompletionDeferral deferral;   // 20
    uint64_t unk40;                   // 40
    AsyncSourceReadBuffer readBuffer; // 48
    RawBuffer decompressBuffer;       // 90
    RuntimeTables runtimeTables;      // B0
    SharedPtr<IOContext> ioContext;   // 190
    SharedPtr<IAsyncSource> source;   // 1A0
    AsyncSourceReadSizes readSizes;   // 1B0
    LoadingContext loadingContext;    // 1D0
    LoadingResult result;             // 230
    SharedPtr<ResourceToken<>> token; // 258
    uint8_t unk268;                   // 268
    uint8_t unk269[0x270 - 0x269];    // 269
};
RED4EXT_ASSERT_SIZE(BinaryLoaderAsyncContext, 0x270);
RED4EXT_ASSERT_OFFSET(BinaryLoaderAsyncContext, callback, 0x0);
RED4EXT_ASSERT_OFFSET(BinaryLoaderAsyncContext, deferral, 0x20);
RED4EXT_ASSERT_OFFSET(BinaryLoaderAsyncContext, readBuffer, 0x48);
RED4EXT_ASSERT_OFFSET(BinaryLoaderAsyncContext, decompressBuffer, 0x90);
RED4EXT_ASSERT_OFFSET(BinaryLoaderAsyncContext, runtimeTables, 0xB0);
RED4EXT_ASSERT_OFFSET(BinaryLoaderAsyncContext, ioContext, 0x190);
RED4EXT_ASSERT_OFFSET(BinaryLoaderAsyncContext, source, 0x1A0);
RED4EXT_ASSERT_OFFSET(BinaryLoaderAsyncContext, readSizes, 0x1B0);
RED4EXT_ASSERT_OFFSET(BinaryLoaderAsyncContext, loadingContext, 0x1D0);
RED4EXT_ASSERT_OFFSET(BinaryLoaderAsyncContext, result, 0x230);
RED4EXT_ASSERT_OFFSET(BinaryLoaderAsyncContext, token, 0x258);

struct BinaryLoaderJobPayload
{
    BinaryLoaderAsyncContext* context;
};

using BinaryLoaderJobHandler = void (*)(BinaryLoaderJobPayload* aPayload, const JobGroup& aJobGroup);

struct ProcessedBufferInfo
{
    ~ProcessedBufferInfo();

    void* data;                              // 00
    uint32_t size;                           // 08
    uint32_t crc32;                          // 0C
    uint8_t result[sizeof(SharedPtr<void>)]; // 10 - SharedPtr<compression::ResultBuffer>
};
RED4EXT_ASSERT_SIZE(ProcessedBufferInfo, 0x20);
RED4EXT_ASSERT_OFFSET(ProcessedBufferInfo, data, 0x0);
RED4EXT_ASSERT_OFFSET(ProcessedBufferInfo, size, 0x8);
RED4EXT_ASSERT_OFFSET(ProcessedBufferInfo, crc32, 0xC);
RED4EXT_ASSERT_OFFSET(ProcessedBufferInfo, result, 0x10);

struct BinarySaver
{
    using ResourcePathResolver = std::function<std::string(uint64_t)>;

    static void SetupNames(const StructureMapper& aMapper, FileTablesBuilder& aBuilder);
    static void SetupImports(const StructureMapper& aMapper, FileTablesBuilder& aBuilder);
    static void SetupExports(const StructureMapper& aMapper, FileTablesBuilder& aBuilder);
    static void SetupBuffers(const StructureMapper& aMapper, FileTablesBuilder& aBuilder);
    static void SetupInplaceResources(const StructureMapper& aMapper, FileTablesBuilder& aBuilder);

    static bool WriteExports(IFile* aStream, const SavingContext& aContext, const StructureMapper& aMapper,
                             FileTablesBuilder& aBuilder, uint64_t aPosition);
    static bool WriteBuffers(IFile* aStream, const SavingContext& aContext, const StructureMapper& aMapper,
                             FileTablesBuilder& aBuilder, uint64_t aPosition);
    static bool SaveObjects(IFile* aStream, const SavingContext& aContext);

    static void WriteDeferredDataBuffer(DeferredDataBuffer* aBuffer, IFile* aStream);
    static void SetResourcePathResolver(ResourcePathResolver aResolver);
    static void EnableCompression();
    static bool IsCompressionEnabled();

private:
    static void* OodleMalloc(uint64_t aSize, uint32_t aAlignment);
    static void OodleFree(void* aMemory);
    static bool IsKnownSavingMapper(const IMapper* aMapper);

    inline static ResourcePathResolver s_resourcePathResolver;
    inline static bool s_enableCompression{false};
};

struct ResourceSerializer
{
    template<class T>
    static bool WriteToBuffer(const Handle<T>& aObject, DynArray<uint8_t>& aOutput);

    template<class T>
    static bool WriteToFile(const Handle<T>& aObject, const std::filesystem::path& aPath);

    template<class T>
    static bool ReadFromBuffer(Handle<T>& aObject, void* aBuffer, uint32_t aSize);

    template<class T>
    static bool ReadFromFile(Handle<T>& aObject, const std::filesystem::path& aPath);
};

struct DataBufferProxyStream : BaseStream
{
    DataBufferProxyStream(DataBuffer& aBuffer)
        : BaseStream(2)
        , buffer(aBuffer)
    {
    }

    void* ReadWrite(void* aBuffer, uint32_t aLength) override
    {
        if (aLength == 4)
        {
            *static_cast<uint32_t*>(aBuffer) = buffer.buffer.size;
        }
        else if (aLength == buffer.buffer.size)
        {
            std::memcpy(aBuffer, buffer.buffer.data, buffer.buffer.size);
        }

        return nullptr;
    }

    size_t GetPointerPosition() override
    {
        return 0;
    }

    size_t GetLength() override
    {
        return 0;
    }

    bool Seek(size_t aDistance) override
    {
        return false;
    }

    bool Flush() override
    {
        return false;
    }

    DataBuffer& buffer;
};

struct ObjectSerializer
{
    template<class T>
    static void WriteToFile(const Handle<T>& aObject, const std::filesystem::path& aPath);

    template<class T>
    static void ReadFromFile(Handle<T>& aObject, const std::filesystem::path& aPath);
};
}

namespace Raw::RawFileReader
{
constexpr auto Create = Core::RawFunc<
    /* addr = */ Red::AddressLib::RawFileReader_Create,
    /* type = */ void* (*)(Red::UniquePtr<Red::RawFileReader>& aOut, const Red::CString& aPath)>();
}

namespace Raw::BinaryLoaderAsyncContext
{
constexpr auto Construct = Core::RawFunc<
    /* addr = */ Red::AddressLib::BinaryLoaderAsyncContext_ctor,
    /* type = */ Red::BinaryLoaderAsyncContext* (*)(Red::BinaryLoaderAsyncContext* aContext)>();

constexpr auto Destruct = Core::RawFunc<
    /* addr = */ Red::AddressLib::BinaryLoaderAsyncContext_dtor,
    /* type = */ void (*)(Red::BinaryLoaderAsyncContext* aContext)>();

constexpr auto ExecutePostLoad = Core::RawFunc<
    /* addr = */ Red::AddressLib::BinaryLoaderAsyncContext_ExecutePostLoad,
    /* type = */ bool (*)(Red::BinaryLoaderAsyncContext* aContext)>();

constexpr auto WaitForPostLoadJob = Core::RawFunc<
    /* addr = */ Red::AddressLib::BinaryLoaderAsyncContext_WaitForPostLoadJob,
    /* type = */ void (*)(Red::BinaryLoaderJobPayload* aJobPayload, const Red::JobGroup& aJobGroup)>();

constexpr auto NotifyFinished = Core::RawFunc<
    /* addr = */ Red::AddressLib::BinaryLoaderAsyncContext_NotifyFinished,
    /* type = */ void (*)(Red::BinaryLoaderAsyncContext* aContext)>();

constexpr auto BuildDeserializationJobChain = Core::RawFunc<
    /* addr = */ Red::AddressLib::BinaryLoaderAsyncContext_BuildDeserializationJobChain,
    /* type = */ void (*)(Red::BinaryLoaderAsyncContext* aContext, void* aBlobView)>();

constexpr auto LoadObjectData = Core::RawFunc<
    /* addr = */ Red::AddressLib::BinaryLoaderAsyncContext_LoadObjectData,
    /* type = */ void (*)(Red::BinaryLoaderAsyncContext* aContext)>();

constexpr auto LoadFileTableHeader = Core::RawFunc<
    /* addr = */ Red::AddressLib::BinaryLoaderAsyncContext_LoadFileTableHeader,
    /* type = */ void (*)(Red::BinaryLoaderAsyncContext* aContext)>();

constexpr auto OnObjectDataLoaded = Core::RawFunc<
    /* addr = */ Red::AddressLib::BinaryLoaderAsyncContext_OnObjectDataLoaded,
    /* type = */ void (*)(void* aResult, Red::BinaryLoaderAsyncContext* aContext, int32_t aStatus)>();
}

namespace Raw::StructureMapper
{
constexpr auto Destruct = Core::RawFunc<
    /* addr = */ Red::AddressLib::StructureMapper_dtor,
    /* type = */ void (*)(Red::StructureMapper* aMapper)>();

constexpr auto MapObjects = Core::RawFunc<
    /* addr = */ Red::AddressLib::StructureMapper_MapObjects,
    /* type = */ void (*)(Red::StructureMapper* aMapper, const Red::SavingContext* aContext)>();

constexpr auto MapName = Core::RawFunc<
    /* addr = */ Red::AddressLib::StructureMapper_MapName,
    /* type = */ void (*)(Red::StructureMapper* aMapper, Red::CName aName, uint16_t* aIndex)>();

constexpr auto MapType = Core::RawFunc<
    /* addr = */ Red::AddressLib::StructureMapper_MapType,
    /* type = */ void (*)(Red::StructureMapper* aMapper, const Red::IType* aType, uint16_t* aIndex)>();

constexpr auto MapPointer = Core::RawFunc<
    /* addr = */ Red::AddressLib::StructureMapper_MapPointer,
    /* type = */ void (*)(Red::StructureMapper* aMapper, const Red::Handle<Red::ISerializable>* aHandle,
                          int32_t* aIndex)>();

constexpr auto MapResourceReference = Core::RawFunc<
    /* addr = */ Red::AddressLib::StructureMapper_MapResourceReference,
    /* type = */ void (*)(Red::StructureMapper* aMapper, Red::ResourcePath aPath, uint16_t* aIndex)>();

constexpr auto MapResourceDeferredReference = Core::RawFunc<
    /* addr = */ Red::AddressLib::StructureMapper_MapResourceDeferredReference,
    /* type = */ void (*)(Red::StructureMapper* aMapper, Red::ResourcePath aPath, uint16_t* aIndex)>();

constexpr auto MapBuffer = Core::RawFunc<
    /* addr = */ Red::AddressLib::StructureMapper_MapBuffer,
    /* type = */ void (*)(Red::StructureMapper* aMapper, const Red::IMapper::MapBufferParam* aParam,
                          uint16_t* aIndex)>();
}

namespace Raw::FileTables
{
constexpr auto Save = Core::RawFunc<
    /* addr = */ Red::AddressLib::FileTables_Save,
    /* type = */ void (*)(const Red::FileTables* aTables, Red::IFile* aStream, uint64_t aPosition)>();
}

namespace Raw::FileTablesBuilder
{
constexpr auto Construct = Core::RawFunc<
    /* addr = */ Red::AddressLib::FileTablesBuilder_ctor,
    /* type = */ void* (*)(Red::FileTablesBuilder* aBuilder, Red::FileTables* aTables,
                           const Red::StructureMapper* aMapper)>();

constexpr auto MapString = Core::RawFunc<
    /* addr = */ Red::AddressLib::FileTablesBuilder_MapString,
    /* type = */ uint32_t (*)(Red::FileTablesBuilder* aBuilder, const Red::StringView* aView)>();
}

namespace Raw::ProcessedBufferInfo::ResultBuffer
{
constexpr auto Destruct = Core::RawFunc<
    /* addr = */ Red::AddressLib::ProcessedBufferInfo_ResultBufferPtr_dtor,
    /* type = */ void (*)(void* aResultBuffer)>();
}

namespace Raw::BinarySaver
{
constexpr auto SetupExports = Core::RawFunc<
    /* addr = */ Red::AddressLib::BinarySaver_SetupExports,
    /* type = */ void (*)(const Red::StructureMapper* aMapper, Red::FileTablesBuilder* aBuilder)>();

constexpr auto ProcessBuffer = Core::RawFunc<
    /* addr = */ Red::AddressLib::BinarySaver_ProcessBuffer,
    /* type = */ bool (*)(const Red::IFile* aStream, const Red::SavingContext* aContext,
                          const Red::StructureMapper::BufferInfo* aBuffer, Red::ProcessedBufferInfo* aOutput)>();
}

namespace Raw::RuntimeTables
{
constexpr auto LoadExports = Core::RawFunc<
    /* addr = */ Red::AddressLib::RuntimeTables_LoadExports,
    /* type = */ void (*)(Red::RuntimeTables* aRuntimeTables, uint64_t a2, Red::IFile& aFile, Red::JobHandle& aJob,
                          Red::LoadingContext& aContext, Red::FileTables& aFileTables, Red::LoadingResult& aResult,
                          Red::AsyncSourceReadBuffer& aReadBuffer)>();
}

namespace Raw::BinaryLoader
{
constexpr auto LoadAsyncWithCallback = Core::RawFunc<
    /* addr = */ Red::AddressLib::BinaryLoader_LoadAsyncWithCallback,
    /* type = */ void (*)(void* aLoader, Red::IAsyncSourcePtr& aSource, Red::LoadingContext& aContext,
                          Red::LoaderCallbackContext& aCallback, Red::JobCompletionDeferral&& aDeferral)>();

constexpr auto LoadFromMemory = Core::RawFunc<
    /* addr = */ Red::AddressLib::BinaryLoader_LoadFromMemory,
    /* type = */ bool (*)(void* aLoader, void* aBuffer, uint32_t aSize,
                          Red::LoadingContext& aContext, Red::LoadingResult& aResult, bool aWait)>();
}

namespace Raw::DeferredDataBuffer
{
constexpr auto Serialize = Core::RawFunc<
    /* addr = */ Red::AddressLib::DeferredDataBuffer_Serialize,
    /* type = */ void (*)(Red::DeferredDataBuffer* aBuffer, Red::IFile* aStream)>();

constexpr auto LoadContentDirect = Core::RawFunc<
    /* addr = */ Red::AddressLib::DeferredDataBuffer_LoadContentDirect,
    /* type = */ void* (*)(Red::DeferredDataBuffer* aBuffer, Red::BufferHandleRO* aHandle)>();

constexpr auto SetContentDirect = Core::RawFunc<
    /* addr = */ Red::AddressLib::DeferredDataBuffer_SetContentDirect,
    /* type = */ void* (*)(Red::DeferredDataBuffer* aBuffer, const Red::DataBuffer& aData)>();
}

namespace Raw::DeferredDataBufferType
{
constexpr auto Serialize = Core::RawFunc<
    /* addr = */ Red::AddressLib::DeferredDataBufferType_Serialize,
    /* type = */ bool (*)(Red::IType* aType, Red::IFile* aStream, void* aData, Red::ISerializable* aOwner)>();
}

namespace Raw::Compression
{
constexpr auto EnsureOodleInit = Core::RawFunc<
    /* addr = */ Red::AddressLib::Compression_EnsureOodleInit,
    /* type = */ void (*)()>();
}

namespace Raw::ObjectSerializer
{
constexpr auto Prepare = Core::RawFunc<
    /* addr = */ Red::AddressLib::ObjectSerializer_Prepare,
    /* type = */ void* (*)(void* a1, Red::ObjectSerializerParams* aParams)>();

constexpr auto WriteObject = Core::RawFunc<
    /* addr = */ Red::AddressLib::ObjectSerializer_WriteToBuffer,
    /* type = */ Red::DataBuffer (*)(const Red::Handle<Red::ISerializable>& aObject,
                                     uint64_t a3, uint32_t aSizeLimit)>();

constexpr auto ReadObject = Core::RawFunc<
    /* addr = */ Red::AddressLib::ObjectSerializer_ReadFromStrean,
    /* type = */ void* (*)(Red::Handle<Red::ISerializable>& aObject,
                           Red::BaseStream& aStream,
                           Red::CClass* aObjectType)>();
}

namespace Red
{
inline SavingContext::SavingContext(const Handle<ISerializable>& aRoot)
    : objects(Memory::BackendAllocator::Get())
    , unk10(0)
    , compression(0)
    , cooking(false)
    , deepCopy(false)
    , unk17(false)
    , unk18(false)
    , unk19(false)
    , unk1A(false)
{
    if (aRoot)
    {
        objects.PushBack(aRoot);
    }
}

inline LoadingContext::LoadingContext()
    : loader(ResourceLoader::Get())
{
}

inline LoadingResult::LoadingResult()
    : roots(Memory::EngineAllocator::Get())
    , objects(Memory::EngineAllocator::Get())
    , status(EAsyncResult::InProgress)
    , unk2C(0)
{
}

inline IFile::IFile(uint32_t aFlags, uint32_t aVersion, IMapper* aMapper, Memory::IAllocator* aAllocator)
    : flags(aFlags)
    , version(aVersion)
    , mapper(aMapper)
    , allocator(aAllocator)
{
}

inline Memory::IAllocator* IFile::GetAllocator()
{
    return Memory::EngineAllocator::Get();
}

inline bool IFile::IsWriter() const
{
    return flags & WriterFlag;
}

inline bool IFile::IsReader() const
{
    return flags & ReaderFlag;
}

inline bool IFile::IsMemory() const
{
    return flags & MemoryFlag;
}

inline bool IFile::IsNull() const
{
    return flags & NullFlag;
}

inline bool IFile::IsCooking() const
{
    return flags & CookingFlag;
}

inline bool IFile::IsMapper() const
{
    return mapper != nullptr;
}

inline bool IFile::IsDeepCopy() const
{
    return flags & DeepCopyFlag;
}

inline bool IFile::HasError() const
{
    return flags & ErrorFlag;
}

inline MemoryFileWriter::MemoryFileWriter(DynArray<uint8_t>& aBuffer)
    : IFile(WriterFlag | MemoryFlag, CR2WVersion)
    , buffer(&aBuffer)
    , position(aBuffer.Size())
    , unk2C(0)
{
}

inline void MemoryFileWriter::Serialize(void* aData, uint64_t aSize)
{
    if (!aSize)
    {
        return;
    }

    if (position + aSize > buffer->Size())
    {
        buffer->Resize(static_cast<uint32_t>(position + aSize));
    }

    std::memcpy(buffer->Data() + position, aData, aSize);
    position += static_cast<uint32_t>(aSize);
}

inline uint64_t MemoryFileWriter::GetOffset() const
{
    return position;
}

inline uint64_t MemoryFileWriter::GetSize() const
{
    return buffer->Size();
}

inline void MemoryFileWriter::Seek(int64_t aOffset)
{
    position = static_cast<uint32_t>(aOffset);
}

inline void MemoryFileWriter::sub_30()
{
}

inline void MemoryFileWriter::ClearError()
{
    flags &= ~ErrorFlag;
}

inline const char* MemoryFileWriter::GetFileNameForDebug() const
{
    return debugName.c_str();
}

inline MemoryFileReader::MemoryFileReader(const uint8_t* aBuffer, uint32_t aSize, uint64_t aOffset)
    : IFile(ReaderFlag | MemoryFlag, CR2WVersion)
    , data(aBuffer)
    , size(aSize)
    , position(aOffset)
{
}

inline void MemoryFileReader::Serialize(void* aData, uint64_t aSize)
{
    if (!aSize)
    {
        return;
    }

    if (position + aSize > size)
    {
        aSize = size - position;
    }

    std::memcpy(aData, data + position, aSize);
    position += aSize;
}

inline uint64_t MemoryFileReader::GetOffset() const
{
    return position;
}

inline uint64_t MemoryFileReader::GetSize() const
{
    return size;
}

inline void MemoryFileReader::Seek(int64_t aOffset)
{
    if (aOffset >= 0 && aOffset <= size)
    {
        position = aOffset;
    }
}

inline void MemoryFileReader::sub_30()
{
}

inline void MemoryFileReader::ClearError()
{
    flags &= ~ErrorFlag;
}

inline const char* MemoryFileReader::GetFileNameForDebug() const
{
    return "";
}

inline UniquePtr<RawFileReader> RawFileReader::Create(const CString& aPath)
{
    UniquePtr<RawFileReader> reader;
    Raw::RawFileReader::Create(reader, aPath);
    return reader;
}

inline FileTables::FileTables()
    : strings(Memory::EngineAllocator::Get())
    , names(Memory::EngineAllocator::Get())
    , imports(Memory::EngineAllocator::Get())
    , exports(Memory::EngineAllocator::Get())
    , properties(Memory::EngineAllocator::Get())
    , buffers(Memory::EngineAllocator::Get())
    , inplaceResources(Memory::EngineAllocator::Get())
    , unk70(0)
    , unk74(0)
{
}

inline void FileTables::Save(IFile& aStream, uint64_t aPosition) const
{
    Raw::FileTables::Save(this, &aStream, aPosition);
}

inline FileTablesBuilder::FileTablesBuilder(FileTables& aTables, const StructureMapper& aMapper)
{
    Raw::FileTablesBuilder::Construct(this, &aTables, &aMapper);
}

inline uint16_t FileTablesBuilder::AddName(CName aName)
{
    auto index = static_cast<int16_t>(tables->names.Size());

    FileTables::Name entry{};
    entry.offset = MapString(aName.ToString());
    entry.hash = HashMapHash<CName>{}(aName);

    tables->names.PushBack(entry);
    nameMap.InsertOrAssign(aName, index);

    return index;
}

inline uint32_t FileTablesBuilder::AddBuffer(const BufferInfo& aBuffer)
{
    FileTables::Buffer entry{};

    if (aBuffer.unk08)
    {
        entry.flags |= 0x0001;
    }

    if (aBuffer.unk09)
    {
        entry.flags |= 0x0002;
    }

    if (aBuffer.unk0A)
    {
        entry.flags |= 0x0010;
    }

    if (aBuffer.unk0B)
    {
        entry.flags |= 0x0020;
    }

    if (aBuffer.unk0C)
    {
        entry.flags |= 0x0040;
    }

    entry.unk04 = aBuffer.unk04;
    entry.diskSize = aBuffer.unk04;
    entry.memorySize = aBuffer.unk00;

    tables->buffers.PushBack(entry);

    return tables->buffers.Size();
}

inline uint32_t FileTablesBuilder::MapString(const StringView& aView)
{
    return Raw::FileTablesBuilder::MapString(this, &aView);
}

inline uint16_t FileTablesBuilder::MapName(CName aName) const
{
    if (!aName)
    {
        return 0;
    }

    auto* index = nameMap.Get(aName);
    return index ? *index : 0;
}

inline StructureMapper::StructureMapper()
    : objects(Memory::EngineAllocator::Get())
    , imports(Memory::EngineAllocator::Get())
    , names(Memory::EngineAllocator::Get())
    , unk38(Memory::EngineAllocator::Get())
    , buffers(Memory::EngineAllocator::Get())
    , inplaceResources(Memory::EngineAllocator::Get())
    , context(nullptr)
    , objectMap(Memory::EngineAllocator::Get())
    , nameMap(Memory::EngineAllocator::Get())
    , bufferMap(Memory::EngineAllocator::Get())
    , unk100(Memory::EngineAllocator::Get())
    , importMap(Memory::EngineAllocator::Get())
    , results(Memory::EngineAllocator::Get())
    , resultMap(Memory::EngineAllocator::Get())
{
}

inline void StructureMapper::MapObjects(const SavingContext& aContext)
{
    Raw::StructureMapper::MapObjects(this, &aContext);
}

inline void StructureMapper::MapName(CName aName, uint16_t& aIndex)
{
    Raw::StructureMapper::MapName(this, aName, &aIndex);
}

inline void StructureMapper::MapType(IType* aType, uint16_t& aIndex)
{
    Raw::StructureMapper::MapType(this, aType, &aIndex);
}

inline void StructureMapper::MapPointer(const Handle<ISerializable>& aHandle, int32_t& aIndex)
{
    Raw::StructureMapper::MapPointer(this, &aHandle, &aIndex);
}

inline void StructureMapper::MapResourceReference(ResourcePath aPath, uint16_t& aIndex)
{
    Raw::StructureMapper::MapResourceReference(this, aPath, &aIndex);
}

inline void StructureMapper::MapResourceDeferredReference(ResourcePath aPath, uint16_t& aIndex)
{
    Raw::StructureMapper::MapResourceDeferredReference(this, aPath, &aIndex);
}

inline void StructureMapper::MapBuffer(const MapBufferParam& aParam, uint16_t& aIndex)
{
    Raw::StructureMapper::MapBuffer(this, &aParam, &aIndex);
}

inline void StructureMapper::UnmapName(uint16_t aIndex, CName& aName)
{
}

inline void StructureMapper::UnmapType(uint16_t aIndex, IType*& aType)
{
}

inline void StructureMapper::UnmapPointer(int32_t aIndex, Handle<ISerializable>& aObject)
{
}

inline void StructureMapper::UnmapResourceReference(uint16_t aIndex, ResourcePath& aPath)
{
}

inline void StructureMapper::UnmapResourceDeferredReference(uint16_t aIndex, ResourcePath& aPath)
{
}

inline void StructureMapper::UnmapBuffer(uint16_t aIndex, void* aToken, void* aProxy)
{
}

inline bool StructureMapper::IsRelinking() const
{
    return false;
}

inline ResourcePath StructureMapper::RelinkPath(ResourcePath aPath) const
{
    return aPath;
}

inline SavingMapper::SavingMapper(const StructureMapper* aMapper, FileTablesBuilder* aBuilder)
    : mapper(aMapper)
    , builder(aBuilder)
{
}

inline void SavingMapper::MapName(CName aName, uint16_t& aIndex)
{
    aIndex = builder->MapName(aName);
}

inline void SavingMapper::MapType(IType* aType, uint16_t& aIndex)
{
    aIndex = aType ? builder->MapName(aType->GetName()) : 0;
}

inline void SavingMapper::MapPointer(const Handle<ISerializable>& aHandle, int32_t& aIndex)
{
    aIndex = 0;

    if (aHandle)
    {
        if (auto* index = mapper->objectMap.Get(aHandle))
        {
            aIndex = *index;
        }
    }
}

inline void SavingMapper::MapResourceReference(ResourcePath aPath, uint16_t& aIndex)
{
    aIndex = 0;

    if (aPath)
    {
        if (auto* index = mapper->importMap.Get(aPath.hash))
        {
            aIndex = static_cast<uint16_t>(*index);
        }
    }
}

inline void SavingMapper::MapResourceDeferredReference(ResourcePath aPath, uint16_t& aIndex)
{
    MapResourceReference(aPath, aIndex);
}

inline void SavingMapper::MapBuffer(const MapBufferParam& aParam, uint16_t& aIndex)
{
    aIndex = 0;

    auto* buffer = aParam.uncompressed ? aParam.uncompressed->data.instance : nullptr;

    if (buffer && buffer->size)
    {
        auto crc32 = CRC32(static_cast<const uint8_t*>(buffer->data), buffer->size, 0);

        if (auto* index = mapper->bufferMap.Get(crc32))
        {
            aIndex = static_cast<uint16_t>(*index);
        }
    }
}

inline void SavingMapper::UnmapName(uint16_t, CName&)
{
}

inline void SavingMapper::UnmapType(uint16_t, IType*&)
{
}

inline void SavingMapper::UnmapPointer(int32_t, Handle<ISerializable>&)
{
}

inline void SavingMapper::UnmapResourceReference(uint16_t, ResourcePath&)
{
}

inline void SavingMapper::UnmapResourceDeferredReference(uint16_t, ResourcePath&)
{
}

inline void SavingMapper::UnmapBuffer(uint16_t, void*, void*)
{
}

inline bool SavingMapper::IsRelinking() const
{
    return false;
}

inline ResourcePath SavingMapper::RelinkPath(ResourcePath aPath) const
{
    return aPath;
}

inline ProcessedBufferInfo::~ProcessedBufferInfo()
{
    Raw::ProcessedBufferInfo::ResultBuffer::Destruct(&result);
}

inline void BinarySaver::SetupNames(const StructureMapper& aMapper, FileTablesBuilder& aBuilder)
{
    for (uint32_t i = 1; i < aMapper.names.Size(); ++i)
    {
        aBuilder.AddName(aMapper.names[i]);
    }
}

inline void BinarySaver::SetupImports(const StructureMapper& aMapper, FileTablesBuilder& aBuilder)
{
    for (const auto& import : aMapper.imports)
    {
        if (!import.hash)
        {
            continue;
        }

        std::string path;
        if (s_resourcePathResolver)
        {
            path = s_resourcePathResolver(import.hash);
        }

        StringView view{path.data(), static_cast<uint32_t>(path.size())};

        FileTables::Import entry{};
        entry.offset = aBuilder.MapString(view);

        if (import.isSoft)
        {
            entry.flags |= FileTables::SoftImportFlag;
        }

        aBuilder.tables->imports.PushBack(entry);
    }
}

inline void BinarySaver::SetupExports(const StructureMapper& aMapper, FileTablesBuilder& aBuilder)
{
    Raw::BinarySaver::SetupExports(&aMapper, &aBuilder);
}

inline void BinarySaver::SetupBuffers(const StructureMapper& aMapper, FileTablesBuilder& aBuilder)
{
    for (const auto& buffer : aMapper.buffers)
    {
        FileTablesBuilder::BufferInfo info{};
        info.unk00 = buffer.info.unk00;
        info.unk08 = buffer.info.unk0A;
        info.unk09 = buffer.info.unk0B;
        info.unk0A = buffer.info.unk0C;
        info.unk0B = buffer.info.unk0D[0];
        info.unk0C = buffer.info.unk0D[1];

        aBuilder.AddBuffer(info);
    }
}

inline void BinarySaver::SetupInplaceResources(const StructureMapper& aMapper, FileTablesBuilder& aBuilder)
{
    for (const auto& resource : aMapper.inplaceResources)
    {
        FileTables::InplaceResource entry{};
        entry.importIndex = resource.importIndex;
        entry.chunkIndex = resource.chunkIndex;

        aBuilder.tables->inplaceResources.PushBack(entry);
        aBuilder.tables->imports[resource.importIndex - 1].flags |= FileTables::InplaceImportFlag;
    }
}

inline bool BinarySaver::WriteExports(IFile* aStream, const SavingContext& aContext,
                                      const StructureMapper& aMapper, FileTablesBuilder& aBuilder,
                                      uint64_t aPosition)
{
    SavingMapper savingMapper(&aMapper, &aBuilder);
    aStream->mapper = &savingMapper;
    aStream->flags |= IFile::MapperFlag;

    auto& exports = aBuilder.tables->exports;

    for (uint32_t i = 0; i < aMapper.objects.Size(); ++i)
    {
        auto object = aMapper.objects[i];

        if (!object)
        {
            continue;
        }

        const auto start = static_cast<uint32_t>(aStream->GetOffset() - aPosition);
        object->sub_40(reinterpret_cast<BaseStream*>(aStream));
        const auto end = static_cast<uint32_t>(aStream->GetOffset() - aPosition);

        auto& entry = exports[i];
        entry.offset = start;
        entry.size = end - start;
        entry.crc32 = 0;
    }

    aStream->mapper = nullptr;

    return true;
}

inline bool BinarySaver::WriteBuffers(IFile* aStream, const SavingContext& aContext,
                                      const StructureMapper& aMapper, FileTablesBuilder& aBuilder,
                                      uint64_t aPosition)
{
    for (uint32_t i = 0; i < aMapper.buffers.Size(); ++i)
    {
        const auto start = static_cast<uint32_t>(aStream->GetOffset() - aPosition);

        ProcessedBufferInfo processed{};

        if (!Raw::BinarySaver::ProcessBuffer(aStream, &aContext, &aMapper.buffers[i], &processed))
        {
            return false;
        }

        aStream->Serialize(processed.data, processed.size);

        if (static_cast<uint32_t>(aStream->GetOffset() - aPosition) != start + processed.size)
        {
            return false;
        }

        auto& entry = aBuilder.tables->buffers[i];
        entry.offset = start;
        entry.diskSize = processed.size;
        entry.crc32 = processed.crc32;
    }

    return true;
}

inline bool BinarySaver::SaveObjects(IFile* aStream, const SavingContext& aContext)
{
    StructureMapper mapper;
    mapper.MapObjects(aContext);

    if (mapper.imports.Size() >= std::numeric_limits<uint16_t>::max() - 2)
    {
        return false;
    }

    if (mapper.names.Size() >= std::numeric_limits<uint16_t>::max() - 2)
    {
        return false;
    }

    FileTables tables;
    FileTablesBuilder builder(tables, mapper);

    SetupNames(mapper, builder);
    SetupImports(mapper, builder);
    SetupExports(mapper, builder);
    SetupBuffers(mapper, builder);
    SetupInplaceResources(mapper, builder);

    tables.unk70 = aContext.unk10;

    const auto headerPos = aStream->GetOffset();

    tables.Save(*aStream, headerPos);

    if (!WriteExports(aStream, aContext, mapper, builder, headerPos))
    {
        return false;
    }

    if (!WriteBuffers(aStream, aContext, mapper, builder, headerPos))
    {
        return false;
    }

    const auto endPos = aStream->GetOffset();

    aStream->Seek(static_cast<int64_t>(headerPos));
    tables.Save(*aStream, headerPos);
    aStream->Seek(static_cast<int64_t>(endPos));

    return true;
}

inline void BinarySaver::WriteDeferredDataBuffer(DeferredDataBuffer* aBuffer, IFile* aStream)
{
    if (!aBuffer || !aStream || !aStream->IsWriter() || !aStream->IsMapper() || !IsKnownSavingMapper(aStream->mapper))
    {
        return;
    }

    BufferHandleRO uncompressed;
    BufferHandleRO compressed;

    Raw::DeferredDataBuffer::LoadContentDirect(aBuffer, &uncompressed);

    IMapper::MapBufferParam bufferParam;
    bufferParam.uncompressed = &uncompressed;
    bufferParam.compressed = &compressed;
    bufferParam.enableCompression = s_enableCompression;

    uint16_t bufferIndex = 0;
    aStream->mapper->MapBuffer(bufferParam, bufferIndex);

    aStream->Serialize(&bufferIndex, sizeof(bufferIndex));
}

inline void BinarySaver::SetResourcePathResolver(ResourcePathResolver aResolver)
{
    s_resourcePathResolver = std::move(aResolver);
}

inline void BinarySaver::EnableCompression()
{
    static constexpr auto OodleModuleName = L"oo2ext_7_win64.dll";
    static constexpr auto SetAllocatorsFuncName = "OodleCore_Plugins_SetAllocators";

    using OodleMallocFunc = void* (*)(uint64_t aSize, uint32_t aAlignment);
    using OodleFreeFunc = void (*)(void* aMemory);
    using SetAllocatorsFunc = void (*)(OodleMallocFunc, OodleFreeFunc);

    auto oodleHandle = GetModuleHandleW(OodleModuleName);

    if (!oodleHandle)
    {
        return;
    }

    auto setAllocatorsFunc = reinterpret_cast<SetAllocatorsFunc>(GetProcAddress(oodleHandle, SetAllocatorsFuncName));

    if (!setAllocatorsFunc)
    {
        return;
    }

    Raw::Compression::EnsureOodleInit();
    setAllocatorsFunc(&OodleMalloc, &OodleFree);

    s_enableCompression = true;
}

inline bool BinarySaver::IsCompressionEnabled()
{
    return s_enableCompression;
}

inline void* BinarySaver::OodleMalloc(uint64_t aSize, uint32_t aAlignment)
{
    auto result = Memory::EngineAllocator::Get()->AllocAligned(aSize, uint32_t(aAlignment));
    return result.memory;
}

inline void BinarySaver::OodleFree(void* aMemory)
{
    Memory::EngineAllocator::Get()->Free(aMemory);
}

inline bool BinarySaver::IsKnownSavingMapper(const IMapper* aMapper)
{
    static const auto s_structureMapperVFT = []() {
        StructureMapper m;
        return *std::bit_cast<uintptr_t*>(&m);
    }();

    static const auto s_savingMapperVFT = []() {
        SavingMapper m{nullptr, nullptr};
        return *std::bit_cast<uintptr_t*>(&m);
    }();

    const auto mapperVFT = *std::bit_cast<uintptr_t*>(aMapper);
    return mapperVFT == s_structureMapperVFT || mapperVFT == s_savingMapperVFT;
}

template<class T>
inline bool ResourceSerializer::WriteToBuffer(const Handle<T>& aObject, DynArray<uint8_t>& aOutput)
{
    if (!aObject)
    {
        return false;
    }

    MemoryFileWriter writer(aOutput);
    SavingContext context(aObject);

    context.compression = BinarySaver::IsCompressionEnabled() ? 0 : 4;
    context.cooking = true;
    writer.flags |= IFile::CookingFlag;

    return BinarySaver::SaveObjects(&writer, context);
}

template<class T>
inline bool ResourceSerializer::WriteToFile(const Handle<T>& aObject, const std::filesystem::path& aPath)
{
    DynArray<uint8_t> output;

    if (!WriteToBuffer(aObject, output))
    {
        return false;
    }

    std::ofstream out(aPath, std::ios::binary);
    out.write(reinterpret_cast<const char*>(output.Data()), output.Size());

    return true;
}

template<class T>
inline bool ResourceSerializer::ReadFromBuffer(Handle<T>& aObject, void* aBuffer, uint32_t aSize)
{
    LoadingContext context;
    LoadingResult result;

    auto success = Raw::BinaryLoader::LoadFromMemory(nullptr, aBuffer, aSize, context, result, true);

    if (success && !result.roots.IsEmpty())
    {
        aObject = Cast<T>(result.roots.Front());
    }

    return success && aObject;
}

template<class T>
inline bool ResourceSerializer::ReadFromFile(Handle<T>& aObject, const std::filesystem::path& aPath)
{
    std::ifstream in(aPath, std::ios::binary);

    if (!in)
    {
        return false;
    }

    auto allocator = Memory::EngineAllocator::Get();
    DynArray<char> buffer{std::istreambuf_iterator(in), std::istreambuf_iterator<char>(), allocator};

    if (buffer.size() < CR2WMinSize || *reinterpret_cast<const uint32_t*>(buffer.Data()) != CR2WMagic)
    {
        return false;
    }

    return ReadFromBuffer(aObject, buffer.Data(), static_cast<uint32_t>(buffer.size()));
}

template<class T>
inline void ObjectSerializer::WriteToFile(const Handle<T>& aObject, const std::filesystem::path& aPath)
{
    constexpr uint32_t MagicSizeLimit = 1337;

    Core::Hook::Before<Raw::ObjectSerializer::Prepare>(+[](void*, ObjectSerializerParams* aParams) {
        if (aParams->sizeLimit == MagicSizeLimit)
        {
            aParams->sizeLimit = 0;
            aParams->flags = 0x10000000;
        }
    });

    auto buffer = Raw::ObjectSerializer::WriteObject(aObject, 0, MagicSizeLimit);

    std::ofstream out(aPath, std::ios::binary);
    out.write(reinterpret_cast<char*>(&buffer.buffer.size), sizeof(buffer.buffer.size));
    out.write(reinterpret_cast<char*>(&buffer.buffer.alignment), sizeof(buffer.buffer.alignment));
    out.write(reinterpret_cast<char*>(buffer.buffer.data), buffer.buffer.size);
}

template<class T>
inline void ObjectSerializer::ReadFromFile(Handle<T>& aObject, const std::filesystem::path& aPath)
{
    auto allocator = RawBuffer::AllocatorType::Get();
    DataBuffer buffer;

    std::ifstream in(aPath, std::ios::binary);
    in.read(reinterpret_cast<char*>(&buffer.buffer.size), sizeof(buffer.buffer.size));
    in.read(reinterpret_cast<char*>(&buffer.buffer.alignment), sizeof(buffer.buffer.alignment));

    buffer.buffer.data = allocator->AllocAligned(buffer.buffer.size, buffer.buffer.alignment).memory;

    in.read(static_cast<char*>(buffer.buffer.data), buffer.buffer.size);

    DataBufferProxyStream stream(buffer);
    Raw::ObjectSerializer::ReadObject(aObject, stream, Red::GetClass<T>());

    allocator->Free(buffer.buffer.data);
}
}
