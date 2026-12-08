#include "render.h"
#include "board.h"
#include "game.h"
#include <cstdlib>
#include <iostream>
using namespace std;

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
