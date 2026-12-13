#include "Config.hpp"

bool App::ResourceMetaConfig::IsDefined()
{
    return !scopes.empty() || !fixes.empty();
}

void App::ResourceMetaConfig::LoadYAML(const YAML::Node& aNode)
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

    LoadScopes(rootNode["scope"]);
    LoadFixes(rootNode["fix"]);
}

void App::ResourceMetaConfig::LoadScopes(const YAML::Node& aNode)
{
    if (!aNode.IsDefined() || aNode.IsNull())
    {
        return;
    }

    if (!aNode.IsMap())
    {
        AddIssue(aNode, "Resource scope config must contain a map of resource paths.");
        return;
    }

    for (const auto& entryNode : aNode)
    {
        if (entryNode.second.IsNull())
        {
            continue;
        }

        const auto& scopePathStr = entryNode.first.Scalar();
        const auto& scopePath = Red::ResourcePath(scopePathStr.data());
        const auto& targetsNode = entryNode.second;

        if (targetsNode.IsScalar())
        {
            const auto& targetPathStr = targetsNode.Scalar();
            const auto& targetPath = Red::ResourcePath(targetPathStr.data());

            if (targetPath)
            {
                scopes[scopePath].insert(targetPath);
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
                        scopes[scopePath].insert(targetPath);
                        paths[targetPath] = targetPathStr;
                    }
                }
                else
                {
                    AddIssue(targetNode, "Resource scope entry must be a resource path.");
                }
            }
        }
        else
        {
            AddIssue(targetsNode, "Resource scope definition must contain a resource path or list of paths.");
        }

        paths[scopePath] = scopePathStr;
    }
}

void App::ResourceMetaConfig::LoadFixes(const YAML::Node& aNode)
{
    if (!aNode.IsDefined() || aNode.IsNull())
    {
        return;
    }

    if (!aNode.IsMap())
    {
        AddIssue(aNode, "Resource fix config must be a map.");
        return;
    }

    for (const auto& entryNode : aNode)
    {
        const auto& definitionNode = entryNode.second;

        if (!definitionNode.IsDefined() || definitionNode.IsNull())
        {
            continue;
        }

        if (!definitionNode.IsMap())
        {
            AddIssue(aNode, "Resource fix definition must be a map.");
            continue;
        }

        const auto& targetPathStr = entryNode.first.Scalar();
        const auto& targetPath = Red::ResourcePath(targetPathStr.data());

        {
            const auto& namesNode = definitionNode["names"];
            if (namesNode.IsDefined() && !namesNode.IsNull())
            {
                if (namesNode.IsMap())
                {
                    for (const auto& nameNode : namesNode)
                    {
                        if (nameNode.second.IsScalar())
                        {
                            auto oldName = Red::CNamePool::Add(nameNode.first.Scalar().data());
                            auto newName = Red::CNamePool::Add(nameNode.second.Scalar().data());

                            fixes[targetPath].names[oldName] = newName;
                        }
                        else
                        {
                            AddIssue(nameNode, "Resource name fix entry must be a string.");
                        }
                    }
                }
                else
                {
                    AddIssue(namesNode, "Resource name fix must contain a map of names.");
                }
            }
        }

        {
            const auto& pathsNode = definitionNode["paths"];
            if (pathsNode.IsDefined() && !pathsNode.IsNull())
            {
                if (pathsNode.IsMap())
                {
                    for (const auto& pathNode : pathsNode)
                    {
                        if (pathNode.second.IsScalar())
                        {
                            auto oldPath = Red::ResourcePath(pathNode.first.Scalar().data());
                            auto newPath = Red::ResourcePath(pathNode.second.Scalar().data());

                            fixes[targetPath].paths[oldPath] = newPath;

                            paths[oldPath] = pathNode.first.Scalar();
                            paths[newPath] = pathNode.second.Scalar();
                        }
                        else
                        {
                            AddIssue(pathNode, "Resource path fix entry must be a resource path.");
                        }
                    }
                }
                else
                {
                    AddIssue(pathsNode, "Resource name fix must contain a map of resource paths.");
                }
            }
        }

        {
            const auto& contextNode = definitionNode["context"];
            if (contextNode.IsDefined() && !contextNode.IsNull())
            {
                if (contextNode.IsMap())
                {
                    for (const auto& paramNode : contextNode)
                    {
                        if (paramNode.second.IsScalar())
                        {
                            auto paramName = Red::CNamePool::Add(paramNode.first.Scalar().data());
                            const auto& paramValue = paramNode.second.Scalar();

                            fixes[targetPath].context[paramName] = paramValue;
                        }
                        else
                        {
                            AddIssue(paramNode, "Resource context entry must be a param name with scalar value.");
                        }
                    }
                }
                else
                {
                    AddIssue(contextNode, "Resource context must contain a map of params and values.");
                }
            }
        }

        paths[targetPath] = targetPathStr;
    }
}
