#include "Extension.hpp"

namespace
{
constexpr auto ExtensionName = "Localization";
}

std::string_view App::LocalizationExtension::GetName()
{
    return ExtensionName;
}

bool App::LocalizationExtension::Load()
{
    HookAfter<Raw::Localization::LoadTexts>(&LocalizationExtension::OnLoadTexts).OrThrow();
    Hook<Raw::Localization::LoadTextsJob>(&LocalizationExtension::OnLoadTextsJob).OrThrow();
    HookAfter<Raw::Localization::LoadSubtitles>(&LocalizationExtension::OnLoadSubtitles).OrThrow();
    Hook<Raw::Localization::LoadSubtitlesJob>(&LocalizationExtension::OnLoadSubtitlesJob).OrThrow();
    HookBefore<Raw::Localization::LoadVoiceOvers>(&LocalizationExtension::OnLoadVoiceOvers).OrThrow();
    HookAfter<Raw::Localization::LoadLipsyncs>(&LocalizationExtension::OnLoadLipsyncs).OrThrow();

    return true;
}

bool App::LocalizationExtension::Unload()
{
    Unhook<Raw::Localization::LoadTexts>();
    Unhook<Raw::Localization::LoadTextsJob>();
    Unhook<Raw::Localization::LoadSubtitles>();
    Unhook<Raw::Localization::LoadSubtitlesJob>();
    Unhook<Raw::Localization::LoadVoiceOvers>();
    Unhook<Raw::Localization::LoadLipsyncs>();

    return true;
}

void App::LocalizationExtension::Configure()
{
    for (auto config = m_configs.begin(); config != m_configs.end();)
    {
        if (config->extend.empty())
        {
            ++config;
            continue;
        }

        const auto target = std::ranges::find_if(m_configs, [&](auto& aConfig) {
            return aConfig.name == config->extend;
        });

        if (target != m_configs.end())
        {
            for (const auto& [language, resources] : config->onscreens)
            {
                for (const auto& resource : resources)
                {
                    target->onscreens[language].push_back(resource);
                }
            }

            for (const auto& [language, resources] : config->subtitles)
            {
                for (const auto& resource : resources)
                {
                    target->subtitles[language].push_back(resource);
                }
            }

            for (const auto& [language, resources] : config->lipmaps)
            {
                for (const auto& resource : resources)
                {
                    target->lipmaps[language].push_back(resource);
                }
            }

            for (const auto& [language, resources] : config->vomaps)
            {
                for (const auto& resource : resources)
                {
                    target->vomaps[language].push_back(resource);
                }
            }
        }

        config = m_configs.erase(config);
    }
}

void App::LocalizationExtension::OnLoadTexts(Red::Handle<TextResource>& aOnScreens, Red::ResourcePath aPath)
{
    const auto language = Red::ResolveLanguageFromResource(aPath);

    if (!language)
    {
        return;
    }

    LogInfo("[{}] Initializing texts for \"{}\" language...", ExtensionName, language.ToString());

    auto mergedAny = false;
    auto successAll = true;

    auto patches = GetTextPatches(language);

    if (!patches.empty())
    {
        auto& entryList = aOnScreens->entries;
        const auto originalCount = entryList.Size();
        const auto originalMaxKey = entryList.Back().primaryKey;
        auto usedKeyMap = TextEntryMap();

        for (const auto& patch : patches)
        {
            successAll &= MergeTextPatch(patch, entryList, usedKeyMap, originalCount, originalMaxKey);
        }

        mergedAny = true;
    }

    if (!mergedAny)
    {
        LogInfo("[{}] No translations to merge.", ExtensionName);
    }
    else if (successAll)
    {
        LogInfo("[{}] All translations merged.", ExtensionName);
    }
    else
    {
        LogWarning("[{}] Translations merged with issues.", ExtensionName);
    }
}

