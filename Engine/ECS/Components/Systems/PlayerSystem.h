#pragma once
#include "BaseSystem.h"

class PlayerSystem: public BaseSystem
{
public:
    void Process(float deltaTime) override;
};
