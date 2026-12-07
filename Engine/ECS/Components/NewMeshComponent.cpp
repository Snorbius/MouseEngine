#include "NewMeshComponent.h"

#include "../../BaseMesh.h"

std::string NewMeshComponent::FetchSaveInfo()
{
    return std::format("{}, {}",
        mesh->meshPath, material->resourcePath);
}

void NewMeshComponent::OnImGui()
{
    std::vector<std::string> meshes = EngineContext->Assets->FetchAvailableMeshes();
    std::vector<std::string> materials = Material::GetAvailableMaterials();
    
    int selectedMeshIndex = -1;
    int selectedMaterialIndex = -1;
    for (int i = 0; i < meshes.size() && mesh != nullptr; ++i)
    {
        if (meshes[i] == mesh->meshObj)
        {
            selectedMeshIndex = i;
            break;
        }
    }
    
    for (int i = 0; i < materials.size() && material != nullptr; ++i)
    {
        if (materials[i] == material->resourcePath)
        {
            selectedMaterialIndex = i;
            break;
        }
    }
    
    if (ImGui::BeginCombo("Mesh", (selectedMeshIndex >= 0 ? meshes[selectedMeshIndex] : "none").c_str()))
    {
        for (int i = 0; i < meshes.size(); ++i)
        {
            const bool selected = i == selectedMeshIndex;
            if (ImGui::Selectable(meshes[i].c_str(), selected))
                mesh = EngineContext->Assets->LoadMesh(meshes[i]);
        }
        ImGui::EndCombo();
    }
    
    std::string preview = "none";
    if (selectedMaterialIndex >= 0)
    {
        preview = materials[selectedMaterialIndex];
        preview = preview.substr(preview.find_last_of('/') + 1);
    }
    
    if (ImGui::Button("R"))
    {
        material = defaultMaterial;   
    } 
    ImGui::SameLine();
    if (ImGui::BeginCombo("Material", preview.c_str()))
    {
        for (int i = 0; i < materials.size(); ++i)
        {
            const bool selected = i == selectedMaterialIndex;
            const std::string name = materials[i].substr(materials[i].find_last_of('/') + 1);
            if (ImGui::Selectable(name.c_str(), selected))
                material = Material::LoadResource<Material>(materials[i]);
        }
        ImGui::EndCombo();
    }
}
