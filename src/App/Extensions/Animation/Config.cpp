#include "Config.hpp"
#include "App/Utils/Num.hpp"

namespace
{
constexpr auto AnimationsNodeKey = "animations";
constexpr auto EntityNodeKey = "entity";
constexpr auto AnimSetNodeKey = "set";
constexpr auto VariablesNodeKey = "vars";
constexpr auto PriorityNodeKey = "priority";
constexpr auto ComponentNodeKey = "component";
}

bool App::AnimationsConfig::IsDefined()
{
    return !animations.empty();
}

void App::AnimationsConfig::LoadYAML(const YAML::Node& aNode)
{
    const auto& animationsNode = aNode[AnimationsNodeKey];

    if (!animationsNode.IsDefined() || animationsNode.IsNull())
    {
        return;
    }

    if (!animationsNode.IsSequence())
    {
        AddIssue(animationsNode, "Animations config must contain a list of definitions.");
        return;
    }

    for (const auto& definitionNode : animationsNode)
    {
        if (definitionNode.IsNull())
        {
            continue;
        }

        if (!definitionNode.IsMap())
        {
            AddIssue(animationsNode, "Animation definition must be a map.");
            return;
        }

        const auto& entityNode = definitionNode[EntityNodeKey];

        if (!entityNode.IsDefined())
        {
            AddIssue(definitionNode, "Animation definition must define an entity path.");
            continue;
        }

        if (!entityNode.IsScalar() && !entityNode.IsSequence())
        {
            AddIssue(entityNode, "Animation entity must contain a resource path or list of paths.");
            continue;
        }

        AnimationEntry entry;

        if (entityNode.IsScalar())
        {
            entry.entities.insert(entityNode.Scalar());
        }
        else if (entityNode.IsSequence())
        {
            for (const auto& pathNode : entityNode)
            {
                if (pathNode.IsScalar())
                {
                    entry.entities.insert(pathNode.Scalar());
                }
                else
                {
                    AddIssue(pathNode, "Animation entity must be a resource path.");
                }
            }
        }

        if (entry.entities.empty())
        {
            continue;
        }

        {
            const auto& animSetNode = definitionNode[AnimSetNodeKey];

            if (!animSetNode.IsDefined())
            {
                AddIssue(definitionNode, "Animation definition must define a set path.");
                continue;
            }

            if (!animSetNode.IsScalar())
            {
                AddIssue(animSetNode, "Animation set must be a resource path.");
                continue;
            }

            entry.set = animSetNode.Scalar();
        }

        {
            const auto& variablesNode = definitionNode[VariablesNodeKey];
            if (variablesNode.IsDefined() && !variablesNode.IsNull())
            {
                if (variablesNode.IsSequence())
                {
                    for (const auto& variableNode : variablesNode)
                    {
                        if (variableNode.IsScalar())
                        {
                            entry.variables.push_back(variableNode.Scalar());
                        }
                        else
                        {
                            AddIssue(variableNode, "Animation var must be a name.");
                        }
                    }
                }
                else
                {
                    AddIssue(variablesNode, "Animation vars must contain a list of names.");
                }
            }
        }

        {
            const auto& priorityNode = definitionNode[PriorityNodeKey];
            if (priorityNode.IsDefined() && !priorityNode.IsNull())
            {
                if (priorityNode.IsScalar())
                {
                    ParseInt(priorityNode.Scalar(), entry.priority);
                }
                else
                {
                    AddIssue(priorityNode, "Animation priority must be a number.");
                }
            }
        }

        {
            const auto& componentNode = definitionNode[ComponentNodeKey];
            if (componentNode.IsDefined() && !componentNode.IsNull())
            {
                if (componentNode.IsScalar())
                {
                    entry.component = componentNode.Scalar();
                }
                else
                {
                    AddIssue(componentNode, "Animation component must be a name.");
                }
            }
        }

        animations.emplace_back(std::move(entry));
    }
}
