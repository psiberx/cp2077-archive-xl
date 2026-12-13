#include "Config.hpp"

namespace
{
constexpr auto JournalNodeKey = "journal";
}

bool App::JournalConfig::IsDefined()
{
    return !journals.empty();
}

void App::JournalConfig::LoadYAML(const YAML::Node& aNode)
{
    const auto& rootNode = aNode[JournalNodeKey];

    if (!rootNode.IsDefined() || rootNode.IsNull())
    {
        return;
    }

    if (rootNode.IsScalar())
    {
        journals.emplace_back(rootNode.Scalar());
    }
    else if (rootNode.IsSequence())
    {
        for (const auto& pathNode : rootNode)
        {
            if (pathNode.IsScalar())
            {
                journals.emplace_back(pathNode.Scalar());
            }
            else
            {
                AddIssue(pathNode, "Journal entry must be a resource path.");
            }
        }
    }
    else
    {
        AddIssue(rootNode, "Journal config must contain a resource path or list of paths.");
    }
}
