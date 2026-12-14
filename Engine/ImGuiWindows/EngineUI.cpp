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
    
    ComponentManager* c = EngineContext->Components;

    ImGui::Checkbox("Display only scene entities", &onlySceneEntities);
    
    std::vector<Entity> sceneEntities = EngineContext->ActiveScene->GetSceneEntities();
    std::vector<Entity> entities = onlySceneEntities ? 
                                    sceneEntities : 
                                    EngineContext->Entities->GetAllEntities();
    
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
            bool disabled = std::ranges::find(sceneEntities, entity) == sceneEntities.end();
            if (disabled)
                ImGui::BeginDisabled();
            
            if (ImGui::Button("Delete entity"))
            {
                EngineContext->ActiveScene->RemoveEntityFromScene(entity);
                selectedEntity = 0;
            }
            
            if (disabled)
                ImGui::EndDisabled();
            
            ImGui::EndPopup();
        }
    }
    
    ImGui::End();
}

void EngineUI::DrawInspector()
{
    ImGui::Begin("Inspector");
    
    if (selectedEntity == 0)
    {
        ImGui::TextDisabled("No entity selected!");
        
        ImGui::End();
        return;
    }
    
    
    ComponentManager* c = MouseEngineContext::GetInstance()->Components;
    
    std::string label = c->HasComponent<NameComponent>(selectedEntity) 
                            ? c->GetComponent<NameComponent>(selectedEntity).name 
                            : std::format("Entity {}", std::to_string(selectedEntity));
    ImGui::Text(label.c_str());
    
    ImGui::Indent();
    
    Component::AttemptDrawComponentGUI<NameComponent>(selectedEntity);
    Component::AttemptDrawComponentGUI<TransformComponent>(selectedEntity);
    Component::AttemptDrawComponentGUI<NewMeshComponent>(selectedEntity);
    Component::AttemptDrawComponentGUI<CameraComponent>(selectedEntity);
    Component::AttemptDrawComponentGUI<CameraMovementComponent>(selectedEntity);
    Component::AttemptDrawComponentGUI<PlayerMovementComponent>(selectedEntity);
    
    if (ImGui::BeginCombo("Add component", "---"))
    {
        if (!c->HasComponent<NameComponent>(selectedEntity) && ImGui::Selectable(Component::GetComponentName<NameComponent>().c_str()))
            c->AddComponent<NameComponent>(selectedEntity);
            
        if (!c->HasComponent<TransformComponent>(selectedEntity) && ImGui::Selectable(Component::GetComponentName<TransformComponent>().c_str()))
            c->AddComponent<TransformComponent>(selectedEntity);
            
        if (!c->HasComponent<NewMeshComponent>(selectedEntity) && ImGui::Selectable(Component::GetComponentName<NewMeshComponent>().c_str()))
            c->AddComponent<NewMeshComponent>(selectedEntity);
            
        if (!c->HasComponent<CameraComponent>(selectedEntity) && ImGui::Selectable(Component::GetComponentName<CameraComponent>().c_str()))
            c->AddComponent<CameraComponent>(selectedEntity);
            
        if (!c->HasComponent<CameraMovementComponent>(selectedEntity) && ImGui::Selectable(Component::GetComponentName<CameraMovementComponent>().c_str()))
            c->AddComponent<CameraMovementComponent>(selectedEntity);
            
        if (!c->HasComponent<PlayerMovementComponent>(selectedEntity) && ImGui::Selectable(Component::GetComponentName<PlayerMovementComponent>().c_str()))
            c->AddComponent<PlayerMovementComponent>(selectedEntity);
            
        ImGui::EndCombo();
    }
        
    ImGui::Unindent();
    
    ImGui::End();
}

void EngineUI::Draw()
{
    menuBar->Draw();
    if (showMaterialWindow)
        materialWindow->Draw();
    
    DrawHierarchy();
    DrawInspector();
}
