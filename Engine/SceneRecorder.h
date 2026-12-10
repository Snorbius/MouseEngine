#pragma once
#include <format>
#include <vector>

#include "ECS/Components/Systems/BaseSystem.h"
#include "InputManager.h"

#define RECORDINGS_DIRECTORY "Engine/Recordings"

struct RecordedFrame
{
    float deltaTime;
    std::vector<std::pair<int, int>> inputs;
    
    std::string toString()
    {
        std::string result;
        result += std::to_string(deltaTime);
        for (std::pair<int, int>& input : inputs)
            result += std::format(" {} {}", input.first, input.second);
    
        return result;
    }
};

class SceneRecorder: public BaseSystem
{
public:
    SceneRecorder();
    
private:
    float lastDeltaTime = 0.0f;
    std::vector<std::pair<int, int>> lastInputs;
    std::vector<RecordedFrame> frames;
    
public:
    bool isRecording = false;
    
    void Process(float deltaTime) override;
    
    void StartRecording();
    void StopRecording();
    void InputCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
};
