#pragma once
#include <iostream>
#include <string>
#include <vector>
#include "Resource.h"
#include <vulkan/vulkan_raii.hpp>


class Vertex;
/*
    The mesh resource architecture separates vertex and index data into distinct GPU buffers, following modern graphics API best practices. Vertex buffers contain per-vertex attributes such as positions, normals, texture coordinates, and color information, while index buffers define how vertices connect to form triangles. 
    This separation enables efficient vertex reuse, where a single vertex can be referenced by multiple triangles, significantly reducing memory usage for typical 3D models.

    The count tracking serves dual purposes: it provides essential information for rendering calls that specify how many vertices or indices to process, and it enables validation and debugging by allowing systems to verify that buffer contents match expected data sizes.
*/

class Mesh : public Resource {
    private:
        //vertex data management - stores per-vertex arributes like position, normal, UV coordinates
        vk::Buffer vertexBuffer; //GPU buffer containing vertex attribute data
        vk::DeviceMemory vertexBufferMemory; //GPU memory backing vertex buffer
        vk::DeviceSize vertexBufferOffset; //Offset withing the memory allocation for vertex buffer
        uint32_t vertexCount = 0; //Number of vertices in this mesh

        //Index data management - defines triangle connectivity using vertex indices
        vk::Buffer indexBuffer;
        vk::DeviceMemory indexBufferMemory;
        vk::DeviceSize indexBufferOffset;
        uint32_t indexCount = 0; //number fo indices in this mesh(typically 3 per triangle)

    public:
        explicit Mesh(const std::string& id) : Resource(id) {}
        ~Mesh();

        /*
            The loading pipeline follows a structured approach that separates file parsing from GPU resource creation, enabling better error handling and code reusability. The choice of glTF format provides several advantages including industry-standard mesh representation, embedded material information, and support for advanced features like skeletal animations and morph targets.

            The temporary CPU-side storage approach enables validation and processing of geometric data before committing to GPU resources. This intermediate step allows for mesh optimization techniques such as vertex cache optimization, triangle strip generation, or level-of-detail processing that can significantly improve rendering performance.

            The metadata caching strategy stores frequently accessed information locally to avoid expensive GPU queries during rendering. These counts are essential for draw calls, where the GPU needs to know exactly how many vertices to process and how many triangles to render, making local storage much more efficient than querying the GPU buffers repeatedly.
        */
        bool Load();

        //if using vk::Device raither than vk::rai
        void Unload();

        //public interface for safe access to GPU resources and metadata
        vk::Buffer GetVertexBuffer() const { return vertexBuffer; }
        vk::Buffer GetIndexBuffer() const { return indexBuffer; }
        uint32_t GetVertexCount() const { return vertexCount; }
        uint32_t GetIndexCount() const { return indexCount; }

    private:
        bool LoadMeshData(const std::string& filePath, std::vector<Vertex>& vertices, std::vector<uint32_t>& indices);
        /*
            The buffer creation methods represent some of the most performance-critical code in the mesh resource system, as inefficient GPU memory management can significantly impact rendering performance. 
            Production implementations typically use staging buffers for data upload, implement memory pooling to reduce allocation overhead, and carefully select memory types based on GPU architecture characteristics.

        */
        void CreateVertexBuffer(const std::vector<Vertex>& vertices);
        void CreateIndexBuffer(const std::vector<uint32_t>& indices);
        vk::Device GetDevice();
};