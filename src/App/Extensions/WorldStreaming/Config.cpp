#include "Config.hpp"
#include "App/Utils/Num.hpp"

bool App::WorldStreamingConfig::IsDefined()
{
    return !blocks.empty() || !sectors.empty();
}

void App::WorldStreamingConfig::LoadYAML(const YAML::Node& aNode)
{
    const auto& rootNode = aNode["streaming"];

    if (!rootNode.IsDefined() || rootNode.IsNull())
    {
        return;
    }

    if (!rootNode.IsMap())
    {
        AddIssue(rootNode, "Streaming config must be a map.");
        return;
    }

    LoadBlocks(rootNode["blocks"]);
    LoadSectors(rootNode["sectors"]);
}

void App::WorldStreamingConfig::LoadBlocks(const YAML::Node& aNode)
{
    if (!aNode.IsDefined() || aNode.IsNull())
    {
        return;
    }

    if (aNode.IsSequence())
    {
        for (const auto& pathNode : aNode)
        {
            if (pathNode.IsScalar())
            {
                blocks.emplace_back(pathNode.Scalar());
            }
            else
            {
                AddIssue(pathNode, "Streaming block must be a resource path.");
            }
        }
    }
    else
    {
        AddIssue(aNode, "Streaming blocks config must contain a list of resource path.");
    }
}