void App::LocalizationExtension::OnLoadTextsJob(Red::OnScreensRepositoryAsyncContext* aContext,
                                                const Red::JobGroup& aJobGroup)
{
    Red::CName language;
    Red::Handle<TextResource> entries;

    for (const auto& token : aContext->tokens)
    {
        if ((language = Red::ResolveLanguageFromResource(token->path)))
        {
            if (token->IsFinished())
            {
                entries = Red::Cast<Red::localizationPersistenceOnScreenEntries>(token->resource->root);
            }
            break;
        }
    }

    if (!language || !entries)
    {
        Raw::Localization::LoadTextsJob(aContext, aJobGroup);
        return;
    }

    LogInfo("[{}] Initializing texts for \"{}\" language...", ExtensionName, language.ToString());

    auto patches = GetTextPatches(language);

    if (patches.empty())
    {
        LogInfo("[{}] No translations to merge.", ExtensionName);

        Raw::Localization::LoadTextsJob(aContext, aJobGroup);
        return;
    }

    Red::JobQueue jobQueue{aJobGroup};

    auto loader = Red::ResourceLoader::Get();
    for (auto& patch : patches)
    {
        patch.token = loader->LoadAsync<Red::JsonResource>(patch.path.data());
        jobQueue.Wait(patch.token->job);
    }

    jobQueue.Dispatch([patches = std::move(patches), entries]() {
        auto successAll = true;

        auto& entryList = entries->entries;
        const auto originalCount = entryList.Size();
        const auto originalMaxKey = entryList.Back().primaryKey;
        auto usedKeyMap = TextEntryMap();

        for (const auto& patch : patches)
        {
            successAll &= MergeTextPatch(patch, entryList, usedKeyMap, originalCount, originalMaxKey);
        }

        if (successAll)
        {
            LogInfo("[{}] All translations merged.", ExtensionName);
        }
        else
        {
            LogWarning("[{}] Translations merged with issues.", ExtensionName);
        }
    });

    jobQueue.Dispatch([aContext](const Red::JobGroup& aJobGroup) {
        Raw::Localization::LoadTextsJob(aContext, aJobGroup);
    });
}

bool App::LocalizationExtension::MergeTextPatch(const LanguagePatch& aPatch, TextEntryList& aFinalList,
                                                TextEntryMap& aUsedKeyMap, uint32_t aOriginalCount,
                                                uint64_t aOriginalMaxKey)
{
    Red::Handle<TextResource> resource;

    if (aPatch.token)
    {
        if (aPatch.token->IsLoaded())
        {
            resource = Red::Cast<Red::localizationPersistenceOnScreenEntries>(aPatch.token->resource->root);
        }
    }
    else
    {
        Raw::Localization::LoadTexts(resource, aPatch.path.data());
    }

    if (!resource)
    {
        LogError("[{}] Resource \"{}\" failed to load.", ExtensionName, aPatch.path);
        return false;
    }

    LogInfo("[{}] Merging entries from \"{}\"...", ExtensionName, aPatch.path);

    bool success = true;
    auto& newEntries = resource->entries;

    for (uint32_t i = 0; i < newEntries.Size(); ++i)
    {
        auto& newEntry = newEntries[i];

        if (IsCommentEntry(newEntry))
        {
            continue;
        }

        if (newEntry.primaryKey == 0)
        {
            if (newEntry.secondaryKey.Length() == 0)
            {
                LogDebug("[{}] Item #{} has no primary or secondary key.", ExtensionName, i);
                success = false;
                continue;
            }

            newEntry.primaryKey = Red::FNV1a32(newEntry.secondaryKey.c_str());
            MergeTextEntry(aFinalList, newEntry, i, aUsedKeyMap, aOriginalCount, aOriginalMaxKey, aPatch.fallback);

            newEntry.primaryKey = Red::FNV1a64(newEntry.secondaryKey.c_str());
            newEntry.secondaryKey = "";
            MergeTextEntry(aFinalList, newEntry, i, aUsedKeyMap, aOriginalCount, aOriginalMaxKey, aPatch.fallback,
                           true);
        }
        else
        {
            MergeTextEntry(aFinalList, newEntry, i, aUsedKeyMap, aOriginalCount, aOriginalMaxKey, aPatch.fallback);
        }
    }

    return success;
}

void App::LocalizationExtension::MergeTextEntry(TextEntryList& aFinalList, TextEntry& aNewEntry, uint32_t aIndex,
                                                TextEntryMap& aUsedKeyMap, uint32_t aOriginalCount,
                                                uint64_t aOriginalMaxKey, bool aFallback, bool aExtraEntry)
{
    const auto& existingIt = aUsedKeyMap.find(aNewEntry.primaryKey);

    if (existingIt == aUsedKeyMap.end())
    {
        if (aNewEntry.primaryKey <= aOriginalMaxKey)
        {
            auto* originalEntry = FindSameTextEntry(aNewEntry, aFinalList, aOriginalCount);
            if (originalEntry)
            {
                if (!aFallback)
                {
                    *originalEntry = aNewEntry;
                    //aUsedKeyMap.emplace(originalEntry->primaryKey, originalEntry);
                }
                return;
            }
        }

        aUsedKeyMap.emplace(aNewEntry.primaryKey, aFinalList.Size());
        aFinalList.EmplaceBack(aNewEntry);
    }
    else if (!aFallback)
    {
        auto* originalEntry = aFinalList.Data() + existingIt.value();

        if (!aExtraEntry)
        {
            if (originalEntry->secondaryKey.Length() == 0)
                LogDebug("[{}] Item #{} overwrites entry {}.",
                         ExtensionName, aIndex, originalEntry->primaryKey);
            else
                LogDebug("[{}] Item #{} overwrites entry {} (\"{}\").",
                         ExtensionName, aIndex, originalEntry->primaryKey, originalEntry->secondaryKey.c_str());
        }

        *originalEntry = aNewEntry;
    }
}

