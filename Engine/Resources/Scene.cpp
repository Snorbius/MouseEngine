#include "Scene.h"
#include "../ECS/ComponentManager.h"
#include "../ECS/EntityManager.h"
#include "../ECS/Components/CameraComponent.h"
#include "../ECS/Components/CameraMovementComponent.h"
#include "../ECS/Components/NameComponent.h"
#include "../ECS/Components/NewMeshComponent.h"
#include "../ECS/Components/PlayerMovementComponent.h"
#include "../ECS/Components/TransformComponent.h"

Scene::~Scene()
{
#if AUTO_SAVE_ON_CLOSE
    SaveScene();
#endif
    
    EntityManager* e = MouseEngineContext::GetInstance()->Entities;
    
    for (Entity entity : sceneEntities)
        e->RemoveEntity(entity);
}

std::vector<std::string> Scene::GetComponentParameters(std::string line)
{
    size_t startIndex = line.find('(') + 1;
    size_t endIndex = line.find(',', startIndex + 1);
    
    if (endIndex == std::string::npos)
        endIndex = line.find(')', startIndex + 1);
                
    std::vector<std::string> params;
                
    while (endIndex != std::string::npos)
    {
        std::string result = line.substr(startIndex, endIndex - startIndex);
        startIndex = endIndex + 1;
        endIndex = line.find(',', startIndex + 1);
        if (endIndex == std::string::npos)
            endIndex = line.find(')', startIndex + 1);
                    
        if (result.empty())
            continue;
                    
        result = result.substr(result.find_first_not_of(' '));
                    
        params.push_back(result);
    }
    return params;
}

void Scene::LoadEntities()
{
    if (!std::filesystem::exists(resourcePath))
    {
        print_line(std::format("Could not find specified file: {}", resourcePath));
        return;
    }
        
    std::fstream file(resourcePath);
            
    if (!file.is_open())
    {
        print_warning(std::format("Could not open file located at: {}", resourcePath));
        return;
    }
        
    EntityManager* e = MouseEngineContext::GetInstance()->Entities;
    
    for (Entity entity : sceneEntities)
        e->RemoveEntity(entity);
    sceneEntities.clear();
    
    std::string line;
    Entity currentEntity = 0;
    bool componentMode = false;
    
    ComponentManager* c = MouseEngineContext::GetInstance()->Components;
    
    while (std::getline(file, line))
    {
        if (line == "[Entity]")
        {
            currentEntity = MouseEngineContext::GetInstance()->Entities->CreateEntity();
            componentMode = true;
            continue;
        }
        
        if (line.empty() && componentMode)
        {
            componentMode = false;
            if (currentEntity != 0)
                sceneEntities.push_back(currentEntity);
            continue;
        }
        
        if (componentMode)
        {
            if (line.starts_with(Component::GetComponentName<TransformComponent>()))
            {
                std::vector<std::string> params = GetComponentParameters(line);
                
                glm::vec3 pos, rot, scale;
                pos.x = std::stof(params[0]);
                pos.y = std::stof(params[1]);
                pos.z = std::stof(params[2]);
                rot.x = std::stof(params[3]);
                rot.y = std::stof(params[4]);
                rot.z = std::stof(params[5]);
                scale.x = std::stof(params[6]);
                scale.y = std::stof(params[7]);
                scale.z = std::stof(params[8]);
                
                TransformComponent transform(pos, rot, scale);
                c->AddComponent(currentEntity, transform);
            }
            
            if (line.starts_with(Component::GetComponentName<NewMeshComponent>()))
            {
                std::vector<std::string> params = GetComponentParameters(line);
                c->AddComponent(currentEntity, NewMeshComponent(
                   MouseEngineContext::GetInstance()->Assets->LoadMesh(params[0]), 
                   LoadResource<Material>(params[1])
                ));
            }
            
            if (line.starts_with(Component::GetComponentName<NameComponent>()))
                c->AddComponent(currentEntity, NameComponent(GetComponentParameters(line)[0]));
            
            if (line.starts_with(Component::GetComponentName<PlayerMovementComponent>()))
                c->AddComponent(currentEntity, PlayerMovementComponent(std::stof(GetComponentParameters(line)[0])));
            
            if (line.starts_with(Component::GetComponentName<CameraMovementComponent>()))
                c->AddComponent<CameraMovementComponent>(currentEntity);
            
            if (line.starts_with(Component::GetComponentName<CameraComponent>()))
                c->AddComponent<CameraComponent>(currentEntity);
        }
    }
    
    if (currentEntity != 0)
        sceneEntities.push_back(currentEntity);
    
    file.close();
}

