#pragma once

#include <memory>
#include "tizon/core/Window.h"
#include "EventBus.h"
#include "InputSystem.h"

#include "Event.h"
#include "Events.h"

//#include "ImGuiLayer.h" eventually
// class Application {
//     private:
//         EventBus eventBus;
//         InputSystem inputSystem;
//         std::unique_ptr<Window> window;

//     public:
//         Application();
//         virtual ~Application();

//         void OnEvent(Event& e);
//         Window& GetWindow();

//         void Close();

//     private:
//         void Run();
//         bool OnWindowClose(WindowCloseEvent& e);
//         bool OnWindowResize(WindowResizeEvent& e);
// }

class Application {
    private:
        EventBus eventBus; //publishes events to listeners
        InputSystem inputSystem; //create events and calls the EventBus to publish them to listeners
        std::unique_ptr<Window> window;
        bool minimized = false;

    public:
        Application();
        void Run();
        void OnEvent(Event& e);
};