﻿#include <platform/Window.h>
#include <GLFW/glfw3.h>
#include <stdexcept>
#include <iostream>

namespace cppcraft {

Window::Window(int width, int height, const std::string& title)
    : width(width), height(height), title(title), window(nullptr), vsyncEnabled(true) {
    init();
}

Window::~Window() {
    shutdown();
}

void Window::init() {
    // 鍒濆鍖朑LFW
    if (!glfwInit()) {
        throw std::runtime_error("Failed to initialize GLFW");
    }

    // 璁剧疆GLFW绐楀彛灞炴€?    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

    // 鍒涘缓GLFW绐楀彛
    window = glfwCreateWindow(width, height, title.c_str(), nullptr, nullptr);
    if (!window) {
        glfwTerminate();
        throw std::runtime_error("Failed to create GLFW window");
    }

    // 璁剧疆褰撳墠涓婁笅鏂?    glfwMakeContextCurrent(static_cast<GLFWwindow*>(window));

    // 璁剧疆VSync
    setVSync(vsyncEnabled);

    std::cout << "Window created: " << width << "x" << height << std::endl;
}

void Window::shutdown() {
    if (window) {
        glfwDestroyWindow(static_cast<GLFWwindow*>(window));
        window = nullptr;
    }
    glfwTerminate();
    std::cout << "Window destroyed" << std::endl;
}

void Window::update() {
    glfwPollEvents();
}

void Window::swapBuffers() {
    glfwSwapBuffers(static_cast<GLFWwindow*>(window));
}

void Window::setVSync(bool enabled) {
    vsyncEnabled = enabled;
    glfwSwapInterval(enabled ? 1 : 0);
}

bool Window::shouldClose() const {
    return glfwWindowShouldClose(static_cast<GLFWwindow*>(window)) != 0;
}

void Window::close() {
    glfwSetWindowShouldClose(static_cast<GLFWwindow*>(window), GLFW_TRUE);
}

} // namespace cppcraft
