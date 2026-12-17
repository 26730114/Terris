#include <cassert>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <limits>
#include <cstdlib>
#include <unistd.h>

#include "../src/blocks.h"
#include "../src/board.h"
#include "../src/game.h"
#include "../src/input.h"

static void clearBoard() {
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++)
            board[y][x] = 0;
}

static void writeTextFile(const char* path, const char* content) {
    std::ofstream fout(path, std::ios::trunc);
    assert(fout.is_open());
    fout << content;
}

int main() {
    char tmpHighScore[] = "/tmp/terris_test_highscore.XXXXXX";
    const int fd = mkstemp(tmpHighScore);
    if (fd < 0) {
        std::perror("mkstemp");
        return 1;
    }
    close(fd);
    HIGHSCORE_FILE = tmpHighScore;
    highScore = 0;

    // TC-01: Boundary and collision checks in fits()
    resetGame();
    loadPiece(1); // O-piece (2x2 at top-left of 4x4)
    assert(fits(cur, 0, 0));
    assert(!fits(cur, -1, 0));
    assert(!fits(cur, W - 1, 0));
    assert(!fits(cur, 0, H - 1));
    board[5][5] = 1;
    assert(!fits(cur, 4, 4));
    assert(fits(cur, 0, 4));

    // TC-02: Rotation succeeds when clear and is blocked when all kicks collide
    resetGame();
    loadPiece(2); // T-piece
    px = 4; py = 4;
    int before[4][4];
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            before[i][j] = cur[i][j];
    rotate();
    bool changed = false;
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (before[i][j] != cur[i][j]) changed = true;
    assert(changed);

    // Block rotation across all wall-kick offsets
    resetGame();
    loadPiece(0); // I-piece horizontal at row 1
    px = 0; py = 0;
    for (int y = 0; y < 4; y++)
        for (int x = 0; x < 5; x++) board[y][x] = 1;
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            before[i][j] = cur[i][j];
    rotate();
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            assert(before[i][j] == cur[i][j]);

    // A rejected turn must also restore the active Block object. Clear the
    // obstacles and retry: it should take one clockwise turn, not two.
    initBoard();
    px = 3; py = 5;
    rotate();
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            assert(cur[i][j] == (j == 2));

    // TC-03: Single line clear and row shift
    resetGame();
    clearBoard();
    for (int x = 0; x < W; x++) board[H - 1][x] = 1;
    board[H - 2][0] = 1; // partial row above
    loadPiece(1);        // O-piece placed at top so it doesn't touch bottom
    px = 4; py = 0;
    lockPiece();
    assert(totalLines == 1);
    assert(score == 100);
    assert(board[H - 1][0] == 1);
    assert(board[H - 1][1] == 0);

    // TC-04: 4-line clear (Tetris)
    resetGame();
    clearBoard();
    for (int y = H - 4; y < H; y++)
        for (int x = 0; x < W; x++)
            board[y][x] = 1;
    loadPiece(1);
    px = 0; py = 0;
    lockPiece();
    assert(totalLines == 4);
    assert(score == 800);

    // Scoring uses the current level before the line clear advances it.
    resetGame();
    level = 3;
    totalLines = 2;
    for (int x = 0; x < W; ++x) board[H - 1][x] = 1;
    loadPiece(1);
    assert(lockPiece() == 1);
    assert(score == 300);
    assert(level == 4 && totalLines == 3);

    // TC-05: Line clear scoring table
    assert(calcLineScore(-1, 1) == 0);
    assert(calcLineScore(0, 2) == 0);
    assert(calcLineScore(1, 2) == 200);
    assert(calcLineScore(2, 2) == 600);
    assert(calcLineScore(3, 2) == 1000);
    assert(calcLineScore(4, 2) == 1600);
    assert(calcLineScore(5, 2) == 1600);

    // TC-06: Drop scoring
    score = 0;
    addDropScore(0, false);
    addDropScore(-2, true);
    assert(score == 0);
    addDropScore(3, false);
    assert(score == 3);
    addDropScore(5, true);
    assert(score == 13);

    // TC-07: Level progression and drop tick speed scaling
    assert(calcLevel(0) == 1);
    assert(calcLevel(1) == 2);
    assert(calcLevel(9) == 10);
    assert(calcLevel(25) == 26);
    assert(getDropTicks(1) == 10);
    assert(getDropTicks(5) == 6);
    assert(getDropTicks(9) == 2);
    assert(getDropTicks(15) == 2);

    // TC-08: Game over detection when spawn area is blocked
    resetGame();
    for (int y = 0; y < 2; y++)
        for (int x = 0; x < W; x++)
            board[y][x] = 1;
    assert(!spawn());

    // Locking at the bottom must end the game when the next spawn is blocked.
    resetGame();
    initBoard();
    for (int x = 0; x < W; ++x) {
        // Leave a gap so these rows will not be cleared by lockPiece().
        if (x != 0) board[0][x] = board[1][x] = 1;
    }
    loadPiece(1);
    px = 4;
    py = H - 2;
    assert(stepDown() == 0);
    assert(gameOver);

    // TC-09: Full state reset via resetGame()
    score = 999;
    level = 4;
    totalLines = 35;
    gameOver = true;
    resetGame();
    assert(!gameOver);
    assert(score == 0);
    assert(level == 1);
    assert(totalLines == 0);
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++)
            assert(board[y][x] == 0);
    assert(fits(cur, px, py));

    // TC-11: High score file persistence & resilience to missing/corrupted files
    std::remove(tmpHighScore);
    assert(loadHighScore(tmpHighScore) == 0); // missing file -> 0

    highScore = 0;
    score = 1250;
    updateHighScore(tmpHighScore);
    assert(highScore == 1250);
    assert(loadHighScore(tmpHighScore) == 1250);

    score = 400; // lower score must not overwrite saved high score
    updateHighScore(tmpHighScore);
    assert(highScore == 1250);
    assert(loadHighScore(tmpHighScore) == 1250);

    writeTextFile(tmpHighScore, "");
    assert(loadHighScore(tmpHighScore) == 0); // empty file -> 0

    writeTextFile(tmpHighScore, "corrupted_text\n");
    assert(loadHighScore(tmpHighScore) == 0); // non-numeric -> 0

    writeTextFile(tmpHighScore, "500abc\n");
    assert(loadHighScore(tmpHighScore) == 0); // trailing garbage -> 0

    writeTextFile(tmpHighScore, "-250\n");
    assert(loadHighScore(tmpHighScore) == 0); // negative value -> 0

    writeTextFile(tmpHighScore, "999999999999\n");
    assert(loadHighScore(tmpHighScore) == 2147483647); // clamp to INT_MAX

    writeTextFile(tmpHighScore, "500 600\n");
    assert(loadHighScore(tmpHighScore) == 0); // multiple values -> invalid

    writeTextFile(tmpHighScore, "9999999999999999999999999999999\n");
    assert(loadHighScore(tmpHighScore) == std::numeric_limits<int>::max());

    writeTextFile(tmpHighScore, "  +500  \n");
    assert(loadHighScore(tmpHighScore) == 500);

    // TC-12: Board helpers and 7 tetromino definitions + colors
    resetGame();
    board[3][4] = 5;
    assert(getCell(4, 3) == 5);
    assert(getCell(0, 0) == 0);
    assert(getCell(-1, 0) == -1);
    assert(getCell(W, 0) == -1);
    assert(getCell(0, H) == -1);
    initBoard();
    assert(getCell(4, 3) == 0);
    int cellCount[7] = {0};
    for (int k = 0; k < 7; k++) {
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                cellCount[k] += shapes[k][i][j];
        assert(cellCount[k] == 4);
        for (int m = 0; m < k; m++) assert(colors[k] != colors[m]);
    }
    loadPiece(2);
    px = 0; py = 0;
    lockPiece();
    assert(getCell(1, 0) == 3);

    // TC-13: Wall kick and O-piece rotation invariance
    resetGame();
    initBoard();
    loadPiece(1);
    px = 4; py = 4;
    rotate();
    assert(px == 4);
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            assert(cur[i][j] == shapes[1][i][j]);

    initBoard();
    loadPiece(0);
    px = 3; py = 5;
    rotate();
    for (int i = 0; i < 4; i++) assert(cur[i][2] == 1);
    px = 7;
    rotate();
    assert(px == 6);
    assert(fits(cur, px, py));
    loadPiece(0);
    px = 3;
    rotate();
    px = -2;
    rotate();
    assert(px == 0);
    assert(fits(cur, px, py));

    // TC-14: Drop distance calculation
    initBoard();
    loadPiece(1);
    px = 0; py = 0;
    assert(dropDistance() == H - 2);
    board[10][0] = 1;
    assert(dropDistance() == 8);
    py = 8;
    assert(dropDistance() == 0);

    // TC-15: Cleared row return count and non-consecutive row clearing
    resetGame();
    initBoard();
    for (int x = 0; x < W; x++) board[H - 1][x] = board[H - 3][x] = 1;
    board[H - 2][0] = 1;
    loadPiece(1);
    px = 4; py = 0;
    assert(lockPiece() == 2);
    assert(totalLines == 2);
    assert(board[H - 1][0] == 1);
    assert(board[H - 1][1] == 0);
    assert(board[H - 2][0] == 0);
    assert(board[2][4] != 0 && board[3][5] != 0);
    assert(board[0][4] == 0 && board[1][4] == 0);

    initBoard();
    loadPiece(1);
    px = 0; py = H - 2;
    assert(lockPiece() == 0);

    resetBag();
    for (int round = 0; round < 3; round++) {
        int seen[7] = {0};
        for (int k = 0; k < 7; k++) {
            initBoard();
            int expected = peekNext();
            assert(expected >= 0 && expected < 7);
            assert(peekNext() == expected);
            assert(spawn());
            assert(curType == expected);
            for (int i = 0; i < 4; i++)
                for (int j = 0; j < 4; j++)
                    assert(cur[i][j] == shapes[expected][i][j]);
            seen[curType]++;
        }
        for (int t = 0; t < 7; t++) assert(seen[t] == 1);
    }
    spawn();
    spawn();
    resetGame();
    int afterReset[7] = {0};
    afterReset[curType]++;
    for (int k = 0; k < 6; k++) {
        initBoard();
        spawn();
        afterReset[curType]++;
    }
    for (int t = 0; t < 7; t++) assert(afterReset[t] == 1);

    resetGame();
    assert(holdType == -1 && !holdUsed);
    int firstType = curType;
    int nextBefore = peekNext();
    assert(hold());
    assert(holdType == firstType);
    assert(curType == nextBefore);
    assert(holdUsed);
    int secondType = curType;
    px = 5; py = 6;
    assert(hold());
    assert(curType == secondType && holdType == firstType && px == 5 && py == 6);
    initBoard();
    stepDown();
    while (stepDown() < 0) {}
    assert(!holdUsed);
    int third = curType;
    assert(hold());
    assert(curType == firstType && holdType == third);
    assert(px == 3 && py == 0);

    resetGame();
    initBoard();
    score = 0;
    loadPiece(1);
    int lockedType = curType;
    int expectedNext = peekNext();
    int d = dropDistance();
    assert(d == H - 2);
    int ghostY = py + d;
    assert(fits(cur, px, ghostY) && !fits(cur, px, ghostY + 1));
    assert(hardDrop() == 0);
    assert(score == 2 * (H - 2));
    assert(board[H - 1][3] == lockedType + 1 && board[H - 2][4] == lockedType + 1);
    assert(curType == expectedNext && py == 0);

    resetGame();
    initBoard();
    for (int x = 0; x < W; x++) if (x != 4 && x != 5) board[H - 1][x] = 1;
    loadPiece(1);
    px = 4; py = 0;
    score = 0;
    assert(hardDrop() == 1);
    assert(totalLines == 1);
    assert(score == 2 * (H - 2) + 100);

    resetGame();
    initBoard();
    loadPiece(2);
    px = 3; py = 0;
    assert(stepDown() == -1 && py == 1);

    // TC-19: T-piece returns to its original shape after four rotations
    {
        Block* t = makeBlock(2);
        int original[4][4], turned[4][4];
        t->copyTo(original);
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                assert(original[i][j] == shapes[2][i][j]);
        t->rotate();
        t->copyTo(turned);
        const int clockwise[4][4] = {{0, 1, 0}, {0, 1, 1}, {0, 1, 0}};
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                assert(turned[i][j] == clockwise[i][j]);
        for (int k = 0; k < 3; k++) t->rotate();
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                assert(t->cell(i, j) == original[i][j]);
        delete t;
    }

    // TC-20: O-piece does not change when rotated
    {
        Block* o = makeBlock(1);
        assert(o->type() == 1);
        o->rotate();
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                assert(o->cell(i, j) == shapes[1][i][j]);
        delete o;
    }

    // TC-21: I-piece rotates inside the 4 x 4 box
    {
        Block* bar = makeBlock(0);
        assert(bar->type() == 0);
        bar->rotate();
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                assert(bar->cell(i, j) == (j == 2));
        bar->rotate();
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                assert(bar->cell(i, j) == (i == 2));
        for (int k = 0; k < 2; k++) bar->rotate();
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                assert(bar->cell(i, j) == shapes[0][i][j]);
        delete bar;
    }

    {
        resetGame();
        clearBoard();
        for (int x = 2; x <= 4; x++) board[H - 3][x] = 1;
        loadPiece(6);
        px = 5;
        py = H - 3;
        assert(!lockReady(1000));
        py++;
        assert(!fits(cur, px, py + 1));
        assert(!lockReady(1000));
        assert(!lockReady(1000 + LOCK_DELAY_MS - 1));
        assert(fits(cur, px - 1, py));
        px--;
        extendLockDelay();
        assert(!lockReady(1000 + LOCK_DELAY_MS));
        assert(lockReady(1000 + 2 * LOCK_DELAY_MS));
        resetLockDelay();
        for (int k = 0; k < MAX_LOCK_RESETS; k++) {
            assert(!lockReady(5000));
            extendLockDelay();
        }
        assert(!lockReady(5000));
        extendLockDelay();
        assert(lockReady(5000 + LOCK_DELAY_MS));
        stepDown();
        assert(board[H - 1][4] == 7);
        assert(!lockReady(9000));
    }

    for (int type = 0; type < 7; type++) {
        resetGame();
        clearBoard();
        loadPiece(type);
        py += dropDistance();
        int flat[4][4];
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++) flat[i][j] = cur[i][j];
        rotate();
        bool turned = false;
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                if (flat[i][j] != cur[i][j]) turned = true;
        assert(turned == (type != 1));
        assert(fits(cur, px, py) && !fits(cur, px, py + 1));
    }

    {
        resetGame();
        clearBoard();
        board[12][3] = board[12][4] = 1;
        loadPiece(1);
        py = 10;
        for (int k = 0; k < MAX_LOCK_RESETS; k++) {
            assert(!lockReady(1000));
            extendLockDelay();
        }
        assert(!lockReady(1000));
        px = 6;
        extendLockDelay();
        py = H - 2;
        assert(!lockReady(3000));
        assert(!lockReady(3000 + LOCK_DELAY_MS - 1));
        assert(lockReady(3000 + LOCK_DELAY_MS));
    }

    {
        int fds[2];
        assert(pipe(fds) == 0);
        const char keys[] = "\x1b[1;2D\x1b[1;2C\x1b[1;2A\x1b[1;2B\x1b[3~\x1b[Da";
        assert(write(fds[1], keys, sizeof keys - 1) == (ssize_t)(sizeof keys - 1));
        close(fds[1]);
        assert(dup2(fds[0], STDIN_FILENO) == STDIN_FILENO);
        close(fds[0]);
        const int expected[] = {KEY_LEFT, KEY_RIGHT, KEY_UP, KEY_DOWN, KEY_LEFT, 'a', KEY_NONE};
        for (int key : expected) assert(readKey() == key);
    }

    std::remove(tmpHighScore);

    std::cout << "ALL_TETRIS_TESTS_PASSED (26/26)" << std::endl;
    return 0;
}
