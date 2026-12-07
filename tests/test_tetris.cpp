#include <cassert>
#include <cstdio>
#include <fstream>
#include <iostream>

#define main tetris_main
#include "../Tetris.cpp"
#undef main

static void clearBoard() {
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++)
            board[y][x] = 0;
}

static void loadShape(int idx) {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            cur[i][j] = shapes[idx][i][j];
}

static void writeTextFile(const char* path, const char* content) {
    std::ofstream fout(path, std::ios::trunc);
    assert(fout.is_open());
    fout << content;
}

int main() {
    const char* tmpHighScore = "/tmp/terris_test_highscore.txt";
    HIGHSCORE_FILE = tmpHighScore;
    std::remove(tmpHighScore);
    highScore = 0;

    // TC-01: Boundary and collision checks in fits()
    resetGame();
    loadShape(1); // O-piece (2x2 at top-left of 4x4)
    assert(fits(cur, 0, 0));
    assert(!fits(cur, -1, 0));
    assert(!fits(cur, W - 1, 0));
    assert(!fits(cur, 0, H - 1));
    board[5][5] = 1;
    assert(!fits(cur, 4, 4));
    assert(fits(cur, 0, 4));

    // TC-02: Rotation succeeds when clear and is blocked near wall/obstacle
    resetGame();
    loadShape(2); // T-piece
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

    // Block rotation with occupied column
    resetGame();
    loadShape(0); // I-piece horizontal at row 1
    px = 0; py = 0;
    for (int y = 0; y < 4; y++) board[y][2] = 1;
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            before[i][j] = cur[i][j];
    rotate();
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            assert(before[i][j] == cur[i][j]);

    // TC-03: Single line clear and non-consecutive 2-line clear with row shift
    resetGame();
    clearBoard();
    for (int x = 0; x < W; x++) board[H - 1][x] = 1;
    board[H - 2][0] = 1; // partial row above
    loadShape(1);        // O-piece placed at top so it doesn't touch bottom
    px = 4; py = 0;
    lockPiece();
    assert(totalLines == 1);
    assert(score == 100);
    assert(board[H - 1][0] == 1);
    assert(board[H - 1][1] == 0);

    // Non-consecutive 2-line clear (rows H-1 and H-3 full, H-2 and H-4 partial)
    resetGame();
    clearBoard();
    for (int x = 0; x < W; x++) {
        board[H - 1][x] = 1;
        board[H - 3][x] = 1;
    }
    board[H - 2][2] = 1;
    board[H - 4][5] = 1;
    loadShape(1);
    px = 0; py = 0;
    lockPiece();
    assert(totalLines == 2);
    assert(score == 300);
    assert(board[H - 1][2] == 1);
    assert(board[H - 2][5] == 1);

    // TC-04: 4-line clear (Tetris)
    resetGame();
    clearBoard();
    for (int y = H - 4; y < H; y++)
        for (int x = 0; x < W; x++)
            board[y][x] = 1;
    loadShape(1);
    px = 0; py = 0;
    lockPiece();
    assert(totalLines == 4);
    assert(score == 800);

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
    assert(calcLevel(9) == 1);
    assert(calcLevel(10) == 2);
    assert(calcLevel(25) == 3);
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

    std::remove(tmpHighScore);

    std::cout << "ALL_TETRIS_TESTS_PASSED (10/10)" << std::endl;
    return 0;
}
