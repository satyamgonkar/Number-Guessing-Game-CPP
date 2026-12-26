# Number Guessing Game

Think of any secret number, and let the computer guess it by asking simple **yes / no** questions!

Each round, the game asks whether your number falls inside a smaller range, narrowing down the possibilities until only your number is left.

## How to Play

1. Start the game and pick a range (for example, `1` to `100`).
2. Think of a secret number inside that range — keep it in your head!
3. Press **Enter** when you're ready.
4. Answer each question with **`y`** (yes) or **`n`** (no).
5. Watch the range shrink until the game reveals your number.

### Example Game

```text
Think of a number between 1 and 100 (keep it secret!).
I will find it in at most 7 questions.
Press Enter when you are ready (or 'q' to quit):

Q1 | Current range: 1 to 100
Is your number between 1 and 50? (y/n, or 'q' to quit): y
Okay! New range: 1 to 50.

Q2 | Current range: 1 to 50
Is your number between 1 and 25? (y/n, or 'q' to quit): n
Okay! New range: 26 to 50.
...
Q7 | Current range: 36 to 37
Is your number 36? (y/n, or 'q' to quit): n

Only one number is left in the range: 37!
Is your number 37? (y/n): y
Got it! Your number is 37!
Found in 7 questions.
```

## Available Ranges

| Choice | Mode | Number Range | Most Questions Needed |
|--------|------|--------------|-----------------------|
| `1` | Easy | `1` to `50` | `6` |
| `2` | Medium | `1` to `100` | `7` |
| `3` | Hard | `1` to `500` | `9` |
| `4` | Custom | Pick your own range (up to `-1,000,000` to `1,000,000`) | Shown before play |

## Features

- Works right in your terminal with no extra installs or internet connection needed
- Play standard presets or choose your own custom range (including negative numbers)
- Shows your updated range after every answer so you can follow along
- Spots accidental answer mix-ups if no number matches at the end
- Tracks your fewest questions per mode and shows a summary when you finish

## Controls

| Key | What It Does |
|-----|--------------|
| `1`–`4` | Choose a range mode |
| `Enter` | Begin once you've picked your secret number |
| `y` / `yes` | Yes, my number is in that range |
| `n` / `no` | No, my number is outside that range |
| `q` | Quit the current round or exit the game |

## How to Run

### Windows

Open PowerShell or Command Prompt in the project folder and run:

```powershell
g++ -std=c++14 main.cpp -o number_guess.exe
.\number_guess.exe
```

*(If you don't have `g++` yet, install MinGW-w64 or MSYS2 first. Run inside a terminal so you can see the final summary before the window closes.)*

### Linux / macOS

```bash
g++ -std=c++14 main.cpp -o number_guess
./number_guess
```

## Credits

Created by [Satyam Gonkar](https://github.com/satyamgonkar).
