#include "Extension.hpp"
#include "App/Extensions/Customization/Extension.hpp"
#include "App/Extensions/Mesh/Extension.hpp"
#include "App/Extensions/ResourceMeta/Extension.hpp"
#include "Core/Facades/Container.hpp"
#include "Red/MorphTarget.hpp"
#include "Red/PersistencySystem.hpp"
#include "Red/Shared/DataBuffer.hpp"
#include "Red/Shared/EntityBuilder.hpp"
#include "Red/Shared/Mesh.hpp"
#include "Red/Shared/StreamingSystem.hpp"

namespace
{
constexpr auto ExtensionName = "ResourcePatch";

constexpr auto ResourcePatchTag = Red::CName("ResourcePatch");
constexpr auto AppearancePartsTag = Red::CName("AppearanceParts");

constexpr auto EntityTemplateAppearancesProp = Red::CName("appearances");
constexpr auto EntityTemplateEntityProp = Red::CName("entity");
constexpr auto EntityTemplateComponentsProp = Red::CName("components");
constexpr auto EntityTemplateDependenciesProp = Red::CName("resolvedDependencies");
constexpr auto EntityTemplateVisualTagsProp = Red::CName("visualTags");

constexpr auto AppearanceResourceDefinitionsProp = Red::CName("appearances");
constexpr auto AppearanceResourceComponentsProp = Red::CName("components");
constexpr auto AppearanceResourcePartsValuesProp = Red::CName("partsValues");
constexpr auto AppearanceResourcePartsOverridesProp = Red::CName("partsOverrides");
constexpr auto AppearanceResourceDependenciesProp = Red::CName("resolvedDependencies");
constexpr auto AppearanceResourceVisualTagsProp = Red::CName("visualTags");
constexpr auto AppearanceResourceCensorshipProp = Red::CName("censorshipMapping");

constexpr auto MeshAppearancesProp = Red::CName("appearances");
constexpr auto MeshBlobProp = Red::CName("renderResourceBlob");

constexpr auto MorphTargetMeshProp = Red::CName("baseMesh");
constexpr auto MorphTargetMeshAppProp = Red::CName("baseMeshAppearance");
constexpr auto MorphTargetTextureProp = Red::CName("baseTexture");
constexpr auto MorphTargetTextureParamProp = Red::CName("baseTextureParamName");
constexpr auto MorphTargetBlobProp = Red::CName("blob");
constexpr auto MorphTargetBoundingBoxProp = Red::CName("boundingBox");
constexpr auto MorphTargetTargetsProp = Red::CName("targets");
}

std::string_view App::ResourcePatchExtension::GetName()
{
    return ExtensionName;
}

bool App::ResourcePatchExtension::Load()
{
    HookBefore<Raw::BinaryLoader::LoadAsyncWithCallback>(&OnResourceRequest).OrThrow();
    HookBefore<Raw::RuntimeTables::LoadExports>(&OnResourceDeserialize).OrThrow();
    HookBefore<Raw::BinaryLoaderAsyncContext::ExecutePostLoad>(&OnResourceReady).OrThrow();

    HookBefore<Raw::EntityTemplate::PostLoad>(&OnEntityTemplateLoad).OrThrow();
    HookBefore<Raw::AppearanceResource::PostLoad>(&OnAppearanceResourceLoad).OrThrow();
    HookBefore<Raw::CMesh::PostLoad>(&OnMeshResourceLoad).OrThrow();
    Hook<Raw::MorphTargetMesh::PostLoad>(&OnMorphTargetResourceLoad).OrThrow();
    HookBefore<Raw::EntityBuilder::ScheduleComponentsExtraction>(&OnEntityPackageLoad).OrThrow();
    HookAfter<Raw::AppearanceDefinition::ExtractPartComponents>(&OnPartPackageExtract).OrThrow();
    HookAfter<Raw::GarmentAssembler::ExtractComponentsJob>(&OnGarmentPackageExtract).OrThrow();
    HookAfter<Raw::PersistencySystem::SetPersistentStateData>(&OnSetPersistentStateData).OrThrow();

    s_resourcePathRegistry = Core::Resolve<ResourcePathRegistry>();

    return true;
}

bool App::ResourcePatchExtension::Unload()
{
    Unhook<Raw::BinaryLoader::LoadAsyncWithCallback>();
    Unhook<Raw::RuntimeTables::LoadExports>();
    Unhook<Raw::BinaryLoaderAsyncContext::ExecutePostLoad>();
    Unhook<Raw::EntityTemplate::PostLoad>();
    Unhook<Raw::AppearanceResource::PostLoad>();
    Unhook<Raw::CMesh::PostLoad>();
    Unhook<Raw::MorphTargetMesh::PostLoad>();
    Unhook<Raw::EntityBuilder::ScheduleComponentsExtraction>();
    Unhook<Raw::AppearanceDefinition::ExtractPartComponents>();
    Unhook<Raw::GarmentAssembler::ExtractComponentsJob>();
    Unhook<Raw::PersistencySystem::SetPersistentStateData>();

    s_patches.clear();
    s_targetPatches.clear();
    s_dynamicPatches.clear();

    return true;
}

void App::ResourcePatchExtension::Configure()
{
    s_patches.clear();
    s_targetPatches.clear();
    s_dynamicPatches.clear();

    auto depot = Red::ResourceDepot::Get();

    Core::Map<Red::ResourcePath, std::string> knownPaths;
    Core::Set<Red::ResourcePath> validPaths;
    Core::Set<Red::ResourcePath> invalidPaths;

    for (auto& config : m_configs)
    {
        knownPaths.insert(config.paths.begin(), config.paths.end());

        for (auto& patchConfig : config.patches)
        {
            const auto patchPath = patchConfig.source;

            if (!validPaths.contains(patchPath))
            {
                if (invalidPaths.contains(patchPath))
                {
                    continue;
                }

                if (depot->ResourceExists(patchPath))
                {
                    validPaths.insert(patchPath);
                }
                else
                {
                    LogError("[{}] Patch resource \"{}\" doesn't exist.", ExtensionName, config.paths[patchPath]);
                    invalidPaths.insert(patchPath);
                    continue;
                }
            }

            Core::Set<Red::ResourcePath> targetList;
            {
                const auto includeList = ResourceMetaExtension::ExpandList(patchConfig.includes);
                targetList.insert(includeList.begin(), includeList.end());
            }
            {
                const auto excludeList = ResourceMetaExtension::ExpandList(patchConfig.excludes);
                targetList.erase(excludeList.begin(), excludeList.end());
            }
            targetList.erase(patchPath);

            const auto patchInstance = Core::MakeShared<PatchInstance>(patchConfig.source, std::move(targetList),
                                                                       std::move(patchConfig.props), patchConfig.order);
            s_patches[patchPath].push_back(patchInstance);

            for (const auto targetPath : patchInstance->targets)
            {
                s_targetPatches[targetPath].push_back(patchInstance);
            }
        }
    }

    for (auto patchIt = s_targetPatches.begin(); patchIt != s_targetPatches.end();)
    {
        const auto& targetPath = patchIt->first;

        if (s_patches.contains(targetPath))
        {
            if (!invalidPaths.contains(targetPath))
            {
                LogError(R"([{}] Patch resource "{}" cannot be target of another patch.)",
                         ExtensionName, knownPaths[targetPath]);
                invalidPaths.insert(targetPath);
            }

            patchIt = s_targetPatches.erase(patchIt);
            continue;
        }

        ++patchIt;
    }

    for (auto patchIt = s_targetPatches.begin(); patchIt != s_targetPatches.end(); ++patchIt)
    {
        auto& patchList = patchIt.value();
        std::ranges::sort(patchList,
                          [](const PatchInstancePtr& a, const PatchInstancePtr& b) { return a->order < b->order; });
    }

    for (const auto& [knownPath, knownPathStr] : knownPaths)
    {
        s_resourcePathRegistry->RegisterPath(knownPath, knownPathStr);
    }

    m_configs.clear();
}

