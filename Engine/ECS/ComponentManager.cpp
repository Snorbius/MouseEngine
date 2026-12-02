#include "ComponentManager.h"

ComponentManager::~ComponentManager()
{
    for (std::pair<const std::string, BaseComponentContainer*>& storage : containerStorage)
        delete storage.second;
}

size_t ComponentManager::RegisterAddCallback(const std::function<void(Entity)>& func)
{
    size_t id = currentCallbackId++;
    addCallbacks.insert({id, func});
    return currentCallbackId;
}

void ComponentManager::UnregisterAddCallback(size_t callbackId)
{
    removeCallbacks.erase(callbackId);
}

size_t ComponentManager::RegisterRemoveCallback(const std::function<void(Entity)>& func)
{
    size_t id = currentCallbackId++;
    removeCallbacks.insert({id, func});
    return currentCallbackId;
}

void ComponentManager::UnregisterRemoveCallback(size_t callbackId)
{
    removeCallbacks.erase(callbackId);
}

void ComponentManager::RemoveAllComponentsFromEntity(Entity entity)
{
    for (std::pair<const std::string, BaseComponentContainer*>& storage : containerStorage)
        storage.second->RemoveComponent(entity);
    
    for (const std::pair<const unsigned long long, std::function<void(unsigned)>>& removeCallback : removeCallbacks)
        removeCallback.second(entity);
}


