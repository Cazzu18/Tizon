#pragma once
#include <unordered_map>
#include <vulkan/vulkan_raii.hpp>
#include <functional>


//TODO: Extend for frames?

/*
    A rendergraph is a higher-level abstraction that represents the entire rendering process as a directed acyclic graph (DAG), where nodes are render passes and edges represent dependencies between them. 
    This approach offers several advantages over traditional render pass management:

    What is a Rendergraph?
        A rendergraph is a data structure that:

            Describes Resources: Tracks all resources (textures, buffers) used in rendering.
            Defines Operations: Specifies what operations (render passes) will be performed.
            Manages Dependencies: Automatically determines the dependencies between operations.
            Handles Synchronization: Automatically inserts necessary synchronization primitives.
            Optimizes Memory: Can perform memory aliasing and other optimizations.

    The following is an ARCHITECTURAL PATTERN. The engine issues its render passses directly, witohut going through a rendergraph abstraction

    The data structure architecture reflects the core philosophy of rendergraphs: treating rendering as a series of transformations on resources rather than imperative GPU commands. 
    The Resource structure encapsulates everything needed to create and manage GPU resources, while the Pass structure defines rendering operations in terms of their resource dependencies rather than their implementation details.

    This approach enables powerful optimizations like automatic memory aliasing (where multiple resources share the same memory if their lifetimes don’t overlap) and optimal resource layout transitions. 
    The separation between resource description and actual GPU objects allows the rendergraph to make informed decisions about resource management during the compilation phase.

    Dynamic rendering is a modern Vulkan feature that simplifies the rendering process and works particularly well with rendergraphs
    Dynamic rendering offers several advantages over traditional render passes:
        Simplified API: No need to create and manage VkRenderPass and VkFramebuffer objects, reducing code complexity.
        More Flexible Rendering: Easier to change render targets and attachment formats at runtime.
        Improved Compatibility: Works better with modern rendering techniques that don’t fit well into the traditional render pass model.
        Reduced State Management: Fewer objects to track and synchronize.
        Easier Debugging: Simpler rendering code is easier to debug and maintain.

    When combined with rendergraphs, dynamic rendering becomes even more powerful. 
    The rendergraph handles the resource dependencies and synchronization, while dynamic rendering simplifies the actual rendering process. This combination provides both flexibility and performance.

    Deferred rendering represents a sophisticated rendering technique that separates geometry processing from lighting calculations, enabling efficient handling of complex lighting scenarios.
*/

//a comprehensive rendergraph IMPLEMENTATION for AUTOMATED dependency management
class Rendergraph{
    private:
        //Resource description and management structure
        //Represents Image resource during rendering(textures)
        struct Resource {
            std::string name; //human-readable identifier
            vk::Format format; //Pixel format(RGBA, Depth24Stencil8, etc)
            vk::Extent2D extent; //Dimensions in pixels for 2D resources
            vk::ImageUsageFlags usage; //How this will be used (color attachment, texture, etc)
            vk::ImageLayout initialLayout; //expected layout when frame begins
            vk::ImageLayout finalLayout; // required layout when the frame ends


            //Actual GPU resources - populated during compilation
            vk::raii::Image image = nullptr; //GPU image object
            vk::raii::DeviceMemory memory = nullptr; //Backing memory allocation
            vk::raii::ImageView view = nullptr; //shader accessible view of the image
        };

        //Render pass representation within the graph structure
        //Each pass represents a distinct rendering operation with defined inputs and outputs
        struct Pass {
            std::string name;
            std::vector<std::string> inputs; //Resources this pass reads from (dependencies)
            std::vector<std::string> outputs; //Resources this pass writes to (products)
            std::function<void(vk::raii::CommandBuffer&)> executeFunc; //rendering code
        };

        //Core data storage for the rendergraph system
        std::unordered_map<std::string, Resource> resources; //all resources referenced in the graph
        std::vector<Pass> passes; //all rendering passes in definition order
        std::vector<std::size_t> executionOrder; //computed optimal execution sequence

        //automatic synchronization management
        //These objects ensure correct GPU execution order witohut manual barriers
        std::vector<vk::raii::Semaphore> semaphores;
        std::vector<std::pair<std::size_t, std::size_t>> semaphoreSignalWaitPairs; //(signaling pass, waiting pass)

        vk::raii::Device& device; //Vulkan Device for resource creation

    public:
        explicit Rendergraph(vk::raii::Device& dev) : device(dev) {}
        void AddResource(const std::string& name, vk::Format format, vk::Extent2D extent, vk::ImageUsageFlags usage, vk::ImageLayout initialLayout, vk::ImageLayout finalLayout);
        void AddPass(const std::string& name, const std::vector<std::string>& inputs, std::vector<std::string>& outputs, std::function<void(vk::raii::CommandBuffer&)>  executeFunc);
        void Compile();

        //Resource access interface for retrieving compiled resources
        Resource* GetResource(const std::string& name);
        void Execute(vk::raii::CommandBuffer& commandBuffer, vk::Queue queue);

    private:
        uint32_t FindMemoryType(uint32_t typeFilter, vk::MemoryPropertyFlags properties);
        //TODO: reintroduced mip levels(see Window.cpp)
        void TransitionImageLayout(vk::raii::CommandBuffer &commandBuffer, const vk::raii::Image& image, vk::ImageLayout oldLayout, vk::ImageLayout newLayout);
        void RenderFrame(vk::raii::Device& device, vk::Queue graphicsQueue, vk::Queue presentQueue);
        void SetupDeferredRenderer(Rendergraph& graph, uint32_t width, uint32_t height);
};