void App::ResourcePatchExtension::OnResourceRequest(void* aLoader, Red::IAsyncSourcePtr& aSource,
                                                    Red::LoadingContext& aContext,
                                                    Red::LoaderCallbackContext& aCallback,
                                                    Red::JobCompletionDeferral&& aDeferral)
{
    const auto& patchList = GetPatchList(aContext.path);

    if (patchList.empty())
        return;

    for (auto& patchInstance : patchList)
    {
        patchInstance->LoadResource();
    }
}

void App::ResourcePatchExtension::OnResourceDeserialize(Red::RuntimeTables* aRuntimeTables, uint64_t a2,
                                                        Red::IFile& aFile, Red::JobHandle& aJob,
                                                        Red::LoadingContext& aContext, Red::FileTables& aFileTables,
                                                        Red::LoadingResult& aResult,
                                                        Red::AsyncSourceReadBuffer& aReadBuffer)
{
    const auto& patchList = GetPatchList(aContext.path);

    if (patchList.empty())
        return;

    for (auto& patchInstance : patchList)
    {
        if (const auto patchToken = patchInstance->GetToken())
        {
            aJob.Join(patchToken->job);
        }
    }
}

void App::ResourcePatchExtension::OnResourceReady(Red::BinaryLoaderAsyncContext* aContext)
{
    if (!aContext->result.roots.IsEmpty())
    {
        for (const auto& serializable : aContext->result.roots)
        {
            switch (serializable->GetNativeType()->GetName())
            {
            case Red::GetTypeName<Red::CurveSet>():
            {
                if (const auto& resource = Red::Cast<Red::CurveSet>(serializable))
                {
                    OnCurveSetResourceLoad(resource);
                }
                break;
            }
            case Red::GetTypeName<Red::gameDeviceResource>():
            {
                if (const auto& resource = Red::Cast<Red::gameDeviceResource>(serializable))
                {
                    OnDeviceResourceLoad(resource);
                }
                break;
            }
            case Red::GetTypeName<Red::worldStreamingWorld>():
            {
                if (const auto& resource = Red::Cast<Red::worldStreamingWorld>(serializable))
                {
                    OnStreamingWorldLoad(resource);
                }
                break;
            }
            case Red::GetTypeName<Red::inkanimAnimationLibraryResource>():
            {
                if (const auto& resource = Red::Cast<Red::inkanimAnimationLibraryResource>(serializable))
                {
                    OnInkAnimResourceLoad(resource);
                }
                break;
            }
            }
        }
    }
}

void App::ResourcePatchExtension::OnEntityTemplateLoad(Red::EntityTemplate* aTemplate, void*)
{
    const auto& patchList = GetPatchList(aTemplate->path);

    if (patchList.empty())
        return;

    auto depot = Red::ResourceDepot::Get();

    for (const auto& patchInstance : patchList)
    {
        auto patchResource = patchInstance->GetResource<Red::EntityTemplate>();

        if (!patchResource)
            continue;

        const auto targetPathStr = s_resourcePathRegistry->ResolvePathOrHash(aTemplate->path);
        const auto patchPathStr = s_resourcePathRegistry->ResolvePathOrHash(patchResource->path);

        if (patchInstance->Modifies(EntityTemplateAppearancesProp))
        {
            for (const auto& patchAppearance : patchResource->appearances)
            {
                auto isNewAppearance = true;

                for (auto& existingAppearance : aTemplate->appearances)
                {
                    if (existingAppearance.name == patchAppearance.name)
                    {
                        existingAppearance = patchAppearance;
                        isNewAppearance = false;
                        break;
                    }
                }

                if (isNewAppearance)
                {
                    aTemplate->appearances.EmplaceBack(patchAppearance);

                    LogDebug(R"([{}] Appearance "{}" from "{}" added to "{}".)",
                             ExtensionName, patchAppearance.name.ToString(), patchPathStr, targetPathStr);
                }
                else
                {
                    LogDebug(R"([{}] Appearance "{}" from "{}" replaced appearance "{}" of "{}".)",
                             ExtensionName, patchAppearance.name.ToString(), patchPathStr,
                             patchAppearance.name.ToString(), targetPathStr);
                }
            }
        }

        if (patchInstance->Modifies(EntityTemplateDependenciesProp))
        {
            for (const auto& dependency : patchResource->resolvedDependencies)
            {
                const auto dependencyPathStr = s_resourcePathRegistry->ResolvePathOrHash(dependency.path);

                if (!depot->ResourceExists(dependency.path))
                {
                    LogError(R"([{}] Patch resource "{}" refers to non-existent resource "{}".)",
                             ExtensionName, patchPathStr, dependencyPathStr);
                    continue;
                }

                auto isNewDependency =
                    std::none_of(aTemplate->resolvedDependencies.begin(), aTemplate->resolvedDependencies.end(),
                                 [&dependency](const Red::RaRef<Red::CResource>& aDependency) {
                                     return aDependency.path == dependency.path;
                                 });

                if (isNewDependency)
                {
                    aTemplate->resolvedDependencies.PushBack(dependency);

                    LogDebug(R"([{}] Dependency "{}" from "{}" added to "{}".)",
                             ExtensionName, dependencyPathStr, patchPathStr, targetPathStr);
                }
            }
        }

        if (patchInstance->Modifies(EntityTemplateVisualTagsProp) && patchResource->visualTagsSchema &&
            !patchResource->visualTagsSchema->visualTags.IsEmpty())
        {
            if (!aTemplate->visualTagsSchema)
            {
                aTemplate->visualTagsSchema = {};
            }

            aTemplate->visualTagsSchema->visualTags.Add(patchResource->visualTagsSchema->visualTags);

            LogDebug(R"([{}] Visual tags from "{}" merged into "{}".)", ExtensionName, patchPathStr, targetPathStr);
        }
    }
}

