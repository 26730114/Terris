#include "input.h"
#include <chrono>
#include <cstdlib>
#include <cstring>
#include <sys/ioctl.h>
#include <termios.h>
#include <unistd.h>

static termios saved;
static bool haveSaved = false;
static bool active = false;

static void writeAll(const char* s) {
    size_t n = strlen(s);
    while (n > 0) {
        ssize_t w = write(STDOUT_FILENO, s, n);
        if (w <= 0) return;
        s += w;
        n -= w;
    }
}

void stopInput() {
    if (!active) return;
    active = false;
    if (haveSaved) tcsetattr(STDIN_FILENO, TCSANOW, &saved);
    writeAll("\x1b[0m\x1b[?25h\x1b[?1049l");
}

void startInput() {
    if (tcgetattr(STDIN_FILENO, &saved) == 0) {
        haveSaved = true;
        termios raw = saved;
        raw.c_lflag &= ~(ICANON | ECHO);
        raw.c_cc[VMIN] = 0;
        raw.c_cc[VTIME] = 0;
        tcsetattr(STDIN_FILENO, TCSANOW, &raw);
    }
    active = true;
    atexit(stopInput);
    writeAll("\x1b[?1049h\x1b[?25l\x1b[2J");
}

int readKey() {
    using Clock = std::chrono::steady_clock;
    enum class EscapeState { None, Esc, ArrowPrefix };
    static EscapeState state = EscapeState::None;
    static Clock::time_point deadline;
    constexpr auto escapeDelay = std::chrono::milliseconds(100);

    // Escape and arrows share the same first byte. Their bytes may arrive
    // across different polls (e.g. through a remote terminal).
    unsigned char c;
    while (read(STDIN_FILENO, &c, 1) == 1) {
        if (state == EscapeState::None) {
            if (c == KEY_ESC) {
                state = EscapeState::Esc;
                deadline = Clock::now() + escapeDelay;
                continue;
            }
            if (c == '\r' || c == '\n') return KEY_ENTER;
            if (c >= 'A' && c <= 'Z') c = c - 'A' + 'a';
            return c;
        }
        if (state == EscapeState::Esc) {
            if (c == '[' || c == 'O') {
                state = EscapeState::ArrowPrefix;
                deadline = Clock::now() + escapeDelay;
                continue;
            }
            state = EscapeState::None;
            return KEY_ESC;
        }
        if (c >= 0x20 && c <= 0x3f) {
            deadline = Clock::now() + escapeDelay;
            continue;
        }
        state = EscapeState::None;
        if (c == 'A') return KEY_UP;
        if (c == 'B') return KEY_DOWN;
        if (c == 'C') return KEY_RIGHT;
        if (c == 'D') return KEY_LEFT;
    }
    if (state != EscapeState::None && Clock::now() >= deadline) {
        const bool standalone = state == EscapeState::Esc;
        state = EscapeState::None;
        if (standalone) return KEY_ESC;
    }
    return KEY_NONE;
}

bool terminalSize(int& cols, int& rows) {
    winsize ws;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) != 0 || ws.ws_col == 0) return false;
    cols = ws.ws_col;
    rows = ws.ws_row;
    return true;
}
