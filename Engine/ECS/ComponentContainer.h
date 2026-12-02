#pragma once
#include <assert.h>
#include <format>
#include <optional>
#include <unordered_map>
#include <vector>

#include "EntityManager.h"
#include "../LogManager.h"

class BaseComponentContainer
{
public:
    virtual void RemoveComponent(Entity entity) = 0;
};

template <typename T>
class ComponentContainer: public BaseComponentContainer
{
public:
    std::vector<T> components;
    
    std::unordered_map<Entity, size_t> entityComponentMap;

    std::unordered_map<size_t, Entity> componentEntityMap;
    
    bool HasComponent(Entity entity);
    T& AddComponent(Entity entity);
    T& AddComponent(Entity entity, T component);
    bool TryGetComponent(Entity entity, T& component);
    T& GetComponent(Entity entity);
    void RemoveComponent(Entity entity) override;
    std::vector<Entity> FilterEntities(const std::vector<Entity>& entities) const;
};

template <typename T>
bool ComponentContainer<T>::HasComponent(Entity entity)
{
    return entityComponentMap.contains(entity);
}

template <typename T>
T& ComponentContainer<T>::AddComponent(Entity entity)
{
    return AddComponent(entity, T());
}

template <typename T>
T& ComponentContainer<T>::AddComponent(Entity entity, T component)
{
    if (entityComponentMap.contains(entity)) // TODO: Remove
    {
        MouseLogs::print_warning(std::format("Trying to add a component {} to entity {}, which already has one.", 
            typeid(T).name(), std::to_string(entity)));
        return components[entityComponentMap[entity]];
    }
    
    size_t componentIndex = components.size();
    component.owningEntity = entity;
    entityComponentMap[entity] = componentIndex;
    componentEntityMap[componentIndex] = entity;
    
    components.push_back(component);
    return components.back();
}

template <typename T>
bool ComponentContainer<T>::TryGetComponent(Entity entity, T& component)
{
    if (!entityComponentMap.contains(entity))
    {
        MouseLogs::print_warning(std::format("Entity {} does not have component of type \"{}\"",
            std::to_string(entity), typeid(T).name()));
        return false;
    }
    
    component = GetComponent(entity);
    return true;
}

template <typename T>
T& ComponentContainer<T>::GetComponent(Entity entity)
{
    assert(entityComponentMap.contains(entity));
    
    return components[entityComponentMap[entity]];
}

template <typename T>
void ComponentContainer<T>::RemoveComponent(Entity entity)
{
    if (!entityComponentMap.contains(entity))
        return;
    
    if (components.size() == 1)
    {
        components.clear();
        entityComponentMap.clear();
        componentEntityMap.clear();
        return;
    }
    
    size_t indexToRemove = entityComponentMap[entity];
    
    components[indexToRemove] = components.back();
    components.pop_back();
    
    Entity oldLast = componentEntityMap[components.size()];
    entityComponentMap[oldLast] = indexToRemove;
    entityComponentMap.erase(entity);
    componentEntityMap[indexToRemove] = oldLast;
    componentEntityMap.erase(components.size());
}

template <typename T>
std::vector<Entity> ComponentContainer<T>::FilterEntities(const std::vector<Entity>& entities) const
{
    std::vector<Entity> result;
    result.reserve(entities.size());
    
    for (Entity entity : entities)
        if (entityComponentMap.contains(entity))
            result.push_back(entity);
    
    return result;
}
