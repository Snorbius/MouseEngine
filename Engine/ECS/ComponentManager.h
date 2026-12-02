#pragma once
#include <functional>
#include <map>
#include <set>
#include <string>
#include <unordered_map>

#include "ComponentContainer.h"

class ComponentManager
{
public:
    ComponentManager() = default;
    ~ComponentManager();
    
private:
    std::unordered_map<std::string, BaseComponentContainer*> containerStorage;
    
    size_t currentCallbackId = 0;
    std::map<size_t, std::function<void(Entity)>> addCallbacks;
    std::map<size_t, std::function<void(Entity)>> removeCallbacks;
    
    
public:
    template <typename T>
    ComponentContainer<T>* GetContainer();

    size_t RegisterAddCallback(const std::function<void(Entity)>& func);
    void UnregisterAddCallback(size_t callbackId);
    size_t RegisterRemoveCallback(const std::function<void(Entity)>& func);
    void UnregisterRemoveCallback(size_t callbackId);
    
    /**
     * Checks whether a given entity has a component of a specified type.
     * @tparam T The type of the component.
     * @param entity The relevant entity.
     * @return Whether the entity has such a component.
     */
    template <typename T>
    bool HasComponent(Entity entity);

    /**
     * Adds a component of specified type to an entity.
     * @tparam T The type of the component.
     * @param entity The relevant entity.
     * @return A reference to the newly added component.
     */
    template <typename T>
    T& AddComponent(Entity entity);

    /**
     * Adds a component of specified type to an entity. The newly added component will retain any values set on 
     * the component parameter.
     * @tparam T The type of the component.
     * @param entity The relevant entity.
     * @param component A component to use as a base.
     * @return 
     */
    template <typename T>
    T& AddComponent(Entity entity, T component);

    /**
     * Tries to fetch a component of a specified type from an entity.
     * @tparam T The type of the component.
     * @param entity The relevant entity.
     * @param component A reference where the component (if found) will be placed.
     * @return Whether the entity had such a component.
     */
    template <typename T>
    bool TryGetComponent(Entity entity, T& component);

    /**
     * Directly fetches a component from an entity. This function will NOT validate, make sure the entity in question 
     * has this component before calling this.
     * @tparam T The type of the component.
     * @param entity The relevant entity.
     * @return A reference to the component.
     */
    template <typename T>
    T& GetComponent(Entity entity);

    /**
     * Removes a component of specified type from the given entity.
     * @tparam T The type of the component.
     * @param entity The relevant entity.
     */
    template <typename T>
    void RemoveComponent(Entity entity);

    /**
     * Filters a list of entities to only contain entities that has the specified components.
     * @tparam Types The types to filter to.
     * @param entities A base list of entities to filter.
     * @return The filtered list.
     */
    template <typename T, typename... Types>
    std::vector<Entity> FilterEntities(std::vector<Entity> entities);

    /**
     * Get a list of all components of a specified type.
     * @tparam T The component type.
     * @return A vector of all components
     */
    template<typename T>
    std::vector<T>& GetAllComponentsOfType();
    
    void RemoveAllComponentsFromEntity(Entity entity);
};

template <typename T>
ComponentContainer<T>* ComponentManager::GetContainer()
{
    if (!containerStorage.contains(typeid(T).name()))
        containerStorage[typeid(T).name()] = new ComponentContainer<T>();
    
    return static_cast<ComponentContainer<T>*>(containerStorage[typeid(T).name()]);
}

template <typename T>
bool ComponentManager::HasComponent(Entity entity)
{
    return GetContainer<T>()->HasComponent(entity);
}

template <typename T>
T& ComponentManager::AddComponent(Entity entity)
{
    return AddComponent(entity, T());
}

template <typename T>
T& ComponentManager::AddComponent(Entity entity, T component)
{
    ComponentContainer<T>* container = GetContainer<T>();
    
    T& ref = container->AddComponent(entity, component);

    for (const std::pair<const unsigned long long, std::function<void(unsigned)>>& addCallback : addCallbacks)
        addCallback.second(entity);
    
    return ref;
}

template <typename T>
bool ComponentManager::TryGetComponent(Entity entity, T& component)
{
    ComponentContainer<T>* container = GetContainer<T>();
    
    return container->TryGetComponent(entity, component);
}

template <typename T>
T& ComponentManager::GetComponent(Entity entity)
{
    return GetContainer<T>()->GetComponent(entity);
}

template <typename T>
void ComponentManager::RemoveComponent(Entity entity)
{
    ComponentContainer<T>* container = GetContainer<T>();
    
    container->RemoveComponent(entity);
    
    for (const std::pair<const unsigned long long, std::function<void(unsigned)>>& removeCallback : removeCallbacks)
        removeCallback.second(entity);
}

template <typename T, typename ... Types>
std::vector<Entity> ComponentManager::FilterEntities(std::vector<Entity> entities)
{
    ComponentContainer<T>* container = GetContainer<T>();
    std::vector<Entity> filtered = container->FilterEntities(entities);
    
    if constexpr (sizeof...(Types) > 0)
        return FilterEntities<Types...>(filtered);
        
    return filtered;
}

template <typename T>
std::vector<T>& ComponentManager::GetAllComponentsOfType()
{
    return GetContainer<T>()->components;
}
