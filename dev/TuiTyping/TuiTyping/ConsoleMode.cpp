#include "ConsoleMode.h"

ConsoleModeGuard::ConsoleModeGuard(HANDLE inputHandle, HANDLE outputHandle) : m_hIn(inputHandle), m_hOut(outputHandle) {
    if (!GetConsoleMode(m_hIn, &m_prevInMode)) {
        throw std::runtime_error("GetConsoleMode (input) failed");
    }
    // Disable line/echo/processed input; enable window resize; clear QuickEdit.
    DWORD targetIn = ENABLE_WINDOW_INPUT | ENABLE_EXTENDED_FLAGS;
    if (!SetConsoleMode(m_hIn, targetIn)) {
        throw std::runtime_error("SetConsoleMode (input) failed");
    }

    if (m_hOut != nullptr && m_hOut != INVALID_HANDLE_VALUE) {
        if (!GetConsoleMode(m_hOut, &m_prevOutMode)) {
            SetConsoleMode(m_hIn, m_prevInMode);
            throw std::runtime_error("GetConsoleMode (output) failed");
        }
        DWORD targetOut = m_prevOutMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING;
        if (!SetConsoleMode(m_hOut, targetOut)) {
            SetConsoleMode(m_hIn, m_prevInMode);
            throw std::runtime_error("SetConsoleMode (output) failed");
        }
        m_hasOutMode = true;
    }

    m_prevOutCP = GetConsoleOutputCP();
    if (m_prevOutCP != 0 && SetConsoleOutputCP(CP_UTF8)) {
        m_hasOutCP = true;
    }
}

ConsoleModeGuard::~ConsoleModeGuard() {
    SetConsoleMode(m_hIn, m_prevInMode);
    if (m_hasOutMode) {
        SetConsoleMode(m_hOut, m_prevOutMode);
    }
    if (m_hasOutCP) {
        SetConsoleOutputCP(m_prevOutCP);
    }
}
