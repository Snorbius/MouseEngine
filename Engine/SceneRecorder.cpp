#include "SceneRecorder.h"

#include <filesystem>
#include <format>
#include <fstream>

SceneRecorder::SceneRecorder()
{
    MouseEngineContext::GetInstance()->Input->RegisterInputFunction(GLFW_KEY_F10, PRESSED, [this](float _)
    {
        if (isRecording)
            StopRecording();
        else
            StartRecording();
    });
}

void SceneRecorder::InputCallback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    lastInputs.emplace_back(key, action);
}

void SceneRecorder::Process(float deltaTime)
{
    if (!isRecording)
        return;
    
    if (lastDeltaTime != 0.0f)
        frames.emplace_back(lastDeltaTime, lastInputs);

    lastDeltaTime = deltaTime;
    lastInputs.clear();
}

void SceneRecorder::StartRecording()
{
    isRecording = true;
    print_debug_line("Started recording!!!");
}

void SceneRecorder::StopRecording()
{
    isRecording = false;
    print_debug_line(std::format("Stopped recording that lasted {} frames.", frames.size()));
    
    if (!std::filesystem::exists(RECORDINGS_DIRECTORY))
    {
        if (!std::filesystem::create_directory(RECORDINGS_DIRECTORY))
        {
            print_error("Could not access/create recordings directory. Recording could not be saved.");
            frames.clear();
            return;
        }
    }
    
    std::string timestamp = std::format("_{:%Y_%m_%d_%H_%M_%S}", std::chrono::system_clock::now());
    
    std::string filename = std::format("{}/Recording{}.rec", RECORDINGS_DIRECTORY, timestamp);
    
    std::ofstream file(filename);
    
    if (!file.is_open())
    {
        print_warning(std::format("Could not create file at \"{}\", could not open file.", filename));
        file.close();
        frames.clear();
        return;
    }

    for (RecordedFrame& frame : frames)
        file << frame.toString() + "\n";
    
    file.close();
    
    frames.clear();
}
