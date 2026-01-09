#pragma once

#include <cstdint>
#include <GLFW/glfw3.h>

namespace cppcraft {

class Input {
public:
    static void init(void* window); // GLFWwindow*
    static void update();

    // Keyboard input
    static bool isKeyPressed(int key);
    static bool isKeyDown(int key);
    static bool isKeyUp(int key);

    // Mouse input
    static bool isMouseButtonPressed(int button);
    static bool isMouseButtonDown(int button);
    static bool isMouseButtonUp(int button);
    static void getMousePosition(double& x, double& y);
    static void getMouseDelta(double& dx, double& dy);
    static void setMouseLocked(bool locked);
    static bool isMouseLocked();

private:
    // Keyboard state
    static uint8_t keys[GLFW_KEY_LAST + 1];
    static uint8_t keysPrev[GLFW_KEY_LAST + 1];

    // Mouse state
    static uint8_t mouseButtons[GLFW_MOUSE_BUTTON_LAST + 1];
    static uint8_t mouseButtonsPrev[GLFW_MOUSE_BUTTON_LAST + 1];
    static double mouseX;
    static double mouseY;
    static double mouseDeltaX;
    static double mouseDeltaY;
    static bool mouseLocked;
    static void* window; // GLFWwindow*

    // GLFW callbacks
    static void keyCallback(void* window, int key, int scancode, int action, int mods);
    static void mouseButtonCallback(void* window, int button, int action, int mods);
    static void cursorPosCallback(void* window, double xpos, double ypos);
};

} // namespace cppcraft