void App::ResourcePatchExtension::OnAppearanceResourceLoad(Red::AppearanceResource* aResource, Red::PostLoadParams*)
{
    const auto& patchList = GetPatchList(aResource->path);

    if (patchList.empty())
        return;

    auto depot = Red::ResourceDepot::Get();

    Core::Set<Red::CName> newAppearances;

    for (const auto& patchInstance : patchList)
    {
        auto patchResource = patchInstance->GetResource<Red::AppearanceResource>();

        if (!patchResource)
            continue;

        const auto targetPathStr = s_resourcePathRegistry->ResolvePathOrHash(aResource->path);
        const auto patchPathStr = s_resourcePathRegistry->ResolvePathOrHash(patchResource->path);

        if (patchInstance->Modifies(AppearanceResourceDefinitionsProp))
        {
            for (const auto& patchDefinition : patchResource->appearances)
            {
                const auto isMultiTargetPatch = patchDefinition->name.IsNone();

                if (patchInstance->Modifies(AppearanceResourceComponentsProp))
                {
                    patchInstance->PrefetchAppearance(patchDefinition);
                }

                auto isNewAppearance = !isMultiTargetPatch;

                for (auto& existingDefinition : aResource->appearances)
                {
                    if (!isMultiTargetPatch)
                    {
                        if (existingDefinition->name != patchDefinition->name)
                        {
                            continue;
                        }

                        isNewAppearance = false;

                        if (newAppearances.contains(patchDefinition->name))
                        {
                            break;
                        }
                    }

                    if (patchInstance->Modifies(AppearanceResourcePartsValuesProp))
                    {
                        for (const auto& partValue : patchDefinition->partsValues)
                        {
                            const auto partPathStr = s_resourcePathRegistry->ResolvePathOrHash(partValue.resource.path);

                            if (!depot->ResourceExists(partValue.resource.path))
                            {
                                LogError(R"([{}] Patch resource "{}" refers to non-existent resource "{}".)",
                                         ExtensionName, patchPathStr, partPathStr);
                                continue;
                            }

                            auto isNewPart =
                                std::none_of(existingDefinition->partsValues.begin(),
                                             existingDefinition->partsValues.end(),
                                             [&partValue](const Red::appearanceAppearancePart& aExistingPart) {
                                                 return aExistingPart.resource.path == partValue.resource.path;
                                             });

                            if (isNewPart)
                            {
                                existingDefinition->partsValues.PushBack(partValue);

                                LogDebug(R"([{}] Part resource "{}" from "{}" of "{}" added to "{}" of "{}".)",
                                         ExtensionName, partPathStr, patchDefinition->name.ToString(), patchPathStr,
                                         existingDefinition->name.ToString(), targetPathStr);
                            }
                        }
                    }

                    if (patchInstance->Modifies(AppearanceResourcePartsOverridesProp) &&
                        !patchDefinition->partsOverrides.IsEmpty())
                    {
                        for (const auto& partOverride : patchDefinition->partsOverrides)
                        {
                            existingDefinition->partsOverrides.PushBack(partOverride);
                        }

                        LogDebug(R"([{}] Parts overrides from "{}" of "{}" added to "{}" of "{}".)",
                                 ExtensionName, patchDefinition->name.ToString(), patchPathStr,
                                 existingDefinition->name.ToString(), targetPathStr);
                    }

                    if (patchInstance->Modifies(AppearanceResourceDependenciesProp))
                    {
                        for (const auto& dependency : patchDefinition->resolvedDependencies)
                        {
                            const auto dependencyPathStr = s_resourcePathRegistry->ResolvePathOrHash(dependency.path);

                            if (!depot->ResourceExists(dependency.path))
                            {
                                LogError(R"([{}] Patch resource "{}" refers to non-existent resource "{}".)",
                                         ExtensionName, patchPathStr, dependencyPathStr);
                                continue;
                            }

                            auto isNewDependency =
                                std::none_of(existingDefinition->resolvedDependencies.begin(),
                                             existingDefinition->resolvedDependencies.end(),
                                             [&dependency](const Red::RaRef<Red::CResource>& aDependency) {
                                                 return aDependency.path == dependency.path;
                                             });

                            if (isNewDependency)
                            {
                                existingDefinition->resolvedDependencies.PushBack(dependency);

                                LogDebug(R"([{}] Dependency "{}" from "{}" of "{}" added to "{}" of "{}".)",
                                         ExtensionName, dependencyPathStr, patchDefinition->name.ToString(),
                                         patchPathStr, existingDefinition->name.ToString(), targetPathStr);
                            }
                        }
                    }

                    if (patchInstance->Modifies(AppearanceResourceVisualTagsProp) &&
                        !patchDefinition->visualTags.IsEmpty())
                    {
                        existingDefinition->visualTags.Add(patchDefinition->visualTags);

                        LogDebug(R"([{}] Visual tags of "{}" from "{}" merged into "{}" from "{}".)",
                                 ExtensionName, patchDefinition->name.ToString(), patchPathStr,
                                 existingDefinition->name.ToString(), targetPathStr);
                    }

                    if (!isMultiTargetPatch)
                    {
                        break;
                    }
                }

                if (isNewAppearance)
                {
                    aResource->appearances.EmplaceBack(patchDefinition);
                    newAppearances.insert(patchDefinition->name);

                    LogDebug(R"([{}] Appearance "{}" from "{}" added to "{}".)",
                             ExtensionName, patchDefinition->name.ToString(), patchPathStr, targetPathStr);
                }
            }
        }

        if (patchInstance->Modifies(AppearanceResourceCensorshipProp))
        {
            for (const auto& censorship : patchResource->censorshipMapping)
            {
                aResource->censorshipMapping.PushBack(censorship);

                LogDebug(R"([{}] Censorship "{}" from "{}" added to "{}".)",
                         ExtensionName, censorship.Original.ToString(), patchPathStr, targetPathStr);
            }
        }
    }
}

