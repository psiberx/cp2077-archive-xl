#pragma once

namespace Red
{
using FileHandle = uint32_t;

constexpr FileHandle InvalidFileHandle = std::numeric_limits<FileHandle>::max();

struct IOContext
{
    using AllocatorType = Memory::EngineAllocator;

    uint8_t unk00[0x98]; // 00
};
RED4EXT_ASSERT_SIZE(IOContext, 0x98);

struct RawDiskPosition
{
    FileHandle handle; // 00
    uint32_t unk04;    // 04
    uint64_t offset;   // 08
};
RED4EXT_ASSERT_SIZE(RawDiskPosition, 0x10);
RED4EXT_ASSERT_OFFSET(RawDiskPosition, handle, 0x0);
RED4EXT_ASSERT_OFFSET(RawDiskPosition, offset, 0x8);

enum RequestSource : uint8_t;

enum EAsyncPriority : uint8_t;

enum class EAsyncResult : int32_t
{
    Cancelled = -2,
    Failed = -1,
    OK = 0,
    InProgress = 1,
};

struct AsyncSourceReadSizes
{
    uint32_t unk00;             // 00
    uint8_t unk04;              // 04
    uint8_t unk05;              // 05
    uint16_t unk06;             // 06
    uint32_t memorySize;        // 08
    uint32_t diskSize;          // 0C
    uint32_t bufferOffset;      // 10
    uint32_t bufferSize;        // 14
    bool lockBufferRelease;     // 18
    uint8_t unk19[0x1C - 0x19]; // 19
};
RED4EXT_ASSERT_SIZE(AsyncSourceReadSizes, 0x1C);
RED4EXT_ASSERT_OFFSET(AsyncSourceReadSizes, memorySize, 0x8);
RED4EXT_ASSERT_OFFSET(AsyncSourceReadSizes, diskSize, 0xC);
RED4EXT_ASSERT_OFFSET(AsyncSourceReadSizes, bufferOffset, 0x10);
RED4EXT_ASSERT_OFFSET(AsyncSourceReadSizes, bufferSize, 0x14);
RED4EXT_ASSERT_OFFSET(AsyncSourceReadSizes, lockBufferRelease, 0x18);

struct ShareableIOMemory
{
    SharedPtr<RawBuffer> buffer; // 00
    uint64_t offset;             // 10
};
RED4EXT_ASSERT_SIZE(ShareableIOMemory, 0x18);
RED4EXT_ASSERT_OFFSET(ShareableIOMemory, buffer, 0x0);
RED4EXT_ASSERT_OFFSET(ShareableIOMemory, offset, 0x10);

struct AsyncSourceReadBuffer
{
    void Update(ShareableIOMemory&& aMemory, uint32_t aOffset);

    ShareableIOMemory memory;       // 10
    BlobView blobView;              // 18
    AsyncSourceReadSizes readSizes; // 28
    uint32_t offset;                // 44
};
RED4EXT_ASSERT_SIZE(AsyncSourceReadBuffer, 0x48);
RED4EXT_ASSERT_OFFSET(AsyncSourceReadBuffer, memory, 0x0);
RED4EXT_ASSERT_OFFSET(AsyncSourceReadBuffer, blobView, 0x18);
RED4EXT_ASSERT_OFFSET(AsyncSourceReadBuffer, readSizes, 0x28);
RED4EXT_ASSERT_OFFSET(AsyncSourceReadBuffer, offset, 0x44);

struct ManualResetEvent;

struct AsyncReadToken
{
    using Callback = void (*)(const AsyncReadToken& aToken, EAsyncResult aStatus, uint32_t aBytesRead,
                              ShareableIOMemory& aMemory, uint32_t aOffset, RawBuffer& aBuffer);

