#pragma once
#include <iostream>
#include<string>
#include "Resource.h"
#include <vulkan/vulkan_raii.hpp>

/*
The Vulkan texture pipeline requires four distinct GPU objects that work together to provide complete texture functionality. The vk::Image represents the actual pixel data storage on the GPU, while vk::DeviceMemory provides the backing memory allocation. 
The separation between image and memory allows for advanced memory management techniques like suballocation and memory pooling.

The vk::ImageView serves as the interface between shaders and the image data, defining how shaders interpret the pixel format, mipmap levels, and array layers. The vk::Sampler encapsulates filtering and addressing modes that control how the GPU interpolates between pixels and handles texture coordinates outside the [0,1] range. 
This separation of concerns allows the same image to be used with different sampling configurations simultaneously.

The loading pipeline follows a clear sequence that handles the complex transformation from file-based data to GPU resources. The file path construction assumes a standard naming convention that maps resource IDs to physical files, enabling consistent asset organization across the project. 
Using the KTX format provides several advantages including GPU-native format storage, mipmap support, and compression compatibility.

Error handling at each stage prevents partial loading states that could leave the resource in an inconsistent condition. If image data loading fails, the function returns immediately without creating GPU resources, ensuring that the Texture object remains in a clean, unloaded state. 
This approach prevents resource leaks and makes error recovery more predictable for calling code.

The temporary nature of the CPU-side image data reflects the typical texture loading workflow where pixel data is needed only long enough to upload to the GPU. 
Once the GPU resources are created and populated, the CPU copy can be safely discarded, reducing memory pressure and preventing unnecessary data duplication.

*/

class Texture : public Resource {
    private:
        //Core Vulkan GPU resources for texture representation
        vk::Image image; //GPU image object containing pixel data
        vk::DeviceMemory memory; //GPU memory allocation backing the image
        vk::DeviceSize offset; //OFFSET WITHIN the memory allocation for this texture
        vk::ImageView imageView; //Shader-accessible view into the image
        vk::Sampler sampler; //Sampling configuration (filtering, wrapping, etc)

        //Texture metadata for validation and debug
        int width = 0; //in pixels
        int height = 0;
        int channels = 0;

    public:
        explicit Texture(const std::string& id) : Resource(id) {}

        ~Texture() override;

        //TODO: might be doLoad. See Resource.h
        bool Load() override;

        /*
            The cleanup sequence follows Vulkan’s object dependency requirements, where objects must be destroyed in reverse order of their creation to avoid validation errors and potential driver crashes. 
            The sampler and image view depend on the image, so they must be destroyed first. The memory allocation is released last since it backs the image object.
        */
        void Unload();

        //public interface for accessing Vulkan resources safely
        vk::Image GetImage() const {return image;}
        vk::ImageView GetImageView() const {return imageView;}
        vk::Sampler GetSampler() const {return sampler;}

    private:
        unsigned char* LoadImageData(const std::string& filePath, int* width, int* height, int* channels);
        void FreeImageData(unsigned char* data);
        void CreateVulkanImage(unsigned char* data, int width, int height, int channels);
        vk::Device GetDevice();
};