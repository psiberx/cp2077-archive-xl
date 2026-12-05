#pragma once

namespace Raw::NodeRef
{
constexpr auto Create = Core::RawFunc<
    /* addr = */ Red::AddressLib::NodeRef_Create,
    /* type = */ Red::NodeRef* (*)(Red::NodeRef& aOut, const Red::StringView& aReference)>();

constexpr auto Resolve = Core::RawFunc<
    /* addr = */ Red::AddressLib::NodeRef_Resolve,
    /* type = */ Red::NodeRef* (*)(Red::NodeRef& aRef, Red::GlobalNodeRef& aOut, Red::GlobalNodeRef& aContext)>();
}

namespace Red
{
inline NodeRef ParseNodeRef(const StringView& aReference)
{
    NodeRef resolved{};
    Raw::NodeRef::Create(resolved, aReference);

    return resolved.hash;
}

inline NodeRef ResolveNodeRef(NodeRef aNodeRef, GlobalNodeRef aContext = GlobalNodeRef::GlobalRoot)
{
    GlobalNodeRef resolved{};
    Raw::NodeRef::Resolve(aNodeRef, resolved, aContext);

    return resolved.hash;
}

inline EntityID ResolveEntityID(NodeRef aNodeRef, GlobalNodeRef aContext = GlobalNodeRef::GlobalRoot)
{
    return ResolveNodeRef(aNodeRef, aContext).hash;
}
}
