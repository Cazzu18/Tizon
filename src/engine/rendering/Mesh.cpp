#include "Mesh.h"
#include "Vertex.h" //TODO
#include "Resource.h"
#include <vulkan/vulkan_raii.hpp>

#include <iostream>
#include <string>
#include <vector>


Mesh::~Mesh() override {
    Unload(); //ensuring GPU resources are clean up
}

        
bool Mesh::Load() override {
    //Step 2a: Construct file path using standardized naming convention
    std::string filePath = "models/" + GetId() + ".gltf";

    //Step 2b: Parse geometrix data from file format into CPU-accessible structs
    std::vector<Vertex> vertices; //temporary CPU storage for vertex attributes
    std::vector<uint32_t> indices; //temporary CPU storage for triangle indices

    if(!LoadMeshData(filepath, vertices, indices)){
        return false; //Failed to parse
    }

    //Step 2c: Transforming CPU data into OPTIMIZED GPU buffer resources
    CreateVertexBuffer(vertices); //uploading vertex attributes to GPU
    CreateIndexBuffer(indices); //uploading triangle connectivity to GPU

    //Step 2d: Cache metadata for efficient rendering operations
    vertexCount = static_cast<uint32_t>(vertices.size());
    indexCount = static_cast<uint32_t>(indices.size());

    return Resource::Load(); //mark resource successfully loaded

}

//if using vk::Device raither than vk::rai
void Mesh::Unload() override {
    if(IsLoaded()){

        //Phase 3a: Obtaine device handle for resource destruction
        vk::Device device = GetDevice();

        //Phase 3b: Destroy buffers and free GPU memory in proper sequence
        //index resources clean up first to maintain clear depencdency order
        device.destroyBuffer(indexBuffer);
        device.freeMemory(indexBufferMemory);

        //Vertex resources clean up second
        device.destroyBuffer(vertexBuffer);
        device.freeMemory(vertexBufferMemory);

        //Phase 3c: Update base class state to reflect unloaded condition
        Resource::Unload();

    }
}

bool Mesh::LoadMeshData(const std::string& filePath, std::vector<Vertex>& vertices, std::vector<uint32_t>& indices) {
    // Implementation using tinygltf or similar library
    // This method handles the complex task of:
    // - Opening and validating the mesh file format
    // - Parsing vertex attributes (positions, normals, UVs, etc.)
    // - Extracting index data that defines triangle connectivity
    // - Converting from file format to engine-specific vertex structures
    // - Performing validation to ensure data integrity
    // ...
    return true; // Placeholder
}


void Mesh::CreateVertexBuffer(const std::vector<Vertex>& vertices) {
    // Implementation to create Vulkan buffer, allocate memory, and upload data
    // This involves several complex Vulkan operations:
    // - Calculating buffer size requirements based on vertex count and structure
    // - Creating buffer with appropriate usage flags (vertex buffer usage)
    // - Allocating GPU memory with optimal memory type selection
    // - Uploading data via staging buffer for efficient transfer
    // - Setting up memory barriers to ensure data availability
    // ...
}

void Mesh::CreateIndexBuffer(const std::vector<uint32_t>& indices){
    // Implementation to create Vulkan buffer, allocate memory, and upload data
    // Similar to vertex buffer creation but optimized for index data:
    // - Buffer creation with index buffer specific usage flags
    // - Memory allocation optimized for read-heavy access patterns
    // - Efficient data transfer using appropriate staging mechanisms
    // - Index format validation (16-bit vs 32-bit indices)
}

vk::Device Mesh::GetDevice(){
    // Get device from somewhere (e.g., singleton or parameter)
    // Production implementations typically use dependency injection or service locator patterns
    // to avoid tight coupling between resource classes and core engine systems
    // ...
    return vk::Device(); // Placeholder
}
