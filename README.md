# Terris

Simple terminal Tetris in C++.

## Run

```
g++ Tetris.cpp -o tetris && ./tetris
```

Run in Terminal, not in the Xcode console.

## Keys

| Key | Action |
|-----|--------|
| `a` / `d` | Move left / right |
| `w` | Rotate |
| `s` | Move down |
| `q` | Quit |

## Workflow

1. Branch from `main`. Name it `<type>/<story>-<short-name>`, e.g. `feat/e5-s1-scoring`.
2. Commit as `<type>(<scope>): <summary> [<story>]`, e.g. `feat(score): implement line-clear scoring [E5-S1]`.
3. Push the branch and open a pull request into `main`. The template asks for the Trello card and how to test.
4. The reviewer named on the Trello card approves, then the pull request is merged.

Do not push to `main` directly.

Types: `feat`, `fix`, `docs`, `test`, `refactor`, `chore`.
