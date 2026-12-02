#include "EngineUI.h"

#include "../LogManager.h"
#include "../ECS/EntityManager.h"
#include "../MouseEngineContext.h"
#include "../ECS/ComponentManager.h"
#include "../ECS/Components/Component.h"
#include "../ECS/Components/CameraComponent.h"
#include "../ECS/Components/CameraMovementComponent.h"
#include "../ECS/Components/NameComponent.h"
#include "../ECS/Components/NewMeshComponent.h"
#include "../ECS/Components/PlayerMovementComponent.h"
#include "../ECS/Components/TransformComponent.h"
#include "../Resources/Scene.h"

EngineUI::EngineUI()
{
    menuBar = new EngineMenuBar(this);
    materialWindow = new MaterialCreator();
    
    EngineContext = MouseEngineContext::GetInstance();
}

EngineUI::~EngineUI()
{
    delete menuBar;
    delete materialWindow;
}

void EngineUI::DrawHierarchy()
{
    ImGui::Begin("Entity Hierarchy");
    
    std::vector<Entity> entities = EngineContext->ActiveScene->GetSceneEntities();
    
    ComponentManager* c = EngineContext->Components;

    if (ImGui::Button("Add New Entity"))
        EngineContext->ActiveScene->AddEntityToScene();
    
    ImGui::Spacing(); ImGui::Spacing(); ImGui::Spacing();
    
    for (Entity entity : entities)
    {
        std::string label = "Entity " + std::to_string(entity);
        if (c->HasComponent<NameComponent>(entity))
            label = std::format("{} (e{})", c->GetComponent<NameComponent>(entity).name, std::to_string(entity));
            
        if (ImGui::Button(label.c_str()))
            selectedEntity = entity == selectedEntity ? 0 : entity;
        if (ImGui::BeginPopupContextItem())
        {
            if (ImGui::Button("Delete entity"))
                EngineContext->ActiveScene->RemoveEntityFromScene(entity);
            
            ImGui::EndPopup();
        }
        
        if (entity != selectedEntity)
            continue;
        
        ImGui::Indent();
        
        if (ImGui::BeginCombo("Add component", "---"))
        {
            if (ImGui::Selectable(Component::GetComponentName<NameComponent>().c_str()))
                c->AddComponent<NameComponent>(selectedEntity);
            
            if (ImGui::Selectable(Component::GetComponentName<TransformComponent>().c_str()))
                c->AddComponent<TransformComponent>(selectedEntity);
            
            if (ImGui::Selectable(Component::GetComponentName<NewMeshComponent>().c_str()))
                c->AddComponent<NewMeshComponent>(selectedEntity);
            
            if (ImGui::Selectable(Component::GetComponentName<CameraComponent>().c_str()))
                c->AddComponent<CameraComponent>(selectedEntity);
            
            if (ImGui::Selectable(Component::GetComponentName<CameraMovementComponent>().c_str()))
                c->AddComponent<CameraMovementComponent>(selectedEntity);
            
            if (ImGui::Selectable(Component::GetComponentName<PlayerMovementComponent>().c_str()))
                c->AddComponent<PlayerMovementComponent>(selectedEntity);
            
            ImGui::EndCombo();
        }
        
        Component::AttemptDrawComponentGUI<NameComponent>(entity);
        Component::AttemptDrawComponentGUI<TransformComponent>(entity);
        Component::AttemptDrawComponentGUI<NewMeshComponent>(entity);
        Component::AttemptDrawComponentGUI<CameraComponent>(entity);
        Component::AttemptDrawComponentGUI<CameraMovementComponent>(entity);
        Component::AttemptDrawComponentGUI<PlayerMovementComponent>(entity);
        
        ImGui::Unindent();
        // if (c->HasComponent<TransformComponent>(entity))
        // {
        //     TransformComponent& trans = c->GetComponent<TransformComponent>(entity);
        //     // if constexpr (requires {trans.OnImGui();})
        // }
    }
    
    ImGui::End();
}

void EngineUI::Draw()
{
    menuBar->Draw();
    if (showMaterialWindow)
        materialWindow->Draw();
    
    DrawHierarchy();
}
