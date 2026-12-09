#pragma once

namespace Red
{
struct FactoryHandler
{
    ResourcePath path;          // 00
    uint8_t unk08[0x88 - 0x08]; // 08
};
RED4EXT_ASSERT_SIZE(FactoryHandler, 0x88);
RED4EXT_ASSERT_OFFSET(FactoryHandler, path, 0x0);

struct FactoryEntry
{
    CName name;                        // 00
    uint8_t unk08[0x18 - 0x08];        // 08
    UniquePtr<FactoryHandler> handler; // 18
};
RED4EXT_ASSERT_SIZE(FactoryEntry, 0x20);
RED4EXT_ASSERT_OFFSET(FactoryEntry, name, 0x0);
RED4EXT_ASSERT_OFFSET(FactoryEntry, handler, 0x18);
}

namespace Raw::FactoryIndex
{
constexpr auto LoadFactoryAsync = Core::RawFunc<
    /* addr = */ Red::AddressLib::FactoryIndex_LoadFactoryAsync,
    /* type = */ void (*)(void* aFactoryIndex, Red::ResourcePath aPath, void* aContext)>();

constexpr auto ResolveFactory = Core::RawFunc<
    /* addr = */ Red::AddressLib::FactoryIndex_ResolveFactory,
    /* type = */ Red::FactoryEntry* (*)(void* aFactoryIndex, Red::CName aName)>();
}
