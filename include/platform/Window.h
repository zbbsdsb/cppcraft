#pragma once

#include <string>

namespace cppcraft {

class Window {
public:
    Window(int width, int height, const std::string& title);
    ~Window();

    // 绂佹澶嶅埗鍜岀Щ鍔?    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;
    Window(Window&&) = delete;
    Window& operator=(Window&&) = delete;

    void update();
    void swapBuffers();
    void setVSync(bool enabled);
    bool shouldClose() const;
    void close();

    // 鑾峰彇绐楀彛灏哄
    int getWidth() const { return width; }
    int getHeight() const { return height; }

    // 鑾峰彇GLFW绐楀彛鎸囬拡
    void* getNativeWindow() const { return window; }

private:
    void init();
    void shutdown();

    int width;
    int height;
    std::string title;
    void* window; // GLFWwindow*
    bool vsyncEnabled;
};

} // namespace cppcraft
