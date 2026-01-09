#include <platform/Time.h>
#include <GLFW/glfw3.h>

namespace cppcraft {

// 静态成员初始化
double Time::startTime = 0.0;
double Time::lastTime = 0.0;
double Time::deltaTime = 0.0;
float Time::fps = 0.0f;
float Time::fpsAccumulator = 0.0f;
uint64_t Time::frameCount = 0;
uint64_t Time::fpsFrameCount = 0;

void Time::init() {
    startTime = glfwGetTime();
    lastTime = startTime;
    deltaTime = 0.0;
    fps = 0.0f;
    fpsAccumulator = 0.0f;
    frameCount = 0;
    fpsFrameCount = 0;
}

void Time::update() {
    double currentTime = glfwGetTime();
    deltaTime = currentTime - lastTime;
    lastTime = currentTime;
    frameCount++;
    fpsFrameCount++;
    fpsAccumulator += static_cast<float>(deltaTime);

    // 每秒更新一次FPS
    if (fpsAccumulator >= 1.0f) {
        fps = static_cast<float>(fpsFrameCount) / fpsAccumulator;
        fpsFrameCount = 0;
        fpsAccumulator = 0.0f;
    }
}

double Time::getTime() {
    return glfwGetTime() - startTime;
}

double Time::getDeltaTime() {
    return deltaTime;
}

float Time::getFPS() {
    return fps;
}

uint64_t Time::getFrameCount() {
    return frameCount;
}

} // namespace cppcraft
