#include "game.h"
#include "board.h"
#include <fstream>
#include <string>
using namespace std;

const char* HIGHSCORE_FILE = "highscore.txt";
int score = 0, level = 1, totalLines = 0, highScore = 0;
bool gameOver = false;

int loadHighScore(const char* path) {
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

void saveHighScore(int value, const char* path) {
    ofstream fout(path);
    if (fout.is_open()) fout << value << "\n";
}

void updateHighScore(const char* path) {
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

void resetGame() {
    updateHighScore();
    initBoard();
    resetBag();
    holdType = -1;
    score = 0;
    level = 1;
    totalLines = 0;
    gameOver = false;
    if (!spawn()) gameOver = true;
}

int lockPiece() {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (cur[i][j]) board[py + i][px + j] = curType + 1;
    int cleared = clearRows();
    if (cleared > 0) {
        score += calcLineScore(cleared, level);
        totalLines += cleared;
        level = calcLevel(totalLines);
        updateHighScore();
    }
    return cleared;
}

int stepDown() {
    if (fits(cur, px, py + 1)) {
        py++;
        return -1;
    }
    int cleared = lockPiece();
    if (!spawn()) gameOver = true;
    return cleared;
}

int hardDrop() {
    int d = dropDistance();
    py += d;
    addDropScore(d, true);
    int cleared = lockPiece();
    if (!spawn()) gameOver = true;
    return cleared;
}
