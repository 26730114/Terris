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
| `r` | Restart the game |
| `q` | Quit |

## Workflow

1. Branch from `main`. Name it `<type>/<story>-<short-name>`, e.g. `feat/e5-s1-scoring`.
2. Commit as `<type>(<scope>): <summary> [<story>]`, e.g. `feat(score): implement line-clear scoring [E5-S1]`.
3. Push the branch and open a pull request into `main`. The template asks for the Trello card and how to test.
4. The reviewer named on the Trello card approves, then the pull request is merged.

Do not push to `main` directly.

Types: `feat`, `fix`, `docs`, `test`, `refactor`, `chore`.
