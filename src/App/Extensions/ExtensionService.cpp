#include "ExtensionService.hpp"
#include "App/Extensions/Animation/Extension.hpp"
#include "App/Extensions/Attachment/Extension.hpp"
#include "App/Extensions/Customization/Extension.hpp"
#include "App/Extensions/FactoryIndex/Extension.hpp"
#include "App/Extensions/Garment/Extension.hpp"
#include "App/Extensions/InkSpawner/Extension.hpp"
#include "App/Extensions/Journal/Extension.hpp"
#include "App/Extensions/Localization/Extension.hpp"
#include "App/Extensions/Mesh/Extension.hpp"
#include "App/Extensions/PuppetState/Extension.hpp"
#include "App/Extensions/QuestPhase/Extension.hpp"
#include "App/Extensions/ResourceLink/Extension.hpp"
#include "App/Extensions/ResourceMeta/Extension.hpp"
#include "App/Extensions/ResourcePatch/Extension.hpp"
#include "App/Extensions/Transmog/Extension.hpp"
#include "App/Extensions/WorldStreaming/Extension.hpp"
#include "Red/Shared/GameEngine.hpp"
#include "Red/Shared/GameModService.hpp"
#include "Red/TweakDB.hpp"

App::ExtensionService::ExtensionService(const Core::SemVer& aProductVer, std::filesystem::path aBundleDir)
    : m_productVer(aProductVer)
    , m_bundleDir(std::move(aBundleDir))
{
}

void App::ExtensionService::OnBootstrap()
{
    m_loader = Core::MakeUnique<ExtensionLoader>(m_bundleDir, L".xl");

    m_loader->Add<ResourceMetaExtension>();
    m_loader->Add<ResourceLinkExtension>();
    m_loader->Add<ResourcePatchExtension>();
    m_loader->Add<MeshExtension>();
    m_loader->Add<FactoryIndexExtension>();
    m_loader->Add<LocalizationExtension>();
    m_loader->Add<JournalExtension>();
    m_loader->Add<AnimationExtension>();
    m_loader->Add<TransmogExtension>();
    m_loader->Add<AttachmentExtension>();
    m_loader->Add<CustomizationExtension>();
    m_loader->Add<GarmentExtension>();
    m_loader->Add<PuppetStateExtension>();
    m_loader->Add<QuestPhaseExtension>();
    m_loader->Add<WorldStreamingExtension>();
    m_loader->Add<InkSpawnerExtension>();

    HookOnceAfter<Raw::CBaseEngine::LoadGatheredResources>([&]() {
        m_context = Core::MakeShared<GameContext>(m_productVer);
        m_loader->Configure(m_context);
        m_loader->Load();
        m_loader->OnDepotReady();
    }).OrThrow();

    HookAfter<Raw::LoadTweakDB>([&]() {
        m_loader->OnTweakDBReady();
    }).OrThrow();

    HookOnceBefore<Raw::CBaseEngine::Shutdown>([&]() {
        m_loader->Unload();
    }).OrThrow();

    Hook<Raw::ExtensionService::Bootstrap>(+[](void*) {}).OrThrow();
    Hook<Raw::ExtensionService::Shutdown>(+[](void*) {}).OrThrow();
    Hook<Raw::ExtensionLoader::Configure>(+[](void*) {}).OrThrow();
}

void App::ExtensionService::OnShutdown()
{
    m_loader = nullptr;
}

void App::ExtensionService::Configure()
{
    std::unique_lock _(m_reloadMutex);

    if (!IsHooked<Raw::CBaseEngine::ProcessMainLoopFrame>())
    {
        HookAfter<Raw::CBaseEngine::ProcessMainLoopFrame>([&]() {
            std::unique_lock _(m_reloadMutex);

            m_loader->Configure(m_context);
            m_loader->Reload();

            Unhook<Raw::CBaseEngine::ProcessMainLoopFrame>();
        });
    }
}
