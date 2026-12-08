#pragma once

#include "../ComponentManager.h"
#include "../EntityManager.h"
#include "../../MouseEngineContext.h"

class MouseEngineContext;

struct Component
{
protected:
    MouseEngineContext* EngineContext = MouseEngineContext::GetInstance();
    
    /**
     * Helper function to fetch a component of specified type that belongs to the same entity as this component.
     * @tparam T Type of the component you want to fetch.
     * @return Whether the owning entity had this component.
     */
    template <typename T> 
    bool TryGetSiblingComponent(T& component) const;
    
public:
    Entity owningEntity = 0;
    
    template<typename T>
    static std::string GetComponentName();
    
    template<typename T>
    static void AttemptDrawComponentGUI(Entity entity);
};

template <typename T>
bool Component::TryGetSiblingComponent(T& component) const
{
    return EngineContext->Components->TryGetComponent<T>(owningEntity, component);
}

template <typename T>
std::string Component::GetComponentName()
{
    std::string name = typeid(T).name();
    return name.substr(name.find(' ') + 1);
}

template <typename T>
void Component::AttemptDrawComponentGUI(Entity entity)
{
    // I would've loved to make this function just a helper function for the EngineUI class, but I could not for the 
    // life of me get it to compile properly for some reason so it goes here instead :)
    ComponentManager* c = MouseEngineContext::GetInstance()->Components;
    if (!c->HasComponent<T>(entity))
        return;
    
    T& comp = c->GetComponent<T>(entity);
    if (ImGui::TreeNode(Component::GetComponentName<T>().c_str()))
    {
        if (ImGui::BeginPopupContextItem(Component::GetComponentName<T>().c_str()))
        {
            if (ImGui::Button("Remove Component"))
                c->RemoveComponent<T>(entity);
            
            ImGui::EndPopup();
        }
        if constexpr (requires { comp.OnImGui(); })
        {
            comp.OnImGui();
        }
        else
        {
            ImGui::Indent(); ImGui::Indent();
            ImGui::TextDisabled("This component has no editable values!");
            ImGui::Unindent(); ImGui::Unindent();
        }
        
        ImGui::TreePop();
    }
    else if (ImGui::BeginPopupContextItem(Component::GetComponentName<T>().c_str()))
    {
        if (ImGui::Button("Remove Component"))
            c->RemoveComponent<T>(entity);
            
        ImGui::EndPopup();
    }
}
