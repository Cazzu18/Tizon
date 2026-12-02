#pragma once
#include <iostream>
#include <vulkan/vulkan_raii.hpp>

class RenderPassManager;
class CullingSystem;

class Renderer {
    private:
        vk::raii::Device device = nullptr;
        vk::Queue graphicsQueue;
        vk::raii::CommandPool commandPool = nullptr;

        RenderPassManager renderPassManager;
        CullingSystem cullingSystem;

        //Current frame resources
        vk::raii::CommandBuffer commandBuffer = nullptr;
        vk::raii::Fence fence = nullptr;
        vk::raii::Semaphore imageAvailableSemaphore = nullptr;
        vk::raii::Semaphore renderFinishedSemaphore = nullptr;

    public:
        Renderer(vk::raii::Device& dev, vk::Queue queue);
        void SetCamera(Camera* camera){cullingSystem.SetCamera(camera);}
        void Render(const std::vector<Entity*>& entities);
    private:
        void SetupRenderPasses();
};