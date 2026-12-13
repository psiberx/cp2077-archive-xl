#include "Config.hpp"
#include "App/Utils/Num.hpp"

bool App::GarmentOverrideConfig::IsDefined()
{
    return !tags.empty();
}

void App::GarmentOverrideConfig::LoadYAML(const YAML::Node& aNode)
{
    const auto& rootNode = aNode["overrides"];

    if (!rootNode.IsDefined() || rootNode.IsNull())
    {
        return;
    }

    if (!rootNode.IsMap())
    {
        AddIssue(rootNode, "Overrides config must be a map.");
        return;
    }

    const auto& tagsNode = rootNode["tags"];

    if (!tagsNode.IsDefined() || tagsNode.IsNull())
    {
        return;
    }

    if (!tagsNode.IsMap())
    {
        AddIssue(tagsNode, "Override tags config must be a map.");
        return;
    }

    for (const auto& tagNode : tagsNode)
    {
        const auto& tagName = tagNode.first.Scalar();
        const auto& componentsNode = tagNode.second;

        if (componentsNode.IsNull())
        {
            continue;
        }

        if (!componentsNode.IsMap())
        {
            AddIssue(componentsNode, "Override tag definition must be a map.");
            continue;
        }

        OverrideTagDefinition tagDefinition;

        for (const auto& componentNode : componentsNode)
        {
            const auto& componentName = componentNode.first.Scalar();
            const auto& chunksNode = componentNode.second;

            if (chunksNode.IsNull())
            {
                continue;
            }

            switch (chunksNode.Type())
            {
            case YAML::NodeType::Map:
            {
                for (const auto& op : {std::pair{"hide", false}, {"show", true}})
                {
                    const auto& opNode = chunksNode[op.first];
                    if (opNode.IsDefined())
                    {
                        if (opNode.IsSequence())
                        {
                            const auto mask = opNode.as<std::vector<uint8_t>>();
                            tagDefinition.emplace(componentName.data(), ChunkMask(op.second, mask));
                        }
                        else if (opNode.IsScalar())
                        {
                            const auto mask = opNode.as<uint64_t>();
                            tagDefinition.emplace(componentName.data(), ChunkMask(op.second, mask));
                        }
                        else
                        {
                            AddIssue(opNode, "Override component entry must be a chunk mask "
                                             "(bit mask integer or list of chunks).");
                        }
                        break;
                    }
                }
                break;
            }
            case YAML::NodeType::Sequence:
            {
                const auto mask = chunksNode.as<std::vector<uint8_t>>();
                tagDefinition.emplace(componentName.data(), mask);
                break;
            }
            case YAML::NodeType::Scalar:
            {
                uint64_t mask;
                if (ParseInt(chunksNode.Scalar(), mask))
                {
                    tagDefinition.emplace(componentName.data(), mask);
                }
                else
                {
                    AddIssue(chunksNode, "Override component entry must be a chunk mask "
                                         "(bit mask integer or list of chunks).");
                }
                break;
            }
            }
        }

        if (!tagDefinition.empty())
        {
            tags.emplace(tagName, std::move(tagDefinition));
        }
    }
}