void Scene::InitializeResource()
{
    sceneName = resourcePath.substr(resourcePath.find_last_of('/') + 1);
    sceneName = sceneName.substr(0, sceneName.find_last_of(".scene") - std::string(".scene").length() + 1);
    
    LoadEntities();
    
    values.clear();
}

void Scene::SaveToFile(std::string path)
{
    std::string fileEnding = GetResourceFileEnding();
    if (!path.ends_with("." + fileEnding))
        path += "." + fileEnding;

    std::ofstream saveFile(path);
    
    if (!saveFile.is_open())
    {
        print_warning(std::format("Could not create file at \"{}\", could not open file.", path));
        saveFile.close();
        return;
    }
    
    saveFile << GetResourceIdentifier() << "\n";

    ComponentManager* c = MouseEngineContext::GetInstance()->Components;
    
    for (Entity entity : sceneEntities)
    {
        saveFile << "\n[Entity]\n";
        
        if (c->HasComponent<NameComponent>(entity)) 
            saveFile << GetSerializedData<NameComponent>(entity);
        
        if (c->HasComponent<TransformComponent>(entity)) 
            saveFile << GetSerializedData<TransformComponent>(entity);
        
        if (c->HasComponent<NewMeshComponent>(entity)) 
            saveFile << GetSerializedData<NewMeshComponent>(entity);
        
        if (c->HasComponent<CameraComponent>(entity)) 
            saveFile << GetSerializedData<CameraComponent>(entity);
        
        if (c->HasComponent<CameraMovementComponent>(entity)) 
            saveFile << GetSerializedData<CameraMovementComponent>(entity);
        
        if (c->HasComponent<PlayerMovementComponent>(entity)) 
            saveFile << GetSerializedData<PlayerMovementComponent>(entity);
    }
    
    saveFile.close();
}

void Scene::SaveScene()
{
    SaveToFile(resourcePath);
}

void Scene::SaveSnapshot()
{
    if (!std::filesystem::exists(SCENE_SNAPSHOTS_FOLDER))
    {
        if (!std::filesystem::create_directory(SCENE_SNAPSHOTS_FOLDER))
        {
            print_warning(std::format("Could not find or create directory {}, unable to save snapshot", SCENE_SNAPSHOTS_FOLDER));
            return;
        }
    }
    
    std::string timestamp = std::format("_{:%Y_%m_%d_%H_%M_%S}", std::chrono::system_clock::now());
    
    std::string path = std::format("{}/{}", SCENE_SNAPSHOTS_FOLDER, sceneName + timestamp);
    SaveToFile(path);
}

Entity Scene::AddEntityToScene()
{
    return AddEntityToScene(MouseEngineContext::GetInstance()->Entities->CreateEntity());
}

Entity Scene::AddEntityToScene(Entity entity)
{
    sceneEntities.push_back(entity);
    return entity;
}

void Scene::RemoveEntityFromScene(Entity entity)
{
    auto index = std::ranges::find(sceneEntities, entity);
    if (index != sceneEntities.end())
        sceneEntities.erase(index);
    
    MouseEngineContext::GetInstance()->Entities->RemoveEntity(entity);
}

void Scene::LoadSnapshot(const std::string& path)
{
    std::string oldResourcePath = resourcePath;
    std::string oldSceneName = sceneName;
    
    resourcePath = path;
    InitializeResource();
    
    resourcePath = oldResourcePath;
    sceneName = oldSceneName;
}

std::string Scene::CreateScene(std::string name)
{
    std::string fullPath = std::format("{}/{}.scene", SCENE_FOLDER_PATH, name);
    
    if (std::filesystem::exists(fullPath))
    {
        print_warning(std::format("Scene with name {} already exists.", name));
        return CreateScene(name += "_copy");
    }
    
    std::ofstream file(fullPath);
    
    if (!file.is_open())
    {
        print_warning(std::format("Could not open file {}.", fullPath));
        return "";
    }
    
    file.close();
    
    return fullPath; // We only create the empty scene file here, no actual scene loading happens.
}
