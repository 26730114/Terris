#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <unistd.h>
using namespace std;

const int W = 10, H = 20;
const char* HIGHSCORE_FILE = "highscore.txt";
int board[H][W];
int shapes[7][4][4] = {
    {{0,0,0,0},{1,1,1,1}},
    {{1,1},{1,1}},
    {{0,1,0},{1,1,1}},
    {{0,1,1},{1,1,0}},
    {{1,1,0},{0,1,1}},
    {{1,0,0},{1,1,1}},
    {{0,0,1},{1,1,1}}
};
int colors[7] = {36, 33, 35, 32, 31, 34, 37};
int cur[4][4], curType, px, py, score = 0, level = 1, totalLines = 0, highScore = 0;
bool gameOver = false;

int loadHighScore(const char* path = HIGHSCORE_FILE) {
    ifstream fin(path);
    if (!fin.is_open()) return 0;
    string token;
    if (!(fin >> token)) return 0;
    try {
        size_t idx = 0;
        long long val = stoll(token, &idx);
        if (idx != token.size() || val < 0) return 0;
        if (val > 2147483647LL) return 2147483647;
        return static_cast<int>(val);
    } catch (...) {
        return 0;
    }
}

void saveHighScore(int value, const char* path = HIGHSCORE_FILE) {
    ofstream fout(path);
    if (fout.is_open()) fout << value << "\n";
}

void updateHighScore(const char* path = HIGHSCORE_FILE) {
    if (score > highScore) {
        highScore = score;
        saveHighScore(highScore, path);
    }
}

int calcLineScore(int linesCleared, int curLevel) {
    static const int table[5] = {0, 100, 300, 500, 800};
    if (linesCleared < 0) return 0;
    if (linesCleared > 4) linesCleared = 4;
    return table[linesCleared] * curLevel;
}

void addDropScore(int cells, bool isHardDrop) {
    if (cells <= 0) return;
    score += cells * (isHardDrop ? 2 : 1);
    updateHighScore();
}

int calcLevel(int lines) {
    return 1 + lines / 10;
}

int getDropTicks(int curLevel) {
    int ticks = 11 - curLevel;
    return ticks < 2 ? 2 : ticks;
}

void initBoard() {
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++)
            board[y][x] = 0;
}

int getCell(int x, int y) {
    if (x < 0 || x >= W || y < 0 || y >= H) return -1;
    return board[y][x];
}

bool fits(int s[4][4], int x, int y) {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (s[i][j] && getCell(x + j, y + i)) return false;
    return true;
}

bool spawn() {
    curType = rand() % 7;
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            cur[i][j] = shapes[curType][i][j];
    px = 3; py = 0;
    return fits(cur, px, py);
}

void resetGame() {
    updateHighScore();
    initBoard();
    score = 0;
    level = 1;
    totalLines = 0;
    gameOver = false;
    if (!spawn()) gameOver = true;
}

void rotate() {
    int n = 0, r[4][4] = {};
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (cur[i][j]) {
                if (i >= n) n = i + 1;
                if (j >= n) n = j + 1;
            }
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            r[j][n - 1 - i] = cur[i][j];
    int kicks[5] = {0, -1, 1, -2, 2};
    for (int k : kicks)
        if (fits(r, px + k, py)) {
            px += k;
            for (int i = 0; i < 4; i++)
                for (int j = 0; j < 4; j++)
                    cur[i][j] = r[i][j];
            return;
        }
}

int dropDistance() {
    int d = 0;
    while (fits(cur, px, py + d + 1)) d++;
    return d;
}

int lockPiece() {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (cur[i][j]) board[py + i][px + j] = curType + 1;
    int cleared = 0;
    for (int y = H - 1; y >= 0; y--) {
        bool full = true;
        for (int x = 0; x < W; x++) if (!board[y][x]) full = false;
        if (full) {
            for (int k = y; k > 0; k--)
                for (int x = 0; x < W; x++) board[k][x] = board[k - 1][x];
            for (int x = 0; x < W; x++) board[0][x] = 0;
            cleared++;
            y++;
        }
    }
    if (cleared > 0) {
        score += calcLineScore(cleared, level);
        totalLines += cleared;
        level = calcLevel(totalLines);
        updateHighScore();
    }
    return cleared;
}

void draw() {
    system("clear");
    for (int y = 0; y < H; y++) {
        cout << "|";
        for (int x = 0; x < W; x++) {
            int i = y - py, j = x - px;
            bool c = !gameOver && i >= 0 && i < 4 && j >= 0 && j < 4 && cur[i][j];
            cout << (board[y][x] || c ? "#" : " ");
        }
        cout << "|";
        if (y == 1) cout << "  Score: " << score;
        else if (y == 2) cout << "  Level: " << level;
        else if (y == 3) cout << "  Lines: " << totalLines;
        else if (y == 4) cout << "  High Score: " << highScore;
        cout << "\n";
    }
    cout << "+----------+\n";
    if (gameOver)
        cout << "Game Over! Score: " << score << " | High Score: " << highScore << " | Press R to restart, Q to quit\n";
    cout << flush;
}

int main() {
    srand(getpid());
    highScore = loadHighScore();
    system("stty -icanon -echo min 0 time 0");
    resetGame();
    int tick = 0;
    char c;
    while (true) {
        while (read(0, &c, 1) == 1) {
            if (c == 'q' || c == 'Q') {
                updateHighScore();
                system("stty sane");
                return 0;
            }
            if (c == 'r' || c == 'R') { resetGame(); tick = 0; continue; }
            if (gameOver) continue;
            if (c == 'a' && fits(cur, px - 1, py)) px--;
            if (c == 'd' && fits(cur, px + 1, py)) px++;
            if (c == 's' && fits(cur, px, py + 1)) {
                py++;
                addDropScore(1, false);
            }
            if (c == 'w') rotate();
        }
        if (!gameOver && ++tick >= getDropTicks(level)) {
            tick = 0;
            if (fits(cur, px, py + 1)) py++;
            else {
                lockPiece();
                if (!spawn()) gameOver = true;
            }
        }
        draw();
        usleep(50000);
    }
    updateHighScore();
    system("stty sane");
    return 0;
}
