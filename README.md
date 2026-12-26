# Number Guessing Game in C++

A beginner-friendly command-line Number Guessing Game written in C++ using a single `main.cpp` file with zero external dependencies.

You think of a secret number, and the computer narrows the range using binary search (`"Is your number between X and Y?"`) until only your number remains.

## Features

- Four range presets: **Easy** (`1–50`), **Medium** (`1–100`), **Hard** (`1–500`), and **Custom range** (`-1,000,000` to `1,000,000`)
- Prompts you to think of a secret number, then repeatedly asks whether it lies in the lower half of the current range
- Displays the updated narrowed range after every `y` / `n` answer and switches to a direct question when two numbers remain
- Exact worst-case question bound (`ceil(log2(range))`) shown before each round starts
- Final confirmation check that catches inconsistent answers cleanly
- Input validation, `'q'` quit option, fewest-questions tracking per mode, replay loop, and session summary

## Range Modes

| Option | Mode | Range | Max Questions |
|--------|------|-------|---------------|
| `1` | Easy | `1` to `50` | `6` |
| `2` | Medium | `1` to `100` | `7` |
| `3` | Hard | `1` to `500` | `9` |
| `4` | Custom | User-defined (`min < max`) | Calculated automatically |

## Controls

| Input | Action |
|-------|--------|
| `1`–`4` | Select a range mode |
| `Enter` | Start once you have your secret number in mind |
| `y` / `n` | Answer whether your number is in the asked range (or replay at the end) |
| `q` | Quit the current round or exit at the menu/ready prompt |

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