void App::ResourcePatchExtension::OnMeshResourceLoad(Red::CMesh* aMesh, Red::PostLoadParams* aParams)
{
    const auto& fix = ResourceMetaExtension::GetFix(aMesh->path);

    if (fix.DefinesNameMappings())
    {
        for (auto& appearance : aMesh->appearances)
        {
            for (auto& chunkMaterial : appearance->chunkMaterials)
            {
                chunkMaterial = fix.GetMappedName(chunkMaterial);
            }
        }
        for (auto& materialEntry : aMesh->materialEntries)
        {
            materialEntry.name = fix.GetMappedName(materialEntry.name);
        }
    }

    const auto& patchList = GetPatchList(aMesh->path);

    if (!patchList.empty())
    {
        for (const auto& patchInstance : patchList)
        {
            auto patchMesh = patchInstance->GetResource<Red::CMesh>();

            if (!patchMesh)
                continue;

            const auto targetPathStr = s_resourcePathRegistry->ResolvePathOrHash(aMesh->path);
            const auto patchPathStr = s_resourcePathRegistry->ResolvePathOrHash(patchMesh->path);

            if (patchInstance->Modifies(MeshAppearancesProp) && !patchMesh->appearances.IsEmpty())
            {
                auto sourceTag = MeshExtension::RegisterMeshPatch(aMesh, patchMesh);
                auto expansionTag = Red::CName();

                for (const auto& patchAppearance : patchMesh->appearances)
                {
                    auto cloneAppearance = Red::MakeHandle<Red::meshMeshAppearance>();
                    cloneAppearance->name = patchAppearance->name;
                    cloneAppearance->chunkMaterials = patchAppearance->chunkMaterials;

                    if (patchAppearance->tags.Size() == 1)
                    {
                        expansionTag = patchAppearance->tags[0];
                    }

                    cloneAppearance->tags.PushBack(ResourcePatchTag);
                    cloneAppearance->tags.PushBack(expansionTag);
                    cloneAppearance->tags.PushBack(sourceTag);

                    auto isNewAppearance = true;

                    for (auto& existingAppearance : aMesh->appearances)
                    {
                        if (existingAppearance->name == cloneAppearance->name)
                        {
                            if (existingAppearance->chunkMaterials.IsEmpty() ||
                                !cloneAppearance->chunkMaterials.IsEmpty())
                            {
                                existingAppearance = cloneAppearance;
                            }

                            isNewAppearance = false;
                            break;
                        }
                    }

                    if (isNewAppearance)
                    {
                        aMesh->appearances.EmplaceBack(cloneAppearance);

                        LogDebug(R"([{}] Appearance "{}" from "{}" added to "{}".)",
                                 ExtensionName, patchAppearance->name.ToString(), patchPathStr, targetPathStr);
                    }
                    else
                    {
                        LogDebug(R"([{}] Appearance "{}" from "{}" replaced appearance "{}" of "{}".)",
                                 ExtensionName, patchAppearance->name.ToString(), patchPathStr,
                                 patchAppearance->name.ToString(), targetPathStr);
                    }
                }

                aMesh->forceLoadAllAppearances = false;
            }

            if (patchMesh->renderResourceBlob && patchInstance->Modifies(MeshBlobProp, aMesh->renderResourceBlob))
            {
                if (auto& renderBlob = Red::Cast<Red::rendRenderMeshBlob>(patchMesh->renderResourceBlob))
                {
                    aMesh->renderResourceBlob = CopyRenderBlob(renderBlob);
                    // aMesh->parameters = patchMesh->parameters;
                    aMesh->boneNames = patchMesh->boneNames;
                    aMesh->boneRigMatrices = patchMesh->boneRigMatrices;
                    aMesh->boneVertexEpsilons = patchMesh->boneVertexEpsilons;
                    aMesh->lodBoneMask = patchMesh->lodBoneMask;
                    aMesh->lodLevelInfo = patchMesh->lodLevelInfo;
                    aMesh->floatTrackNames = patchMesh->floatTrackNames;
                    aMesh->boundingBox = patchMesh->boundingBox;
                    aMesh->surfaceAreaPerAxis = patchMesh->surfaceAreaPerAxis;
                    aMesh->objectType = patchMesh->objectType;
                    aMesh->castGlobalShadowsCachedInCook = patchMesh->castGlobalShadowsCachedInCook;
                    aMesh->castLocalShadowsCachedInCook = patchMesh->castLocalShadowsCachedInCook;
                    aMesh->useRayTracingShadowLODBias = patchMesh->useRayTracingShadowLODBias;
                    aMesh->castsRayTracedShadowsFromOriginalGeometry = patchMesh->castsRayTracedShadowsFromOriginalGeometry;
                    aMesh->isShadowMesh = patchMesh->isShadowMesh;
                    aMesh->isPlayerShadowMesh = patchMesh->isPlayerShadowMesh;
                    aMesh->constrainAutoHideDistanceToTerrainHeightMap = patchMesh->constrainAutoHideDistanceToTerrainHeightMap;

                    LogDebug(R"([{}] Render blob from "{}" replaced render blob of "{}".)",
                             ExtensionName, patchPathStr, targetPathStr);
                }
            }
        }
    }

    MeshExtension::PrepareMeshState(aMesh, fix.GetContext());
}

void App::ResourcePatchExtension::OnMorphTargetResourceLoad(Red::MorphTargetMesh* aMorphTarget,
                                                            Red::PostLoadParams* aParams)
{
    if (IsPatchResource(aMorphTarget->path))
        return;

    const auto& patchList = GetPatchList(aMorphTarget->path);

    for (const auto& patchInstance : patchList)
    {
        auto patchResource = patchInstance->GetResource<Red::MorphTargetMesh>();

        if (!patchResource)
            continue;

        const auto targetPathStr = s_resourcePathRegistry->ResolvePathOrHash(aMorphTarget->path);
        const auto patchPathStr = s_resourcePathRegistry->ResolvePathOrHash(patchResource->path);

        if (patchResource->baseMesh.path && patchInstance->Modifies(MorphTargetMeshProp))
        {
            aMorphTarget->baseMesh = patchResource->baseMesh;

            LogDebug(R"([{}] Base mesh from "{}" replaced base mesh of "{}".)",
                     ExtensionName, patchPathStr, targetPathStr);
        }

        if (patchInstance->Modifies(MorphTargetMeshAppProp, !patchResource->baseMeshAppearance))
        {
            aMorphTarget->baseMeshAppearance = patchResource->baseMeshAppearance;

            LogDebug(R"([{}] Base mesh appearance from "{}" replaced base mesh appearance of "{}".)",
                     ExtensionName, patchPathStr, targetPathStr);
        }

        if (patchInstance->Modifies(MorphTargetTextureProp, !patchResource->baseTexture.path))
        {
            aMorphTarget->baseTexture = patchResource->baseTexture;

            LogDebug(R"([{}] Base texture from "{}" replaced base texture of "{}".)",
                     ExtensionName, patchPathStr, targetPathStr);
        }

        if (patchInstance->Modifies(MorphTargetTextureParamProp, !patchResource->baseTextureParamName))
        {
            aMorphTarget->baseTextureParamName = patchResource->baseTextureParamName;

            LogDebug(R"([{}] Base texture param from "{}" replaced base texture param of "{}".)",
                     ExtensionName, patchPathStr, targetPathStr);
        }

        if (patchResource->blob && patchInstance->Modifies(MorphTargetBlobProp, aMorphTarget->blob))
        {
            if (auto& renderBlob = Red::Cast<Red::rendRenderMorphTargetMeshBlob>(patchResource->blob))
            {
                aMorphTarget->blob = CopyRenderBlob(renderBlob);

                LogDebug(R"([{}] Render blob from "{}" replaced render blob of "{}".)",
                         ExtensionName, patchPathStr, targetPathStr);
            }
        }

        if (patchResource->boundingBox.Max.X > patchResource->boundingBox.Min.X
            && patchInstance->Modifies(MorphTargetBoundingBoxProp))
        {
            aMorphTarget->boundingBox = patchResource->boundingBox;

            LogDebug(R"([{}] Bounding box from "{}" replaced bounding box of "{}".)",
                     ExtensionName, patchPathStr, targetPathStr);
        }

        if (patchInstance->Modifies(MorphTargetTargetsProp))
        {
            for (const auto& patchTarget : patchResource->targets)
            {
                auto isNewTarget = true;

                for (auto& existingTarget : aMorphTarget->targets)
                {
                    if (existingTarget.name == patchTarget.name)
                    {
                        existingTarget = patchTarget;
                        isNewTarget = false;
                        break;
                    }
                }

                if (isNewTarget)
                {
                    aMorphTarget->targets.EmplaceBack(patchTarget);

                    LogDebug(R"([{}] Morph target "{}" from "{}" added to "{}".)",
                             ExtensionName, patchTarget.name.ToString(), patchPathStr, targetPathStr);
                }
                else
                {
                    LogDebug(R"([{}] Morph target "{}" from "{}" replaced morph target "{}" of "{}".)",
                             ExtensionName, patchTarget.name.ToString(), patchPathStr,
                             patchTarget.name.ToString(), targetPathStr);
                }
            }
        }
    }

    Raw::MorphTargetMesh::PostLoad(aMorphTarget, aParams);
}