App::TextEntry* App::LocalizationExtension::FindSameTextEntry(TextEntry& aEntry, TextEntryList& aList, uint32_t aCount)
{
    auto end = aList.Begin() + aCount;
    auto it = std::lower_bound(aList.Begin(), end, aEntry,
        [](const TextEntry& a, const TextEntry& b) -> bool {
            return a.primaryKey < b.primaryKey;
        });

    if (it == end || it->primaryKey != aEntry.primaryKey)
        return nullptr;

    return it.Base();
}

bool App::LocalizationExtension::IsCommentEntry(App::TextEntry& aEntry)
{
    if (aEntry.secondaryKey.Length() == 0)
        return false;

    const auto* keyStr = aEntry.secondaryKey.c_str();
    return keyStr && (*keyStr == '-' || *keyStr == '=');
}

void App::LocalizationExtension::OnLoadSubtitles(Red::Handle<SubtitleResource>& aSubtitles, Red::ResourcePath aPath)
{
    const auto language = Red::ResolveLanguageFromResource(aPath);

    if (language.IsNone())
        return;

    LogInfo("[{}] Initializing subtitles for \"{}\" language...", ExtensionName, language.ToString());

    auto mergedAny = false;
    auto successAll = true;

    auto patches = GetSubtitlePatches(language);

    if (!patches.empty())
    {
        auto& entryList = aSubtitles->entries;

        for (const auto& patch : patches)
        {
            successAll &= MergeSubtitlePatch(patch, entryList);
        }

        mergedAny = true;
    }

    if (!mergedAny)
    {
        LogInfo("[{}] No subtitles to merge.", ExtensionName);
    }
    else if (successAll)
    {
        LogInfo("[{}] All subtitles merged.", ExtensionName);
    }
    else
    {
        LogWarning("[{}] Subtitles merged with issues.", ExtensionName);
    }
}

void App::LocalizationExtension::OnLoadSubtitlesJob(Red::SubtitleRepositoryAsyncContext* aContext,
                                                    const Red::JobGroup& aJobGroup)
{
    Red::CName language;
    Red::Handle<SubtitleResource> subtitles;

    for (const auto& token : aContext->tokens)
    {
        if ((language = Red::ResolveLanguageFromResource(token->path)))
        {
            if (token->IsFinished())
            {
                subtitles = Red::Cast<Red::localizationPersistenceSubtitleMap>(token->resource->root);
            }
            break;
        }
    }

    if (!language || !subtitles)
    {
        Raw::Localization::LoadSubtitlesJob(aContext, aJobGroup);
        return;
    }

    LogInfo("[{}] Initializing subtitles for \"{}\" language...", ExtensionName, language.ToString());

    auto patches = GetSubtitlePatches(language);

    if (patches.empty())
    {
        LogInfo("[{}] No subtitles to merge.", ExtensionName);

        Raw::Localization::LoadSubtitlesJob(aContext, aJobGroup);
        return;
    }

    Red::JobQueue jobQueue{aJobGroup};

    auto loader = Red::ResourceLoader::Get();
    for (auto& patch : patches)
    {
        patch.token = loader->LoadAsync<Red::JsonResource>(patch.path.data());
        jobQueue.Wait(patch.token->job);
    }

    jobQueue.Dispatch([patches = std::move(patches), subtitles]() {
        auto successAll = true;

        auto& entryList = subtitles->entries;

        for (const auto& patch : patches)
        {
            successAll &= MergeSubtitlePatch(patch, entryList);
        }

        if (successAll)
        {
            LogInfo("[{}] All subtitles merged.", ExtensionName);
        }
        else
        {
            LogWarning("[{}] Subtitles merged with issues.", ExtensionName);
        }
    });

    jobQueue.Dispatch([aContext](const Red::JobGroup& aJobGroup) {
        Raw::Localization::LoadSubtitlesJob(aContext, aJobGroup);
    });
}

