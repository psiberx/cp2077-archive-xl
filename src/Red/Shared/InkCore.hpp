#pragma once

#include "Red/Shared/Image.hpp"

namespace Red
{
struct EventManager {};
}

namespace Raw::inkLayer
{
using EventBroker = Core::OffsetPtr<0xA8, void*>;
}

namespace Raw::inkLayerProxy
{
constexpr auto RegisterListener = Core::RawFunc<
    /* addr = */ Red::AddressLib::InkLayerProxy_RegisterListener,
    /* type = */ void (*)(Red::inkLayerProxy* aLayer, const Red::Handle<Red::IScriptable>& aListener)>();
}

namespace Raw::inkWidget
{
using EventManager = Core::OffsetPtr<0x50, Red::EventManager>;

constexpr auto GetChildren = Core::RawVFunc<
    /* addr = */ 0x110,
    /* type = */ Red::inkMultiChildren* (Red::inkWidget::*)()>();

constexpr auto GetLayer = Core::RawFunc<
    /* addr = */ Red::AddressLib::InkWidget_GetLayer,
    /* type = */ void (*)(Red::inkWidget* aWidget, Red::Handle<Red::inkLayerProxy>& aProxy)>();

constexpr auto SetLayer = Core::RawFunc<
    /* addr = */ Red::AddressLib::InkWidget_SetLayer,
    /* type = */ void (*)(Red::inkWidget* aWidget, Red::Handle<Red::inkLayerProxy>& aProxy)>();

constexpr auto ScriptReparent = Core::RawFunc<
    /* addr = */ Red::AddressLib::InkWidget_ScriptReparent,
    /* type = */ void (*)(Red::inkWidget* aWidget, Red::CStackFrame* aFrame, void*, void*)>();

constexpr auto TriggerEvent = Core::RawFunc<
    /* addr = */ Red::AddressLib::InkWidget_TriggerEvent,
    /* type = */ bool (*)(void* aManager, Red::CName aName, Red::Handle<Red::Event> aObject)>();
}

namespace Raw::inkCompoundWidget
{
constexpr auto ScriptAddChild = Core::RawFunc<
    /* addr = */ Red::AddressLib::InkWidget_ScriptAddChild,
    /* type = */ void (*)(Red::inkCompoundWidget* aWidget, Red::CStackFrame* aFrame, void*, void*)>();
}

namespace Raw::inkImageWidget
{
constexpr auto SetDynamicAtlas = Core::RawFunc<
    /* addr = */ Red::AddressLib::InkImageWidget_SetDynamicAtlas,
    /* type = */ void (*)(Red::inkImageWidget* aWidget, const Red::Handle<Red::inkTextureAtlas>& aAtlas)>();

constexpr auto SetDynamicTexture = Core::RawFunc<
    /* addr = */ Red::AddressLib::InkImageWidget_SetDynamicTexture,
    /* type = */ void (*)(Red::inkImageWidget* aWidget, const Red::Handle<Red::DynamicTexture>& aTexture)>();
}

namespace Raw::inkTextureAtlas
{
using DynamicTexture = Core::OffsetPtr<0x6B, Red::Handle<Red::DynamicTexture>>;

constexpr auto AddPart = Core::RawFunc<
    /* addr = */ Red::AddressLib::InkTextureAtlas_AddPart,
    /* type = */ void* (*)(Red::inkTextureAtlas* aAtlas, const Red::Vector2& aOffset, const Red::Vector2& aSize,
                           Red::CName aName)>();
}

namespace Raw::inkLogicController
{
constexpr auto OnInitialize = Core::RawFunc<
    /* addr = */ Red::AddressLib::InkLogicController_OnInitialize,
    /* type = */ void (*)(Red::inkLogicController* aController)>();

constexpr auto OnUninitialize = Core::RawFunc<
    /* addr = */ Red::AddressLib::InkLogicController_OnUninitialize,
    /* type = */ void (*)(Red::inkLogicController* aController)>();

constexpr auto OnArrangeChildrenComplete = Core::RawFunc<
    /* addr = */ Red::AddressLib::InkLogicController_OnArrangeChildrenComplete,
    /* type = */ void (*)(Red::inkLogicController* aController)>();
}

namespace Red
{
inline DynArray<Handle<inkWidget>> CollectWidgets(const Handle<inkWidget>& aRoot)
{
    DynArray<Handle<inkWidget>> result;

    Core::Vector<std::pair<inkWidget*, uint32_t>> stack;
    stack.emplace_back(aRoot, 0);

    while (!stack.empty())
    {
        auto [widget, step] = stack.back();
        stack.pop_back();

        auto children = Raw::inkWidget::GetChildren(widget);
        if (!children || step >= children->GetNumChildren())
        {
            result.PushBack(ToHandle(widget));
        }
        else
        {
            stack.emplace_back(widget, step + 1);
            stack.emplace_back(children->GetChildPtrByIndex(step), 0);
        }
    }

    return result;
}

inline DynArray<Handle<inkWidgetLogicController>> CollectControllers(const Handle<inkWidget>& aWidget)
{
    DynArray<Handle<inkWidgetLogicController>> result;

    if (aWidget->logicController)
    {
        result.PushBack(aWidget->logicController);
    }

    for (const auto& controller : aWidget->secondaryControllers)
    {
        result.PushBack(controller);
    }

    return result;
}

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