void App::WorldStreamingConfig::LoadSectors(const YAML::Node& aNode)
{
    if (!aNode.IsDefined() || aNode.IsNull())
    {
        return;
    }

    if (!aNode.IsSequence())
    {
        AddIssue(aNode, "Streaming sectors config must contain a list of definitions.");
        return;
    }

    for (size_t sectorIndex = 0, sectorCount = aNode.size(); sectorIndex < sectorCount; ++sectorIndex)
    {
        const auto& sectorNode = aNode[sectorIndex];

        if (sectorNode.IsNull())
        {
            continue;
        }

        if (!sectorNode.IsMap())
        {
            AddIssue(sectorNode, "Streaming sector definition must be a map.");
            continue;
        }

        WorldSectorMod sectorData{};
        sectorData.mod = name;

        {
            const auto& pathNode = sectorNode["path"];

            if (!pathNode.IsDefined())
            {
                AddIssue(sectorNode, "Streaming sector definition must define a sector path.");
                continue;
            }

            if (!pathNode.IsScalar() || pathNode.Scalar().empty())
            {
                AddIssue(pathNode, "Streaming sector path must be a resource path.");
                continue;
            }

            sectorData.path = pathNode.Scalar();
        }

        {
            const auto& countNode = sectorNode["expectedNodes"];

            if (!countNode.IsDefined())
            {
                AddIssue(sectorNode, "Streaming sector definition must define expected nodes count.");
                continue;
            }

            if (!countNode.IsScalar())
            {
                AddIssue(countNode, "Streaming sector expected nodes count must be a positive number.");
                continue;
            }

            if (!ParseInt(countNode.Scalar(), sectorData.expectedNodes))
            {
                AddIssue(countNode, "Streaming sector expected nodes count must be a positive number.");
                continue;
            }

            if (sectorData.expectedNodes <= 0)
            {
                AddIssue(countNode, "Streaming sector expected nodes count must be a positive number.");
                continue;
            }
        }

        {
            const auto& deletionsNode = sectorNode["nodeDeletions"];

            if (deletionsNode.IsDefined() && !deletionsNode.IsNull())
            {
                if (deletionsNode.IsSequence())
                {
                    for (const auto& deletionNode : deletionsNode)
                    {
                        if (deletionNode.IsNull())
                        {
                            continue;
                        }

                        if (!deletionNode.IsMap())
                        {
                            AddIssue(deletionNode, "Streaming sector deletion must be a map.");
                            continue;
                        }

                        WorldNodeDeletion deletionData{};

                        {
                            const auto& typeNode = deletionNode["type"];

                            if (!typeNode.IsDefined())
                            {
                                AddIssue(deletionNode, "Streaming sector deletion must define a node type.");
                                continue;
                            }

                            if (!typeNode.IsScalar() || typeNode.Scalar().empty())
                            {
                                AddIssue(typeNode, "Streaming node type must be a string.");
                                continue;
                            }

                            deletionData.nodeType = typeNode.Scalar().data();
                        }

                        {
                            const auto& indexNode = deletionNode["index"];

                            if (!indexNode.IsDefined())
                            {
                                AddIssue(deletionNode, "Streaming sector deletion must define a node index.");
                                continue;
                            }

                            if (!indexNode.IsScalar() || indexNode.Scalar().empty())
                            {
                                AddIssue(indexNode, "Streaming node index must be a positive number.");
                                continue;
                            }

                            if (!ParseInt(indexNode.Scalar(), deletionData.nodeIndex))
                            {
                                AddIssue(indexNode, "Streaming node index must be a positive number.");
                                continue;
                            }

                            if (deletionData.nodeIndex < 0 || deletionData.nodeIndex >= sectorData.expectedNodes)
                            {
                                AddIssue(indexNode, "Streaming node index must be a positive number "
                                                    "not exceeding expected number of nodes.");
                                continue;
                            }
                        }

                        ParseSubDeletions(deletionNode["actorDeletions"], deletionNode["expectedActors"],
                                          deletionData.elementDeletions, deletionData.expectedElements);
                        ParseSubDeletions(deletionNode["instanceDeletions"], deletionNode["expectedInstances"],
                                          deletionData.elementDeletions, deletionData.expectedElements);

                        sectorData.nodeDeletions.emplace_back(std::move(deletionData));
                    }
                }
                else
                {
                    AddIssue(deletionsNode, "Streaming sector deletions must be a list of definitions.");
                }
            }
        }

        {
            const auto& mutationsNode = sectorNode["nodeMutations"];

            if (mutationsNode.IsDefined() && mutationsNode.IsSequence())
            {
                for (const auto& mutationNode : mutationsNode)
                {
                    if (mutationNode.IsNull())
                    {
                        continue;
                    }

                    if (!mutationNode.IsMap())
                    {
                        AddIssue(mutationNode, "Streaming sector mutation must be a map.");
                        continue;
                    }

                    WorldNodeMutation mutationData{};

                    {
                        const auto& typeNode = mutationNode["type"];

                        if (!typeNode.IsDefined())
                        {
                            AddIssue(mutationNode, "Streaming sector mutation must define a node type.");
                            continue;
                        }

                        if (!typeNode.IsScalar() || typeNode.Scalar().empty())
                        {
                            AddIssue(typeNode, "Streaming node type must be a string.");
                            continue;
                        }

                        mutationData.nodeType = typeNode.Scalar().data();
                    }

                    {
                        const auto& indexNode = mutationNode["index"];

                        if (!indexNode.IsDefined())
                        {
                            AddIssue(mutationNode, "Streaming sector mutation must define a node index.");
                            continue;
                        }

                        if (!indexNode.IsScalar() || indexNode.Scalar().empty())
                        {
                            AddIssue(indexNode, "Streaming node index must be a positive number.");
                            continue;
                        }

                        if (!ParseInt(indexNode.Scalar(), mutationData.nodeIndex))
                        {
                            AddIssue(indexNode, "Streaming node index must be a positive number.");
                            continue;
                        }

                        if (mutationData.nodeIndex < 0 || mutationData.nodeIndex >= sectorData.expectedNodes)
                        {
                            AddIssue(indexNode, "Streaming node index must be a positive number "
                                                "not exceeding expected number of nodes.");
                            continue;
                        }
                    }

                    {
                        const auto& positionNode = mutationNode["position"];

                        if (positionNode.IsDefined())
                        {
                            if (!positionNode.IsSequence())
                            {
                                AddIssue(positionNode, "Streaming node position must be a 3- or 4-component vector.");
                                continue;
                            }

                            const auto positionValues = positionNode.as<std::vector<float>>();

                            if (positionValues.size() != 3 && positionValues.size() != 4)
                            {
                                AddIssue(positionNode, "Streaming node position must be a 3- or 4-component vector.");
                                continue;
                            }

                            mutationData.position.X = positionValues[0];
                            mutationData.position.Y = positionValues[1];
                            mutationData.position.Z = positionValues[2];
                            mutationData.position.W = 0;

                            mutationData.modifyPosition = true;
                        }
                    }

                    {
                        const auto& orientationNode = mutationNode["orientation"];

                        if (orientationNode.IsDefined())
                        {
                            if (!orientationNode.IsSequence())
                            {
                                AddIssue(orientationNode, "Streaming node orientation must be a quaternion.");
                                continue;
                            }

                            const auto orientationValues = orientationNode.as<std::vector<float>>();

                            if (orientationValues.size() != 4)
                            {
                                AddIssue(orientationNode, "Streaming node orientation must be a quaternion.");
                                continue;
                            }

                            mutationData.orientation.i = orientationValues[0];
                            mutationData.orientation.j = orientationValues[1];
                            mutationData.orientation.k = orientationValues[2];
                            mutationData.orientation.r = orientationValues[3];

                            mutationData.modifyOrientation = true;
                        }
                    }

                    {
                        const auto& scaleNode = mutationNode["scale"];

                        if (scaleNode.IsDefined())
                        {
                            if (!scaleNode.IsSequence())
                            {
                                AddIssue(scaleNode, "Streaming node scale must be a 3-component vector.");
                                continue;
                            }

                            const auto scaleValues = scaleNode.as<std::vector<float>>();

                            if (scaleValues.size() != 3)
                            {
                                AddIssue(scaleNode, "Streaming node scale must be a 3-component vector.");
                                continue;
                            }

                            mutationData.scale.X = scaleValues[0];
                            mutationData.scale.Y = scaleValues[1];
                            mutationData.scale.Z = scaleValues[2];

                            mutationData.modifyScale = true;
                        }
                    }

                    {
                        const auto& propertyNode = mutationNode["nbNodesUnderProxyDiff"];

                        if (propertyNode.IsDefined())
                        {
                            if (!propertyNode.IsScalar())
                            {
                                AddIssue(propertyNode, "Streaming node proxy count diff must be a number.");
                                continue;
                            }

                            if (!ParseInt(propertyNode.Scalar(), mutationData.nbNodesUnderProxyDiff))
                            {
                                AddIssue(propertyNode, "Streaming node proxy count diff must be a number.");
                                continue;
                            }

                            mutationData.modifyProxyNodes = true;
                        }
                    }

                    ParseResource(mutationNode["resource"], mutationData.resourcePath, mutationData.modifyResource);
                    ParseResource(mutationNode["mesh"], mutationData.resourcePath, mutationData.modifyResource);
                    ParseResource(mutationNode["meshRef"], mutationData.resourcePath, mutationData.modifyResource);
                    ParseResource(mutationNode["material"], mutationData.resourcePath, mutationData.modifyResource);
                    ParseResource(mutationNode["effect"], mutationData.resourcePath, mutationData.modifyResource);
                    ParseResource(mutationNode["entityTemplate"], mutationData.resourcePath, mutationData.modifyResource);

                    ParseName(mutationNode["appearance"], mutationData.appearanceName, mutationData.modifyAppearance);
                    ParseName(mutationNode["appearanceName"], mutationData.appearanceName, mutationData.modifyAppearance);
                    ParseName(mutationNode["meshAppearance"], mutationData.appearanceName, mutationData.modifyAppearance);

                    ParseRecordID(mutationNode["recordID"], mutationData.recordID, mutationData.modifyRecordID);
                    ParseRecordID(mutationNode["recordId"], mutationData.recordID, mutationData.modifyRecordID);
                    ParseRecordID(mutationNode["objectRecordId"], mutationData.recordID, mutationData.modifyRecordID);

                    ParseSubMutations(mutationNode["actorMutations"], mutationNode["expectedActors"],
                                      mutationData.elementMutations, mutationData.expectedElements);
                    ParseSubMutations(mutationNode["instanceMutations"], mutationNode["expectedInstances"],
                                      mutationData.elementMutations, mutationData.expectedElements);

                    sectorData.nodeMutations.emplace_back(std::move(mutationData));
                }
            }
        }

        if (sectorData.nodeDeletions.empty() && sectorData.nodeMutations.empty())
        {
            continue;
        }

        sectors.emplace_back(std::move(sectorData));
    }
}

