#pragma once
#include <map>
#include <vector>
#include <glm/vec4.hpp>
#include <glm/ext/matrix_float4x4.hpp>

#include "ECS/EntityManager.h"

class MouseEngineContext;
class Renderable;
class Material;

class BaseRenderer
{
public:
    BaseRenderer();
    
private:
    MouseEngineContext* EngineContext;
    
    std::vector<Entity> entitiesToRender;
    
    glm::vec4 clearColor = glm::vec4(1.0f, 0.9f, 1.0f, 1.0f);
    glm::ivec4 viewport;
    
    void OnEntityComponentAdded(Entity entity);
    void OnEntityComponentRemoved(Entity entity);
    
public:
    void ClearScreen();
    
    /**
     * Renders the screen.
     */
    void RenderScreen(const glm::mat4& view, const glm::mat4& projection);

    /**
     * Sets the color used when clearing the screen.
     * @param color The color.
     */
    void SetClearColor(glm::vec4 color);

    /**
     * Sets the viewport dimensions. This will also scissor using the same dimensions.
     * @param x The x position
     * @param y The y position
     * @param width The width
     * @param height The height
     */
    void SetViewportDimensions(int x, int y, int width, int height);

    /**
     * Clears the entire screen using the current clear color.
     * Scissor testing is temporarily disabled to achieve this.
     */
    void ClearEntireScreen();
    
    void RenderComponents(const glm::mat4& view, const glm::mat4& projection);
};
