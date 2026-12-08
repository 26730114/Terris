# Terris

Simple terminal Tetris in C++.

## Run

```
make && ./tetris
```

Run the tests with `make test`. Remove build output with `make clean`.

Run in Terminal, not in the Xcode console.

## Code layout

| File | What it holds |
|------|---------------|
| `src/board.h`, `src/board.cpp` | Board, the 7 pieces and their colors, collision, spawn, rotation, drop distance, row clearing |
| `src/game.h`, `src/game.cpp` | Score, level, high score, game over, reset, locking a piece |
| `src/input.h`, `src/input.cpp` | Terminal setup and non-blocking key reads |
| `src/render.h`, `src/render.cpp` | Drawing the board and side panel |
| `src/main.cpp` | Game loop and key handling |

## Keys

| Key | Action |
|-----|--------|
| `a` / `d` | Move left / right |
| `w` | Rotate |
| `s` | Move down |
| `q` | Quit |
