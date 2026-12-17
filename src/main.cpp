#include "board.h"
#include "game.h"
#include "input.h"
#include "render.h"
#include "sound.h"
#include <chrono>
#include <csignal>
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <unistd.h>

enum Screen { START, HELP, PLAY, PAUSE, OVER };

static long long nowMs() {
    using namespace std::chrono;
    return duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count();
}

static void quitGame() {
    updateHighScore();
    stopMusic();
    stopInput();
    exit(0);
}

static void onSignal(int) {
    stopMusic();
    stopInput();
    _exit(130);
}

static void afterLock(int cleared, int oldLevel) {
    if (cleared < 0) return;
    if (cleared == 0) playSfx(SFX_LOCK);
    else if (cleared == 4) {
        playSfx(SFX_TETRIS);
        flashBoard(220, 260);
    } else {
        playSfx(SFX_CLEAR);
        flashBoard(231, 160);
    }
    if (level > oldLevel) playSfx(SFX_LEVEL);
}

int main() {
    if (!isatty(STDIN_FILENO) || !isatty(STDOUT_FILENO)) {
        std::fputs("Terris needs an interactive terminal.\n", stderr);
        return EXIT_FAILURE;
    }
    srand(getpid());
    highScore = loadHighScore();
    initSound();
    startInput();
    signal(SIGINT, onSignal);
    signal(SIGTERM, onSignal);
    signal(SIGHUP, onSignal);
    resetGame();
    startMusic();

    const char* pauseItems[3] = {"Resume", "Restart", "Quit"};
    const char* overItems[2] = {"Play again", "Quit"};
    Screen screen = START;
    int sel = 0;
    bool dirty = true;
    bool newHigh = false;
    int startHigh = highScore;
    long long lastDrop = nowMs();
    int lastCols = 0, lastRows = 0;

    auto beginGame = [&]() {
        resetGame();
        screen = PLAY;
        newHigh = false;
        startHigh = highScore;
        lastDrop = nowMs();
        startMusic();
    };
    auto checkOver = [&]() {
        if (!gameOver) return;
        newHigh = score > startHigh;
        updateHighScore();
        screen = OVER;
        sel = 0;
        stopMusic();
        playSfx(SFX_OVER);
    };

    while (true) {
        int k;
        while ((k = readKey()) != KEY_NONE) {
            dirty = true;
            if (k == 'm') {
                toggleMute();
                if (screen == PAUSE || screen == OVER) stopMusic();
                continue;
            }
            if (screen == PLAY) {
                int oldLevel = level;
                if (k == 'p' || k == KEY_ESC) {
                    screen = PAUSE;
                    sel = 0;
                    stopMusic();
                    playSfx(SFX_SELECT);
                } else if (k == 'q') {
                    quitGame();
                } else if (k == 'r') {
                    playSfx(SFX_SELECT);
                    beginGame();
                } else if (k == KEY_LEFT || k == 'a') {
                    if (fits(cur, px - 1, py)) { px--; extendLockDelay(); playSfx(SFX_MOVE); }
                } else if (k == KEY_RIGHT || k == 'd') {
                    if (fits(cur, px + 1, py)) { px++; extendLockDelay(); playSfx(SFX_MOVE); }
                } else if (k == KEY_UP || k == 'w' || k == 'x') {
                    int before[4][4];
                    memcpy(before, cur, sizeof before);
                    int bx = px;
                    // Only play the sound for a visible rotation or a successful wall kick.
                    rotate();
                    if (memcmp(before, cur, sizeof before) != 0 || bx != px) {
                        extendLockDelay();
                        playSfx(SFX_ROTATE);
                    }
                } else if (k == KEY_DOWN || k == 's') {
                    if (fits(cur, px, py + 1)) {
                        py++;
                        addDropScore(1, false);
                        lastDrop = nowMs();
                        playSfx(SFX_MOVE);
                    }
                } else if (k == ' ') {
                    playSfx(SFX_DROP);
                    afterLock(hardDrop(), oldLevel);
                    lastDrop = nowMs();
                } else if (k == 'c') {
                    if (!holdUsed) {
                        if (!hold()) gameOver = true;
                        resetLockDelay();
                        playSfx(SFX_HOLD);
                        lastDrop = nowMs();
                    }
                }
                checkOver();
            } else if (screen == HELP) {
                if (k == 'q') quitGame();
                screen = START;
                sel = 1;
                playSfx(SFX_SELECT);
            } else {
                int count = screen == OVER ? 2 : 3;
                if (k == KEY_UP || k == 'w') {
                    sel = (sel + count - 1) % count;
                    playSfx(SFX_MOVE);
                } else if (k == KEY_DOWN || k == 's') {
                    sel = (sel + 1) % count;
                    playSfx(SFX_MOVE);
                } else if (k == 'q') {
                    quitGame();
                } else if (screen == PAUSE && (k == 'p' || k == KEY_ESC)) {
                    screen = PLAY;
                    lastDrop = nowMs();
                    resetLockDelay();
                    startMusic();
                } else if (screen == OVER && k == 'r') {
                    beginGame();
                } else if (k == KEY_ENTER || (k == ' ' && screen != OVER)) {
                    playSfx(SFX_SELECT);
                    if (screen == START) {
                        if (sel == 0) beginGame();
                        else if (sel == 1) screen = HELP;
                        else quitGame();
                    } else if (screen == PAUSE) {
                        if (sel == 0) {
                            screen = PLAY;
                            lastDrop = nowMs();
                            resetLockDelay();
                            startMusic();
                        } else if (sel == 1) beginGame();
                        else quitGame();
                    } else {
                        if (sel == 0) beginGame();
                        else quitGame();
                    }
                }
            }
        }

        bool fallDue = nowMs() - lastDrop >= getDropTicks(level) * 50LL;
        if (screen == PLAY && (fits(cur, px, py + 1) ? fallDue : lockReady(nowMs()))) {
            lastDrop = nowMs();
            int oldLevel = level;
            afterLock(stepDown(), oldLevel);
            checkOver();
            dirty = true;
        }

        updateMusic();

        int cols, rows;
        if (terminalSize(cols, rows) && (cols != lastCols || rows != lastRows)) {
            lastCols = cols;
            lastRows = rows;
            clearScreen();
            dirty = true;
        }

        if (flashing()) dirty = true;

        if (dirty) {
            dirty = false;
            if (screen == START) drawStart(sel);
            else if (screen == HELP) drawHelp();
            else if (screen == PLAY) drawGame(nullptr, nullptr, 0, 0, nullptr);
            else if (screen == PAUSE) drawGame("PAUSED", pauseItems, 3, sel, nullptr);
            else drawGame("GAME OVER", overItems, 2, sel, newHigh ? "New high score!" : nullptr);
        }
        usleep(8000);
    }
}
