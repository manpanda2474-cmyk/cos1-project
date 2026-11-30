#pragma once
#define NOMINMAX
#include <windows.h>
#include <cstdint>
#include <deque>
#include <optional>
#include <stdexcept>

// gemini 4 auto helped with this
struct ConsoleModeGuard {
    HANDLE m_hIn;
    DWORD m_prevMode;

    explicit ConsoleModeGuard(HANDLE inputHandle) : m_hIn(inputHandle) {
        if (!GetConsoleMode(m_hIn, &m_prevMode)) {
            throw std::runtime_error("GetConsoleMode failed");
        }
        // Disable line/echo/processed input; enable window resize & mouse; clear QuickEdit.
        DWORD target = ENABLE_WINDOW_INPUT | ENABLE_EXTENDED_FLAGS;
        if (!SetConsoleMode(m_hIn, target)) {
            throw std::runtime_error("SetConsoleMode failed");
        }
    }

    ~ConsoleModeGuard() {
        SetConsoleMode(m_hIn, m_prevMode);
    }

    ConsoleModeGuard(const ConsoleModeGuard&) = delete;
    ConsoleModeGuard& operator=(const ConsoleModeGuard&) = delete;
};