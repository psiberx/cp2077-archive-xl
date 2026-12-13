#include "Config.hpp"

namespace
{
constexpr auto CustomizationNodeKey = "customizations";
constexpr auto MaleNodeKey = "male";
constexpr auto FemaleNodeKey = "female";
}

bool App::CustomizationConfig::IsDefined()
{
    return !maleOptions.empty() || !femaleOptions.empty();
}

void App::CustomizationConfig::LoadYAML(const YAML::Node& aNode)
{
    const auto& rootNode = aNode[CustomizationNodeKey];

    if (!rootNode.IsDefined() || rootNode.IsNull())
    {
        return;
    }

    if (!rootNode.IsMap())
    {
        AddIssue(rootNode, "Customizations config must be a map.");
        return;
    }

    ReadOptions(rootNode[MaleNodeKey], maleOptions);
    ReadOptions(rootNode[FemaleNodeKey], femaleOptions);
}

void App::CustomizationConfig::ReadOptions(const YAML::Node& aNode, Core::Vector<std::string>& aOptions)
{
    if (!aNode.IsDefined() || aNode.IsNull())
    {
        return;
    }

    if (aNode.IsScalar())
    {
        aOptions.emplace_back(aNode.Scalar());
    }
    else if (aNode.IsSequence())
    {
        for (const auto& pathNode : aNode)
        {
            if (pathNode.IsScalar())
            {
                aOptions.emplace_back(pathNode.Scalar());
            }
            else
            {
                AddIssue(pathNode, "Customization entry must be a resource path.");
            }
        }
    }
    else
    {
        AddIssue(aNode, "Customization definition must contain a resource path or list of paths.");
    }
}