void App::ResourcePatchExtension::OnEntityPackageLoad(Red::EntityBuilder* aBuilder, Red::JobQueue& aJobQueue)
{
    aJobQueue.Dispatch([entityBuilderWeak = aBuilder->self](const Red::JobGroup& aJobGroup) {
        auto entityBuilder = entityBuilderWeak.Lock();

        if (!entityBuilder)
            return;

        auto forceParts = entityBuilder->entityTemplate->visualTagsSchema &&
                          entityBuilder->entityTemplate->visualTagsSchema->visualTags.Contains(AppearancePartsTag);

        if (entityBuilder->flags.ExtractAppearance && entityBuilder->appearance.loader)
        {
            IncludeAppearanceParts(entityBuilder->appearance.resource,
                                   entityBuilder->appearance.definition,
                                   entityBuilder->appearance.loader->results,
                                   entityBuilder->appearance.loader->disablePostLoad,
                                   entityBuilder->appearance.loader->disableImports,
                                   entityBuilder->appearance.loader->disablePreInitialization,
                                   forceParts, aJobGroup, entityBuilder);
        }

        if (entityBuilder->flags.ExtractAppearances)
        {
            for (auto& appearance : entityBuilder->appearances)
            {
                if (appearance.loader)
                {
                    IncludeAppearanceParts(appearance.resource,
                                           appearance.definition,
                                           appearance.loader->results,
                                           appearance.loader->disablePostLoad,
                                           appearance.loader->disableImports,
                                           appearance.loader->disablePreInitialization,
                                           forceParts, aJobGroup, entityBuilder);
                }
            }
        }
    });

    aJobQueue.Dispatch([entityBuilderWeak = aBuilder->self](const Red::JobGroup& aJobGroup) {
        auto entityBuilder = entityBuilderWeak.Lock();

        if (!entityBuilder)
            return;

        if (entityBuilder->flags.ExtractEntity && entityBuilder->entityLoader)
        {
            PatchPackageResults(entityBuilder->entityTemplate,
                                entityBuilder->entityLoader->results,
                                entityBuilder->entityLoader->disablePostLoad,
                                entityBuilder->entityLoader->disableImports,
                                entityBuilder->entityLoader->disablePreInitialization);
        }

        if (entityBuilder->flags.ExtractAppearance && entityBuilder->appearance.loader)
        {
            PatchPackageResults(entityBuilder->appearance.resource,
                                entityBuilder->appearance.definition,
                                entityBuilder->appearance.loader->results,
                                entityBuilder->appearance.loader->disablePostLoad,
                                entityBuilder->appearance.loader->disableImports,
                                entityBuilder->appearance.loader->disablePreInitialization,
                                aJobGroup, entityBuilder);
        }

        if (entityBuilder->flags.ExtractAppearances)
        {
            for (auto& appearance : entityBuilder->appearances)
            {
                if (appearance.loader)
                {
                    PatchPackageResults(appearance.resource,
                                        appearance.definition,
                                        appearance.loader->results,
                                        appearance.loader->disablePostLoad,
                                        appearance.loader->disableImports,
                                        appearance.loader->disablePreInitialization,
                                        aJobGroup, entityBuilder);
                }
            }
        }
    });
}

void App::ResourcePatchExtension::OnPartPackageExtract(
    Red::DynArray<Red::Handle<Red::ISerializable>>& aResultObjects,
    const Red::SharedPtr<Red::ResourceToken<Red::EntityTemplate>>& aPartToken)
{
    PatchPackageResults(aPartToken->resource, aResultObjects, false, true, false);
}

void App::ResourcePatchExtension::OnGarmentPackageExtract(Red::SharedPtr<Red::GarmentProcessingContext>& aContext,
                                                          Red::Handle<Red::entEntityTemplate>& aPartTemplate, void* a3,
                                                          const Red::JobGroup& aJobGroup)
{
    const auto& patchList = GetPatchList(aPartTemplate->path);

    if (patchList.empty())
        return;

    for (const auto& patchInstance : patchList)
    {
        auto patchResource = patchInstance->GetResource<Red::EntityTemplate>();

        if (!patchResource)
            continue;

        if (patchInstance->Modifies(EntityTemplateComponentsProp))
        {
            Raw::GarmentAssembler::ExtractComponentsJob(aContext, patchResource, a3, aJobGroup);
        }
    }
}

void App::ResourcePatchExtension::OnStreamingWorldLoad(Red::worldStreamingWorld* aWorld)
{
    const auto& patchList = GetPatchList(aWorld->path);

    if (patchList.empty())
        return;

    LogInfo("[{}] World streaming is initializing...", ExtensionName);
    bool allSucceeded = true;

    for (const auto& patchInstance : patchList)
    {
        auto patchToken = patchInstance->GetToken<Red::worldStreamingBlock>();

        if (!patchToken)
        {
            allSucceeded = false;
            continue;
        }

        aWorld->blockRefs.EmplaceBack();

        auto& blockRef = aWorld->blockRefs.Back();
        blockRef.path = patchToken->path;
        blockRef.token = patchToken;

        LogInfo("[{}] Merging streaming block \"{}\"...", ExtensionName,
                s_resourcePathRegistry->ResolvePathOrHash(patchToken->path));
    }

    if (allSucceeded)
        LogInfo("[{}] All streaming blocks merged.", ExtensionName);
    else
        LogWarning("[{}] Streaming blocks merged with issues.", ExtensionName);
}

void App::ResourcePatchExtension::OnCurveSetResourceLoad(Red::CurveSet* aResource)
{
    const auto& patchList = GetPatchList(aResource->path);

    if (patchList.empty())
        return;

    for (const auto& patchInstance : patchList)
    {
        auto patchResource = patchInstance->GetResource<Red::CurveSet>();

        if (!patchResource)
            continue;

        for (const auto& patchEntry : patchResource->curves)
        {
            auto isNewEntry = true;

            for (auto& existingEntry : aResource->curves)
            {
                if (existingEntry.name == patchEntry.name)
                {
                    isNewEntry = false;

                    if (existingEntry.curve.valueType == patchEntry.curve.valueType)
                    {
                        existingEntry.curve.interpolationType = patchEntry.curve.interpolationType;
                        existingEntry.curve.linkType = patchEntry.curve.linkType;
                        existingEntry.curve.Resize(patchEntry.curve.GetSize());
                        std::memcpy(existingEntry.curve.buffer.data, patchEntry.curve.buffer.data,
                                    patchEntry.curve.buffer.size);
                    }

                    break;
                }
            }

            if (isNewEntry)
            {
                aResource->curves.EmplaceBack();
                auto& newEntry = aResource->curves.Back();
                newEntry.name = patchEntry.name;
                newEntry.curve.name = patchEntry.curve.name;
                newEntry.curve.valueType = patchEntry.curve.valueType;
                newEntry.curve.interpolationType = patchEntry.curve.interpolationType;
                newEntry.curve.linkType = patchEntry.curve.linkType;
                newEntry.curve.Resize(patchEntry.curve.GetSize());
                std::memcpy(newEntry.curve.buffer.data, patchEntry.curve.buffer.data, patchEntry.curve.buffer.size);
            }
        }
    }
}

