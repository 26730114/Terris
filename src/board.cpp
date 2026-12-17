#include "board.h"
#include "blocks.h"
#include <cstdlib>
#include <memory>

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
int colors[7] = {51, 220, 135, 46, 196, 33, 208};
int cur[4][4], curType, px, py;
// cur is the read-only snapshot used by collision, locking, and rendering.
static std::unique_ptr<Block> fallingBlock;
int holdType = -1;
bool holdUsed = false;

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

int bag[7], bagPos = 7, nextType = -1;

int drawFromBag() {
    if (bagPos == 7) {
        for (int i = 0; i < 7; i++) bag[i] = i;
        for (int i = 6; i > 0; i--) {
            int j = rand() % (i + 1);
            int t = bag[i]; bag[i] = bag[j]; bag[j] = t;
        }
        bagPos = 0;
    }
    return bag[bagPos++];
}

int peekNext() {
    if (nextType < 0) nextType = drawFromBag();
    return nextType;
}

void resetBag() {
    bagPos = 7;
    nextType = -1;
}

void loadPiece(int type) {
    fallingBlock.reset(makeBlock(type));
    curType = fallingBlock->type();
    fallingBlock->copyTo(cur);
    px = 3; py = 0;
}

bool spawn() {
    int type = peekNext();
    nextType = drawFromBag();
    loadPiece(type);
    holdUsed = false;
    return fits(cur, px, py);
}

bool hold() {
    if (holdUsed) return true;
    int type = curType;
    if (holdType < 0) {
        holdType = type;
        if (!spawn()) return false;
    } else {
        loadPiece(holdType);
        holdType = type;
        if (!fits(cur, px, py)) return false;
    }
    holdUsed = true;
    return true;
}

void rotate() {
    if (!fallingBlock) return;

    fallingBlock->rotate();
    int rotated[4][4];
    fallingBlock->copyTo(rotated);
    const int kicks[] = {0, -1, 1, -2, 2};
    const int maxLift = curType == 0 ? 2 : 1;
    for (int lift = 0; lift <= maxLift; lift++) {
        for (int kick : kicks) {
            if (fits(rotated, px + kick, py - lift)) {
                px += kick;
                py -= lift;
                fallingBlock->copyTo(cur);
                return;
            }
        }
    }

    // Undo the candidate turn. The gameplay snapshot and position stay unchanged.
    for (int i = 0; i < 3; ++i) fallingBlock->rotate();
}

int dropDistance() {
    int d = 0;
    while (fits(cur, px, py + d + 1)) d++;
    return d;
}

int clearRows() {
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
    return cleared;
}
