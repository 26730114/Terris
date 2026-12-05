# Spec: Board GUI

Show an empty Tetris board in a window. No gameplay yet.

## Board

- 10 columns × 20 rows.
- Each cell is 30 × 30 px.
- Window is 300 × 600 px, titled `Terris`.
- Dark background, light grid lines between cells.

## Behavior

- Open the window and draw the board.
- A piece starts at the top and falls one row every 0.5 s.
- It stops on the bottom row or on top of another piece, and stays there.
- Then the next piece starts at the top. Pieces come in order: I, O, T, S, Z, J, L, then repeat.
- Each shape has its own color.
- A piece never goes past the left wall, the right wall or the floor, and never overlaps a landed piece.
- Press `↑` to rotate the falling piece 90° clockwise. If the rotated piece would not fit, it does not rotate.
- If a new piece has no room at the top, the board is cleared.
- Close the window or press `Esc` to quit.

## Out of scope

- Moving left and right, line clears, scoring.

## Build

Needs SDL3 (`brew install sdl3`).

```
g++ Board.cpp -o board -I/opt/homebrew/include -L/opt/homebrew/lib -lSDL3 && ./board
```
