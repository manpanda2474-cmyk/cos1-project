#include "FrameTimeLimit.h"

void FrameTimeLimit::waitNextFrame() {
    using namespace std::chrono;

    auto now = Clock::now();
    if (now >= nextFrame_) {
        // Frame took >= period_; resync deadline without spiraling.
        nextFrame_ = now + period_;
        return;
    }

    constexpr auto spinGuard = microseconds(1500); // Tune ~1-2 ms on Windows
    auto sleepUntil = nextFrame_ - spinGuard;
    if (now < sleepUntil) {
        std::this_thread::sleep_until(sleepUntil);
    }

    while (Clock::now() < nextFrame_) {
        std::this_thread::yield();
    }

    nextFrame_ += period_;
}