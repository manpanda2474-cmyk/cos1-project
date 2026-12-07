#pragma once
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <cstdint>
#include <deque>
#include <optional>


// gemini 4 auto helped with this
enum class EventType : uint8_t { Key, Mouse, Resize };

struct KeyEvent {
    WORD vk;              // VK_* virtual key code
    wchar_t ch;           // UTF-16 code unit (0 for non-char keys)
    DWORD controlState;   // LEFT_CTRL_PRESSED, SHIFT_PRESSED, ENHANCED_KEY, etc.
    bool keyDown;
    WORD repeatCount;
};

//struct MouseEvent {
//    int16_t x, y;         // Character cell coordinates
//    DWORD buttonState;    // FROM_LEFT_1ST_BUTTON_PRESSED, etc.
//    DWORD eventFlags;     // MOUSE_MOVED, MOUSE_WHEELED, DOUBLE_CLICK
//    int16_t wheelDelta;   // Signed wheel delta when MOUSE_WHEELED / MOUSE_HWHEELED
//};

struct ResizeEvent {
    int16_t cols, rows;
};

struct InputEvent {
    EventType type;
    union {
        KeyEvent key;
        //MouseEvent mouse;
        ResizeEvent resize;
    };
};

class InputBuffer {
public:
    explicit InputBuffer(HANDLE hIn) : hIn_(hIn) {}

    // Drains available kernel INPUT_RECORDs into the user-space queue.
    void poll(DWORD waitMs = 0);

    bool empty() const noexcept { return queue_.empty(); }

    std::optional<InputEvent> pop();

    void clear() noexcept { queue_.clear(); }

private:
    HANDLE hIn_;
    std::deque<InputEvent> queue_;

    void translate(const INPUT_RECORD& rec);
};