    uint32_t unk00;                 // 00
    uint32_t unk04;                 // 04
    Callback callback;              // 08
    SharedPtr<IOContext> ioContext; // 10
    void* userData;                 // 20
    void* buffer;                   // 28
    const char* debugName;          // 30
    uint64_t offset;                // 38
    uint32_t readSize;              // 40
    uint32_t decompressSize;        // 44
    RequestSource requestSource;    // 48
    uint8_t unk49;                  // 49
    uint8_t unk4A[0x50 - 0x4A];     // 4A
};
RED4EXT_ASSERT_SIZE(AsyncReadToken, 0x50);
RED4EXT_ASSERT_OFFSET(AsyncReadToken, callback, 0x8);
RED4EXT_ASSERT_OFFSET(AsyncReadToken, ioContext, 0x10);
RED4EXT_ASSERT_OFFSET(AsyncReadToken, userData, 0x20);
RED4EXT_ASSERT_OFFSET(AsyncReadToken, buffer, 0x28);
RED4EXT_ASSERT_OFFSET(AsyncReadToken, debugName, 0x30);
RED4EXT_ASSERT_OFFSET(AsyncReadToken, offset, 0x38);
RED4EXT_ASSERT_OFFSET(AsyncReadToken, readSize, 0x40);
RED4EXT_ASSERT_OFFSET(AsyncReadToken, decompressSize, 0x44);
RED4EXT_ASSERT_OFFSET(AsyncReadToken, requestSource, 0x48);

struct GameFileHandleCache
{
    static constexpr auto MaxFiles = 65536;
    static constexpr auto MaxPathLength = 512;

    using FilePath = char[MaxPathLength];

    struct FileState
    {
        HANDLE* handle;   // 00
        int32_t refCount; // 08
        uint8_t flags;    // 0C
    };

    virtual ~GameFileHandleCache() = 0;                             // 00
    virtual FileHandle Open(const char* aPath, uint8_t aFlags) = 0; // 08
    virtual void AddRef(FileHandle aHandle) = 0;                    // 10
    virtual void Release(FileHandle aHandle) = 0;                   // 18
    virtual void* GetAsyncFile(FileHandle aHandle) = 0;             // 20
    virtual const char* GetFileName(FileHandle aHandle) = 0;        // 28
    virtual uint8_t GetAsyncFlags(FileHandle aHandle) = 0;          // 30
    virtual void SetMemoryAllocator(void* aAllocator) = 0;          // 38

    bool CloseHandle(FileHandle aHandle);
    bool ReopenHandle(FileHandle aHandle);
    bool UpdateHandle(FileHandle aHandle, FileHandle aNewHandle);

    uint64_t unk08;            // 08
    uint64_t unk10;            // 10
    uint64_t unk18;            // 18
    uint64_t unk20;            // 20
    uint64_t unk28;            // 28
    uint64_t unk30;            // 30
    uint64_t unk38;            // 38
    uint32_t unk40;            // 40
    uint32_t unk44;            // 44
    uint64_t unk48;            // 48
    uint8_t unk50;             // 50
    FileState files[MaxFiles]; // 58
    FilePath paths[MaxFiles];  // 100058
    uint64_t unk2100058;       // 2100058
};
RED4EXT_ASSERT_OFFSET(GameFileHandleCache, files, 0x58);
RED4EXT_ASSERT_OFFSET(GameFileHandleCache, paths, 0x100058);

struct AsyncIO
{
    FileHandle OpenFile(const char* aPath, uint8_t aFlags) const;
    void AddFileRef(FileHandle aHandle) const;
    void ReleaseFile(FileHandle aHandle) const;
    uint64_t GetFileSize(FileHandle aHandle) const;
    void BeginRead(FileHandle aHandle, const AsyncReadToken& aToken, EAsyncPriority aPriority) const;

    static AsyncIO* Get();
    static GameFileHandleCache* GetCache();

    uint8_t unk00[0xF0];            // 00
    GameFileHandleCache* fileCache; // F0
    uint8_t unkF8[0x110 - 0xF8];    // 00
};
RED4EXT_ASSERT_SIZE(AsyncIO, 0x110);
RED4EXT_ASSERT_OFFSET(AsyncIO, fileCache, 0xF0);

struct IAsyncSource
{
    using AllocatorType = Memory::ResourceAllocator;

