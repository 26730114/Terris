#pragma once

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
void resetGame();
int lockPiece();
int stepDown();
int hardDrop();
