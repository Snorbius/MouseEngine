#include "BaseSystem.h"

#include "../../../MouseEngineContext.h"

BaseSystem::BaseSystem()
{
    MouseEngineContext::GetInstance()->RegisterForProcess(this);
}
