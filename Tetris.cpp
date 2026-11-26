#include <iostream>
#include <cstdlib>
#include <ctime>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
using namespace std;

const int W = 10, H = 20;
int board[H][W];
int shapes[7][4][4] = {
    {{0,0,0,0},{1,1,1,1},{0,0,0,0},{0,0,0,0}},
    {{1,1,0,0},{1,1,0,0},{0,0,0,0},{0,0,0,0}},
    {{0,1,0,0},{1,1,1,0},{0,0,0,0},{0,0,0,0}},
    {{0,1,1,0},{1,1,0,0},{0,0,0,0},{0,0,0,0}},
    {{1,1,0,0},{0,1,1,0},{0,0,0,0},{0,0,0,0}},
    {{1,0,0,0},{1,1,1,0},{0,0,0,0},{0,0,0,0}},
    {{0,0,1,0},{1,1,1,0},{0,0,0,0},{0,0,0,0}}
};
int cur[4][4], px, py, score = 0;
termios oldt;

void rawMode() {
    tcgetattr(0, &oldt);
    termios t = oldt;
    t.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &t);
    fcntl(0, F_SETFL, O_NONBLOCK);
}

void restore() {
    tcsetattr(0, TCSANOW, &oldt);
    fcntl(0, F_SETFL, 0);
}

bool fits(int s[4][4], int x, int y) {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (s[i][j]) {
                int bx = x + j, by = y + i;
                if (bx < 0 || bx >= W || by >= H) return false;
                if (by >= 0 && board[by][bx]) return false;
            }
    return true;
}

bool spawn() {
    int k = rand() % 7;
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            cur[i][j] = shapes[k][i][j];
    px = 3; py = 0;
    return fits(cur, px, py);
}

void rotate() {
    int r[4][4];
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            r[j][3 - i] = cur[i][j];
    if (fits(r, px, py))
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                cur[i][j] = r[i][j];
}

void lockPiece() {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (cur[i][j] && py + i >= 0) board[py + i][px + j] = 1;
    for (int y = H - 1; y >= 0; y--) {
        bool full = true;
        for (int x = 0; x < W; x++) if (!board[y][x]) full = false;
        if (full) {
            for (int k = y; k > 0; k--)
                for (int x = 0; x < W; x++) board[k][x] = board[k - 1][x];
            for (int x = 0; x < W; x++) board[0][x] = 0;
            score += 100;
            y++;
        }
    }
}

void draw() {
    string out = "\033[H";
    for (int y = 0; y < H; y++) {
        out += "|";
        for (int x = 0; x < W; x++) {
            int i = y - py, j = x - px;
            bool c = i >= 0 && i < 4 && j >= 0 && j < 4 && cur[i][j];
            out += (board[y][x] || c) ? "[]" : " .";
        }
        out += "|\n";
    }
    out += "+--------------------+\nScore: " + to_string(score) + "\na/d: move  w: rotate  s: down  space: drop  q: quit\n";
    cout << out << flush;
}

int main() {
    srand(time(0));
    rawMode();
    cout << "\033[2J\033[?25l";
    spawn();
    int tick = 0;
    while (true) {
        char c;
        while (read(0, &c, 1) == 1) {
            if (c == 'q') { restore(); cout << "\033[?25h"; return 0; }
            if (c == 'a' && fits(cur, px - 1, py)) px--;
            if (c == 'd' && fits(cur, px + 1, py)) px++;
            if (c == 's' && fits(cur, px, py + 1)) py++;
            if (c == 'w') rotate();
            if (c == ' ') while (fits(cur, px, py + 1)) py++;
        }
        if (++tick >= 10) {
            tick = 0;
            if (fits(cur, px, py + 1)) py++;
            else {
                lockPiece();
                if (!spawn()) break;
            }
        }
        draw();
        usleep(50000);
    }
    restore();
    cout << "\033[?25hGame Over! Score: " << score << endl;
    return 0;
}
