#include "Extension.hpp"
#include "App/Extensions/Garment/Dynamic.hpp"
#include "Red/AppearanceResource.hpp"
#include "Red/Shared/FactoryIndex.hpp"
#include "Red/Shared/TweakDB.hpp"

namespace
{
constexpr auto ExtensionName = "Transmog";

constexpr auto ItemEntityOffset = 0xD0; // todo: use OffsetPtr
constexpr auto EntityPathOffset = 0x60;
constexpr auto EntityNameFlat = ".entityName";
constexpr auto RecordOffset = 0x100;
constexpr auto FactoryOffset = 0x120;
}

std::string_view App::TransmogExtension::GetName()
{
    return ExtensionName;
}

bool App::TransmogExtension::Load()
{
    Hook<Raw::ItemFactoryAppearanceChangeRequest::LoadTemplate>(&OnLoadTemplate).OrThrow();
    Hook<Raw::AppearanceChanger::SelectAppearanceName>(&OnSelectAppearance).OrThrow();

    return true;
}

bool App::TransmogExtension::Unload()
{
    Unhook<Raw::ItemFactoryAppearanceChangeRequest::LoadTemplate>();
    Unhook<Raw::AppearanceChanger::SelectAppearanceName>();

    return true;
}

bool App::TransmogExtension::OnLoadTemplate(Red::ItemFactoryAppearanceChangeRequest* aRequest)
{
    Red::ResourcePath originalPath;

    auto targetEntity = *reinterpret_cast<uintptr_t*>(reinterpret_cast<uintptr_t>(aRequest) + ItemEntityOffset);
    auto visualRecord = *reinterpret_cast<Red::gamedataTweakDBRecord**>(aRequest + RecordOffset);
    auto entityFactory = *reinterpret_cast<void**>(aRequest + FactoryOffset);

    if (entityFactory && targetEntity && visualRecord)
    {
        auto entityFlat = Red::GetFlatPtr<Red::CName>({visualRecord->recordID, EntityNameFlat});
        if (entityFlat)
        {
#ifndef NDEBUG
            auto recordName = Red::ToStringDebug(visualRecord->recordID);
            auto factoryName = entityFlat->ToString();
#endif

            auto entityFactoryEntry = Raw::FactoryIndex::ResolveFactory(entityFactory, *entityFlat);

            if (entityFactoryEntry && entityFactoryEntry->handler->path)
            {
                originalPath = *reinterpret_cast<Red::ResourcePath*>(targetEntity + EntityPathOffset);
                *reinterpret_cast<Red::ResourcePath*>(targetEntity + EntityPathOffset) = entityFactoryEntry->handler->path;
            }
        }
    }

    bool result = Raw::ItemFactoryAppearanceChangeRequest::LoadTemplate(aRequest);

    if (originalPath)
    {
        *reinterpret_cast<Red::ResourcePath*>(targetEntity + EntityPathOffset) = originalPath;
    }

    return result;
}

void* App::TransmogExtension::OnSelectAppearance(Red::CName* aOut,
                                                    const Red::Handle<Red::TweakDBRecord>& aItemRecord,
                                                    const Red::ItemID& aItemID,
                                                    const Red::Handle<Red::AppearanceResource>& aAppearanceResource,
                                                    uint64_t a5, Red::CName aAppearanceName)
{
    if (!aAppearanceName)
    {
        {
            auto appearanceName = Red::GetFlatValue<Red::CName>({aItemRecord->recordID, ".appearanceName"});
            if (appearanceName)
            {
                std::shared_lock _(Raw::AppearanceResource::Mutex::Ref(aAppearanceResource));
                for (const auto& appearanceDefinition : aAppearanceResource->appearances)
                {
                    if (appearanceDefinition->name == appearanceName)
                    {
                        *aOut = appearanceName;
                        return aOut;
                    }
                }
            }
        }
        {
            auto visualTags = Red::GetFlatPtr<Red::DynArray<Red::CName>>({aItemRecord->recordID, ".visualTags"});
            if (visualTags && visualTags->Size() == 1)
            {
                auto& appearanceName = visualTags->Data()[0];
                std::shared_lock _(Raw::AppearanceResource::Mutex::Ref(aAppearanceResource));
                for (const auto& appearanceDefinition : aAppearanceResource->appearances)
                {
                    if (appearanceDefinition->name == appearanceName)
                    {
                        *aOut = appearanceName;
                        return aOut;
                    }
                }
            }
        }
    }

    return Raw::AppearanceChanger::SelectAppearanceName(aOut, aItemRecord, aItemID, aAppearanceResource,
                                                        a5, aAppearanceName);
}
