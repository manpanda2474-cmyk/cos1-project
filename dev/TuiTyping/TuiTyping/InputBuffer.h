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
    void poll(DWORD waitMs = 0) {
        DWORD waited = WaitForSingleObject(hIn_, waitMs);
        if (waited != WAIT_OBJECT_0) return;

        DWORD pending = 0;
        if (!GetNumberOfConsoleInputEvents(hIn_, &pending) || pending == 0) return;

        INPUT_RECORD records[128];
        while (pending > 0) {
            DWORD chunk = pending < 128 ? pending : 128;
            DWORD read = 0;
            if (!ReadConsoleInputW(hIn_, records, chunk, &read) || read == 0) break;

            for (DWORD i = 0; i < read; ++i) {
                translate(records[i]);
            }
            pending -= read;
        }
    }

    bool empty() const noexcept { return queue_.empty(); }

    std::optional<InputEvent> pop() {
        if (queue_.empty()) return std::nullopt;
        InputEvent ev = queue_.front();
        queue_.pop_front();
        return ev;
    }

    void clear() noexcept { queue_.clear(); }

private:
    HANDLE hIn_;
    std::deque<InputEvent> queue_;

    void translate(const INPUT_RECORD& rec) {
        switch (rec.EventType) {
        case KEY_EVENT: {
            const auto& k = rec.Event.KeyEvent;
            InputEvent ev{};
            ev.type = EventType::Key;
            ev.key = KeyEvent{
                k.wVirtualKeyCode,
                k.uChar.UnicodeChar,
                k.dwControlKeyState,
                k.bKeyDown != FALSE,
                k.wRepeatCount
            };
            queue_.push_back(ev);
            break;
        }
        //case MOUSE_EVENT: {
        //    const auto& m = rec.Event.MouseEvent;
        //    InputEvent ev{};
        //    ev.type = EventType::Mouse;
        //    int16_t delta = (m.dwEventFlags & (MOUSE_WHEELED | MOUSE_HWHEELED))
        //        ? static_cast<int16_t>(HIWORD(m.dwButtonState))
        //        : 0;
        //    ev.mouse = MouseEvent{
        //        m.dwMousePosition.X,
        //        m.dwMousePosition.Y,
        //        m.dwButtonState,
        //        m.dwEventFlags,
        //        delta
        //    };
        //    queue_.push_back(ev);
        //    break;
        //}
        case WINDOW_BUFFER_SIZE_EVENT: {
            InputEvent ev{};
            ev.type = EventType::Resize;
            ev.resize = ResizeEvent{
                rec.Event.WindowBufferSizeEvent.dwSize.X,
                rec.Event.WindowBufferSizeEvent.dwSize.Y
            };
            queue_.push_back(ev);
            break;
        }
        default:
            break; // Ignore FOCUS_EVENT / MENU_EVENT unless needed
        }
    }
};