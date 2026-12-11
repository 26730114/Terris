#include "input.h"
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
    unsigned char c;
    if (read(STDIN_FILENO, &c, 1) != 1) return KEY_NONE;
    if (c == 27) {
        unsigned char a, b;
        if (read(STDIN_FILENO, &a, 1) != 1) return KEY_ESC;
        if (a != '[' && a != 'O') return KEY_ESC;
        if (read(STDIN_FILENO, &b, 1) != 1) return KEY_ESC;
        if (b == 'A') return KEY_UP;
        if (b == 'B') return KEY_DOWN;
        if (b == 'C') return KEY_RIGHT;
        if (b == 'D') return KEY_LEFT;
        return KEY_NONE;
    }
    if (c == '\r' || c == '\n') return KEY_ENTER;
    if (c >= 'A' && c <= 'Z') c = c - 'A' + 'a';
    return c;
}

bool terminalSize(int& cols, int& rows) {
    winsize ws;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) != 0 || ws.ws_col == 0) return false;
    cols = ws.ws_col;
    rows = ws.ws_row;
    return true;
}
