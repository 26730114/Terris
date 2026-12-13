#include <cassert>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <typeinfo>

#include "../src/board.h"
#include "../src/blocks.h"
#include "../src/game.h"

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

    // TC-02: Rotation succeeds when clear and is blocked when all kicks collide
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

    // Block rotation across all wall-kick offsets
    resetGame();
    loadShape(0); // I-piece horizontal at row 1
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

    // TC-03: Single line clear and row shift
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
    curType = 2;
    loadShape(2);
    px = 0; py = 0;
    lockPiece();
    assert(getCell(1, 0) == 3);

    // TC-13: Wall kick and O-piece rotation invariance
    resetGame();
    initBoard();
    loadShape(1);
    px = 4; py = 4;
    rotate();
    assert(px == 4);
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            assert(cur[i][j] == shapes[1][i][j]);

    initBoard();
    loadShape(0);
    px = 3; py = 5;
    rotate();
    for (int i = 0; i < 4; i++) assert(cur[i][2] == 1);
    px = 7;
    rotate();
    assert(px == 6);
    assert(fits(cur, px, py));
    loadShape(0);
    px = 3;
    rotate();
    px = -2;
    rotate();
    assert(px == 0);
    assert(fits(cur, px, py));

    // TC-14: Drop distance calculation
    initBoard();
    loadShape(1);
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
    loadShape(1);
    px = 4; py = 0;
    assert(lockPiece() == 2);
    assert(totalLines == 2);
    assert(board[H - 1][0] == 1);
    assert(board[H - 1][1] == 0);
    assert(board[H - 2][0] == 0);
    assert(board[2][4] != 0 && board[3][5] != 0);
    assert(board[0][4] == 0 && board[1][4] == 0);

    initBoard();
    loadShape(1);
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

    // TC-19: Base Block copies and rotates a T shape in a 3x3 frame
    for (int type = 0; type < 7; type++) {
        Block copiedBlock(type);
        assert(copiedBlock.type() == type);
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                assert(copiedBlock.cell(i, j) == shapes[type][i][j]);
    }
    Block tBlock(2);
    int originalT[4][4];
    tBlock.copyTo(originalT);
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            assert(originalT[i][j] == shapes[2][i][j]);
    tBlock.rotate();
    const int rotatedT[4][4] = {
        {0, 1, 0, 0},
        {0, 1, 1, 0},
        {0, 1, 0, 0},
        {0, 0, 0, 0}
    };
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            assert(tBlock.cell(i, j) == rotatedT[i][j]);
    for (int turn = 0; turn < 3; turn++) tBlock.rotate();
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            assert(tBlock.cell(i, j) == originalT[i][j]);

    // TC-20: O rotation is invariant and the factory creates OBlock
    OBlock oBlock;
    int originalO[4][4];
    oBlock.copyTo(originalO);
    oBlock.rotate();
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            assert(oBlock.cell(i, j) == originalO[i][j]);
    Block* madeO = makeBlock(1);
    assert(dynamic_cast<OBlock*>(madeO) != nullptr);
    delete madeO;

    // TC-21: I rotation uses a 4x4 frame and the factory maps every type
    Block* madeI = makeBlock(0);
    assert(dynamic_cast<IBlock*>(madeI) != nullptr);
    madeI->rotate();
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            assert(madeI->cell(i, j) == (j == 2 ? 1 : 0));
    for (int turn = 0; turn < 3; turn++) madeI->rotate();
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            assert(madeI->cell(i, j) == shapes[0][i][j]);
    delete madeI;
    for (int type = 2; type < 7; type++) {
        Block* fallback = makeBlock(type);
        assert(typeid(*fallback) == typeid(Block));
        delete fallback;
    }

    std::remove(tmpHighScore);

    std::cout << "ALL_TETRIS_TESTS_PASSED (19/19)" << std::endl;
    return 0;
}
