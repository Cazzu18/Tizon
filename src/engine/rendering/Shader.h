#pragma once
#include "Resource.h"

class Shader : public Resource {
    private:
        vk::ShaderModule shaderModule;
        vk::ShaderStageFlagBits stage;
    public:
        Shader(const std::string& id, vk::ShaderStageFlagBits shaderStage) : Resource(id), stage(shaderStage) {}

        ~Shader() override;
        bool Load() override;
        void Unload() override;

        //Getters for Vulkan resources
        vk::ShaderModule GetShaderModule() const { return shaderModule; }
        vk::ShaderStageFlagBits GetStage() const { return stage; }

    private:
        bool ReadFile(const std::string& filePath, std::vector<char>& buffer);
        void CreateShaderModule(const std::vector<char>& code);
        vk::Device GetDevice();
};