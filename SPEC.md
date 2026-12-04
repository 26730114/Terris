# Spec: Board GUI

Show an empty Tetris board in a window. No gameplay yet.

## Board

- 10 columns × 20 rows.
- Each cell is 30 × 30 px.
- Window is 300 × 600 px, titled `Terris`.
- Dark background, light grid lines between cells.

## Behavior

- Open the window and draw the board.
- Close the window or press `Esc` to quit.

## Out of scope

- Pieces, movement, rotation, scoring.

## Build

Needs SDL3 (`brew install sdl3`).

```
g++ Board.cpp -o board -I/opt/homebrew/include -L/opt/homebrew/lib -lSDL3 && ./board
```
