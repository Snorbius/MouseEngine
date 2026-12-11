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

std::vector<std::string> SceneRecorder::FetchAvailableRecordings(bool forceRefresh)
{
    static std::vector<std::string> result;
    
    if (!forceRefresh && !result.empty())
        return result;
    
    if (!std::filesystem::exists(RECORDINGS_DIRECTORY))
        return result;
    
    result.clear();
    
    const std::filesystem::path sceneDirectory(RECORDINGS_DIRECTORY);

    for (auto const& entry : std::filesystem::directory_iterator(sceneDirectory))
    {
        std::string path = entry.path().string();
        std::ranges::replace(path, '\\', '/');
        result.push_back(path);
    }

    return result;
}

std::vector<RecordedFrame> SceneRecorder::FetchRecording(const std::string& path)
{
    if (!std::filesystem::exists(path))
        return {};
    
    std::fstream file(path);
            
    if (!file.is_open())
    {
        print_warning(std::format("Could not open file located at: {}", path));
        return {};
    }
    
    std::vector<RecordedFrame> result;
        
    std::string line;
    while (std::getline(file, line))
    {
        float deltaTime = 0.0f;
        
        int key, action;
        
        std::stringstream s(line);
        
        s >> deltaTime;
        
        std::vector<std::pair<int, int>> input;
        do
        {
            key = -1;
            action = -1;
            s >> key >> action;
            if (key != -1 && action != -1)
                input.emplace_back(key, action);
        }
        while (key != -1 && action != -1);
        
        result.emplace(result.begin(), deltaTime, input);
    }
    
    return result;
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
    FetchAvailableRecordings(true);
    
    frames.clear();
}