void App::ResourcePatchExtension::OnDeviceResourceLoad(Red::gameDeviceResource* aResource)
{
    const auto& patchList = GetPatchList(aResource->path);

    if (patchList.empty())
        return;

    auto deviceMap = std::bit_cast<Red::HashMap<uint64_t, Red::gameCookedDeviceData>*>(&aResource->data->unk30);

    for (const auto& patchInstance : patchList)
    {
        auto patchResource = patchInstance->GetResource<Red::gameDeviceResource>();

        if (!patchResource)
            continue;

        auto patchMap = std::bit_cast<Red::HashMap<uint64_t, Red::gameCookedDeviceData>*>(&patchResource->data->unk30);
        patchMap->ForEach([&deviceMap](const uint64_t& aKey, const Red::gameCookedDeviceData& aData)
                          {
                              deviceMap->InsertOrAssign(aKey, aData);
                          });
    }
}

void App::ResourcePatchExtension::OnSetPersistentStateData(uint64_t a1, Red::DataBuffer& aData, uint64_t a3,
                                                           uint32_t a4)
{
    auto streamingSystem = Red::GetRuntimeSystem<Red::worldRuntimeSystemWorldStreaming>();
    auto& streamingWorld = Raw::RuntimeSystemWorldStreaming::StreamingWorld::Ref(streamingSystem);

    const auto& patchList = GetPatchList(streamingWorld->persistentStateData.path);

    if (patchList.empty())
        return;

    for (const auto& patchInstance : patchList)
    {
        auto patchResource = patchInstance->GetResource<Red::gamePersistentStateDataResource>();

        if (!patchResource)
            continue;

        Raw::PersistencySystem::SetPersistentStateData(a1, patchResource->buffer, a3, a4);
    }
}

void App::ResourcePatchExtension::OnInkAnimResourceLoad(Red::inkanimAnimationLibraryResource* aResource)
{
    const auto& patchList = GetPatchList(aResource->path);

    if (patchList.empty())
        return;

    for (const auto& patchInstance : patchList)
    {
        auto patchResource = patchInstance->GetResource<Red::inkanimAnimationLibraryResource>();

        if (!patchResource)
            continue;

        for (const auto& patchEntry : patchResource->sequences)
        {
            auto isNewEntry = true;

            for (auto& existingEntry : aResource->sequences)
            {
                if (existingEntry->name == patchEntry->name)
                {
                    isNewEntry = false;
                    existingEntry = patchEntry;
                    break;
                }
            }

            if (isNewEntry)
            {
                aResource->sequences.PushBack(patchEntry);
            }
        }
    }
}

void App::ResourcePatchExtension::IncludeAppearanceParts(const Red::Handle<Red::AppearanceResource>& aResource,
                                                         const Red::Handle<Red::AppearanceDefinition>& aDefinition,
                                                         Red::DynArray<Red::Handle<Red::ISerializable>>& aResultObjects,
                                                         bool aDisablePostLoad, bool aDisableImports,
                                                         bool aDisablePreInitialization, bool aForceIncludeParts,
                                                         const Red::JobGroup& aJobGroup,
                                                         const Red::SharedPtr<Red::EntityBuilder>& aBuilder)
{
    if (!aResource || !aDefinition)
        return;

    if (aDefinition->partsValues.IsEmpty())
        return;

    if (!aForceIncludeParts && !aDefinition->visualTags.Contains(AppearancePartsTag))
        return;

    Red::JobQueue jobQueue{aJobGroup};

    for (const auto& part : aDefinition->partsValues)
    {
        auto partToken = Red::ResourceLoader::Get()->LoadAsync<Red::EntityTemplate>(part.resource.path);

        jobQueue.Wait(partToken->job);
        jobQueue.Dispatch([partToken = std::move(partToken), &aResultObjects, aDisablePostLoad, aDisableImports,
                           aDisablePreInitialization, aResource, aDefinition, aBuilder]() {
            if (partToken->IsFailed())
                return;

            auto& partHeader = partToken->resource->compiledDataHeader;

            if (partHeader.IsEmpty())
                return;

            auto partObjectLoader = Red::PackageObjectLoader(partHeader);
            partObjectLoader.disablePostLoad = aDisablePostLoad;
            partObjectLoader.disableImports = aDisableImports;
            partObjectLoader.disablePreInitialization = aDisablePreInitialization;
            partObjectLoader.LoadSync();

            if (!partObjectLoader.results.IsEmpty())
            {
                MergeComponents(aResultObjects, partObjectLoader.results, true, partToken->path, aResource->path);

                // TODO: Process external components and components overrides
            }
        });
    }
}

void App::ResourcePatchExtension::PatchPackageResults(const Red::Handle<Red::EntityTemplate>& aTemplate,
                                                      Red::DynArray<Red::Handle<Red::ISerializable>>& aResultObjects,
                                                      bool aDisablePostLoad, bool aDisableImports,
                                                      bool aDisablePreInitialization)
{
    if (!aTemplate)
        return;

    auto& templateHeader = aTemplate->compiledDataHeader;

    if (templateHeader.IsEmpty())
        return;

    const auto& patchList = GetPatchList(aTemplate->path);

    if (patchList.empty())
        return;

    for (const auto& patchInstance : patchList)
    {
        auto patchResource = patchInstance->GetResource<Red::EntityTemplate>();

        if (!patchResource)
            continue;

        if (!patchInstance->Modifies(EntityTemplateEntityProp) &&
            !patchInstance->Modifies(EntityTemplateComponentsProp))
            continue;

        auto& patchBuffer = patchResource->compiledData;

        if (!patchBuffer.buffer.size)
            continue;

        auto& patchHeader = patchResource->compiledDataHeader;

        if (patchHeader.IsEmpty())
        {
            // auto patchReader = Red::ObjectPackageReader(patchBuffer);
            // patchReader.ReadHeader(patchHeader);
            //
            // if (patchHeader.IsEmpty())
            //     continue;

            continue;
        }

        auto patchObjectLoader = Red::PackageObjectLoader(patchHeader);
        patchObjectLoader.disablePostLoad = aDisablePostLoad;
        patchObjectLoader.disableImports = aDisableImports;
        patchObjectLoader.disablePreInitialization = aDisablePreInitialization;
        patchObjectLoader.LoadSync();

        if (!patchObjectLoader.results.IsEmpty())
        {
            if (patchInstance->Modifies(EntityTemplateComponentsProp))
            {
                MergeComponents(aResultObjects, patchObjectLoader.results, false, patchResource->path, aTemplate->path);
            }

            if (patchInstance->Modifies(EntityTemplateEntityProp))
            {
                MergeEntity(aResultObjects, patchObjectLoader.results, templateHeader.entityIndex, patchHeader.entityIndex);
            }
        }
    }
}

