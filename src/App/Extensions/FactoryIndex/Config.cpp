#include "Config.hpp"

namespace
{
constexpr auto FactoryIndexNodeKey = "factories";
}

bool App::FactoryIndexConfig::IsDefined()
{
    return !factories.empty();
}

void App::FactoryIndexConfig::LoadYAML(const YAML::Node& aNode)
{
    const auto& rootNode = aNode[FactoryIndexNodeKey];

    if (!rootNode.IsDefined() || rootNode.IsNull())
    {
        return;
    }

    if (rootNode.IsScalar())
    {
        factories.emplace_back(rootNode.Scalar());
    }
    else if (rootNode.IsSequence())
    {
        for (const auto& pathNode : rootNode)
        {
            if (pathNode.IsScalar())
            {
                factories.emplace_back(pathNode.Scalar());
            }
            else
            {
                AddIssue(pathNode, "Factory entry must be a resource path.");
            }
        }
    }
    else
    {
        AddIssue(rootNode, "Factory config must contain a resource path or list of paths.");
    }
}
