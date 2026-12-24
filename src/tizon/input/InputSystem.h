#pragma once
#include <unordered_map>
#include "EventBus.h"
#include "KeyCodes.h"

//potential use of the event system
class InputSystem{
    private:
        EventBus& eventBus;

        //Key states
        std::unordered_map<KeyCode, bool> keyStates;
        
        //needed only if we want to track mouse movement and scroll events
        // //Mouse offset states (rotation)
        // struct MouseState {
        //     float yOffset = 0.0f;
        //     float xOffset = 0.0f;
        // };

        // std::unordered_map<int, MouseState> mouseStates;

    public:
        explicit InputSystem(EventBus& bus) : eventBus(bus) {}

        void Update();
        void ProcessKeyPress(KeyCode keyCode, bool repeat);
        void ProcessKeyRelease(KeyCode keyCode, bool repeat);
        void ProcessMouseMovement(float xOffset, float yOffset); //potentially needs a setter
        void ProcessMouseScroll(float yOffset); //for handling scroll wheel input
};