#include "TimeManager.h"

#include <GLFW/glfw3.h>

void TimeManager::Update(float deltaTimeOverride)
{
    double current = glfwGetTime();
    deltaTime = deltaTimeOverride == 0.0f ? current - lastTime : deltaTimeOverride;
    lastTime = current;
    
    time += deltaTime;
}
