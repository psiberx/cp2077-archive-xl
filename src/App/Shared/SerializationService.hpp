#pragma once

#include "App/Shared/ResourcePathRegistry.hpp"
#include "Core/Foundation/Feature.hpp"
#include "Core/Hooking/HookingAgent.hpp"
#include "Core/Logging/LoggingAgent.hpp"

namespace App
{
class SerializationService
    : public Core::Feature
    , public Core::HookingAgent
    , public Core::LoggingAgent
{
public:
    SerializationService();

protected:
    struct SharedInstance
    {
        Red::SharedSpinLock m_lock;
        bool m_initialized{false};
    };

    void OnBootstrap() override;

    inline static SharedInstance* s_instance;
    static inline Core::SharedPtr<ResourcePathRegistry> s_pathRegistry;
};
}
