#pragma once

#define USE_NAIVE_LOADER true
#include <string>

class BaseMesh;

class MeshLoader
{
private:
    static BaseMesh* LoadMeshNaiveLoader(const std::string& meshPath, BaseMesh* meshToModify);
    static BaseMesh* LoadMeshExternalLoader(const std::string& meshPath, BaseMesh* meshToModify);

public:
    /**
     * Creates a BaseMesh from a mesh file. Make sure this is what you want to use, consider taking a look at 
     * AssetManager::LoadMesh instead.
     * @param meshPath The path to the mesh file.
     * @param meshToModify An optional mesh to send in to be modified. Leaving it as null will create a new mesh.
     * @return The newly created mesh.
     */
    static BaseMesh* LoadMesh(const std::string& meshPath, BaseMesh* meshToModify = nullptr);
};
