#pragma once

const int LOCK_DELAY_MS = 500, MAX_LOCK_RESETS = 15;

extern const char* HIGHSCORE_FILE;
extern int score, level, totalLines, highScore;
extern bool gameOver;

int loadHighScore(const char* path = HIGHSCORE_FILE);
void saveHighScore(int value, const char* path = HIGHSCORE_FILE);
void updateHighScore(const char* path = HIGHSCORE_FILE);
int calcLineScore(int linesCleared, int curLevel);
void addDropScore(int cells, bool isHardDrop);
int calcLevel(int lines);
int getDropTicks(int curLevel);
void resetLockDelay();
void extendLockDelay();
bool lockReady(long long now);
void resetGame();
int lockPiece();
int stepDown();
int hardDrop();