bool App::WorldStreamingConfig::ParseResource(const YAML::Node& aNode, Red::ResourcePath& aValue, bool& aFlag)
{
    if (!aNode.IsDefined())
    {
        return false;
    }

    if (!aNode.IsScalar())
    {
        AddIssue(aNode, "The value must be a resource path.");
        return false;
    }

    aValue = aNode.Scalar().data();
    aFlag = true;

    return true;
}

bool App::WorldStreamingConfig::ParseName(const YAML::Node& aNode, Red::CName& aValue, bool& aFlag)
{
    if (!aNode.IsDefined())
    {
        return false;
    }

    if (!aNode.IsScalar())
    {
        AddIssue(aNode, "The value must be a name.");
        return false;
    }

    aValue = aNode.Scalar().data();
    aFlag = true;

    return true;
}

bool App::WorldStreamingConfig::ParseRecordID(const YAML::Node& aNode, Red::TweakDBID& aValue, bool& aFlag)
{
    if (!aNode.IsDefined())
    {
        return false;
    }

    if (!aNode.IsScalar())
    {
        AddIssue(aNode, "The value must be a TweakDBID.");
        return false;
    }

    aValue = Red::TweakDBID{aNode.Scalar().data(), aNode.Scalar().size()};
    aFlag = true;

    return true;
}

