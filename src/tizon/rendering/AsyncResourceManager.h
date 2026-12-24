#pragma once
#include <iostream>
#include <thread>
#include <queue>
#include <mutex>
#include "ResourceManager.h"

/*
    For LARGE Resources, it's often beneficial to load them asynchronously to avoid blocking the main thread

    Essentially:
        Don't make the main thread wait while a resource is being loaded. Put the loading operation into a queue and let another thread perform it.

    Resource Streaming
        For very large resources like high-resolution textures or detailed meshes, you might want to implement streaming:
            Level of Detail (LOD) - Load lower-resolution versions first, then progressively load higher-resolution versions.
            Texture Streaming - Load mipmap levels progressively, starting with the smallest.
            Mesh Streaming - Load simplified versions of meshes first, then add detail.


*/
class AsyncResourceManager {
    private:
        ResourceManager resourceManager;
        std::thread workerThread;
        std::queue<std::function<void()>> taskQueue; //std::function is a c++ object that can store a callable function. So we create a queue of callable functions
        std::mutex queueMutex; //Mutual Exclusion is a synchronization primitive that protects shared resources from concurrent access, helping prevent race conditions in multithreaded programs.
        std::condition_variable condition;
        bool running = false;
    public:
        AsyncResourceManager() {
            Start(); //automatically starting worker thread upon object creation
        }

        ~AsyncResourceManager(){
            Stop(); //stopping worker thread after managaer that owns it has disappeared
        }

        void Start();
        void Stop();

        //the std::function<void(ResourceHandle<T>)> callback says "Give me a function that accepts ResourceHandle<T> and returns nothing(void)"
        template <typename T>
        void LoadAsync(const std::string& resourceId, std::function<void(ResourceHandle<T>)> callback){
            std::lock_guard<std::mutex> lock(queueMutex);

            //adding tasks(as lambdas)
            taskQueue.push([this, resourceId, callback](){
                auto handle = resourceManager.Load<T>(resourceId); //worker thread loads resource
                callback(handle); //worker thread calls the user provided callback
            });
            condition.notify_one(); //This tells the worker that There's a new task available(we just pushed one). This awakes the worker
        }
    private:
        void WorkerThread();
};

/*
    USAGE EXAMPLE:

        AsyncResourceManager asyncResourceManager;

        asyncResourceManager.LoadAsync<Texture>("large_texture", [](ResourceHandle<Texture> texture) {
            // This callback will be called when the texture is loaded
            if (texture) {
                std::cout << "Texture loaded successfully!" << std::endl;
            } else {
                std::cout << "Failed to load texture." << std::endl;
            }
        }); //manager out of scope and C++ calls the destructor which calls Stop()
*/