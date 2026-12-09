#include "SerializationService.hpp"
#include "Red/Shared/Serialization.hpp"
#include "Red/Shared/SharedStorage.hpp"

namespace
{
constexpr auto SharedInstanceName = Red::CName("SerializationServiceV1");
}

App::SerializationService::SerializationService()
{
    s_instance = Red::AcquireSharedInstance<SharedInstanceName, SharedInstance>();
}

void App::SerializationService::OnBootstrap()
{
    s_pathRegistry = Resolve<ResourcePathRegistry>();

    std::unique_lock lock(s_instance->m_lock);

    if (!s_instance->m_initialized)
    {
        s_instance->m_initialized = true;

        HookBefore<Raw::DeferredDataBuffer::Serialize>(&Red::ResourceSerializer::WriteDeferredDataBuffer).OrThrow();

        Red::ResourceSerializer::EnableCompression();
        Red::ResourceSerializer::SetResourcePathResolver([](uint64_t aPathHash) -> std::string {
            return s_pathRegistry->ResolvePath(aPathHash);
        });
    }
}
