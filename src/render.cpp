#include "render.h"
#include "board.h"
#include "game.h"
#include "input.h"
#include "sound.h"
#include <chrono>
#include <string>
#include <unistd.h>
#include <vector>
#include "block.h"
using namespace std;

namespace {

const int PANEL_W = 18;
const int CANVAS_W = 2 + 2 + W * 2 + 2 + PANEL_W;
const int CANVAS_H = H + 3;
const int FRAME = 62;
const int BOARD_BG = 234;
const int LABEL = 245;
const int VALUE = 231;
const int OVERLAY_BG = 237;
const int SELECT_BG = 25;
const string RESET = "\x1b[0m";
const string BOLD = "\x1b[1m";

string fg(int c) { return "\x1b[38;5;" + to_string(c) + "m"; }
string bg(int c) { return "\x1b[48;5;" + to_string(c) + "m"; }

string repeat(const string& s, int n) {
    string r;
    for (int i = 0; i < n; i++) r += s;
    return r;
}

string centerText(const string& text, int width) {
    int left = (width - (int)text.size()) / 2;
    if (left < 0) left = 0;
    int right = width - left - (int)text.size();
    if (right < 0) right = 0;
    return string(left, ' ') + text + string(right, ' ');
}

string indent(int visible) {
    int left = (CANVAS_W - visible) / 2;
    return string(left > 0 ? left : 0, ' ');
}

long long flashUntil = 0;
int flashColor = 231;

long long nowMs() {
    using namespace std::chrono;
    return duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count();
}

void present(const vector<string>& lines) {
    int cols = CANVAS_W, rows = CANVAS_H;
    terminalSize(cols, rows);
    int left = (cols - CANVAS_W) / 2;
    int topPad = (rows - CANVAS_H) / 2;
    string pad(left > 0 ? left : 0, ' ');
    string out = "\x1b[H";
    for (int i = 0; i < topPad; i++) out += "\x1b[K\r\n";
    for (size_t i = 0; i < lines.size(); i++) {
        out += pad + lines[i] + RESET + "\x1b[K";
        if (i + 1 < lines.size()) out += "\r\n";
    }
    out += "\x1b[J";
    const char* p = out.data();
    size_t n = out.size();
    while (n > 0) {
        ssize_t w = write(STDOUT_FILENO, p, n);
        if (w <= 0) return;
        p += w;
        n -= w;
    }
}

bool tooSmall() {
    int cols, rows;
    if (!terminalSize(cols, rows)) return false;
    if (cols >= CANVAS_W && rows >= CANVAS_H) return false;
    vector<string> lines;
    lines.push_back(BOLD + fg(214) + "Terminal too small");
    lines.push_back(fg(LABEL) + "Need " + to_string(CANVAS_W) + "x" + to_string(CANVAS_H) + ", now " + to_string(cols) + "x" + to_string(rows));
    lines.push_back(fg(LABEL) + "Make the window bigger.");
    present(lines);
    return true;
}

bool pieceAt(int y, int x, int top) {
    int i = y - top, j = x - px;
    return i >= 0 && i < 4 && j >= 0 && j < 4 && cur[i][j];
}

const int LIGHT[7] = {159, 229, 183, 157, 217, 117, 223};

string solid(int type) {
    return bg(colors[type]) + fg(LIGHT[type]) + "▔▔" + RESET;
}

string boardRow(int y, bool showPiece, int ghostY) {
    string s;
    for (int x = 0; x < W; x++) {
        if (showPiece && pieceAt(y, x, py)) s += solid(curType);
        else if (board[y][x]) s += solid(board[y][x] - 1);
        else if (showPiece && ghostY != py && pieceAt(y, x, ghostY)) s += bg(BOARD_BG) + fg(colors[curType]) + "░░" + RESET;
        else s += bg(BOARD_BG) + fg(238) + " ·" + RESET;
    }
    return s;
}

string miniRow(int type, int row, bool dim) {
    // TODO(Vân Anh, E6-S5): vẽ ô NEXT và HOLD bằng Block::cell thay cho shapes[type]
    if (type < 0) return "";
    int top = 0;
    while (top < 3) {
        bool any = false;
        for (int j = 0; j < 4; j++) if (shapes[type][top][j]) any = true;
        if (any) break;
        top++;
    }
    int r = top + row;
    string s = "  ";
    for (int j = 0; j < 4; j++) {
        if (r < 4 && shapes[type][r][j]) s += (dim ? bg(240) + fg(245) + "▔▔" + RESET : solid(type));
        else s += "  ";
    }
    return s;
}

string label(const string& text) {
    return fg(LABEL) + text + RESET;
}

string value(long long v) {
    return BOLD + fg(VALUE) + to_string(v) + RESET;
}

string title() {
    const string word = "TERRIS";
    string s;
    for (size_t i = 0; i < word.size(); i++) s += BOLD + fg(colors[i]) + word[i];
    return s + RESET;
}

vector<string> panel() {
    vector<string> p(CANVAS_H);
    p[0] = title();
    p[2] = label("SCORE");
    p[3] = value(score);
    p[5] = label("LEVEL") + "      " + label("LINES");
    string lv = to_string(level);
    p[6] = value(level) + string(11 - lv.size(), ' ') + value(totalLines);
    p[8] = label("HIGH SCORE");
    p[9] = value(highScore);
    p[11] = label("NEXT");
    p[12] = miniRow(peekNext(), 0, false);
    p[13] = miniRow(peekNext(), 1, false);
    p[15] = label(holdUsed ? "HOLD (used)" : "HOLD");
    p[16] = miniRow(holdType, 0, holdUsed);
    p[17] = miniRow(holdType, 1, holdUsed);
    p[19] = fg(LABEL) + (isMuted() ? "♪ off" : "♪ on ") + "  m: sound" + RESET;
    p[20] = fg(LABEL) + "p: pause  q: quit" + RESET;
    return p;
}

struct OverlayLine {
    string text;
    string style;
};

vector<OverlayLine> overlay(const char* t, const char* const* items, int count, int selected, const char* info) {
    vector<OverlayLine> o;
    o.push_back({"", ""});
    o.push_back({t, BOLD + fg(220)});
    if (info) o.push_back({info, fg(214)});
    o.push_back({"", ""});
    for (int i = 0; i < count; i++) {
        if (i == selected) o.push_back({string("> ") + items[i] + " <", BOLD + bg(SELECT_BG) + fg(231)});
        else o.push_back({items[i], fg(252)});
    }
    o.push_back({"", ""});
    return o;
}

const char* FONT[6][5] = {
    {"###", ".#.", ".#.", ".#.", ".#."},
    {"###", "#..", "##.", "#..", "###"},
    {"##.", "#.#", "##.", "#.#", "#.#"},
    {"##.", "#.#", "##.", "#.#", "#.#"},
    {"###", ".#.", ".#.", ".#.", "###"},
    {"###", "#..", "###", "..#", "###"},
};

void bigTitle(vector<string>& lines) {
    const int width = 6 * 6 + 5;
    for (int row = 0; row < 5; row++) {
        string s = indent(width);
        for (int l = 0; l < 6; l++) {
            for (int c = 0; c < 3; c++) s += FONT[l][row][c] == '#' ? fg(colors[l]) + "██" : string("  ");
            if (l < 5) s += " ";
        }
        lines.push_back(s + RESET);
    }
}

void menuLine(vector<string>& lines, const string& text, bool selected) {
    const int width = 20;
    string body = centerText(selected ? "> " + text + " <" : text, width);
    lines.push_back(indent(width) + (selected ? BOLD + bg(SELECT_BG) + fg(231) : fg(250)) + body + RESET);
}

void centered(vector<string>& lines, const string& text, const string& style) {
    lines.push_back(indent(text.size()) + style + text + RESET);
}

}

