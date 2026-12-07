#pragma once
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <cstdint>
#include <deque>
#include <optional>
#include <stdexcept>

// gemini 4 auto helped with this
struct ConsoleModeGuard {
    HANDLE m_hIn;
    HANDLE m_hOut;
    DWORD m_prevInMode = 0;
    DWORD m_prevOutMode = 0;
    UINT m_prevOutCP = 0;
    bool m_hasOutMode = false;
    bool m_hasOutCP = false;

    ConsoleModeGuard(HANDLE inputHandle, HANDLE outputHandle);

    ~ConsoleModeGuard();

    ConsoleModeGuard(const ConsoleModeGuard&) = delete;
    ConsoleModeGuard& operator=(const ConsoleModeGuard&) = delete;
};