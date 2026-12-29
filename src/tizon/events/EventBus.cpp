#include "EventBus.h"
#include "Event.h"
#include "EventListener.h"
#include <iostream>
#include <algorithm>

void EventBus::AddListener(EventListener* listener, int categoryFilter, int priority){
    listeners.push_back({listener, categoryFilter, priority});

    //sorting listeners by priority (higher priority first)
    //TODO: consider using a more efficient sort like SIMD or a priority queue if performance becomes an issue
    std::sort(listeners.begin(), listeners.end(),
                [](const ListenerInfo& a, const ListenerInfo& b){
                    return a.priority > b.priority;
                });
}

void EventBus::RemoveListener(EventListener* listener){
    auto it = std::find(listeners.begin(), listeners.end(), [listener](const ListenerInfo& info){return info.listener == listener;});
    if(it != listeners.end()){
        listeners.erase(it);
    }
}

void EventBus::PublishEvent(const Event& event){
    if(immediateMode){
        //dispatch immediately
        for(const auto& info : listeners){
            if(info.categoryFilter == -1 || (event.GetCategoryFlags() & info.categoryFilter)){
                info.listener->OnEvent(event);
            }
        }
    } else {
        //queue event for later processing
        std::lock_guard<std::mutex> lock(queueMutex);
        eventQueue.push(std::unique_ptr<Event>(event.Clone()));
    }
}


void EventBus::processEvents(){
    if(immediateMode) return;

    std::queue<std::unique_ptr<Event>> currentEvents;

    {
        std::lock_guard<std::mutex> lock(queueMutex); //unlocks whne scope is terminated
        std::swap(currentEvents, eventQueue);
    } //scope terminatesd

    while(!currentEvents.empty()){
        auto& event = *currentEvents.front();

        for(auto listenerInfo : listeners){
            listenerInfo.listener->OnEvent(event);
        }

        currentEvents.pop();
    }
}