bool App::WorldStreamingConfig::ParseSubDeletions(const YAML::Node& aDeletionsNode, const YAML::Node& aCountNode,
                                                  Core::Vector<WorldNodeElementDeletion>& aDeletions,
                                                  int64_t& aExpectedCount)
{
    if (!aDeletionsNode.IsDefined() || aDeletionsNode.IsNull())
    {
        return false;
    }

    if (!aDeletionsNode.IsSequence())
    {
        AddIssue(aDeletionsNode, "Streaming sector sub-element deletions must be a list.");
        return false;
    }

    if (!aCountNode.IsDefined() || !aCountNode.IsScalar())
    {
        AddIssue(aDeletionsNode, "Streaming sector sub-element deletions must define an expected element count.");
        return false;
    }

    if (!ParseInt(aCountNode.Scalar(), aExpectedCount))
    {
        AddIssue(aCountNode, "Expected sector sub-element count must be a positive number.");
        return false;
    }

    if (aExpectedCount <= 0)
    {
        AddIssue(aCountNode, "Expected sector sub-element count must be a positive number.");
        return false;
    }

    for (const auto& elementDeletionNode : aDeletionsNode)
    {
        WorldNodeElementDeletion deletionData{};

        if (elementDeletionNode.IsScalar())
        {
            if (!ParseInt(elementDeletionNode.Scalar(), deletionData.elementIndex))
            {
                AddIssue(aCountNode, "Streaming sector sub-element deletion entry must be a number.");
                aDeletions.clear();
                return false;
            }
        }
        else if (elementDeletionNode.IsSequence())
        {
            if (elementDeletionNode.size() != 2)
            {
                aDeletions.clear();
                return false;
            }

            if (!ParseInt(elementDeletionNode[0].Scalar(), deletionData.elementIndex))
            {
                aDeletions.clear();
                return false;
            }

            if (!ParseInt(elementDeletionNode[1].Scalar(), deletionData.subElementIndex))
            {
                aDeletions.clear();
                return false;
            }
        }
        else
        {
            AddIssue(aCountNode, "Streaming sector sub-element deletion entry must be a positive number.");
        }

        if (deletionData.elementIndex < 0 || deletionData.elementIndex >= aExpectedCount)
        {
            AddIssue(aCountNode, "Streaming sector sub-element deletion entry must be a positive number "
                                 "not exceeding expected number of elements.");
            aDeletions.clear();
            return false;
        }

        aDeletions.push_back(deletionData);
    }

    return true;
}

