#pragma once

namespace Red
{
using namespace RED4ext;

using IType = rtti::IType;
using ERTTIType = rtti::ERTTIType;

template<typename T = CResource>
using ResourceTokenPtr = SharedPtr<ResourceToken<T>>; // TODO: Move to SDK

template<typename T = CResource>
using ResourceTokenWeakPtr = WeakPtr<ResourceToken<T>>; // TODO: Move to SDK
}

namespace Red::Detail
{
using namespace RED4ext::Detail;
}
