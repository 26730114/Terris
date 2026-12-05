#include <SDL3/SDL.h>

const int W = 10, H = 20, CELL = 30;

struct Cell { int x, y; };
Cell shapes[7][4] = {
    {{0,0},{1,0},{2,0},{3,0}},
    {{0,0},{1,0},{0,1},{1,1}},
    {{1,0},{0,1},{1,1},{2,1}},
    {{1,0},{2,0},{0,1},{1,1}},
    {{0,0},{1,0},{1,1},{2,1}},
    {{0,0},{0,1},{1,1},{2,1}},
    {{2,0},{0,1},{1,1},{2,1}}
};
SDL_Color colors[7] = {
    {0, 200, 220, 255},
    {230, 210, 0, 255},
    {160, 60, 200, 255},
    {40, 200, 60, 255},
    {220, 40, 40, 255},
    {40, 80, 220, 255},
    {240, 140, 0, 255}
};
int type = 0;
Cell piece[4];
int board[H][W];

void loadPiece() {
    for (int i = 0; i < 4; i++) piece[i] = shapes[type][i];
}

bool fits(int px, int py) {
    for (Cell c : piece) {
        int x = px + c.x, y = py + c.y;
        if (x < 0 || x >= W || y >= H) return false;
        if (board[y][x]) return false;
    }
    return true;
}

void rotate(int px, int py) {
    Cell old[4];
    int minX = 0, minY = 0;
    for (int i = 0; i < 4; i++) {
        old[i] = piece[i];
        piece[i] = {-old[i].y, old[i].x};
        if (piece[i].x < minX) minX = piece[i].x;
        if (piece[i].y < minY) minY = piece[i].y;
    }
    for (Cell& c : piece) {
        c.x -= minX;
        c.y -= minY;
    }
    if (!fits(px, py))
        for (int i = 0; i < 4; i++) piece[i] = old[i];
}

void lockPiece(int px, int py) {
    for (Cell c : piece)
        board[py + c.y][px + c.x] = type + 1;
}

int main() {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window* window;
    SDL_Renderer* renderer;
    SDL_CreateWindowAndRenderer("Terris", W * CELL, H * CELL, 0, &window, &renderer);

    loadPiece();
    int px = 3, py = 0;
    Uint64 lastDrop = SDL_GetTicks();

    bool running = true;
    while (running) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_EVENT_QUIT) running = false;
            if (e.type == SDL_EVENT_KEY_DOWN && e.key.key == SDLK_ESCAPE) running = false;
            if (e.type == SDL_EVENT_KEY_DOWN && e.key.key == SDLK_UP) rotate(px, py);
        }

        if (SDL_GetTicks() - lastDrop >= 500) {
            lastDrop = SDL_GetTicks();
            if (fits(px, py + 1)) py++;
            else {
                lockPiece(px, py);
                type = (type + 1) % 7;
                loadPiece();
                px = 3; py = 0;
                if (!fits(px, py)) SDL_memset(board, 0, sizeof(board));
            }
        }

        SDL_SetRenderDrawColor(renderer, 20, 20, 30, 255);
        SDL_RenderClear(renderer);

        for (int y = 0; y < H; y++)
            for (int x = 0; x < W; x++)
                if (board[y][x]) {
                    SDL_Color k = colors[board[y][x] - 1];
                    SDL_SetRenderDrawColor(renderer, k.r, k.g, k.b, 255);
                    SDL_FRect r = {(float)x * CELL, (float)y * CELL, CELL, CELL};
                    SDL_RenderFillRect(renderer, &r);
                }

        SDL_SetRenderDrawColor(renderer, colors[type].r, colors[type].g, colors[type].b, 255);
        for (Cell c : piece) {
            SDL_FRect r = {(float)(px + c.x) * CELL, (float)(py + c.y) * CELL, CELL, CELL};
            SDL_RenderFillRect(renderer, &r);
        }

        SDL_SetRenderDrawColor(renderer, 70, 70, 90, 255);
        for (int x = 0; x <= W; x++)
            SDL_RenderLine(renderer, x * CELL, 0, x * CELL, H * CELL);
        for (int y = 0; y <= H; y++)
            SDL_RenderLine(renderer, 0, y * CELL, W * CELL, y * CELL);

        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
