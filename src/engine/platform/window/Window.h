#pragma once
#include <iostream>
#include <GLFW/glfw3.h>

class CameraComponent;

class Window {
    private:
        static constexpr uint32_t WIDTH = 800;
        static constexpr uint32_t HEIGHT = 600;
        bool framebufferResized = false;
        GLFWwindow *window = nullptr;
    
        void initWindow();
        void mainLoop();
        void cleanup();
        static void framebufferResizeCallback(GLFWwindow* window, int width, int height);
        static void processKeyInputCallback(GLFWwindow* window, CameraComponent& camera, float deltaTime);
        static void processMouseInputCallback(GLFWwindow* window, CameraComponent& camera, double xpos, double ypos);
    public:
        void run();
};