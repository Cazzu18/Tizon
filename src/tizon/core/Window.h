#pragma once
#include <string>
#include <cstdint>
#include <functional>
#include <memory>

class Event;
class InputSystem;

struct WindowProps {
    std::string Title;
    std::uint32_t Width;
    std::uint32_t Height;

    WindowProps(const std::string& title = "Tizon Engine", std::uint32_t width = 800, std::uint32_t height = 600) : Title(title), Width(width), Height(height) {}
};

//interface representing a desktop system based Window
class Window {
    public:
    	//To forward window events to the application (like framebuffer resizes)
        using EventCallbackFn = std::function<void(Event&)>; //This is a type alias that defines a callback function SIGNATURE that takes an Event reference and returns void.

        virtual ~Window() = default;
        virtual void OnUpdate() = 0;
        virtual bool ShouldClose() const = 0;

        virtual uint32_t GetWidth() const = 0;
        virtual uint32_t GetHeight() const = 0;
    
        virtual void SetEventCallback(const EventCallbackFn& callback) = 0;
        virtual void* GetNativeWindow() const = 0;

        //unqique pointer needed?
        static std::unique_ptr<Window> Create(InputSystem& input, const WindowProps& props = WindowProps());
};