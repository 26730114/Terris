# Terris

A falling-blocks game for the terminal, written in C++. Colors, ghost piece, next and hold boxes, pause menu, high score, background music and sound effects.

## Requirements

- macOS or Linux, with `g++` (C++17) and `make`.
- A terminal with 256 colors, at least 44 columns by 23 rows. macOS Terminal and iTerm2 work.
- Sound: macOS uses the built-in `afplay`. Linux uses `paplay` or `aplay` if installed. With none of them the game runs silently.

## Build and run

```
make && ./tetris
```

Run it in a terminal window, not in the Xcode console.

`make test` runs the automated tests. `make clean` removes build output.

## Keys

| Key | Action |
|-----|--------|
| `←` / `a` | Move left |
| `→` / `d` | Move right |
| `↑` / `w` | Rotate |
| `↓` / `s` | Soft drop, +1 point per row |
| `Space` | Hard drop, +2 points per row |
| `c` | Hold the current piece, once per piece |
| `p` / `Esc` | Pause |
| `m` | Music and sound on or off |
| `r` | Restart |
| `q` | Quit |

In menus, use `↑` and `↓` to choose and `Enter` to confirm.

## Rules

- Clearing 1, 2, 3 or 4 rows at once gives 100, 300, 500 or 800 points, times the level.
- Every cleared row raises the level by one and pieces fall faster.
- Pieces come in shuffled sets of all 7 shapes, so each shape appears once every 7 pieces.
- The game ends when a new piece has no room at the top. The high score is saved in `highscore.txt`.

## Code layout

| File | What it holds |
|------|---------------|
| `src/board.h`, `src/board.cpp` | Board, the 7 pieces and their colors, collision, spawn, 7-bag, hold, rotation, drop distance, row clearing |
| `src/blocks.h`, `src/blocks.cpp` | `Block` class and its `IBlock` and `OBlock` subclasses: piece shape and rotation |
| `src/game.h`, `src/game.cpp` | Score, level, high score, game over, reset, locking, gravity step, hard drop |
| `src/input.h`, `src/input.cpp` | Raw terminal mode (termios), key reading including arrow keys, terminal size |
| `src/render.h`, `src/render.cpp` | Start, help, game, pause and game over screens |
| `src/sound.h`, `src/sound.cpp` | Music and sound effects, generated as WAV files at startup and played in the background |
| `src/main.cpp` | Game loop, screens and key handling |

`SPEC.md` and `Board.cpp` are the first SDL3 prototype. The game does not use them.

Module diagram, class diagram and where to change each feature: [`docs/source-code.md`](docs/source-code.md) (Vietnamese).

## Troubleshooting

- **"Terminal too small"**: make the window bigger; the game redraws by itself.
- **No sound on Linux**: install `pulseaudio-utils` (for `paplay`) or `alsa-utils` (for `aplay`).
- **Colors look wrong**: use a terminal with 256-color support.

## Workflow

1. Branch from `main`. Name it `<type>/<story>-<short-name>`, e.g. `feat/e5-s1-scoring`.
2. Commit as `<type>(<scope>): <summary> [<story>]`, e.g. `feat(score): implement line-clear scoring [E5-S1]`.
3. Push the branch and open a pull request into `main`. The template asks for the Trello card and how to test.
4. The reviewer named on the Trello card approves, then the pull request is merged.

Do not push to `main` directly.

Types: `feat`, `fix`, `docs`, `test`, `refactor`, `chore`.
