#pragma once

namespace Red
{
constexpr auto LocKeyPrefix = "LocKey#";
constexpr auto LocKeyPrefixLength = std::char_traits<char>::length(LocKeyPrefix);

namespace LanguageCode
{
constexpr auto Arabic = CName("ar-ar");
constexpr auto Czech = CName("cz-cz");
constexpr auto German = CName("de-de");
constexpr auto English = CName("en-us");
constexpr auto Spanish = CName("es-es");
constexpr auto LatinAmericanSpanish = CName("es-mx");
constexpr auto French = CName("fr-fr");
constexpr auto Hungarian = CName("hu-hu");
constexpr auto Italian = CName("it-it");
constexpr auto Japanese = CName("jp-jp");
constexpr auto Korean = CName("kr-kr");
constexpr auto Polish = CName("pl-pl");
constexpr auto BrazilianPortuguese = CName("pt-br");
constexpr auto Russian = CName("ru-ru");
constexpr auto Thai = CName("th-th");
constexpr auto Turkish = CName("tr-tr");
constexpr auto Ukrainian = CName("ua-ua");
constexpr auto SimplifiedChinese = CName("zh-cn");
constexpr auto TraditionalChinese = CName("zh-tw");
};

struct OnScreensRepositoryAsyncContext
{
    void* repository;
    DynArray<ResourceTokenPtr<JsonResource>> tokens;
};

struct SubtitleRepositoryAsyncContext
{
    void* repository;
    DynArray<ResourceTokenPtr<JsonResource>> tokens;
};
}

namespace Raw::Localization
{
using VoiceOverTokens = Core::OffsetPtr<0x8, Red::HashMap<uint32_t, Red::DynArray<Red::SharedPtr<Red::ResourceToken<Red::JsonResource>>>>>;
using LipMapToken = Core::OffsetPtr<0x188, Red::SharedPtr<Red::ResourceToken<Red::animLipsyncMapping>>>;

constexpr auto LoadTexts = Core::RawFunc<
    /* addr = */ Red::AddressLib::Localization_LoadOnScreens,
    /* type = */ uint64_t (*)(Red::Handle<Red::localizationPersistenceOnScreenEntries>& aOut,
                              Red::ResourcePath aPath)>();

constexpr auto LoadTextsAsync = Core::RawFunc<
    /* addr = */ Red::AddressLib::Localization_LoadOnScreensAsync,
    /* type = */ void (*)(void* aReposiyory, Red::DynArray<Red::ResourcePath>& aPaths, Red::JobHandle& aJobHandle)>();

constexpr auto LoadTextsJob = Core::RawFunc<
    /* addr = */ Red::AddressLib::Localization_LoadOnScreensJob,
    /* type = */ void (*)(Red::OnScreensRepositoryAsyncContext* aContext, const Red::JobGroup& aJobGroup)>();

constexpr auto LoadSubtitles = Core::RawFunc<
    /* addr = */ Red::AddressLib::Localization_LoadSubtitles,
    /* type = */ uint64_t (*)(Red::Handle<Red::localizationPersistenceSubtitleMap>& aOut,
                              Red::ResourcePath aPath)>();

constexpr auto LoadSubtitlesJob = Core::RawFunc<
    /* addr = */ Red::AddressLib::Localization_LoadSubtitlesJob,
    /* type = */ void (*)(Red::SubtitleRepositoryAsyncContext* aContext, const Red::JobGroup& aJobGroup)>();

constexpr auto LoadVoiceOvers = Core::RawFunc<
    /* addr = */ Red::AddressLib::Localization_LoadVoiceOvers,
    /* type = */ void (*)(void* aContext, uint64_t a2)>();

constexpr auto LoadLipsyncs = Core::RawFunc<
    /* addr = */ Red::AddressLib::Localization_LoadLipsyncs,
    /* type = */ void (*)(void* aContext, uint8_t a2)>();
}