void App::ResourcePatchExtension::PatchPackageResults(const Red::Handle<Red::AppearanceResource>& aResource,
                                                      const Red::Handle<Red::AppearanceDefinition>& aDefinition,
                                                      Red::DynArray<Red::Handle<Red::ISerializable>>& aResultObjects,
                                                      bool aDisablePostLoad, bool aDisableImports,
                                                      bool aDisablePreInitialization, const Red::JobGroup& aJobGroup,
                                                      const Red::SharedPtr<Red::EntityBuilder>& aBuilder)
{
    if (!aResource || !aDefinition)
        return;

    CustomizationExtension::FixCustomizationComponents(aResource, aDefinition, aResultObjects);

    const auto& patchList = GetPatchList(aResource->path);

    if (patchList.empty())
        return;

    Red::JobQueue jobQueue{aJobGroup};

    for (const auto& patchInstance : patchList)
    {
        auto patchDefinition = patchInstance->GetAppearanceDefinition(aDefinition->name);

        if (!patchDefinition)
            continue;

        auto patchBufferToken = patchDefinition->compiledData.LoadAsync();

        jobQueue.Wait(patchBufferToken->job);
        jobQueue.Dispatch([patchDefinition = std::move(patchDefinition), &aResultObjects, aDisablePostLoad,
                           aDisableImports, aDisablePreInitialization, patchPath = patchInstance->path, aResource,
                           aDefinition, aBuilder](const Red::JobGroup& aJobGroup) {
            auto patchLayoutLoader = Red::EntityLayoutLoader(patchDefinition->compiledData);
            patchLayoutLoader.Load(patchDefinition->compiledDataHeader);

            auto patchObjectLoader = Red::MakeShared<Red::PackageObjectLoader>(patchDefinition->compiledDataHeader);
            patchObjectLoader->disablePostLoad = aDisablePostLoad;
            patchObjectLoader->disableImports = aDisableImports;
            patchObjectLoader->disablePreInitialization = aDisablePreInitialization;

            auto patchLoadingJob = patchObjectLoader->LoadAsync();

            Red::JobQueue jobQueue{aJobGroup};
            jobQueue.Wait(patchLoadingJob);
            jobQueue.Dispatch([patchObjectLoader = std::move(patchObjectLoader), &aResultObjects, patchPath,
                               patchDefinition, aResource, aDefinition, aBuilder]() {
                if (!patchObjectLoader->results.IsEmpty())
                {
                    MergeComponents(aResultObjects, patchObjectLoader->results, false, patchPath, aResource->path,
                                    patchDefinition->name, aDefinition->name);
                }
            });
        });
    }
}

void App::ResourcePatchExtension::MergeEntity(Red::DynArray<Red::Handle<Red::ISerializable>>& aResultObjects,
                                              Red::DynArray<Red::Handle<Red::ISerializable>>& aPatchObjects,
                                              int16_t aResultEntityIndex, int16_t aPatchEntityIndex)
{
    if (aResultEntityIndex < 0 || aResultEntityIndex >= aResultObjects.Size())
        return;

    if (aPatchEntityIndex < 0 || aPatchEntityIndex >= aPatchObjects.Size())
        return;

    if (auto patchEntity = Red::Cast<Red::Entity>(aPatchObjects[aPatchEntityIndex]))
    {
        if (patchEntity->GetNativeType() != Red::GetClass<Red::Entity>())
        {
            aResultObjects[aResultEntityIndex] = std::move(patchEntity);
        }
    }
}

void App::ResourcePatchExtension::MergeComponents(Red::DynArray<Red::Handle<Red::ISerializable>>& aResultObjects,
                                                  Red::DynArray<Red::Handle<Red::ISerializable>>& aPatchObjects,
                                                  bool aPartMerge, Red::ResourcePath aPatchPath,
                                                  Red::ResourcePath aTargetPath, Red::CName aPatchDefinition,
                                                  Red::CName aTargetDefinition)
{
    const auto targetPathStr = s_resourcePathRegistry->ResolvePathOrHash(aTargetPath);
    const auto patchPathStr = s_resourcePathRegistry->ResolvePathOrHash(aPatchPath);

    for (auto& patchObject : aPatchObjects)
    {
        if (auto patchComponent = Red::Cast<Red::IComponent>(patchObject))
        {
            auto isNewComponent = true;

            for (auto& resultObject : aResultObjects)
            {
                if (auto& resultComponent = Red::Cast<Red::IComponent>(resultObject))
                {
                    if (resultComponent->name == patchComponent->name &&
                        resultComponent->id.unk00 == patchComponent->id.unk00)
                    {
                        resultObject = patchComponent;
                        isNewComponent = false;
                        break;
                    }
                }
            }

            if (isNewComponent)
            {
                if (!aPartMerge || !Red::IsInstanceOf<Red::entExternalComponent>(patchComponent))
                {
                    if (aPatchDefinition)
                    {
                        LogDebug(R"([{}] Component "{}" from "{}" of "{}" added to "{}" of "{}".)", ExtensionName,
                                 patchComponent->name.ToString(), aPatchDefinition.ToString(), patchPathStr,
                                 aTargetDefinition.ToString(), targetPathStr);
                    }
                    else if (aTargetDefinition)
                    {
                        LogDebug(R"([{}] Component "{}" from "{}" added to "{}" of "{}".)", ExtensionName,
                                 patchComponent->name.ToString(), patchPathStr, aTargetDefinition.ToString(),
                                 targetPathStr);
                    }
                    else
                    {
                        LogDebug(R"([{}] Component "{}" from "{}" added to "{}".)", ExtensionName,
                                 patchComponent->name.ToString(), patchPathStr, targetPathStr);
                    }

                    aResultObjects.PushBack(std::move(patchComponent));
                }
            }
            else
            {
                if (aPatchDefinition)
                {
                    LogDebug(R"([{}] Component "{}" from "{}" of "{}" replaced component in "{}" of "{}".)", ExtensionName,
                             patchComponent->name.ToString(), aPatchDefinition.ToString(), patchPathStr,
                             aTargetDefinition.ToString(), targetPathStr);
                }
                else if (aTargetDefinition)
                {
                    LogDebug(R"([{}] Component "{}" from "{}" replaced component in "{}" of "{}".)", ExtensionName,
                             patchComponent->name.ToString(), patchPathStr, aTargetDefinition.ToString(),
                             targetPathStr);
                }
                else
                {
                    LogDebug(R"([{}] Component "{}" from "{}" replaced component in "{}".)", ExtensionName,
                             patchComponent->name.ToString(), patchPathStr, targetPathStr);
                }
            }
        }
    }
}