    struct ReadAsyncParams
    {
        uint32_t offset;                // 00
        uint32_t size;                  // 04
        EAsyncPriority priority;        // 08
        bool allowDecompression;        // 09
        uint8_t unk0A;                  // 0A
        uint8_t unk0B;                  // 0B
        uint8_t unk0C;                  // 0C
        uint8_t unk0D[0x10 - 0x0D];     // 0D
        SharedPtr<IOContext> ioContext; // 10
        RequestSource requestSource;    // 20
        uint8_t unk21[0x28 - 0x21];     // 21
    };
    RED4EXT_ASSERT_SIZE(ReadAsyncParams, 0x28);
    RED4EXT_ASSERT_OFFSET(ReadAsyncParams, offset, 0x0);
    RED4EXT_ASSERT_OFFSET(ReadAsyncParams, size, 0x4);
    RED4EXT_ASSERT_OFFSET(ReadAsyncParams, priority, 0x8);
    RED4EXT_ASSERT_OFFSET(ReadAsyncParams, ioContext, 0x10);
    RED4EXT_ASSERT_OFFSET(ReadAsyncParams, requestSource, 0x20);

    struct CallbackContext
    {
        using Callback = void (*)(AsyncSourceReadBuffer&& aResult, RawBuffer&& aIoBuffer,
                                  void* aUserData, EAsyncResult aStatus);

        Callback callback; // 00
        void* userData;    // 08
    };
    RED4EXT_ASSERT_SIZE(CallbackContext, 0x10);
    RED4EXT_ASSERT_OFFSET(CallbackContext, callback, 0x0);
    RED4EXT_ASSERT_OFFSET(CallbackContext, userData, 0x8);

    virtual ~IAsyncSource() = default;                                                        // 00
    virtual CString Debug_GetDescription() const = 0;                                         // 08
    virtual ResourcePath Debug_GetResourcePath() const = 0;                                   // 10
    virtual uint32_t GetSizeOnDisk() const = 0;                                               // 18
    virtual bool RequiresHeaderPreParseStep() const = 0;                                      // 20
    virtual AsyncSourceReadSizes GetReadSizes(uint32_t aOffset, uint32_t aSize) const = 0;    // 28
    virtual bool TryGetMemorySource(BlobView& aBlovView) const = 0;                           // 30
    virtual bool TryGetResourceDependencies(DynArray<ResourcePath>& aDependencies) const = 0; // 38
    virtual bool TryGetMemorySourceFromInlineData(const ReadAsyncParams& aParams, const AsyncSourceReadBuffer& aBuffer,
                                                  BlobView& aBlobView) const = 0; // 40
    virtual void ReadAsync(const ReadAsyncParams& aParams, AsyncSourceReadBuffer aReadBuffer,
                           const CallbackContext& aCallbackContext) const = 0; // 48
    virtual bool ReadInline(uint32_t aOffset, uint32_t aSize, const BlobSpan& aSpan, EAsyncPriority aPriority,
                            RequestSource aSource,
                            ManualResetEvent* aEvent) const = 0;              // 50
    virtual bool TryGetRawDiskPosition(RawDiskPosition& aPosition) const = 0; // 58
};

using IAsyncSourcePtr = SharedPtr<IAsyncSource>;

struct AsyncReadFileContext
{
    using AllocatorType = Memory::ResourceAllocator;

    AsyncSourceReadBuffer readBuffer;              // 00
    IAsyncSource::CallbackContext callbackContext; // 48
    CString debugName;                             // 58
};
RED4EXT_ASSERT_SIZE(AsyncReadFileContext, 0x78);
RED4EXT_ASSERT_OFFSET(AsyncReadFileContext, readBuffer, 0x0);
RED4EXT_ASSERT_OFFSET(AsyncReadFileContext, callbackContext, 0x48);
RED4EXT_ASSERT_OFFSET(AsyncReadFileContext, debugName, 0x58);

struct ResourceAsyncSource : IAsyncSource
{
    ResourceAsyncSource(FileHandle aHandle, std::string_view aPath);

