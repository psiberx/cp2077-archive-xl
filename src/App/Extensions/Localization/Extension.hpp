#pragma once

#include "App/Extensions/ExtensionBase.hpp"
#include "App/Extensions/Localization/Config.hpp"
#include "App/Shared/ResourcePathRegistry.hpp"
#include "Red/Shared/Localization.hpp"

namespace App
{
using TextResource = Red::localizationPersistenceOnScreenEntries;
using TextEntry = Red::localizationPersistenceOnScreenEntry;
using TextEntryList = Red::DynArray<TextEntry>;
using TextEntryMap = Core::Map<uint64_t, uint32_t>;

using SubtitleResource = Red::localizationPersistenceSubtitleMap;
using SubtitleEntry = Red::localizationPersistenceSubtitleMapEntry;
using SubtitleEntryList = Red::DynArray<SubtitleEntry>;

class LocalizationExtension : public ConfigurableExtensionImpl<LocalizationConfig>
{
public:
    std::string_view GetName() override;
    bool Load() override;
    bool Unload() override;
    void Configure() override;

private:
    struct LanguagePatch
    {
        Red::CName language;
        bool fallback;
        std::string_view path;
        Red::ResourceTokenPtr<Red::JsonResource> token;
    };

    void OnLoadTexts(Red::Handle<TextResource>& aOnScreens, Red::ResourcePath aPath);
    void OnLoadTextsJob(Red::OnScreensRepositoryAsyncContext* aContext, const Red::JobGroup& aJobGroup);
    void OnLoadSubtitles(Red::Handle<SubtitleResource>& aSubtitles, Red::ResourcePath aPath);
    void OnLoadSubtitlesJob(Red::SubtitleRepositoryAsyncContext* aContext, const Red::JobGroup& aJobGroup);
    void OnLoadVoiceOvers(void* aContext, uint64_t a2);
    void OnLoadLipsyncs(void* aContext, uint8_t a2);

    static bool MergeTextPatch(const LanguagePatch& aPatch, TextEntryList& aFinalList, TextEntryMap& aUsedKeyMap,
                               uint32_t aOriginalCount, uint64_t aOriginalMaxKey);
    static void MergeTextEntry(TextEntryList& aFinalList, TextEntry& aNewEntry, uint32_t aIndex,
                               TextEntryMap& aUsedKeyMap, uint32_t aOriginalCount, uint64_t aOriginalMaxKey,
                               bool aFallback, bool aExtraEntry = false);
    static TextEntry* FindSameTextEntry(TextEntry& aEntry, TextEntryList& aList, uint32_t aCount);
    static bool IsCommentEntry(TextEntry& aEntry);
    static bool MergeSubtitlePatch(const LanguagePatch& aPatch, SubtitleEntryList& aFinalList);
    static bool MergeLipsyncResource(const Red::Handle<Red::animLipsyncMapping>& aSource,
                                     Red::Handle<Red::animLipsyncMapping>& aTarget);

    Core::Vector<LanguagePatch> GetTextPatches(Red::CName aLanguage);
    Core::Vector<LanguagePatch> GetSubtitlePatches(Red::CName aLanguage);

    static inline Red::ResourceToken<Red::animLipsyncMapping>* s_currentLipMap;
    static inline Core::Map<Red::ResourcePath, std::string> s_paths;
};
}