Red::Handle<Red::rendRenderMeshBlob> App::ResourcePatchExtension::CopyRenderBlob(
    const Red::Handle<Red::rendRenderMeshBlob>& aSourceBlob)
{
    auto cloneBlob = Red::MakeHandle<Red::rendRenderMeshBlob>();
    cloneBlob->header = aSourceBlob->header;

    Red::CopyBuffer(cloneBlob->renderBuffer, aSourceBlob->renderBuffer);

    return cloneBlob;
}

Red::Handle<Red::rendRenderMorphTargetMeshBlob> App::ResourcePatchExtension::CopyRenderBlob(
    const Red::Handle<Red::rendRenderMorphTargetMeshBlob>& aSourceBlob)
{
    auto cloneBlob = Red::MakeHandle<Red::rendRenderMorphTargetMeshBlob>();

    if (auto& baseBlob = Red::Cast<Red::rendRenderMeshBlob>(aSourceBlob->baseBlob))
    {
        cloneBlob->header = aSourceBlob->header;
        cloneBlob->baseBlob = CopyRenderBlob(baseBlob);

        Red::CopyBuffer(cloneBlob->diffsBuffer, aSourceBlob->diffsBuffer);
        Red::CopyBuffer(cloneBlob->mappingBuffer, aSourceBlob->mappingBuffer);
        Red::CopyBuffer(cloneBlob->textureDiffsBuffer, aSourceBlob->textureDiffsBuffer);
    }

    return cloneBlob;
}

const Core::Vector<App::ResourcePatchExtension::PatchInstancePtr>& App::ResourcePatchExtension::GetPatchList(
    Red::ResourcePath aTargetPath)
{
    static const Core::Vector<PatchInstancePtr> s_null;

    const auto& patchIt = s_targetPatches.find(aTargetPath);

    if (patchIt == s_targetPatches.end())
        return s_null;

    return patchIt.value();
}

bool App::ResourcePatchExtension::IsPatchResource(Red::ResourcePath aPath)
{
    return s_patches.contains(aPath);
}

bool App::ResourcePatchExtension::IsPatched(const Red::Handle<Red::meshMeshAppearance>& aAppearance)
{
    return aAppearance->tags.Size() == 3 && aAppearance->tags[0] == ResourcePatchTag;
}

Red::CName App::ResourcePatchExtension::GetExpansionName(const Red::Handle<Red::meshMeshAppearance>& aAppearance)
{
    return aAppearance->tags.Size() == 3 ? aAppearance->tags[1]
                                         : (aAppearance->tags.Size() == 1 ? aAppearance->tags[0] : "");
}

Red::CName App::ResourcePatchExtension::GetPatchSource(const Red::Handle<Red::meshMeshAppearance>& aAppearance)
{
    return aAppearance->tags.Size() == 3 ? aAppearance->tags[2] : "";
}

void App::ResourcePatchExtension::RegisterPatch(Red::ResourcePath aTargetPath, Red::ResourcePath aPatchPath)
{
    auto patchInstance = s_dynamicPatches[aPatchPath];

    if (!patchInstance)
    {
        patchInstance = Core::MakeShared<PatchInstance>(aPatchPath);
        s_dynamicPatches[aPatchPath] = patchInstance;
    }

    patchInstance->targets.insert(aTargetPath);

    s_targetPatches[aTargetPath].push_back(patchInstance);
}

void App::ResourcePatchExtension::RegisterPatch(Red::ResourcePath aTargetPath, const char* aPatchPathStr)
{
    RegisterPatch(aTargetPath, s_resourcePathRegistry->RegisterPath(aPatchPathStr));
}

bool App::ResourcePatchExtension::PatchInstance::Modifies(Red::CName aProp) const
{
    return props.empty() || props.contains(aProp);
}

bool App::ResourcePatchExtension::PatchInstance::Modifies(Red::CName aProp, bool aOverwrite) const
{
    return (!aOverwrite && props.empty()) || props.contains(aProp);
}

App::ResourcePatchExtension::PatchInstance::PatchInstance(Red::ResourcePath aSource)
    : path(aSource)
{
}

App::ResourcePatchExtension::PatchInstance::PatchInstance(Red::ResourcePath aSource,
                                                          Core::Set<Red::ResourcePath> aTargets,
                                                          Core::Set<Red::CName> aProps,
                                                          int32_t aOrder)
    : path(aSource)
    , targets(std::move(aTargets))
    , props(std::move(aProps))
    , order(aOrder)
{
}

void App::ResourcePatchExtension::PatchInstance::LoadResource()
{
    std::unique_lock _(tokenLock);

    if (!token)
    {
        token = Red::ResourceLoader::Get()->LoadAsync(path);
    }
}

template<typename T>
Red::ResourceTokenPtr<T> App::ResourcePatchExtension::PatchInstance::GetToken() const
{
    std::shared_lock _(tokenLock);

    if (!token)
        return {};

    if constexpr (!std::is_same_v<T, Red::CResource>)
    {
        if (token->IsFailed())
        {
            LogError("[{}] Patch resource \"{}\" failed to load.",
                     ExtensionName, s_resourcePathRegistry->ResolvePathOrHash(token->path));
            return {};
        }

        if (!token->IsFinished())
        {
            Red::WaitForResource(token, std::chrono::milliseconds(250));

            if (!token->IsFinished())
            {
                Red::WaitForResource(token, std::chrono::milliseconds(250));

                if (!token->IsFinished())
                {
                    LogError("[{}] Patch resource \"{}\" failed to loaded due to timeout.",
                             ExtensionName, s_resourcePathRegistry->ResolvePathOrHash(token->path));
                    return {};
                }
            }
        }

        if (!Red::IsInstanceOf<T>(token->resource))
        {
            LogError("[{}] Patch resource \"{}\" is expected to be {}, got {}.",
                     ExtensionName, s_resourcePathRegistry->ResolvePathOrHash(token->path),
                     Red::GetTypeName<T>().ToString(), token->resource->GetType()->GetName().ToString());
            return {};
        }
    }

    return Red::Cast<T>(token);
}

template<typename T>
Red::Handle<T> App::ResourcePatchExtension::PatchInstance::GetResource() const
{
    auto typedToken = GetToken<T>();

    if (!typedToken)
        return {};

    return typedToken->resource;
}

void App::ResourcePatchExtension::PatchInstance::PrefetchAppearance(
    const Red::Handle<Red::AppearanceDefinition>& aDefinition)
{
    std::unique_lock _(appearanceLock);

    appearances[aDefinition->name] = aDefinition;

    if (aDefinition->name.IsNone())
    {
        if (aDefinition->compiledData.state == Red::DeferredDataBufferState::Unloaded)
        {
            aDefinition->compiledData.LoadAsync();
        }
    }
}

Red::Handle<Red::AppearanceDefinition> App::ResourcePatchExtension::PatchInstance::GetAppearanceDefinition(
    Red::CName aName)
{
    std::shared_lock _(appearanceLock);

    auto appearanceIt = appearances.find(aName);
    if (appearanceIt != appearances.end())
        return appearanceIt.value();

    appearanceIt = appearances.find({});
    if (appearanceIt != appearances.end())
        return appearanceIt.value();

    return {};
}
