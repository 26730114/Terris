#pragma once

const int W = 10, H = 20;

extern int board[H][W];
extern int shapes[7][4][4];
extern int colors[7];
extern int cur[4][4], curType, px, py;
extern int holdType;
extern bool holdUsed;

void initBoard();
int getCell(int x, int y);
bool fits(int s[4][4], int x, int y);
void loadPiece(int type);
bool spawn();
bool hold();
int peekNext();
void resetBag();
void rotate();
int dropDistance();
int clearRows();