void flashBoard(int color, int ms) {
    flashColor = color;
    flashUntil = nowMs() + ms;
}

bool flashing() {
    return nowMs() < flashUntil + 20;
}

void clearScreen() {
    const char* s = "\x1b[2J";
    ssize_t w = write(STDOUT_FILENO, s, 4);
    (void)w;
}

void drawStart(int selected) {
    if (tooSmall()) return;
    const char* items[3] = {"Play", "How to play", "Quit"};
    vector<string> lines;
    lines.push_back("");
    lines.push_back("");
    bigTitle(lines);
    lines.push_back("");
    centered(lines, "falling blocks, terminal edition", fg(LABEL));
    lines.push_back("");
    lines.push_back("");
    for (int i = 0; i < 3; i++) {
        menuLine(lines, items[i], i == selected);
        lines.push_back("");
    }
    centered(lines, "High score: " + to_string(highScore), fg(214));
    lines.push_back("");
    centered(lines, "Up/Down choose   Enter select", fg(240));
    centered(lines, string("m: sound ") + (isMuted() ? "off" : "on"), fg(240));
    present(lines);
}

void drawHelp() {
    if (tooSmall()) return;
    const char* rows[][2] = {
        {"Left  / a", "Move left"},
        {"Right / d", "Move right"},
        {"Up    / w", "Rotate"},
        {"Down  / s", "Soft drop (+1 per row)"},
        {"Space", "Hard drop (+2 per row)"},
        {"c", "Hold piece (once per piece)"},
        {"p / Esc", "Pause"},
        {"m", "Music and sound on/off"},
        {"r", "Restart"},
        {"q", "Quit"},
    };
    vector<string> lines;
    lines.push_back("");
    centered(lines, "HOW TO PLAY", BOLD + fg(220));
    lines.push_back("");
    for (auto& r : rows) {
        string k = r[0];
        lines.push_back(indent(38) + BOLD + fg(81) + k + string(12 - k.size(), ' ') + RESET + fg(252) + r[1]);
    }
    lines.push_back("");
    centered(lines, "Fill a row to clear it.", fg(LABEL));
    centered(lines, "1/2/3/4 rows: 100/300/500/800 x level.", fg(LABEL));
    centered(lines, "Every cleared row raises the level and speed.", fg(LABEL));
    lines.push_back("");
    centered(lines, "Press any key to go back", fg(240));
    present(lines);
}

