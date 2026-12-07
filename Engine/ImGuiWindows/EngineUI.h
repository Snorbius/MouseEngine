#pragma once
#include "EngineMenuBar.h"
#include "MaterialCreator.h"
#include "../ECS/EntityManager.h"
// #include "../MouseEngineContext.h"
// #include "../ECS/ComponentManager.h"
// #include "../ECS/Components/Component.h"

class MouseEngineContext;

class EngineUI
{
public:
    EngineUI();
    ~EngineUI();
    
private:
    MouseEngineContext* EngineContext;
    EngineMenuBar* menuBar;
    MaterialCreator* materialWindow;
    
    Entity selectedEntity = 0;
    bool onlySceneEntities = true;
    
    void DrawHierarchy();
    
public:
    bool showMaterialWindow = false;
    
    void Draw();
};