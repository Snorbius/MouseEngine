#include "AssetManager.h"

#include "BaseMesh.h"
#include "MeshLoader.h"
#include "Texture.h"
#include "TimeManager.h"
#include "Resources/Material.h"
#include "Resources/Scene.h"

AssetManager::~AssetManager()
{
    auto tempMap = loadedResources;
    for (auto& [key, value] : tempMap) // Scenes need to be deleted first for proper saving
    {
        if (value == nullptr)
            continue;
        Scene* scene = dynamic_cast<Scene*>(value);
        if (scene != nullptr)
            delete loadedResources[key];
    }
    
    tempMap = loadedResources;
    for (auto& [key, value] : tempMap)
    {
        if (value != nullptr)
            delete loadedResources[key];
    }
    loadedResources.clear();
    
    for (const std::pair<const ShaderStruct, Shader*>& shader : loadedShaders)
        if (shader.second != nullptr)
            delete shader.second;
    loadedShaders.clear();

    for (std::pair<const std::string, BaseMesh*>& mesh : loadedMeshes)
        if (mesh.second != nullptr)
            delete mesh.second;
    loadedMeshes.clear();

    for (std::pair<const std::string, Texture*>& texture : loadedTextures)
        if (texture.second != nullptr)
            delete texture.second;
    loadedTextures.clear();

    // for (std::pair<const std::string, Resource*>& resource : loadedResources)
    //     if (resource.second != nullptr)
    //         delete resource.second;

    Material::CleanUp();
}

Resource* AssetManager::FetchResource(const std::string& filePath)
{
    return loadedResources.contains(filePath) ? loadedResources[filePath] : nullptr;
}

Shader* AssetManager::LoadShader(const ShaderStruct& shader, bool unique)
{
    if (!unique && loadedShaders.contains(shader))
        return loadedShaders[shader];
    
    Shader* newShader = new Shader(shader);
    if (!unique)
        loadedShaders[shader] = newShader;
    
    allShaders.emplace_back(newShader);
    
    return newShader;
}

void AssetManager::RegisterShader(Shader* shader)
{
    if (shader == nullptr)
        return;
    allShaders.push_back(shader);
}

BaseMesh* AssetManager::LoadMesh(std::string meshPath, bool unique)
{
    if (!meshPath.starts_with(MESH_FOLDER_PATH))
        meshPath = std::format("{}/{}", MESH_FOLDER_PATH, meshPath);
    
    if (!unique && loadedMeshes.contains(meshPath))
        return loadedMeshes[meshPath];
    
    BaseMesh* mesh = MeshLoader::LoadMesh(meshPath);
    if (!unique)
        loadedMeshes[meshPath] = mesh;
    
    mesh->meshPath = meshPath;
    mesh->meshObj = meshPath.substr(meshPath.find_last_of('/') + 1);
    
    return mesh;
}

Texture* AssetManager::LoadTexture(const std::string& texturePath, bool unique)
{
    if (!unique && loadedTextures.contains(texturePath))
        return loadedTextures[texturePath];
    
    Texture* texture = new Texture(texturePath);
    if (!unique)
        loadedTextures[texturePath] = texture;
    
    return texture;
}

std::vector<std::string> AssetManager::FetchAvailableMeshes()
{
    if (!availableMeshes.empty())
        return availableMeshes;
    
    if (!std::filesystem::exists(MESH_FOLDER_PATH))
        return {};
    
    const std::filesystem::path meshDirectory(MESH_FOLDER_PATH);

    for (auto const& entry : std::filesystem::directory_iterator(meshDirectory))
    {
        std::string name = entry.path().string();
        name = name.substr(name.find_last_of('\\') + 1);
        availableMeshes.push_back(name);
    }
    
    return availableMeshes;
}

void AssetManager::ReloadTextures()
{
    for (std::pair<const std::string, Texture*>& texture : loadedTextures)
        texture.second->ReloadTexture();
}

void AssetManager::ReloadMeshes()
{
    for (std::pair<const std::string, BaseMesh*>& mesh : loadedMeshes)
        mesh.second->ReloadMesh();
}

void AssetManager::ReloadShaders()
{
    for (std::pair<const ShaderStruct, Shader*>& shader : loadedShaders)
        shader.second->ReloadShader();
}

void AssetManager::Update()
{
    if (assetReloadCooldown <= 0.0f)
        return;
    
    float currentTime = MouseEngineContext::GetInstance()->Time->GetTotalElapsedTimef();
    if (currentTime - lastFullReload >= assetReloadCooldown)
    {
        lastFullReload = currentTime;
        ReloadMeshes();
        ReloadShaders();
        ReloadTextures();
    }
}
