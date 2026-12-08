#include "input.h"
#include <cstdlib>
#include <unistd.h>

void startInput() {
    system("stty -icanon -echo min 0 time 0");
}

void stopInput() {
    system("stty sane");
}

bool readKey(char& c) {
    return read(0, &c, 1) == 1;
}
