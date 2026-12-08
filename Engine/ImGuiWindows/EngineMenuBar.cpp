#include "EngineMenuBar.h"

#include <filesystem>
#include <fstream>

#include "EngineUI.h"
#include "imgui.h"
#include "../MouseEngineContext.h"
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
    const std::filesystem::path sceneDirectory("Engine/Content/Scenes");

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
    }
    
    ImGui::EndMainMenuBar();
}