void drawGame(const char* t, const char* const* items, int count, int selected, const char* info) {
    if (tooSmall()) return;
    bool showPiece = !gameOver;
    int ghostY = showPiece ? py + dropDistance() : py;
    vector<OverlayLine> o;
    int top = 0;
    if (t) {
        o = overlay(t, items, count, selected, info);
        top = (H - (int)o.size()) / 2;
    }
    vector<string> p = panel();
    string frame = fg(nowMs() < flashUntil ? flashColor : FRAME);
    vector<string> lines;
    lines.push_back("  " + frame + "╔" + repeat("═", W * 2) + "╗" + RESET + "  " + p[0]);
    for (int y = 0; y < H; y++) {
        string mid;
        int k = y - top;
        if (t && k >= 0 && k < (int)o.size()) mid = bg(OVERLAY_BG) + o[k].style + centerText(o[k].text, W * 2) + RESET;
        else mid = boardRow(y, showPiece, ghostY);
        lines.push_back("  " + frame + "║" + RESET + mid + frame + "║" + RESET + "  " + p[y + 1]);
    }
    lines.push_back("  " + frame + "╚" + repeat("═", W * 2) + "╝" + RESET + "  " + p[H + 1]);
    lines.push_back(fg(240) + "  <- -> move  ^ rotate  v soft  Space drop  c hold");
    present(lines);
}
