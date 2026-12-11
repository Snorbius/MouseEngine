#pragma once
#include <format>
#include <vector>

#include "ECS/Components/Systems/BaseSystem.h"
#include "InputManager.h"
#include "RecordedFrame.h"

#define RECORDINGS_DIRECTORY "Engine/Recordings"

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

    static std::vector<std::string> FetchAvailableRecordings(bool forceRefresh = false);
    static std::vector<RecordedFrame> FetchRecording(const std::string& path);
};
