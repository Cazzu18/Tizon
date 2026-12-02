#pragma once
#include <iostream>
#include <GLFW/glfw3.h>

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

    public:
        void run();
};