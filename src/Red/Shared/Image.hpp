#pragma once

#include "Red/Shared/Serialization.hpp"

namespace Red
{
struct Image
{
    using AllocatorType = Memory::EngineAllocator;

    ~Image();

    void* pixels;          // 00
    uint32_t pixelPitch;   // 08
    uint32_t rowPitch;     // 0C
    uint32_t slicePitch;   // 10
    uint32_t rowAlignment; // 14
    uint8_t unk18;         // 18
    uint8_t unk19;         // 19
    uint16_t channels;     // 1A
    uint16_t width;        // 1C
    uint16_t height;       // 1E
    uint16_t depth;        // 20
    float unk24;           // 24
    void* userData;        // 28
};
RED4EXT_ASSERT_SIZE(Image, 0x30);

struct BaseImageLoader
{
    virtual ~BaseImageLoader() = 0; // 00
    virtual void sub_08() = 0;      // 08

    static SharedPtr<Image> Load(IFile* aFile, const char* aExtension);
};
RED4EXT_ASSERT_SIZE(BaseImageLoader, 0x8);

struct ImageTextureGenerator : IDynamicTextureGenerator
{
    static constexpr const char* NAME = "ImageTextureGenerator";
    static constexpr const char* ALIAS = NAME;

    IRenderResource* resource;  // 38
    SpinLock lock;              // 40
    uint8_t unk44[0x48 - 0x44]; // 44
    SharedPtr<Image> image;     // 48
    uint32_t width;             // 58
    uint32_t height;            // 5C
};
RED4EXT_ASSERT_SIZE(ImageTextureGenerator, 0x60);
RED4EXT_ASSERT_OFFSET(ImageTextureGenerator, image, 0x48);
}

namespace Raw::BaseImageLoader
{
constexpr auto Load = Core::RawFunc<
    /* addr = */ Red::AddressLib::BaseImageLoader_Load,
    /* type = */ void* (*)(Red::SharedPtr<Red::Image>& aOut, Red::IFile* aFile, const char* aExtension)>();
}

namespace Raw::DynamicTexture
{
using Lock = Core::OffsetPtr<0x5B, Red::SharedSpinLock>;
using Setup = Core::OffsetPtr<0x60, Red::STextureGroupSetup>;

constexpr auto RecreateRenderResource = Core::RawFunc<
    /* addr = */ Red::AddressLib::DynamicTexture_RecreateRenderResource,
    /* type = */ void (*)(Red::DynamicTexture* aTexture)>();
}

namespace Raw::CBitmapTexture
{
constexpr auto CreateRenderResource = Core::RawFunc<
    /* addr = */ Red::AddressLib::CBitmapTexture_CreateRenderResource,
    /* type = */ void (*)(void* aTexture)>();
}

namespace Red
{
inline Image::~Image()
{
    if (pixels)
    {
        auto allocator = Memory::ImageAllocator::Get();
        allocator->Free(pixels);

        pixels = nullptr;
    }
}

inline SharedPtr<Image> BaseImageLoader::Load(IFile* aFile, const char* aExtension)
{
    SharedPtr<Image> image;
    Raw::BaseImageLoader::Load(image, aFile, aExtension);
    return image;
}

inline Handle<DynamicTexture> CreateDynamicTextureFromPNG(const CString& aPath)
{
    auto reader = RawFileReader::Create(aPath);

    if (!reader)
    {
        return {};
    }

    auto image = BaseImageLoader::Load(reader, "png");

    if (!image)
    {
        return {};
    }

    auto generator = MakeScriptedHandle<ImageTextureGenerator>();
    generator->image = std::move(image);

    auto texture = MakeScriptedHandle<DynamicTexture>();
    texture->width = generator->image->width;
    texture->height = generator->image->height;
    texture->samplesCount = 1;
    texture->dataFormat = DynamicTextureDataFormat::RGBA_Uint8_SRGB;
    texture->generator = generator;

    auto* setup = Raw::DynamicTexture::Setup::Ptr(texture);
    setup->group = GpuWrapApi::eTextureGroup::TEXG_Generic_Color;

    {
        std::scoped_lock _(Raw::DynamicTexture::Lock::Ref(texture));
        Raw::DynamicTexture::RecreateRenderResource(texture);
    }

    return texture;
}

inline Handle<CBitmapTexture> CreateBitmapTextureFromPNG(const CString& aPath)
{
    auto reader = RawFileReader::Create(aPath);

    if (!reader)
    {
        return {};
    }

    auto image = BaseImageLoader::Load(reader, "png");

    if (!image)
    {
        return {};
    }

    auto blob = MakeScriptedHandle<rendRenderTextureBlobPC>();
    auto* header = &blob->header;
    header->version = 2; // rend::IRenderTextureBlob::IsVersionCurrent
    header->sizeInfo.width = image->width;
    header->sizeInfo.height = image->height;
    header->sizeInfo.depth = 1;
    header->textureInfo.type = GpuWrapApi::eTextureType::TEXTYPE_2D;
    header->textureInfo.textureDataSize = image->slicePitch;
    header->textureInfo.sliceSize = image->slicePitch;
    header->textureInfo.dataAlignment = 8;
    header->textureInfo.sliceCount = 1;
    header->textureInfo.mipCount = 1;
    header->flags = 1; // CRenderTextureBase::LoadFromRenderTextureBlob rejects blobs without flag
    header->formatOverride = GpuWrapApi::eTextureFormat::TEXFMT_NULL;

    rendRenderTextureBlobMipMapInfo mipInfo{};
    mipInfo.layout.rowPitch = image->rowPitch;
    mipInfo.layout.slicePitch = image->slicePitch;
    mipInfo.placement.offset = 0;
    mipInfo.placement.size = image->slicePitch;
    header->mipMapInfo.PushBack(mipInfo);

    DataBuffer dataBuffer{};
    dataBuffer.buffer.data = image->pixels;
    dataBuffer.buffer.size = image->slicePitch;
    Raw::DeferredDataBuffer::SetContentDirect(&blob->textureData, dataBuffer);
    blob->textureData.state = DeferredDataBufferState::Loaded;

    auto texture = MakeScriptedHandle<CBitmapTexture>();
    texture->cookingPlatform = ECookingPlatform::PLATFORM_PC;
    texture->width = image->width;
    texture->height = image->height;
    texture->depth = 1;
    texture->setup.compression = ETextureCompression::TCM_None;
    texture->setup.rawFormat = ETextureRawFormat::TRF_TrueColor;
    texture->setup.group = GpuWrapApi::eTextureGroup::TEXG_Generic_Color;
    texture->setup.isStreamable = false;
    texture->setup.hasMipchain = false;
    texture->setup.isGamma = true;
    texture->renderTextureResource.renderResourceBlobPC = blob;

    return texture;
}
}
