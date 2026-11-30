#include "PlayerSystem.h"

#include <vector>

#include "../CameraMovementComponent.h"
#include "../PlayerMovementComponent.h"


void PlayerSystem::Process(float deltaTime)
{
    std::vector<PlayerMovementComponent> playerComps = MouseEngineContext::GetInstance()->Components->GetAllComponentsOfType<PlayerMovementComponent>();
    std::vector<CameraMovementComponent> cameraMoveComps = MouseEngineContext::GetInstance()->Components->GetAllComponentsOfType<CameraMovementComponent>();

    for (PlayerMovementComponent& playerComp : playerComps)
        playerComp.Process(deltaTime);
    
    for (CameraMovementComponent& cameraComp : cameraMoveComps)
        cameraComp.Process(deltaTime);
}