bool App::LocalizationExtension::MergeSubtitlePatch(const LanguagePatch& aPatch,
                                                    App::SubtitleEntryList& aFinalList)
{
    Red::Handle<SubtitleResource> resource;

    if (aPatch.token)
    {
        if (aPatch.token->IsLoaded())
        {
            resource = Red::Cast<Red::localizationPersistenceSubtitleMap>(aPatch.token->resource->root);
        }
    }
    else
    {
        Raw::Localization::LoadSubtitles(resource, aPatch.path.data());
    }

    if (!resource)
    {
        LogError("[{}] Resource \"{}\" failed to load.", ExtensionName, aPatch.path);
        return false;
    }

    LogInfo("[{}] Merging entries from \"{}\"...", ExtensionName, aPatch.path);

    auto& newEntries = resource->entries;

    for (uint32_t i = 0; i < newEntries.Size(); ++i)
    {
        aFinalList.PushBack(newEntries[i]);
    }

    return true;
}

void App::LocalizationExtension::OnLoadVoiceOvers(void* aContext, uint64_t a2)
{
    LogInfo("[{}] Initializing voiceover index...", ExtensionName);

    auto mergedAny = false;
    auto successAll = true;

    if (!m_configs.empty())
    {
        auto depot = Red::ResourceDepot::Get();
        auto& tokens = Raw::Localization::VoiceOverTokens::Ref(aContext);
        auto map = tokens.Get(0)->Data()[0]->resource->root.GetPtr<Red::locVoLanguageDataMap>();

        for (auto& entry : map->entries)
        {
            for (const auto& unit : m_configs)
            {
                auto paths = unit.vomaps.find(entry.languageCode);
                if (paths != unit.vomaps.end())
                {
                    // LogInfo("[{}] Processing \"{}\"...", ExtensionName, unit.name);

                    for (const auto& path : paths->second)
                    {
                        Red::RaRef<Red::JsonResource> ref(path.c_str());

                        if (depot->ResourceExists(ref.path))
                        {
                            LogInfo("[{}] Merging entries from \"{}\"...", ExtensionName, path);
                            entry.voMapChunks.PushBack(ref);
                        }
                        else
                        {
                            LogError("[{}] Resource \"{}\" not found.", ExtensionName, path);
                            successAll = false;
                        }
                    }

                    mergedAny = true;
                }
            }
        }
    }

    if (!mergedAny)
        LogInfo("[{}] No voiceover maps to merge.", ExtensionName);
    else if (successAll)
        LogInfo("[{}] All voiceover maps merged.", ExtensionName);
    else
        LogWarning("[{}] Voiceover maps merged with issues.", ExtensionName);
}

void App::LocalizationExtension::OnLoadLipsyncs(void* aContext, uint8_t a2)
{
    auto mainToken = Raw::Localization::LipMapToken(aContext)->instance;

    if (s_currentLipMap != mainToken)
    {
        s_currentLipMap = mainToken;

        const auto language = Red::ResolveLanguageFromResource(mainToken->path);

        LogInfo("[{}] Initializing lipsync maps for \"{}\" language...", ExtensionName, language.ToString());

        auto mergedAny = false;
        bool successAll = true;

        auto loader = Red::ResourceLoader::Get();
        Red::DynArray<Red::SharedPtr<Red::ResourceToken<Red::animLipsyncMapping>>> tokens;

        for (const auto& unit : m_configs)
        {
            auto paths = unit.lipmaps.find(language);
            if (paths != unit.lipmaps.end())
            {
                // LogInfo("[{}] Processing \"{}\"...", ExtensionName, unit.name);

                for (const auto& path : paths->second)
                {
                    auto token = loader->LoadAsync<Red::animLipsyncMapping>(path.c_str());

                    if (!token->IsFailed())
                    {
                        s_paths[token->path] = path;
                        tokens.PushBack(std::move(token));
                    }
                    else
                    {
                        LogError("[{}] Resource \"{}\" failed to load.", ExtensionName, path);
                        successAll = false;
                    }
                }

                mergedAny = true;
            }
        }

        if (!tokens.IsEmpty())
        {
            Red::WaitForResources(tokens, std::chrono::milliseconds(5000));

            if (mainToken->IsFinished())
            {
                if (mainToken->IsFailed())
                {
                    LogWarning("[{}] Failed to initialize lipsync maps for \"{}\" language...",
                               ExtensionName, language.ToString());
                    return;
                }

                for (const auto& token : tokens)
                {
                    if (token->IsFailed())
                    {
                        LogError("[{}] Resource \"{}\" failed to load.", ExtensionName, s_paths[token->path]);
                        successAll = false;
                        continue;
                    }

                    successAll &= MergeLipsyncResource(token->resource, mainToken->resource);
                }
            }
            else
            {
                mainToken->OnLoaded([tokens = std::move(tokens)](Red::Handle<Red::animLipsyncMapping>& aResource) {
                    bool successAll = true;

                    for (const auto& token : tokens)
                    {
                        if (token->IsFailed())
                        {
                            LogError("[{}] Resource \"{}\" failed to load.", ExtensionName, s_paths[token->path]);
                            successAll = false;
                            continue;
                        }

                        successAll &= MergeLipsyncResource(token->resource, aResource);
                    }

                    if (successAll)
                        LogInfo("[{}] All lipsync maps merged.", ExtensionName);
                    else
                        LogWarning("[{}] Lipsync maps merged with issues.", ExtensionName);
                });

                return;
            }
        }

        if (!mergedAny)
            LogInfo("[{}] No lipsync maps to merge.", ExtensionName);
        else if (successAll)
            LogInfo("[{}] All lipsync maps merged.", ExtensionName);
        else
            LogWarning("[{}] Lipsync maps merged with issues.", ExtensionName);
    }
}