bool App::WorldStreamingConfig::ParseSubMutations(const YAML::Node& aMutationsNode, const YAML::Node& aCountNode,
                                                  Core::Vector<App::WorldNodeElementMutation>& aMutations,
                                                  int64_t& aExpectedCount)
{
    if (!aMutationsNode.IsDefined() || aMutationsNode.IsNull())
    {
        return false;
    }

    if (!aMutationsNode.IsSequence())
    {
        AddIssue(aMutationsNode, "Streaming sector sub-element mutations must be a list.");
        return false;
    }

    if (!aCountNode.IsDefined() || !aCountNode.IsScalar())
    {
        AddIssue(aMutationsNode, "Streaming sector sub-element mutations must define an expected element count.");
        return false;
    }

    if (!ParseInt(aCountNode.Scalar(), aExpectedCount))
    {
        AddIssue(aCountNode, "Expected sector sub-element count must be a positive number.");
        return false;
    }

    if (aExpectedCount <= 0)
    {
        AddIssue(aCountNode, "Expected sector sub-element count must be a positive number.");
        return false;
    }

    for (const auto& mutationNode : aMutationsNode)
    {
        if (mutationNode.IsNull())
        {
            continue;
        }

        if (!mutationNode.IsMap())
        {
            AddIssue(mutationNode, "Streaming sector sub-element mutation must be a map.");
            continue;
        }

        WorldNodeElementMutation mutationData{};

        {
            const auto& indexNode = mutationNode["index"];

            if (!indexNode.IsDefined())
            {
                AddIssue(mutationNode, "Streaming sector sub-element mutation must define a node index.");
                continue;
            }

            if (!indexNode.IsScalar() || indexNode.Scalar().empty())
            {
                AddIssue(indexNode, "Streaming node index must be a positive number.");
                continue;
            }

            if (!ParseInt(indexNode.Scalar(), mutationData.elementIndex))
            {
                AddIssue(indexNode, "Streaming node index must be a positive number.");
                continue;
            }

            if (mutationData.elementIndex < 0 || mutationData.elementIndex >= aExpectedCount)
            {
                AddIssue(indexNode, "Streaming node index must be a positive number "
                                    "not exceeding expected number of nodes.");
                continue;
            }
        }

        {
            const auto& positionNode = mutationNode["position"];

            if (positionNode.IsDefined())
            {
                if (!positionNode.IsSequence())
                {
                    AddIssue(positionNode, "Streaming node position must be a 3- or 4-component vector.");
                    continue;
                }

                const auto positionValues = positionNode.as<std::vector<float>>();

                if (positionValues.size() != 3 && positionValues.size() != 4)
                {
                    AddIssue(positionNode, "Streaming node position must be a 3- or 4-component vector.");
                    continue;
                }

                mutationData.position.X = positionValues[0];
                mutationData.position.Y = positionValues[1];
                mutationData.position.Z = positionValues[2];
                mutationData.position.W = 0;

                mutationData.modifyPosition = true;
            }
        }

        {
            const auto& orientationNode = mutationNode["orientation"];

            if (orientationNode.IsDefined())
            {
                if (!orientationNode.IsSequence())
                {
                    AddIssue(orientationNode, "Streaming node orientation must be a quaternion.");
                    continue;
                }

                const auto orientationValues = orientationNode.as<std::vector<float>>();

                if (orientationValues.size() != 4)
                {
                    AddIssue(orientationNode, "Streaming node orientation must be a quaternion.");
                    continue;
                }

                mutationData.orientation.i = orientationValues[0];
                mutationData.orientation.j = orientationValues[1];
                mutationData.orientation.k = orientationValues[2];
                mutationData.orientation.r = orientationValues[3];

                mutationData.modifyOrientation = true;
            }
        }

        {
            const auto& scaleNode = mutationNode["scale"];

            if (scaleNode.IsDefined())
            {
                if (!scaleNode.IsSequence())
                {
                    AddIssue(scaleNode, "Streaming node scale must be a 3-component vector.");
                    continue;
                }

                const auto scaleValues = scaleNode.as<std::vector<float>>();

                if (scaleValues.size() != 3)
                {
                    AddIssue(scaleNode, "Streaming node scale must be a 3-component vector.");
                    continue;
                }

                mutationData.scale.X = scaleValues[0];
                mutationData.scale.Y = scaleValues[1];
                mutationData.scale.Z = scaleValues[2];

                mutationData.modifyScale = true;
            }
        }

        if (!mutationData.modifyPosition && !mutationData.modifyOrientation && !mutationData.modifyScale)
        {
            continue;
        }

        aMutations.push_back(mutationData);
    }

    return true;
}
