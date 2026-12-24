#include "tizon/platform/window/WindowsWindow.h"

#ifndef GLFW_INCLUDE_NONE
    #define GLFW_INCLUDE_NONE
#endif

#include <GLFW/glfw3.h>

#include "Events.h"
#include "InputSystem.h"
#include "KeyCodes.h" //engine key codes
#include <climits> //defines macro constants representing the minimum, maximum, and bit-width limits of fundamental integral types on your target system.
#include <optional>
#include <stdexcept>

namespace {
    std::optional<KeyCode> ToEngineKey(int key){
        switch(key){
            case GLFW_KEY_W:            return KeyCode::W;
            case GLFW_KEY_A:            return KeyCode::A;
            case GLFW_KEY_S:            return KeyCode::S;
            case GLFW_KEY_D:            return KeyCode::D;
            case GLFW_KEY_SPACE:        return KeyCode::Space;
            case GLFW_KEY_LEFT_CONTROL: return KeyCode::LeftControl;
            default:                    return std::nullopt;
        }
    }
}

//This backend owns GLFW initialization and terminateion. Use on main thread.
unsigned WindowsWindow::GlfwSession::count = 0;

WindowsWindow::GlfwSession::GlfwSession(){
    if(count = 0 && glfwInit() != GLFW_TRUE)
        throw std::runtime_error("GLFW initialization failed");

    ++count;
}

WindowsWindow::GlfwSession::~GlfwSession(){
    if(--count == 0) glfwTerminate();
}

WindowsWindow::WindowsWindow(InputSystem& inputSystem, const WindowProps& props) : inputSys(inputSystem) {
    
    if(props.Width == 0 || props.Height == 0 || props.Width > INT_MAX || props.Height > INT_MAX){
        throw std::invalid_argument("Invalid window size");
    }

    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API); //do not create an OpenGL context
    glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE); //disabling window resizing for now

    window = glfwCreateWindow(static_cast<int>(props.Width), static_cast<int>(props.Height), props.Title.c_str(), nullptr, nullptr);
    
    glfwSetWindowUserPointer(window, this);//storing an arbitrary pointer inside the reference of the GLFWwindow
    
    glfwSetFramebufferSizeCallback(window, framebufferResizeCallback);
    glfwSetKeyCallback(window, processKeyInputCallback);
    setupMouseInputCallbacks(window);
}

WindowsWindow::~WindowsWindow(){
    glfwDestroyWindow(window);
}

bool WindowsWindow::ShouldClose() const {
    return glfwWindowShouldClose(window) == GLFW_TRUE;
}

std::uint32_t WindowsWindow::GetWidth() const {
    int width = 0;
    glfwGetWindowSize(window, &width, nullptr);
    return static_cast<std::uint32_t>(width);
}

std::uint32_t WindowsWindow::GetHeight() const {
    int height = 0;
    glfwGetWindowSize(window, nullptr, &height);
    return static_cast<std::uint32_t>(height);
}

void WindowsWindow::OnUpdate(){
    while(!glfwWindowShouldClose(window)){
        glfwPollEvents(); //processes all pending events currently sitting in the window system's event queue and returns immediately
    }

    //reporting the initial framebuffer size and coalesce subsequent resizes
    //The application can skip rendering if either is zero

    if(sizePending && callback){
        int width = 0, height = 0;
        glfwGetFramebufferSize(window, &width, &height);
        sizePending = false;
        WindowResizeEvent resized(width, height);
        callback(resized);
    }
}

WindowsWindow& WindowsWindow::From(GLFWwindow* handle){
    //The constructor sets this pointer before registering callbacks
    return *static_cast<WindowsWindow*>(glfwGetWindowUserPointer(handle));
}

void WindowsWindow::processKeyInputCallback(GLFWwindow* handle, int key, int scanCode, int action, int mods){
    
    //WASD movement scheme following standard FPS conventions
    const auto code = ToEngineKey(key);
    if(!code) return;

    auto& input = From(handle).inputSys;

    if(action == GLFW_PRESS){
        input.ProcessKeyPress(*code, false);
    } else if (action == GLFW_RELEASE){
        input.ProcessKeyRelease(*code, false);
    }
    //ignoring GLFW_REPEAT for movement.
}

//Mouse movement calbback for continuous camera rotation
//manages state persistence and coordinate transformatioins for smooth rotation control
void WindowsWindow::processMouseInputCallback(GLFWwindow* handle, double xpos, double ypos){
    auto& self = From(handle);

    //handline initial mouse position to prevent sudden camera jumps
    //The first callbakc provides absolute positions, not relative movement
    if (self.firstMouse){
        self.lastX = static_cast<float>(xpos);
        self.lastY = static_cast<float>(ypos);
        self.firstMouse = false;
    }

    //calculating mouse movement deltas since last callback invocation
    float xoffset = static_cast<float>(xpos - self.lastX); //left to right movement
    float yoffset = static_cast<float>(self.lastY - ypos); //(inverted: screen Y increases downward, camera pitch increases upward)

    //updating state for next callback invocation
    self.lastX = xpos;
    self.lastY = ypos;

    //converting mouse movement to camera rotation
    //delta values drive continuous camera oritentation changes
    if(xoffset != 0.0f || yoffset != 0.0f) self.inputSys.ProcessMouseMovement(xoffset, yoffset);
}

//Scroll whell callback for zoom control
//Provides intuitive field of view adjustments based on scroll wheel interaction
void WindowsWindow::processMouseScrollCallback(GLFWwindow* handle, double xoffset, double yoffset){

    //converting scroll wheel movement to zoom adjustments
    //Positive yoffset (scroll up) typically zooms in, negative (scroll down) zooms out
    From(handle).inputSys.ProcessMouseScroll(static_cast<float>(yoffset));
}

void WindowsWindow::setupMouseInputCallbacks(GLFWwindow* handle){
    glfwSetCursorPosCallback(handle, processMouseInputCallback); //connecting mouse movement to camear rotation
    glfwSetScrollCallback(handle, processMouseScrollCallback); //connecting scroll wheel to zoom control

    // Configure mouse capture mode for first-person camera behavior
    // Disabling the cursor provides continuous mouse input without cursor interference
    glfwSetInputMode(handle, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
}

//static because GLFW does not know how to properly call a member function with the right this pointer to our Tizon instance
//hookup when drawing frames
void WindowsWindow::framebufferResizeCallback(GLFWwindow* handle, int width, int height){
    From(handle).sizePending = true;
}

// void Window::run(){
//     initWindow();
//     mainLoop();
//     cleanup();
// }


