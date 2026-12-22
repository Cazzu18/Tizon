#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

#include "Window.h"
#include "CameraComponent.h"
#include "EventBus.h"
#include "InputSystem.h"

void Window::initWindow(){
    glfwInit();
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API); //do not create an OpenGL context
    glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE); //disabling window resizing for now
    
    //(width, height, title, specify a monitor to open the window on, ONLY RELEVANT to OPENGL)
    Window::window = glfwCreateWindow(Window::WIDTH, Window::HEIGHT, "Tizon Renderer", nullptr, nullptr);
    glfwSetWindowUserPointer(window, this);//storing an arbitrary pointer inside the reference of the GLFWwindow
    glfwSetFramebufferSizeCallback(window, framebufferResizeCallback);
    glfwSetKeyCallback(window, processKeyInputCallback);
    glfwSetCursorPosCallback(window, processMouseInputCallback); //connecting mouse movement to camear rotation
    glfwSetScrollCallback(window, processMouseScrollCallback); //connecting scroll wheel to zoom control

    // Configure mouse capture mode for first-person camera behavior
    // Disabling the cursor provides continuous mouse input without cursor interference
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED); //TODO: Test if this works as intended for mouse capture and camera rotation
}

//static because GLFW does not know how to properly call a member function with the right this pointer to our Tizon instance
//hookup when drawing frames
void Window::framebufferResizeCallback(GLFWwindow* window, int width, int height){
    auto app = reinterpret_cast<Window*>(glfwGetWindowUserPointer(window));
    app->framebufferResized = true;
}

void Window::processKeyInputCallback(GLFWwindow* window, CameraComponent& camera, float deltaTime){

    EventBus& eventBus = camera.GetEventBus();
    InputSystem inputSystem(eventBus);
    //WASD movement scheme following standard FPS conventions

    if(glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
        inputSystem.ProcessKeyPress(KEY_W, false);
    }
    if(glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
        inputSystem.ProcessKeyPress(KEY_A, false);
    }
    if(glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
        inputSystem.ProcessKeyPress(KEY_S, false);
    }
    if(glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
        inputSystem.ProcessKeyPress(KEY_D, false);
    }
    //vertical movement controls for 3D navigations
    //space and control provide intuitive up/down movements
    if(glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) {
        inputSystem.ProcessKeyPress(KEY_SPACE, false);
    }
    if(glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS) {
        inputSystem.ProcessKeyPress(KEY_LEFT_CONTROL, false);
    }
}

//Mouse movement calbback for continuous camera rotation
//manages state persistence and coordinate transformatioins for smooth rotation control
void Window::processMouseInputCallback(GLFWwindow* window, CameraComponent& camera, double xpos, double ypos){
    
    EventBus& eventBus = camera.GetEventBus();
    InputSystem inputSystem(eventBus);

    //State persistence for calculating movement deltas
    //Static variables maintain state between callback invocations
    static bool firstMouse = true; //initial mouse position capture flag
    static float lastX = 0.0f, lastY = 0.0f; //Previous mouse positions for delta calculations

    //handline initial mouse position to prevent sudden camera jumps
    //The first callbakc provides absolute positions, not relative movement
    if (firstMouse){
        lastX = static_cast<float>(xpos);
        lastY = static_cast<float>(ypos);
        firstMouse = false;
    }

    //calculating mouse movement deltas since last callback invocation
    float xoffset = xpos - lastX; //left to right movement
    float yoffset = lastY - ypos; //(inverted: screen Y increases downward, camera pitch increases upward)

    //updating state for next callback invocation
    lastX = xpos;
    lastY = ypos;

    //converting mouse movement to camera rotation
    //delta values drive continuous camera oritentation changes
    inputSystem.ProcessMouseMovement(xoffset, yoffset);
}

//Scroll whell callback for zoom control
//Provides intuitive field of view adjustments based on scroll wheel interaction
void processMouseScrollCallback(GLFWwindow* window, CameraComponent& camera, double xoffset, double yoffset){
    EventBus& eventBus = camera.GetEventBus();
    InputSystem inputSystem(eventBus);

    //converting scroll wheel movement to zoom adjustments
    //Positive yoffset (scroll up) typically zooms in, negative (scroll down) zooms out
    inputSystem.ProcessMouseScroll(yoffset);
}

void Window::mainLoop(){
    while(!glfwWindowShouldClose(Window::window)){
        glfwPollEvents(); //processes all pending events currently sitting in the window system's event queue and returns immediately
    }
}

void Window::cleanup(){
    glfwDestroyWindow(Window::window);
    glfwTerminate();
}

void Window::run(){
    initWindow();
    mainLoop();
    cleanup();
}


