#pragma once

void clearScreen();
void flashBoard(int color, int ms);
bool flashing();
void drawStart(int selected);
void drawHelp();
void drawGame(const char* title, const char* const* items, int count, int selected, const char* info);
