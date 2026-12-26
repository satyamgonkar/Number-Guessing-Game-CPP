# Number Guessing Game in C++

A beginner-friendly command-line Number Guessing Game written in C++ using a single `main.cpp` file with zero external dependencies.

## Features

- Four modes: **Easy** (`1–50`), **Medium** (`1–100`), **Hard** (`1–500`), and **Custom range** (`-1,000,000` to `1,000,000`)
- Clock-seeded `std::mt19937` random number generator (safe on MinGW GCC 6.x as well as modern compilers)
- Dynamic **Go Higher!** / **Go Lower!** hints with live narrowed bounds and a **Very close!** proximity cue
- Exact worst-case **binary-search par** calculation and comparison on every win
- Strict input validation rejecting non-numeric values, decimals, out-of-range numbers, and oversized inputs without crashing
- Attempt counter, per-mode best scores, replay loop, and end-of-session summary

## Difficulty Modes

| Option | Mode | Range | Binary-Search Par |
|--------|------|-------|-------------------|
| `1` | Easy | `1` to `50` | `6` attempts |
| `2` | Medium | `1` to `100` | `7` attempts |
| `3` | Hard | `1` to `500` | `9` attempts |
| `4` | Custom | User-defined (`min < max`) | Calculated automatically |

## Controls

| Input | Action |
|-------|--------|
| `1`–`4` | Select a difficulty mode |
| Whole number | Submit a guess within the selected range |
| `q` | Quit the current round (reveals the secret number) or exit the menu |
| `y` / `n` | Play another round or exit with a session summary |

## Build & Run

### Windows (MinGW `g++`)

```powershell
g++ -Wall -Wextra -Werror -pedantic -std=c++14 main.cpp -o number_guess.exe
.\number_guess.exe
```

### Linux / macOS

```bash
g++ -Wall -Wextra -Werror -pedantic -std=c++14 main.cpp -o number_guess
./number_guess
```

## Notes

- Created by [Satyam Gonkar](https://github.com/satyamgonkar).
