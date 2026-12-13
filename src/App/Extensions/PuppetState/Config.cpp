#include "Config.hpp"

namespace
{
constexpr auto PlayerNodeKey = "player";
constexpr auto BodyTypesNodeKey = "bodyTypes";
}

bool App::PuppetStateConfig::IsDefined()
{
    return !bodyTypes.empty();
}

void App::PuppetStateConfig::LoadYAML(const YAML::Node& aNode)
{
    const auto& rootNode = aNode[PlayerNodeKey];

    if (!rootNode.IsDefined() || rootNode.IsNull())
    {
        return;
    }

    if (!rootNode.IsMap())
    {
        AddIssue(rootNode, "Player config must be a map.");
        return;
    }

    const auto& bodyTypesNode = rootNode[BodyTypesNodeKey];

    if (!bodyTypesNode.IsDefined() || bodyTypesNode.IsNull())
    {
        return;
    }

    if (bodyTypesNode.IsScalar())
    {
        bodyTypes.emplace_back(bodyTypesNode.Scalar());
    }
    else if (bodyTypesNode.IsSequence())
    {
        for (const auto& pathNode : bodyTypesNode)
        {
            if (pathNode.IsScalar())
            {
                bodyTypes.emplace_back(pathNode.Scalar());
            }
            else
            {
                AddIssue(pathNode, "Body type entry must be a name.");
            }
        }
    }
    else
    {
        AddIssue(bodyTypesNode, "Body types config must contain a name or list of names.");
    }
}
