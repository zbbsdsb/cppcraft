#include <platform/Input.h>
#include <GLFW/glfw3.h>
#include <cstring>

namespace cppcraft {

// 闈欐€佹垚鍛樺垵濮嬪寲
uint8_t Input::keys[GLFW_KEY_LAST + 1] = {0};
uint8_t Input::keysPrev[GLFW_KEY_LAST + 1] = {0};
uint8_t Input::mouseButtons[GLFW_MOUSE_BUTTON_LAST + 1] = {0};
uint8_t Input::mouseButtonsPrev[GLFW_MOUSE_BUTTON_LAST + 1] = {0};
double Input::mouseX = 0.0;
double Input::mouseY = 0.0;
double Input::mouseDeltaX = 0.0;
double Input::mouseDeltaY = 0.0;
bool Input::mouseLocked = false;
void* Input::window = nullptr;

void Input::init(void* windowPtr) {
    window = windowPtr;
    GLFWwindow* glfwWindow = static_cast<GLFWwindow*>(window);

    // 鍒濆鍖栫姸鎬佹暟缁?    memset(keys, 0, sizeof(keys));
    memset(keysPrev, 0, sizeof(keysPrev));
    memset(mouseButtons, 0, sizeof(mouseButtons));
    memset(mouseButtonsPrev, 0, sizeof(mouseButtonsPrev));

    // 璁剧疆GLFW鍥炶皟
    glfwSetKeyCallback(glfwWindow, [](GLFWwindow* w, int key, int scancode, int action, int mods) {
        Input::keyCallback(w, key, scancode, action, mods);
    });

    glfwSetMouseButtonCallback(glfwWindow, [](GLFWwindow* w, int button, int action, int mods) {
        Input::mouseButtonCallback(w, button, action, mods);
    });

    glfwSetCursorPosCallback(glfwWindow, [](GLFWwindow* w, double xpos, double ypos) {
        Input::cursorPosCallback(w, xpos, ypos);
    });

    // 鍒濆榧犳爣浣嶇疆
    glfwGetCursorPos(glfwWindow, &mouseX, &mouseY);
}

void Input::update() {
    // 淇濆瓨涓婁竴甯х姸鎬?    memcpy(keysPrev, keys, sizeof(keys));
    memcpy(mouseButtonsPrev, mouseButtons, sizeof(mouseButtons));

    // 閲嶇疆榧犳爣澧為噺
    mouseDeltaX = 0.0;
    mouseDeltaY = 0.0;
}

bool Input::isKeyPressed(int key) {
    return keys[key] == GLFW_PRESS;
}

bool Input::isKeyDown(int key) {
    return keys[key] == GLFW_PRESS && keysPrev[key] == GLFW_RELEASE;
}

bool Input::isKeyUp(int key) {
    return keys[key] == GLFW_RELEASE && keysPrev[key] == GLFW_PRESS;
}

bool Input::isMouseButtonPressed(int button) {
    return mouseButtons[button] == GLFW_PRESS;
}

bool Input::isMouseButtonDown(int button) {
    return mouseButtons[button] == GLFW_PRESS && mouseButtonsPrev[button] == GLFW_RELEASE;
}

bool Input::isMouseButtonUp(int button) {
    return mouseButtons[button] == GLFW_RELEASE && mouseButtonsPrev[button] == GLFW_PRESS;
}

void Input::getMousePosition(double& x, double& y) {
    x = mouseX;
    y = mouseY;
}

void Input::getMouseDelta(double& dx, double& dy) {
    dx = mouseDeltaX;
    dy = mouseDeltaY;
}

void Input::setMouseLocked(bool locked) {
    mouseLocked = locked;
    GLFWwindow* glfwWindow = static_cast<GLFWwindow*>(window);
    
    if (locked) {
        glfwSetInputMode(glfwWindow, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    } else {
        glfwSetInputMode(glfwWindow, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
    }
}

bool Input::isMouseLocked() {
    return mouseLocked;
}

void Input::keyCallback(void* window, int key, int scancode, int action, int mods) {
    if (key >= 0 && key <= GLFW_KEY_LAST) {
        keys[key] = action;
    }
}

void Input::mouseButtonCallback(void* window, int button, int action, int mods) {
    if (button >= 0 && button <= GLFW_MOUSE_BUTTON_LAST) {
        mouseButtons[button] = action;
    }
}

void Input::cursorPosCallback(void* window, double xpos, double ypos) {
    // 璁＄畻榧犳爣澧為噺
    mouseDeltaX = xpos - mouseX;
    mouseDeltaY = ypos - mouseY;
    
    // 鏇存柊榧犳爣浣嶇疆
    mouseX = xpos;
    mouseY = ypos;
}

} // namespace cppcraft
