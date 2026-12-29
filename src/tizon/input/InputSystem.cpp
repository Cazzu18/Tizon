#include "InputSystem.h"
#include "Events.h"
#include "EventBus.h"
#include "KeyCodes.h"

void InputSystem::Update(){
    //I can poll input events from the platform here
    //...

    //example
    //ProcessKeyPress(KEY_W, false);
}

void InputSystem::ProcessKeyPress(KeyCode keyCode, bool repeat){
    bool& keyState = keyStates[keyCode];

    if(!keyState || repeat){
        //key was not pressed before or this is a repeat
        KeyPressEvent event(keyCode, repeat);
        eventBus.PublishEvent(event);
    }

    keyState = true;
}

void InputSystem::ProcessKeyRelease(KeyCode keyCode, bool repeat){
    bool& keyState = keyStates[keyCode];

    if(!keyState || repeat){
        //key was pressed before
        KeyReleaseEvent event(keyCode, repeat);
        eventBus.PublishEvent(event);
    }

    keyState = false;
}

void InputSystem::ProcessMouseMovement(float xOffset, float yOffset){
    //Mouse movement event handling logic
    //...

    MouseMoveEvent event(xOffset, yOffset);
    eventBus.PublishEvent(event);
}

void InputSystem::ProcessMouseScroll(float yOffset){
    //Mouse scroll event handling logic
    //...
    MouseScrollEvent event(yOffset);
    eventBus.PublishEvent(event);
}