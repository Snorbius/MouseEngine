#pragma once

class BaseSystem
{
public:
    BaseSystem();
    
public:
    virtual void Process(float deltaTime) = 0;
};
