#include "AsyncResourceManager.h"
#include <iostream>
#include <thread>
#include <queue>
#include <mutex>

void AsyncResourceManager::Start(){
    running = true;

    //creating a new thread that executes the lambda. Here, the lambda calls WorkerThread(). [this]() is a LAMBDA CAPTURE. The new thread needs to know wich AsyncResourceManager object it should call WorkerThread() on because WorkerThread() is a member function of AsyncResourceManager
    //[this] captures the current object's this pointer
    workerThread = std::thread([this](){
        WorkerThread();
    });
}

void AsyncResourceManager::Stop(){ 
    {
        std::lock_guard<std::mutex> lock(queueMutex); //lock gaurd locks queueMutex immediately and unlocks it when lock goes out of scope
        running = false;
    } //lock destroyed here -> mutex unlocked

    condition.notify_one(); //waking up worker thread if it is asleep so that it realizes running is now false and works to shutdown(wait() in WorkerThread finishes then returns on the preceding conditional check)

    if(workerThread.joinable()){
        workerThread.join(); //mainThread is calling this. MainThread saying "I will wait here until the worker thread completely finishes"
    }
}

void AsyncResourceManager::WorkerThread(){
    while(running){

        //creating a variable that can hole on queued task. The extra {} creates a scope so we don't hold the mutex while executing the task
        std::function<void()> task;
        {
            std::unique_lock<std::mutex> lock(queueMutex); //locking the mutex. unique_lock is similar to lock_gaurd but has additional capabilites that condition_variable::wait( requires
            
            //we pass the lock and a lambda. This basically says Go to sleep until there's a task or we're shutting down
            //the condition variable needs the mutex because they work together. When the worker sleeps, wait() temporarily releases the mitex so another thread can acquire it and add a task
            condition.wait(lock, [this]() {
                return !taskQueue.empty() || !running;
            });

            //exit if we're shutting down AND there are no tasks left in the queue
            if(!running && taskQueue.empty()){
                return;
            }    

            task = std::move(taskQueue.front()); //taking the first task out of the queue and moving(transferring ownership) it to the local variable
            taskQueue.pop();
        }

        task(); //executing task
    }
}