#pragma once

#include <cstdint>

namespace cppcraft {

class Time {
public:
    static void init();
    static void update();

    // Get time in seconds
    static double getTime();
    // Get delta time in seconds
    static double getDeltaTime();
    // Get frames per second
    static float getFPS();
    // Get frame count
    static uint64_t getFrameCount();

private:
    static double startTime;
    static double lastTime;
    static double deltaTime;
    static float fps;
    static float fpsAccumulator;
    static uint64_t frameCount;
    static uint64_t fpsFrameCount;
};

} // namespace cppcraft
