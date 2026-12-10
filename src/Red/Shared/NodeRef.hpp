#pragma once

namespace Red
{
struct GlobalNodeIDPathRegistry
{
    uint64_t Resolve(uint64_t aContextHash, uint64_t aPathHash);

    static GlobalNodeIDPathRegistry* GetInstance();
};
}

namespace Raw::GlobalNodeIDPathRegistry
{
constexpr auto GetInstance = Core::RawFunc<
    /* addr = */ Red::AddressLib::GlobalNodeIDPathRegistry_GetInstance,
    /* type = */ Red::GlobalNodeIDPathRegistry* (*)()>();

constexpr auto Resolve = Core::RawFunc<
    /* addr = */ Red::AddressLib::GlobalNodeIDPathRegistry_Resolve,
    /* type = */ uint64_t (*)(Red::GlobalNodeIDPathRegistry* aRegistry, uint64_t aContextHash,
                              uint64_t aPathHash)>();
}

namespace Raw::NodeRef
{
constexpr auto Create = Core::RawFunc<
    /* addr = */ Red::AddressLib::NodeRef_Create,
    /* type = */ Red::NodeRef* (*)(Red::NodeRef& aOut, const Red::StringView& aReference)>();
}

namespace Red
{
inline GlobalNodeIDPathRegistry* GlobalNodeIDPathRegistry::GetInstance()
{
    return Raw::GlobalNodeIDPathRegistry::GetInstance();
}

inline uint64_t GlobalNodeIDPathRegistry::Resolve(uint64_t aContextHash, uint64_t aPathHash)
{
    return Raw::GlobalNodeIDPathRegistry::Resolve(this, aContextHash, aPathHash);
}

inline NodeRef ParseNodeRef(const StringView& aReference)
{
    NodeRef resolved{};
    Raw::NodeRef::Create(resolved, aReference);

    return resolved.hash;
}

inline NodeRef ResolveNodeRef(NodeRef aNodeRef, GlobalNodeRef aContext = GlobalNodeRef::GlobalRoot)
{
    return GlobalNodeIDPathRegistry::GetInstance()->Resolve(aContext.hash, aNodeRef.hash);
}

inline EntityID ResolveEntityID(NodeRef aNodeRef, GlobalNodeRef aContext = GlobalNodeRef::GlobalRoot)
{
    return ResolveNodeRef(aNodeRef, aContext).hash;
}
}