bool App::LocalizationExtension::MergeLipsyncResource(const Red::Handle<Red::animLipsyncMapping>& aSource,
                                                   Red::Handle<Red::animLipsyncMapping>& aTarget)
{
    if (aSource->scenePaths.Size() != aSource->sceneEntries.Size())
        return false;

    LogInfo("[{}] Merging entries from \"{}\"...", ExtensionName, s_paths[aSource->path]);

    for (uint32_t i = 0; i < aSource->scenePaths.Size(); ++i)
    {
        auto& path = aSource->scenePaths[i];
        auto& entry = aSource->sceneEntries[i];

        LogInfo("[{}] Merging entry #{} with hash {}...", ExtensionName, i + 1, path);

        auto pathIt = std::lower_bound(aTarget->scenePaths.Begin(), aTarget->scenePaths.End(), path);
        auto targetIt = aTarget->sceneEntries.Begin() + (pathIt - aTarget->scenePaths.Begin());

        if (pathIt == aTarget->scenePaths.End() || *pathIt != path)
        {
            aTarget->scenePaths.Emplace(pathIt, path);
            aTarget->sceneEntries.Emplace(targetIt, entry);
        }
        else
        {
            for (auto& tag : entry.actorVoiceTags)
            {
                targetIt->actorVoiceTags.PushBack(tag);
            }

            for (auto& set : entry.animSets)
            {
                targetIt->animSets.PushBack(set);
            }
        }
    }

    return true;
}

Core::Vector<App::LocalizationExtension::LanguagePatch> App::LocalizationExtension::GetTextPatches(Red::CName aLanguage)
{
    Core::Vector<LanguagePatch> patches;

    for (const auto& unit : m_configs)
    {
        if (unit.onscreens.empty())
        {
            continue;
        }

        auto fallback = false;
        auto paths = unit.onscreens.find(aLanguage);

        if (paths == unit.onscreens.end())
        {
            fallback = true;
            paths = unit.onscreens.find(unit.fallback);

            if (paths == unit.onscreens.end())
            {
                continue;
            }
        }

        for (const auto& path : paths->second)
        {
            patches.push_back({aLanguage, fallback, path});
        }

        if (!fallback && aLanguage != unit.fallback)
        {
            fallback = true;
            paths = unit.onscreens.find(unit.fallback);

            for (const auto& path : paths->second)
            {
                patches.push_back({aLanguage, fallback, path});
            }
        }
    }

    return patches;
}

Core::Vector<App::LocalizationExtension::LanguagePatch> App::LocalizationExtension::GetSubtitlePatches(
    Red::CName aLanguage)
{
    Core::Vector<LanguagePatch> patches;

    for (const auto& unit : m_configs)
    {
        if (unit.subtitles.empty())
        {
            continue;
        }

        auto fallback = false;
        auto paths = unit.subtitles.find(aLanguage);

        if (paths == unit.subtitles.end())
        {
            fallback = true;
            paths = unit.subtitles.find(unit.fallback);

            if (paths == unit.subtitles.end())
            {
                continue;
            }
        }

        for (const auto& path : paths->second)
        {
            patches.push_back({aLanguage, fallback, path});
        }
    }

    return patches;
}
