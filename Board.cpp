#include <SDL3/SDL.h>

const int W = 10, H = 20, CELL = 30;

int main() {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window* window;
    SDL_Renderer* renderer;
    SDL_CreateWindowAndRenderer("Terris", W * CELL, H * CELL, 0, &window, &renderer);

    int px = 3, py = 0;
    Uint64 lastDrop = SDL_GetTicks();

    bool running = true;
    while (running) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_EVENT_QUIT) running = false;
            if (e.type == SDL_EVENT_KEY_DOWN && e.key.key == SDLK_ESCAPE) running = false;
        }

        if (SDL_GetTicks() - lastDrop >= 500) {
            lastDrop = SDL_GetTicks();
            if (py < H - 1) py++;
        }

        SDL_SetRenderDrawColor(renderer, 20, 20, 30, 255);
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 0, 200, 220, 255);
        for (int i = 0; i < 4; i++) {
            SDL_FRect cell = {(float)(px + i) * CELL, (float)py * CELL, CELL, CELL};
            SDL_RenderFillRect(renderer, &cell);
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
