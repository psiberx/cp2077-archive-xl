#pragma once

#include "App/Extensions/ExtensionBase.hpp"

namespace App
{
struct LocalizationConfig : ExtensionConfig
{
    bool IsDefined() override;
    void LoadYAML(const YAML::Node& aNode) override;

    void ReadOptions(const YAML::Node& aNode, Core::Map<Red::CName, Core::Vector<std::string>>& aOptions,
                     Red::CName& aFallback);

    Red::CName fallback;
    Core::Map<Red::CName, Core::Vector<std::string>> onscreens;
    Core::Map<Red::CName, Core::Vector<std::string>> subtitles;
    Core::Map<Red::CName, Core::Vector<std::string>> lipmaps;
    Core::Map<Red::CName, Core::Vector<std::string>> vomaps;
    std::string extend;
};
}
