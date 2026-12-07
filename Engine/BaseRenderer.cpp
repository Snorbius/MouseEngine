#include "BaseRenderer.h"

#include "BaseMesh.h"
#include "ECS/ComponentManager.h"
#include "ECS/EntityManager.h"
#include "ECS/Components/NewMeshComponent.h"
#include "ECS/Components/TransformComponent.h"
#include "Resources/Material.h"

BaseRenderer::BaseRenderer()
{
    EngineContext = MouseEngineContext::GetInstance();
    entitiesToRender = EngineContext->Components->FilterEntities<NewMeshComponent, TransformComponent>(EngineContext->Entities->GetAllEntities());
    EngineContext->Components->RegisterAddCallback([this](Entity entity){ OnEntityComponentAdded(entity); });
    EngineContext->Components->RegisterRemoveCallback([this](Entity entity){ OnEntityComponentRemoved(entity); });
}

void BaseRenderer::OnEntityComponentAdded(Entity entity)
{
    if (std::ranges::find(entitiesToRender, entity) != entitiesToRender.end())
        return;
    
    ComponentManager* c = EngineContext->Components;
    bool hasMesh = c->HasComponent<NewMeshComponent>(entity);
    bool hasTransform = c->HasComponent<TransformComponent>(entity);
    if (hasMesh && hasTransform)
        entitiesToRender.push_back(entity);
}

void BaseRenderer::OnEntityComponentRemoved(Entity entity)
{
    ComponentManager* c = EngineContext->Components;
    auto index = std::ranges::find(entitiesToRender, entity);
    if (index != entitiesToRender.end() &&
        (!c->HasComponent<NewMeshComponent>(entity) || 
        !c->HasComponent<TransformComponent>(entity)))
    {
        entitiesToRender.erase(index);
    }
}

void BaseRenderer::ClearScreen()
{
    glClearColor(clearColor.r, clearColor.g, clearColor.b, clearColor.a);
    glClear(GL_COLOR_BUFFER_BIT);
    glClear(GL_DEPTH_BUFFER_BIT);
}

void BaseRenderer::RenderScreen(const glm::mat4& view, const glm::mat4& projection)
{
    ClearScreen();
    
    for (Shader* element : EngineContext->Assets->GetAllLoadedShaders())
    {
        element->SetUniform("u_view", view);
        element->SetUniform("u_projection", projection);
    }
    
    RenderComponents(view, projection);
}

void BaseRenderer::SetClearColor(glm::vec4 color)
{
    clearColor = color;
}

void BaseRenderer::SetViewportDimensions(int x, int y, int width, int height)
{
    viewport.x = x;
    viewport.y = y;
    viewport.z = width;
    viewport.w = height;
    
    glViewport(x, y, width, height);
    glScissor(x, y, width, height);
}

void BaseRenderer::ClearEntireScreen()
{
    glDisable(GL_SCISSOR_TEST);
    ClearScreen();
    glEnable(GL_SCISSOR_TEST);
}

void BaseRenderer::RenderComponents(const glm::mat4& view, const glm::mat4& projection)
{
    for (Shader*& shader : EngineContext->Assets->GetAllLoadedShaders())
    {
        shader->SetUniform("u_view", view);
        shader->SetUniform("u_projection", projection);
    }
    
    for (Entity entity : entitiesToRender)
    {
        TransformComponent& transform = EngineContext->Components->GetComponent<TransformComponent>(entity);
        NewMeshComponent& mesh = EngineContext->Components->GetComponent<NewMeshComponent>(entity);
        Material* material = mesh.material;
        
        material->Use();
        material->shader->SetUniform("u_transform", transform.GetTransformMatrix());
        if (mesh.mesh != nullptr)
            mesh.mesh->Render(material->shader);
    }
}