    ~ResourceAsyncSource() override;
    CString Debug_GetDescription() const override;
    ResourcePath Debug_GetResourcePath() const override;
    uint32_t GetSizeOnDisk() const override;
    bool RequiresHeaderPreParseStep() const override;
    AsyncSourceReadSizes GetReadSizes(uint32_t aOffset, uint32_t aSize) const override;
    bool TryGetMemorySource(BlobView& aBlobView) const override;
    bool TryGetResourceDependencies(DynArray<ResourcePath>& aDependencies) const override;
    bool TryGetMemorySourceFromInlineData(const ReadAsyncParams& aParams, const AsyncSourceReadBuffer& aReadBuffer,
                                          BlobView& aBlobView) const override;
    void ReadAsync(const ReadAsyncParams& aParams, AsyncSourceReadBuffer aReadBuffer,
                   const CallbackContext& aCallbackContext) const override;
    bool ReadInline(uint32_t aOffset, uint32_t aSize, const BlobSpan& aSpan, EAsyncPriority aPriority,
                    RequestSource aSource, ManualResetEvent* aEvent) const override;
    bool TryGetRawDiskPosition(RawDiskPosition& aPosition) const override;

    static void FinishRead(const AsyncReadToken& aReadToken, EAsyncResult aStatus, uint32_t aBytesRead,
                           ShareableIOMemory& aMemory, uint32_t aOffset, RawBuffer& aBuffer);

    FileHandle handle;        // 00
    uint32_t size;            // 04
    ResourcePath debugPath;   // 08
    std::string debugPathStr; // 10
};
}

namespace Raw::AsyncIO
{
constexpr auto Instance = Core::RawPtr<
    /* addr = */ Red::AddressLib::AsyncIO_Instance,
    /* type = */ Red::AsyncIO>();

constexpr auto GetFileSize = Core::RawFunc<
    /* addr = */ Red::AddressLib::AsyncIO_GetFileSize,
    /* type = */ uint64_t (*)(const Red::AsyncIO* aIO, Red::FileHandle aHandle)>();

constexpr auto BeginRead = Core::RawFunc<
    /* addr = */ Red::AddressLib::AsyncIO_BeginRead,
    /* type = */ void (*)(const Red::AsyncIO* aIO, Red::FileHandle aHandle, const Red::AsyncReadToken& aToken,
                          Red::EAsyncPriority aPriority)>();

constexpr auto FinishRead = Core::RawFunc<
    /* addr = */ Red::AddressLib::AsyncIO_FinishAsyncRead,
/* type = */ void (*)(const Red::AsyncReadToken& aToken, Red::EAsyncResult aStatus, uint32_t aBytesRead,
                            Red::ShareableIOMemory& aMemory, uint32_t aOffset, Red::RawBuffer& aBuffer)>();

constexpr auto ReadFileInline = Core::RawFunc<
    /* addr = */ Red::AddressLib::AsyncIO_ReadFileInline,
    /* type = */ bool (*)(const char* aDebug, Red::FileHandle aHandle, uint64_t aOffset, uint32_t aSize, void* aBuffer,
                          Red::EAsyncPriority aPriority, uint8_t aSource, Red::ManualResetEvent* aEvent)>();
}

namespace Raw::SystemFile
{
constexpr auto Open = Core::RawFunc<
    /* addr = */ Red::AddressLib::SystemFile_Open,
    /* type = */ bool (*)(HANDLE* aHandle, const char* aPath, uint8_t aFlags)>{};

constexpr auto Close = Core::RawFunc<
    /* addr = */ Red::AddressLib::SystemFile_Close,
    /* type = */ bool (*)(HANDLE* aHandle)>{};
}

