#include "tizon/core/Window.h"
#include "tizon/input/InputSystem.h"
#include "tizon/platform/window/WindowsWindow.h"

//Why the Factory? Well because Linux

#ifdef TZ_PLATFORM_WINDOWS
    #include "tizon/platform/window/WindowsWindow.h"

std::unique_ptr<Window> Window::Create(InputSystem& input, const WindowProps& props){
    return std::make_unique<WindowsWindow>(input, props);
}

#else
#error "Tizon has NO window backend for this target!"
#endif
