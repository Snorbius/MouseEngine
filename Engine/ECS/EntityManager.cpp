#include "EntityManager.h"

#include "ComponentManager.h"
#include "../MouseEngineContext.h"

Entity EntityManager::CreateEntity()
{
    Entity entity = currentEntity++;
    existingEntities.push_back(entity);
    
    return entity;
}

void EntityManager::RemoveEntity(Entity entity)
{
    print_debug_line(std::format("Removing entity {}", std::to_string(entity)));
    
    MouseEngineContext::GetInstance()->Components->RemoveAllComponentsFromEntity(entity);
    auto index = std::ranges::find(existingEntities, entity);
    if (index != existingEntities.end())
        existingEntities.erase(index);
}
