#pragma once

enum Key { KEY_NONE = 0, KEY_ESC = 27, KEY_LEFT = 1000, KEY_RIGHT, KEY_UP, KEY_DOWN, KEY_ENTER };

void startInput();
void stopInput();
int readKey();
bool terminalSize(int& cols, int& rows);
