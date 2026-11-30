#pragma once
#include <chrono>
#include <thread>

// helped by gemini 4 auto
class FrameTimeLimit {
public:
    using Clock = std::chrono::steady_clock;
    using Duration = Clock::duration;

    explicit FrameTimeLimit(Duration period = std::chrono::milliseconds(10))
        : period_(period), nextFrame_(Clock::now() + period_) {
    }

    void reset() {
        nextFrame_ = Clock::now() + period_;
    }

    // Waits until nextFrame_ using sleep for bulk wait + short spin for sub-ms accuracy.
    void waitNextFrame() {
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

private:
    Duration period_;
    Clock::time_point nextFrame_;
};