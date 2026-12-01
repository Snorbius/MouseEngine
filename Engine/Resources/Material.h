#pragma once
#include "Resource.h"

#define MATERIAL_PATH "Engine/Content/Materials"

class Texture;
class Shader;

class Material: public Resource
{
private:
    static Material* fallbackMaterial;
    // static std::vector<std::string> availableMaterials;
    
public:
    Shader* shader;
    Texture* texture;
    
    std::string GetResourceIdentifier() override { return "Material"; }
    std::string GetResourceFileEnding() override { return "material"; }
    
    void InitializeResource() override;
    
    void Use();
    
    static Material* GetFallbackMaterial();
    static void CleanUp();
    static std::vector<std::string> GetAvailableMaterials(bool force = false);
};
