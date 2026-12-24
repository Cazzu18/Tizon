#include "HotReloadResourceManager.h"
#include <iostream>
#include <string>
#include <unordered_map>
#include <filesystem>
#include <thread>
#include <chrono>
#include "ResourceManager.h"
#include "ResourceHandle.h"


void HotReloadResourceManager::StartWatcher(){
    running = true;
    watcherThread = std::thread([this](){
        WatcherThread();
    });
}

void HotReloadResourceManager::StopWatcher(){
    running = false;
    if(watcherThread.joinable()){
        watcherThread.join();
    }
}

void HotReloadResourceManager::WatcherThread(){
    while(running){
        //checking for file changes
        for(auto& [filePath, timestamp] : fileTimestamps){
            try{
                auto currentTimestamp = std::filesystem::last_write_time(filePath);
                if(currentTimestamp != timestamp) {
                    //file has changed and we reload
                    ReloadResource(filePath);
                    timestamp = currentTimestamp;
                }
            } catch(const std::filesystem::filesystem_error& e){
                //File doesn't exist or can't be accessed
            }
        }

        //sleep to avoid high CPU usage
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
}

void HotReloadResourceManager::ReloadResource(const std::string& filePath){
    //Extract resource ID and type from file path
    //Reload the resource
    //...
}