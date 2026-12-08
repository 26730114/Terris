#include "board.h"
#include "game.h"
#include "input.h"
#include "render.h"
#include <cstdlib>
#include <unistd.h>

int main() {
    srand(getpid());
    highScore = loadHighScore();
    startInput();
    resetGame();
    int tick = 0;
    char c;
    while (true) {
        while (readKey(c)) {
            if (c == 'q' || c == 'Q') {
                updateHighScore();
                stopInput();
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
    stopInput();
    return 0;
}
