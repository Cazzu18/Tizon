#pragma once
#include "tizon/core/Window.h"

// class WindowsWindow final : public Window {
//     private:
//         static constexpr uint32_t WIDTH = 800;
//         static constexpr uint32_t HEIGHT = 600;
//         bool framebufferResized = false;
//         GLFWwindow *window = nullptr;
//         InputSystem inputSystem;
    
//         void initWindow();
//         void mainLoop();
//         void cleanup();
//         static void framebufferResizeCallback(GLFWwindow* window, int width, int height);
//         static void processKeyInputCallback(GLFWwindow* window, int key, int scanCode, int action, int mods);
//         static void processMouseInputCallback(GLFWwindow* window, double xpos, double ypos);
//         static void processMouseScrollCallback(GLFWwindow* window, double xoffset, double yoffset);
//     public:
//         void run();
// };

struct GLFWwindow;

//final prevents another class from inheriting from WindowsWindow
class WindowsWindow final : public Window {
    public:
        WindowsWindow(InputSystem& input, const WindowProps& props);
        ~WindowsWindow();

        WindowsWindow(const WindowsWindow&) = delete; //explicitly disabling the copy constructor. Prevents WindowsWin win2(win1)
        WindowsWindow& operator=(const WindowsWindow&) = delete; //prevents win2 = win1
        WindowsWindow(WindowsWindow&&) = delete; //explicitly disables the move constructor
        WindowsWindow& operator=(WindowsWindow&&) = delete;

        void OnUpdate() override;
        bool ShouldClose() const override;
        std::uint32_t GetWidth() const override;
        std::uint32_t GetHeight() const override;
        
        void SetEventCallback(const EventCallbackFn& cb) override {
            callback = cb; //storing a copy
        }

        //borrowed GLFWwindow*, only valid while this WindowsWindow exists
        void* GetNativeWindow() const override { return window; }
    private:

        //Main-thread lifetime shared by all windows owned by this backend
        //Resource Acquisition Is Initialization
        struct GlfwSession {
            GlfwSession();
            ~GlfwSession();
            static unsigned count;
        } session;

        InputSystem& inputSys;
        GLFWwindow* window = nullptr;
        EventCallbackFn callback;
        bool sizePending = true;
        bool firstMouse = true; //initial mouse position capture flag
        double lastX = 0.0, lastY = 0.0; //Previous mouse positions for delta calculations

        static WindowsWindow& From(GLFWwindow*);
        static void framebufferResizeCallback(GLFWwindow* window, int width, int height);
        static void processKeyInputCallback(GLFWwindow* window, int key, int scanCode, int action, int mods);
        static void processMouseInputCallback(GLFWwindow* window, double xpos, double ypos);
        static void processMouseScrollCallback(GLFWwindow* window, double xoffset, double yoffset);
        static void setupMouseInputCallbacks(GLFWwindow* window);
};