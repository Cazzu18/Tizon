#pragma once
#include <string>
#include <unordered_map>
#include "ResourceManager.h"
#include "ResourceHandle.h"

/* To update resources withoiut restarting the application during development */
class HotReloadResourceManager : public ResourceManager {
    private:
        std::unordered_map<std::string, std::filesystem::file_time_type> fileTimestamps;
        std::thread watcherThread;
        bool running = false;
    public:
        HotReloadResourceManager(){
            StartWatcher();
        }

        ~HotReloadResourceManager(){
            StopWatcher();
        }

        void StartWatcher();
        void StopWatcher();

        template<typename T>
        ResourceHandle<T> Load(const std::string& resourceId){
            auto handle = ResourceManager::Load<T>(resourceId); //parent class call

            //storing file fileTimestamps
            std::string filePath = GetFilePath<T>(resourceId);
            try{
                fileTimestamps[filePath] = std::filesystem::last_write_time(filePath);
            } catch (const std::filesystem::filesystem_error& e){
                //File doesn't exist or can't be accessedd
            }

            return handle;
        }

    private:
        template<typename T>
        std::string GetFilePath(const std::string& resourceId){
            //determine filepath based on resource type and ID

            if constexpr (std::is_same_v<T, Texture>){
                return "textures/" + resourceId + ".ktx";
            } else if constexpr (std::is_same_v<T, Mesh>){
                return "models/" + resourceId + ".gltf";
            } else if constexpr (std::is_same_v<T, Shader>){
                return "shaders/" + resourceId + ".spv";
            } else {
                return "";
            }
        }

        void WatcherThread();
        void ReloadResource(const std::string& filePath);

};