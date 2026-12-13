#include "Config.hpp"

bool App::QuestPhaseConfig::IsDefined()
{
    return !phases.empty();
}

void App::QuestPhaseConfig::LoadYAML(const YAML::Node& aNode)
{
    const auto& rootNode = aNode["quest"];

    if (!rootNode.IsDefined() || rootNode.IsNull())
    {
        return;
    }

    if (!rootNode.IsMap())
    {
        AddIssue(rootNode, "Quest config must be a map.");
        return;
    }

    const auto& phasesNode = rootNode["phases"];

    if (!phasesNode.IsDefined() || phasesNode.IsNull())
    {
        return;
    }

    if (!phasesNode.IsSequence())
    {
        AddIssue(phasesNode, "Quest phases config must contains a list of definitions.");
        return;
    }

    for (const auto& phaseNode : phasesNode)
    {
        if (phaseNode.IsNull())
        {
            continue;
        }

        if (!phaseNode.IsMap())
        {
            AddIssue(phaseNode, "Quest phase definition must be a map.");
            continue;
        }

        const auto& pathNode = phaseNode["path"];
        const auto& parentNode = phaseNode["parent"];

        if (!pathNode.IsDefined())
        {
            AddIssue(phaseNode, "Quest phase definition must define a phase path.");
            continue;
        }

        if (!pathNode.IsScalar())
        {
            AddIssue(pathNode, "Quest phase path must be a resource path.");
            continue;
        }

        if (!parentNode.IsDefined())
        {
            AddIssue(phaseNode, "Quest phase definition must define a parent path.");
            continue;
        }

        if (!parentNode.IsScalar())
        {
            AddIssue(parentNode, "Quest phase parent must be a resource path.");
            continue;
        }

        QuestPhaseMod phaseData{};
        phaseData.mod = name;
        phaseData.phasePath = pathNode.Scalar();
        phaseData.parentPaths.insert(parentNode.Scalar());

        FillConnection(phaseNode["connection"], phaseData.input);
        FillConnection(phaseNode["input"], phaseData.input);
        FillConnection(phaseNode["output"], phaseData.output);

        {
            const auto& interceptNode = phaseNode["intercept"];
            if (interceptNode.IsDefined() && !interceptNode.IsNull())
            {
                if (interceptNode.IsScalar())
                {
                    if (interceptNode.as<bool>())
                    {
                        phaseData.intercept = true;
                    }
                }
                else
                {
                    AddIssue(interceptNode, "Quest phase intercept must be a true or false.");
                }
            }
        }

        phases.emplace_back(std::move(phaseData));
    }
}

bool App::QuestPhaseConfig::FillConnection(const YAML::Node& aNode, App::QuestPhaseConnection& aConnection)
{
    if (!aNode.IsDefined() || aNode.IsNull())
    {
        return false;
    }

    if (aNode.IsMap())
    {
        const auto& pathNode = aNode["node"];
        const auto& socketNode = aNode["socket"];

        if (!pathNode.IsDefined())
        {
            AddIssue(pathNode, "Quest phase connection must define a node ID path.");
            return false;
        }

        if (!pathNode.IsSequence())
        {
            AddIssue(pathNode, "Quest phase path node ID path must be a list of IDs.");
            return false;
        }

        if (!socketNode.IsDefined())
        {
            AddIssue(socketNode, "Quest phase connection must define a socket name.");
            return false;
        }

        if (!socketNode.IsScalar())
        {
            AddIssue(socketNode, "Quest phase socket name must be a string.");
            return false;
        }

        aConnection.nodePath = pathNode.as<Core::Vector<uint16_t>>();
        aConnection.socketName = socketNode.Scalar().data();
        return true;
    }

    if (aNode.IsSequence())
    {
        aConnection.nodePath = aNode.as<Core::Vector<uint16_t>>();
        return true;
    }

    AddIssue(aNode, "Quest phase connection must be a node ID path, or a map with node ID path and socket name.");
    return false;
}
