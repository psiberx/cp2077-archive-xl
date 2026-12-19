#include "Config.hpp"
#include "Red/Shared/Localization.hpp"

namespace
{
constexpr auto LocalizationNodeKey = "localization";
constexpr auto OnScreensNodeKey = "onscreens";
constexpr auto SubtitlesNodeKey = "subtitles";
constexpr auto LipMapsNodeKey = "lipmaps";
constexpr auto VoiceOverMapsNodeKey = "vomaps";
}

bool App::LocalizationConfig::IsDefined()
{
    return !onscreens.empty() || !subtitles.empty() || !lipmaps.empty() || !vomaps.empty();
}

void App::LocalizationConfig::LoadYAML(const YAML::Node& aNode)
{
    const auto& rootNode = aNode[LocalizationNodeKey];

    if (!rootNode.IsDefined() || rootNode.IsNull())
    {
        return;
    }

    if (!rootNode.IsMap())
    {
        AddIssue(rootNode, "Localization config must be a map.");
        return;
    }

    ReadOptions(rootNode[OnScreensNodeKey], onscreens, fallback);
    ReadOptions(rootNode[SubtitlesNodeKey], subtitles, fallback);
    ReadOptions(rootNode[LipMapsNodeKey], lipmaps, fallback);
    ReadOptions(rootNode[VoiceOverMapsNodeKey], vomaps, fallback);

    const auto& extendNode = rootNode["extend"];
    if (extendNode.IsDefined() && !extendNode.IsNull())
    {
        if (extendNode.IsScalar())
        {
            extend = extendNode.Scalar();
        }
        else
        {
            AddIssue(extendNode, "Localization extend must be an .xl config name.");
        }
    }
}

void App::LocalizationConfig::ReadOptions(const YAML::Node& aNode,
                                          Core::Map<Red::CName, Core::Vector<std::string>>& aOptions,
                                          Red::CName& aFallback)
{
    if (!aNode.IsDefined() || aNode.IsNull())
    {
        return;
    }

    switch (aNode.Type())
    {
    case YAML::NodeType::Map:
    {
        for (const auto& it : aNode)
        {
            const auto& key = it.first.Scalar();
            const auto language = Red::CName(key.c_str());

            if (!Red::IsSupportedLanguage(language))
            {
                AddIssue(it.first, "Unsupported language code \"{}\".", key);
                continue;
            }

            const auto& itemsNode = it.second;
            auto paths = Core::Vector<std::string>();

            if (itemsNode.IsSequence())
            {
                for (const auto& itemNode : itemsNode)
                {
                    if (itemNode.IsScalar())
                    {
                        paths.emplace_back(itemNode.Scalar());
                    }
                    else
                    {
                        AddIssue(itemNode, "Localization entry must be a resource path.");
                    }
                }
            }
            else if (itemsNode.IsScalar())
            {
                paths.emplace_back(itemsNode.Scalar());
            }
            else
            {
                AddIssue(itemsNode, "Localization definition must contain a resource path or list of paths.");
            }

            if (!paths.empty())
            {
                aOptions.insert({language, paths});

                if (!aFallback)
                {
                    aFallback = language;
                }
            }
        }
        break;
    }
    case YAML::NodeType::Sequence:
    {
        const auto language = Red::LanguageCode::English;
        auto paths = Core::Vector<std::string>();

        for (const auto& itemNode : aNode)
        {
            if (itemNode.IsScalar())
            {
                paths.emplace_back(itemNode.Scalar());
            }
            else
            {
                AddIssue(itemNode, "Localization entry must be a resource path.");
            }
        }

        if (!paths.empty())
        {
            aOptions.insert({language, paths});

            if (!aFallback)
            {
                aFallback = language;
            }
        }
        break;
    }
    case YAML::NodeType::Scalar:
    {
        const auto language = Red::LanguageCode::English;

        aOptions.insert({language, {aNode.Scalar()}});

        if (!aFallback)
        {
            aFallback = language;
        }
        break;
    }
    }
}
