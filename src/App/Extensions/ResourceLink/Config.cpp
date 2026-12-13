#include "Config.hpp"

bool App::ResourceLinkConfig::IsDefined()
{
    return !links.empty() || !copies.empty();
}

void App::ResourceLinkConfig::LoadYAML(const YAML::Node& aNode)
{
    const auto& rootNode = aNode["resource"];

    if (!rootNode.IsDefined() || rootNode.IsNull())
    {
        return;
    }

    if (!rootNode.IsMap())
    {
        AddIssue(rootNode, "Resource config must be a map.");
        return;
    }

    LoadLinks(rootNode["link"]);
    LoadCopies(rootNode["copy"]);
}

void App::ResourceLinkConfig::LoadLinks(const YAML::Node& aNode)
{
    if (!aNode.IsDefined() || aNode.IsNull())
    {
        return;
    }

    if (!aNode.IsMap())
    {
        AddIssue(aNode, "Resource link config must contain a map of resource paths.");
        return;
    }

    for (const auto& linkNode : aNode)
    {
        if (linkNode.second.IsNull())
        {
            continue;
        }

        const auto& targetPathStr = linkNode.first.Scalar();
        const auto& targetPath = Red::ResourcePath(targetPathStr.data());
        const auto& sourcesNode = linkNode.second;

        if (sourcesNode.IsScalar())
        {
            const auto& linkPathStr = sourcesNode.Scalar();
            const auto& sourcePath = Red::ResourcePath(linkPathStr.data());

            if (sourcePath)
            {
                links[sourcePath].insert(targetPath);
                paths[sourcePath] = linkPathStr;
            }
        }
        else if (sourcesNode.IsSequence())
        {
            for (const auto& sourceNode : sourcesNode)
            {
                if (sourceNode.IsScalar())
                {
                    const auto& linkPathStr = sourceNode.Scalar();
                    const auto& sourcePath = Red::ResourcePath(linkPathStr.data());

                    if (sourcePath)
                    {
                        links[targetPath].insert(sourcePath);
                        paths[sourcePath] = linkPathStr;
                    }
                }
                else
                {
                    AddIssue(sourceNode, "Resource link entry must be a resource path.");
                }
            }
        }
        else
        {
            AddIssue(sourcesNode, "Resource link definition must contain a resource path or list of paths.");
        }

        paths[targetPath] = targetPathStr;
    }
}

void App::ResourceLinkConfig::LoadCopies(const YAML::Node& aNode)
{
    if (!aNode.IsDefined() || aNode.IsNull())
    {
        return;
    }

    if (!aNode.IsMap())
    {
        AddIssue(aNode, "Resource copy config must contain a map of resource paths.");
        return;
    }

    for (const auto& copyNode : aNode)
    {
        if (copyNode.second.IsNull())
        {
            continue;
        }

        const auto& sourcePathStr = copyNode.first.Scalar();
        const auto& sourcePath = Red::ResourcePath(sourcePathStr.data());
        const auto& targetsNode = copyNode.second;

        if (targetsNode.IsScalar())
        {
            const auto& targetPathStr = targetsNode.Scalar();
            const auto& targetPath = Red::ResourcePath(targetPathStr.data());

            if (targetPath)
            {
                copies[sourcePath].insert(targetPath);
                paths[targetPath] = targetPathStr;
            }
        }
        else if (targetsNode.IsSequence())
        {
            for (const auto& targetNode : targetsNode)
            {
                if (targetNode.IsScalar())
                {
                    const auto& targetPathStr = targetNode.Scalar();
                    const auto& targetPath = Red::ResourcePath(targetPathStr.data());

                    if (targetPath)
                    {
                        copies[sourcePath].insert(targetPath);
                        paths[targetPath] = targetPathStr;
                    }
                }
                else
                {
                    AddIssue(targetNode, "Resource copy entry must be a resource path.");
                }
            }
        }
        else
        {
            AddIssue(targetsNode, "Resource copy definition must contain a resource path or list of paths.");
        }

        paths[sourcePath] = sourcePathStr;
    }
}
