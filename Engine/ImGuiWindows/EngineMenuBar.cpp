#include "EngineMenuBar.h"

#include <filesystem>
#include <fstream>

#include "EngineUI.h"
#include "imgui.h"
#include "../MouseEngineContext.h"
#include "../SceneRecorder.h"
#include "../Resources/Scene.h"
#include "misc/cpp/imgui_stdlib.h"

EngineMenuBar::EngineMenuBar(EngineUI* root)
{
    this->root = root;
    
    FetchAvailableScenes();
}

void EngineMenuBar::FetchAvailableScenes()
{
    availableScenes.clear();
    availableSnapshots.clear();
    const std::filesystem::path sceneDirectory(SCENE_FOLDER_PATH);

    for (auto const& entry : std::filesystem::directory_iterator(sceneDirectory))
    {
        std::fstream file(entry.path());
            
        if (!file.is_open())
            continue;
        
        std::string line;
        std::string sceneName = entry.path().string();
        std::ranges::replace(sceneName, '\\', '/');
        while (std::getline(file, line))
        {
            if (line.starts_with("sceneName"))
            {
                size_t index = line.find(':');
                sceneName = line.substr(index + 1);
            }
        }
        
        availableScenes.emplace_back(sceneName, sceneName);
        
        file.close();
    }
    
    if (!std::filesystem::exists(SCENE_SNAPSHOTS_FOLDER))
        return;
    
    const std::filesystem::path snapshotDirectory(SCENE_SNAPSHOTS_FOLDER);

    for (auto const& entry : std::filesystem::directory_iterator(snapshotDirectory))
    {
        std::fstream file(entry.path());
            
        if (!file.is_open())
            continue;
        
        std::string line;
        std::string sceneName = entry.path().string();
        std::ranges::replace(sceneName, '\\', '/');
        while (std::getline(file, line))
        {
            if (line.starts_with("sceneName"))
            {
                size_t index = line.find(':');
                sceneName = line.substr(index + 1);
            }
        }
        
        availableSnapshots.emplace_back(sceneName);
        
        file.close();
    }
}

void EngineMenuBar::Draw()
{
    if (ImGui::BeginMainMenuBar())
    {
        if (ImGui::BeginMenu("Window"))
        {
            ImGui::MenuItem("Material", nullptr, &root->showMaterialWindow);
            
            ImGui::EndMenu();
        }
        
        if (ImGui::BeginMenu("Scene"))
        {
            if (ImGui::MenuItem("Save Current Scene"))
                MouseEngineContext::GetInstance()->ActiveScene->SaveScene();
            if (ImGui::BeginMenu("Change Scene"))
            {
                
                if (ImGui::BeginMenu("New Scene..."))
                {
                    static std::string newSceneNameInput;
                    ImGui::InputTextWithHint("##", "Scene name...", &newSceneNameInput); ImGui::SameLine();
                    if (ImGui::Button("Create"))
                    {
                        std::string newScene = Scene::CreateScene(newSceneNameInput);
                        FetchAvailableScenes();
                        if (!newScene.empty())
                            MouseEngineContext::GetInstance()->LoadScene(newScene);
                    }
                    
                    ImGui::EndMenu();
                }
                
                for (std::pair<std::string, std::string>& scene : availableScenes)
                {
                    std::string name = scene.first.substr(scene.first.find_last_of('/') + 1);
                    if (ImGui::MenuItem(name.c_str()))
                    {
                        MouseEngineContext::GetInstance()->LoadScene(scene.second);
                    }
                }
                
                ImGui::EndMenu();
            }
            
            if (ImGui::BeginMenu("Snapshot"))
            {
                if (ImGui::MenuItem("Save Snapshot"))
                {
                    MouseEngineContext::GetInstance()->ActiveScene->SaveSnapshot();
                }
                
                if (ImGui::BeginMenu("Load Snapshot"))
                {
                    if (ImGui::MenuItem("Refresh"))
                    {
                        FetchAvailableScenes();
                    }
                    
                    for (const std::string& snapshot : availableSnapshots)
                    {
                        std::string name = snapshot.substr(snapshot.find_last_of('/') + 1);
                        if (ImGui::MenuItem(name.c_str()))
                        {
                            MouseEngineContext::GetInstance()->ActiveScene->LoadSnapshot(snapshot);
                        }
                    }
                    
                    if (ImGui::MenuItem("Clear snapshots"))
                    {
                        const std::filesystem::path snapshotDirectory(SCENE_SNAPSHOTS_FOLDER);

                        for (auto const& entry : std::filesystem::directory_iterator(snapshotDirectory))
                            std::filesystem::remove(entry);
                        
                        availableSnapshots.clear();
                    }
                    
                    ImGui::EndMenu();
                }
                
                ImGui::EndMenu();
            }
            
            ImGui::EndMenu();
        }
        
        if (ImGui::BeginMenu("Assets"))
        {
            if (ImGui::MenuItem("Reload textures"))
                MouseEngineContext::GetInstance()->Assets->ReloadTextures();
            
            if (ImGui::MenuItem("Reload meshes"))
                MouseEngineContext::GetInstance()->Assets->ReloadMeshes();
            
            if (ImGui::MenuItem("Reload shaders"))
                MouseEngineContext::GetInstance()->Assets->ReloadShaders();
            
            ImGui::EndMenu();
        }
        
        if (ImGui::BeginMenu("Recording"))
        {
            if (ImGui::BeginMenu("Replay Recording"))
            {
                std::vector<std::string> recordings = SceneRecorder::FetchAvailableRecordings();
                
                if (recordings.empty())
                {
                    ImGui::MenuItem("No available recordings :(");
                }
                else
                {
                    for (const std::string& recording : recordings)
                    {
                        std::string label = recording.substr(recording.find_last_of('/') + 1);
                        if (ImGui::MenuItem(label.c_str()))
                            MouseEngineContext::GetInstance()->StartRecordedPlayback(recording);
                    }
                }
                
                ImGui::EndMenu();
            }
            
            ImGui::EndMenu();
        }
    }
    
    ImGui::EndMainMenuBar();
}
