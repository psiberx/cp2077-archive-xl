#pragma once

#include "Red/Shared/Serialization.hpp"

namespace Raw::ISerializable
{
constexpr auto CreateHandle = Core::RawFunc<
    /* addr = */ Red::AddressLib::ISerializable_CreateHandle,
    /* type = */ void* (*)(Red::Handle<Red::ISerializable>& aHandle, Red::ISerializable* aObject)>();
}

namespace Raw::ObjectTools
{
constexpr auto CopyObject = Core::RawFunc<
    /* addr = */ Red::AddressLib::ObjectTools_CopyObject,
    /* type = */ void* (*)(Red::Handle<Red::ISerializable> & aOut, Red::SavingContext& aContext)>();
}

namespace Red
{
inline Handle<IScriptable> CopyObject(const Handle<ISerializable>& aObject)
{
    SavingContext context{aObject};
    context.deepCopy = true;

    Handle<IScriptable> copy;
    Raw::ObjectTools::CopyObject(copy, context);

    return copy;
}
}
