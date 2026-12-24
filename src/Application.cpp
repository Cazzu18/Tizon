#include "Application.h"
#include "Events.h"
#include "EventDispatcher.h"

#include <chrono>

Application::Application() : inputSystem(eventBus){
    window = Window::Create(inputSystem, WindowProps("Tizon Engine", 1920, 1080));

    //"this" captures the memory address of the current Application instance. I am giving window a function that knows how to calll Application::OnEvent()
    window->SetEventCallback(
        [this](Event& e){
            OnEvent(e);
        }
    );
}


//only when not minimized
void Application::OnEvent(Event& e){
    EventDispatcher dispatcher(e);

    dispatcher.Dispatch<WindowResizeEvent>(
        [this](const WindowResizeEvent& e){
            minimized = e.GetWidth() == 0 || e.GetHeight() == 0;

            return false;
        }
    );

    if(!minimized){
        eventBus.PublishEvent(e);
    }
}


void Application::Run(){
    using Clock = std::chrono::steady_clock;

    auto previousTime = Clock::now();

    while(!window->ShouldClose()){
        window->OnUpdate();

        if(window->ShouldClose())
            break;

        auto currentTime = Clock::now();

        float deltaTime = std::chrono::duration<float>(currentTime - previousTime).count();

        previousTime = currentTime;

        //process queued events here if needed
        //World.Update(deltaTime)


        if(!minimized){
            //renderer.DrawFrame()
        } else {
            //Pase of throttle rendering, etcc
        }
    }
}