namespace Red
{
inline bool IsSupportedLanguage(CName aLanguage)
{
    switch (aLanguage)
    {
    case LanguageCode::Arabic:
    case LanguageCode::Czech:
    case LanguageCode::German:
    case LanguageCode::English:
    case LanguageCode::Spanish:
    case LanguageCode::LatinAmericanSpanish:
    case LanguageCode::French:
    case LanguageCode::Hungarian:
    case LanguageCode::Italian:
    case LanguageCode::Japanese:
    case LanguageCode::Korean:
    case LanguageCode::Polish:
    case LanguageCode::BrazilianPortuguese:
    case LanguageCode::Russian:
    case LanguageCode::Thai:
    case LanguageCode::Turkish:
    case LanguageCode::Ukrainian:
    case LanguageCode::SimplifiedChinese:
    case LanguageCode::TraditionalChinese:
        return true;
    default:
        return false;
    }
}

inline CName ResolveLanguageFromResource(ResourcePath aPath)
{
    static Core::Map<ResourcePath, CName> s_codes{
        {R"(base\localization\ar-ar\onscreens\onscreens.json)", "ar-ar"},
        {R"(base\localization\cz-cz\onscreens\onscreens.json)", "cz-cz"},
        {R"(base\localization\db-db\onscreens\onscreens.json)", "db-db"},
        {R"(base\localization\de-de\onscreens\onscreens.json)", "de-de"},
        {R"(base\localization\en-us\onscreens\onscreens.json)", "en-us"},
        {R"(base\localization\es-es\onscreens\onscreens.json)", "es-es"},
        {R"(base\localization\es-mx\onscreens\onscreens.json)", "es-mx"},
        {R"(base\localization\fr-fr\onscreens\onscreens.json)", "fr-fr"},
        {R"(base\localization\hu-hu\onscreens\onscreens.json)", "hu-hu"},
        {R"(base\localization\it-it\onscreens\onscreens.json)", "it-it"},
        {R"(base\localization\jp-jp\onscreens\onscreens.json)", "jp-jp"},
        {R"(base\localization\kr-kr\onscreens\onscreens.json)", "kr-kr"},
        {R"(base\localization\pl-pl\onscreens\onscreens.json)", "pl-pl"},
        {R"(base\localization\pt-br\onscreens\onscreens.json)", "pt-br"},
        {R"(base\localization\ru-ru\onscreens\onscreens.json)", "ru-ru"},
        {R"(base\localization\th-th\onscreens\onscreens.json)", "th-th"},
        {R"(base\localization\tr-tr\onscreens\onscreens.json)", "tr-tr"},
        {R"(base\localization\ua-ua\onscreens\onscreens.json)", "ua-ua"},
        {R"(base\localization\zh-cn\onscreens\onscreens.json)", "zh-cn"},
        {R"(base\localization\zh-tw\onscreens\onscreens.json)", "zh-tw"},
        {R"(base\localization\ar-ar\subtitles\subtitles.json)", "ar-ar"},
        {R"(base\localization\cz-cz\subtitles\subtitles.json)", "cz-cz"},
        {R"(base\localization\db-db\subtitles\subtitles.json)", "db-db"},
        {R"(base\localization\de-de\subtitles\subtitles.json)", "de-de"},
        {R"(base\localization\en-us\subtitles\subtitles.json)", "en-us"},
        {R"(base\localization\es-es\subtitles\subtitles.json)", "es-es"},
        {R"(base\localization\es-mx\subtitles\subtitles.json)", "es-mx"},
        {R"(base\localization\fr-fr\subtitles\subtitles.json)", "fr-fr"},
        {R"(base\localization\hu-hu\subtitles\subtitles.json)", "hu-hu"},
        {R"(base\localization\it-it\subtitles\subtitles.json)", "it-it"},
        {R"(base\localization\jp-jp\subtitles\subtitles.json)", "jp-jp"},
        {R"(base\localization\kr-kr\subtitles\subtitles.json)", "kr-kr"},
        {R"(base\localization\pl-pl\subtitles\subtitles.json)", "pl-pl"},
        {R"(base\localization\pt-br\subtitles\subtitles.json)", "pt-br"},
        {R"(base\localization\ru-ru\subtitles\subtitles.json)", "ru-ru"},
        {R"(base\localization\th-th\subtitles\subtitles.json)", "th-th"},
        {R"(base\localization\tr-tr\subtitles\subtitles.json)", "tr-tr"},
        {R"(base\localization\ua-ua\subtitles\subtitles.json)", "ua-ua"},
        {R"(base\localization\zh-cn\subtitles\subtitles.json)", "zh-cn"},
        {R"(base\localization\zh-tw\subtitles\subtitles.json)", "zh-tw"},
        {R"(base\localization\ar-ar.lipmap)", "ar-ar"},
        {R"(base\localization\cz-cz.lipmap)", "cz-cz"},
        {R"(base\localization\db-db.lipmap)", "db-db"},
        {R"(base\localization\de-de.lipmap)", "de-de"},
        {R"(base\localization\en-us.lipmap)", "en-us"},
        {R"(base\localization\es-es.lipmap)", "es-es"},
        {R"(base\localization\es-mx.lipmap)", "es-mx"},
        {R"(base\localization\fr-fr.lipmap)", "fr-fr"},
        {R"(base\localization\hu-hu.lipmap)", "hu-hu"},
        {R"(base\localization\it-it.lipmap)", "it-it"},
        {R"(base\localization\jp-jp.lipmap)", "jp-jp"},
        {R"(base\localization\kr-kr.lipmap)", "kr-kr"},
        {R"(base\localization\pl-pl.lipmap)", "pl-pl"},
        {R"(base\localization\pt-br.lipmap)", "pt-br"},
        {R"(base\localization\ru-ru.lipmap)", "ru-ru"},
        {R"(base\localization\th-th.lipmap)", "th-th"},
        {R"(base\localization\tr-tr.lipmap)", "tr-tr"},
        {R"(base\localization\ua-ua.lipmap)", "ua-ua"},
        {R"(base\localization\zh-cn.lipmap)", "zh-cn"},
        {R"(base\localization\zh-tw.lipmap)", "zh-tw"},
    };

    const auto it = s_codes.find(aPath);

    if (it == s_codes.end())
    {
        return {};
    }

    return it.value();
}
}
