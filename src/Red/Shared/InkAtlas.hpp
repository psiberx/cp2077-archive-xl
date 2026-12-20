#pragma once

#include "Red/Shared/Image.hpp"

namespace Raw::inkTextureAtlas
{
using DynamicTexture = Core::OffsetPtr<0x6B, Red::Handle<Red::DynamicTexture>>;

constexpr auto AddPart = Core::RawFunc<
    /* addr = */ Red::AddressLib::InkTextureAtlas_AddPart,
    /* type = */ void* (*)(Red::inkTextureAtlas* aAtlas, const Red::Vector2& aOffset, const Red::Vector2& aSize,
                           Red::CName aName)>();
}

namespace Red
{
inline Handle<inkTextureAtlas> CreateDynamicAtlasFromPNG(const CString& aPath)
{
    auto texture = CreateDynamicTextureFromPNG(aPath);

    if (!texture)
    {
        return {};
    }

    auto atlas = MakeScriptedHandle<inkTextureAtlas>();
    atlas->activeTexture = inkTextureType::DynamicTexture;
    Raw::inkTextureAtlas::DynamicTexture::Set(atlas, texture);

    Vector2 pos{};
    Vector2 size{static_cast<float>(texture->width), static_cast<float>(texture->height)};
    Raw::inkTextureAtlas::AddPart(atlas, pos, size, "img");

    return atlas;
}
}
