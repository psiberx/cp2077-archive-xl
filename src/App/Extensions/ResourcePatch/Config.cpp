#include "Config.hpp"
#include "App/Utils/Num.hpp"

bool App::ResourcePatchConfig::IsDefined()
{
    return !patches.empty();
}

void App::ResourcePatchConfig::LoadYAML(const YAML::Node& aNode)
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

    const auto& patchNode = rootNode["patch"];

    if (!patchNode.IsDefined() || patchNode.IsNull())
    {
        return;
    }

    if (!patchNode.IsMap() && !patchNode.IsSequence())
    {
        AddIssue(patchNode, "Resource patch config must contain a map or list of patches.");
        return;
    }

    const auto isSequence = patchNode.IsSequence();

    for (const auto& entryNode : patchNode)
    {
        ResourcePatch patchConfig;

        if (isSequence)
        {
            if (entryNode.IsNull())
            {
                continue;
            }

            const auto& sourceNode = entryNode["source"];

            if (!sourceNode.IsDefined())
            {
                AddIssue(sourceNode, "Resource patch definition must defone a source path.");
                continue;
            }

            if (!sourceNode.IsScalar() || sourceNode.Scalar().empty())
            {
                AddIssue(sourceNode, "Resource patch source must be a resource path.");
                continue;
            }

            patchConfig.source = sourceNode.Scalar().c_str();
            paths[patchConfig.source] = sourceNode.Scalar();
        }
        else
        {
            if (entryNode.second.IsNull())
            {
                continue;
            }

            if (!entryNode.first.IsScalar() || entryNode.first.Scalar().empty())
            {
                AddIssue(entryNode.first, "Resource patch source path must be a resource path.");
                continue;
            }

            patchConfig.source = entryNode.first.Scalar().c_str();
            paths[patchConfig.source] = entryNode.first.Scalar();
        }

        const auto& definitionNode = isSequence ? entryNode : entryNode.second;

        if (definitionNode.IsScalar())
        {
            const auto& targetPathStr = definitionNode.Scalar();
            const auto& targetPath = Red::ResourcePath(targetPathStr.data());

            if (targetPath)
            {
                patchConfig.includes.insert(targetPath);
                paths[targetPath] = targetPathStr;
            }
        }
        else if (definitionNode.IsSequence())
        {
            for (const auto& targetNode : definitionNode)
            {
                if (targetNode.IsScalar())
                {
                    const auto& targetPathStr = targetNode.Scalar();
                    const auto& targetPath = Red::ResourcePath(targetPathStr.data());

                    if (targetPath)
                    {
                        if (definitionNode.Tag() != "!exclude")
                        {
                            patchConfig.includes.insert(targetPath);
                        }
                        else
                        {
                            patchConfig.excludes.insert(targetPath);
                        }

                        paths[targetPath] = targetPathStr;
                    }
                }
                else
                {
                    AddIssue(targetNode, "Resource patch entry must be a resource path.");
                }
            }
        }
        else if (definitionNode.IsMap())
        {
            const auto& propsNode = definitionNode["props"];
            const auto& targetsNode = definitionNode["targets"];

            if (!propsNode.IsDefined())
            {
                AddIssue(definitionNode, "Resource patch definition must define props.");
                continue;
            }

            if (!targetsNode.IsDefined())
            {
                AddIssue(definitionNode, "Resource patch definition must define targets.");
                continue;
            }

            if (propsNode.IsScalar())
            {
                const auto& propNameStr = propsNode.Scalar();
                const auto& propName = Red::CName(propNameStr.data());

                if (propName)
                {
                    patchConfig.props.insert(propName);
                }
            }
            else if (propsNode.IsSequence())
            {
                for (const auto& propNode : propsNode)
                {
                    if (propNode.IsScalar())
                    {
                        const auto& propNameStr = propNode.Scalar();
                        const auto& propName = Red::CName(propNameStr.data());

                        if (propName)
                        {
                            patchConfig.props.insert(propName);
                        }
                    }
                    else
                    {
                        AddIssue(propNode, "Resource patch prop must be a name.");
                    }
                }
            }
            else
            {
                AddIssue(propsNode, "Resource patch props must contain a name path or list of names.");
                continue;
            }

            if (patchConfig.props.empty())
            {
                AddIssue(definitionNode, "Resource patch definition must define props.");
                continue;
            }

            if (targetsNode.IsScalar())
            {
                const auto& targetPathStr = targetsNode.Scalar();
                const auto& targetPath = Red::ResourcePath(targetPathStr.data());

                if (targetPath)
                {
                    patchConfig.includes.insert(targetPath);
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
                            if (definitionNode.Tag() != "!exclude")
                            {
                                patchConfig.includes.insert(targetPath);
                            }
                            else
                            {
                                patchConfig.excludes.insert(targetPath);
                            }

                            paths[targetPath] = targetPathStr;
                        }
                    }
                    else
                    {
                        AddIssue(targetNode, "Resource patch target must be a resource path.");
                    }
                }
            }
            else
            {
                AddIssue(targetsNode, "Resource patch tagets must contain a resource path or list of paths.");
                continue;
            }

            if (patchConfig.includes.empty())
            {
                AddIssue(definitionNode, "Resource patch definition must define targets.");
                continue;
            }

            {
                const auto& orderNode = definitionNode["order"];
                if (orderNode.IsDefined() && !orderNode.IsNull())
                {
                    if (orderNode.IsScalar())
                    {
                        ParseInt(orderNode.Scalar(), patchConfig.order);
                    }
                    else
                    {
                        AddIssue(orderNode, "Resource patch order must be a number.");
                    }
                }
            }
        }
        else
        {
            AddIssue(definitionNode, "Resource patch definition must be a resource path, list or map.");
            continue;
        }

        if (patchConfig.includes.empty())
        {
            continue;
        }

        patches.emplace_back(std::move(patchConfig));
    }
}