namespace Red
{
inline void AsyncSourceReadBuffer::Update(ShareableIOMemory&& aMemory, uint32_t aOffset)
{
    memory = std::move(aMemory);
    offset = aOffset;

    if (memory.buffer && memory.buffer->data)
    {
        blobView.data = memory.buffer->data;
        blobView.size = memory.buffer->size;

        if (offset)
        {
            *reinterpret_cast<uint8_t**>(&blobView.data) += offset + readSizes.bufferOffset;
            blobView.size = readSizes.diskSize;
        }
    }
    else
    {
        blobView.data = nullptr;
        blobView.size = 0;
    }
}

inline bool GameFileHandleCache::CloseHandle(FileHandle aHandle)
{
    auto& file = files[aHandle];
    auto& path = paths[aHandle];

    if (!file.handle || *file.handle == INVALID_HANDLE_VALUE || !path[0])
        return false;

    auto success = Raw::SystemFile::Close(file.handle);
    *file.handle = INVALID_HANDLE_VALUE;

    return success;
}

inline bool GameFileHandleCache::ReopenHandle(FileHandle aHandle)
{
    auto& file = files[aHandle];
    auto& path = paths[aHandle];

    if (!file.handle || *file.handle != INVALID_HANDLE_VALUE || !path[0])
        return false;

    auto systemFlags = (0xF * (file.flags & 0x4)) | (((file.flags & 0x8) == 0) ? 0x21 : 0xA1);
    auto success = Raw::SystemFile::Open(file.handle, path, systemFlags);

    return success;
}

inline bool GameFileHandleCache::UpdateHandle(FileHandle aHandle, FileHandle aNewHandle)
{
    auto& file = files[aHandle];
    auto& path = paths[aHandle];

    if (!file.handle || *file.handle != INVALID_HANDLE_VALUE || !path[0])
        return false;

    auto& newFile = files[aNewHandle];
    auto& newPath = paths[aNewHandle];

    if (!newFile.handle || *newFile.handle == INVALID_HANDLE_VALUE || !newPath[0] || strcmp(path, newPath) != 0)
        return false;

    auto allocator = Memory::EngineAllocator::Get();
    allocator->Free(file.handle);

    file.handle = newFile.handle;

    files[aNewHandle] = {};
    paths[aNewHandle][0] = 0;

    return true;
}

inline FileHandle AsyncIO::OpenFile(const char* aPath, uint8_t aFlags) const
{
    return fileCache->Open(aPath, aFlags);
}

inline void AsyncIO::AddFileRef(FileHandle aHandle) const
{
    fileCache->AddRef(aHandle);
}

inline void AsyncIO::ReleaseFile(FileHandle aHandle) const
{
    fileCache->Release(aHandle);
}

inline uint64_t AsyncIO::GetFileSize(FileHandle aHandle) const
{
    return Raw::AsyncIO::GetFileSize(this, aHandle);
}

inline void AsyncIO::BeginRead(FileHandle aHandle, const AsyncReadToken& aToken, EAsyncPriority aPriority) const
{
    Raw::AsyncIO::BeginRead(this, aHandle, aToken, aPriority);
}

inline AsyncIO* AsyncIO::Get()
{
    return Raw::AsyncIO::Instance;
}

inline GameFileHandleCache* AsyncIO::GetCache()
{
    return Get()->fileCache;
}

inline ResourceAsyncSource::ResourceAsyncSource(FileHandle aHandle, std::string_view aPath)
    : handle(aHandle)
    , size(0)
    , debugPath(aPath.data())
    , debugPathStr(aPath)
{
    if (handle != InvalidFileHandle)
    {
        auto* asyncIO = AsyncIO::Get();
        asyncIO->AddFileRef(handle);

        size = static_cast<uint32_t>(asyncIO->GetFileSize(handle));
    }
}

inline ResourceAsyncSource::~ResourceAsyncSource()
{
    if (handle != InvalidFileHandle)
    {
        auto* asyncIO = AsyncIO::Get();
        asyncIO->ReleaseFile(handle);

        handle = InvalidFileHandle;
    }
}

inline CString ResourceAsyncSource::Debug_GetDescription() const
{
    return "ResourceAsyncSource (" + debugPathStr + ")";
}

inline ResourcePath ResourceAsyncSource::Debug_GetResourcePath() const
{
    return debugPath;
}

inline uint32_t ResourceAsyncSource::GetSizeOnDisk() const
{
    return size;
}

inline bool ResourceAsyncSource::RequiresHeaderPreParseStep() const
{
    return true;
}

inline AsyncSourceReadSizes ResourceAsyncSource::GetReadSizes(uint32_t aOffset, uint32_t aSize) const
{
    AsyncSourceReadSizes sizes{};

    if (aOffset + aSize <= size)
    {
        sizes.memorySize = aSize;
        sizes.diskSize = aSize;
        sizes.bufferSize = aSize;
    }

    return sizes;
}

inline bool ResourceAsyncSource::TryGetMemorySource(BlobView& aBlobView) const
{
    aBlobView = {};
    return false;
}

inline bool ResourceAsyncSource::TryGetResourceDependencies(DynArray<ResourcePath>& aDependencies) const
{
    aDependencies.Clear();
    return false;
}

inline bool ResourceAsyncSource::TryGetMemorySourceFromInlineData(const ReadAsyncParams& aParams,
                                                                  const AsyncSourceReadBuffer& aReadBuffer,
                                                                  BlobView& aBlobView) const
{
    aBlobView = {};
    return false;
}

inline void ResourceAsyncSource::ReadAsync(const ReadAsyncParams& aParams, AsyncSourceReadBuffer aReadBuffer,
                                           const CallbackContext& aCallbackContext) const
{
    auto* readContext = Memory::New<AsyncReadFileContext>();
    readContext->readBuffer = std::move(aReadBuffer);
    readContext->callbackContext = aCallbackContext;
    readContext->debugName = debugPathStr.c_str();

    const auto& readMemory = readContext->readBuffer.memory;
    const auto& readSizes = readContext->readBuffer.readSizes;

    AsyncReadToken readToken{};
    // readToken.callback = Raw::AsyncIO::FinishRead;
    readToken.callback = &ResourceAsyncSource::FinishRead;
    readToken.userData = readContext;
    readToken.debugName = debugPathStr.c_str();
    readToken.ioContext = aParams.ioContext;
    readToken.offset = aParams.offset;
    readToken.readSize = aParams.size;
    readToken.requestSource = aParams.requestSource;
    readToken.buffer = readMemory.buffer ? readMemory.buffer->data : nullptr;

    if (aParams.allowDecompression && readSizes.memorySize > readSizes.diskSize)
    {
        readToken.decompressSize = readSizes.memorySize;
    }

    // Archive only?
    // readToken.unk00 = readSizes.memorySize;
    // readToken.unk04 = (readSizes.unk00 & 0x3FFFFFF)
    //     | (static_cast<uint32_t>(readSizes.unk04 & 7) << 26)
    //     | (static_cast<uint32_t>(readSizes.unk05 & 1) << 29);
    // readToken.unk49 = (aParams.requestSource & 0xFC) | (aParams.unk0A & 1);

    AsyncIO::Get()->BeginRead(handle, readToken, aParams.priority);
}

inline void ResourceAsyncSource::FinishRead(const AsyncReadToken& aReadToken, EAsyncResult aStatus, uint32_t,
                                            ShareableIOMemory& aMemory, uint32_t aOffset, RawBuffer& aBuffer)
{
    auto* readContext = static_cast<AsyncReadFileContext*>(aReadToken.userData);

    if (aMemory.buffer && aMemory.buffer->data)
    {
        readContext->readBuffer.Update(std::move(aMemory), aOffset);
    }

    readContext->callbackContext.callback(std::move(readContext->readBuffer), std::move(aBuffer),
                                          readContext->callbackContext.userData, aStatus);

    Memory::Delete(readContext);
}

inline bool ResourceAsyncSource::ReadInline(uint32_t aOffset, uint32_t aSize, const BlobSpan& aSpan,
                                            EAsyncPriority aPriority, RequestSource aSource,
                                            ManualResetEvent* aEvent) const
{
    return Raw::AsyncIO::ReadFileInline("", handle, aOffset, aSize, aSpan.data, aPriority, aSource, aEvent);
}

inline bool ResourceAsyncSource::TryGetRawDiskPosition(RawDiskPosition&) const
{
    return false;
}
}
