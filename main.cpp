#include <chrono>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>

using namespace std;

const int kCustomMinLimit = -1000000;
const int kCustomMaxLimit = 1000000;

struct Difficulty {
    int id;
    string name;
    int minVal;
    int maxVal;
};

const int kModeCount = 4;

enum class InputStatus {
    Ok,
    Quit,
    EndOfInput
};

enum class RoundOutcome {
    Won,
    Quit,
    EndOfInput
};

// Seed Mersenne Twister using clock time to avoid MinGW GCC 6.x deterministic random_device
mt19937 createRng() {
    auto clockSeed = static_cast<unsigned long long>(
        chrono::high_resolution_clock::now().time_since_epoch().count());
    auto timeSeed = static_cast<unsigned long long>(time(nullptr));
    unsigned int seed = static_cast<unsigned int>(clockSeed ^ (timeSeed << 16));
    return mt19937(seed);
}

int generateSecretNumber(mt19937& rng, int minVal, int maxVal) {
    uniform_int_distribution<int> dist(minVal, maxVal);
    return dist(rng);
}

// Remove leading and trailing spaces, tabs, or carriage returns
string trim(string text) {
    while (!text.empty() &&
           (text.front() == ' ' || text.front() == '\t' || text.front() == '\r')) {
        text.erase(text.begin());
    }
    while (!text.empty() &&
           (text.back() == ' ' || text.back() == '\t' || text.back() == '\r')) {
        text.pop_back();
    }
    return text;
}

// Strictly parse a signed base-10 integer without overflowing
bool parseInt(const string& text, int& value) {
    if (text.empty()) {
        return false;
    }

    size_t idx = 0;
    bool negative = false;

    if (text[idx] == '-' || text[idx] == '+') {
        negative = (text[idx] == '-');
        idx++;
    }

    if (idx >= text.size()) {
        return false;
    }

    long long result = 0;
    const long long limit = static_cast<long long>(kCustomMaxLimit);

    for (; idx < text.size(); idx++) {
        char ch = text[idx];
        if (ch < '0' || ch > '9') {
            return false;
        }
        result = result * 10 + (ch - '0');
        if (result > limit) {
            return false;
        }
    }

    if (negative) {
        result = -result;
    }

    if (result < kCustomMinLimit || result > kCustomMaxLimit) {
        return false;
    }

    value = static_cast<int>(result);
    return true;
}

InputStatus readIntInRange(const string& prompt,
                           int minVal,
                           int maxVal,
                           int& outValue,
                           bool allowQuit) {
    string line;

    while (true) {
        cout << prompt;
        if (!getline(cin, line)) {
            return InputStatus::EndOfInput;
        }

        line = trim(line);
        if (allowQuit && (line == "q" || line == "Q")) {
            return InputStatus::Quit;
        }

        int parsed = 0;
        if (!parseInt(line, parsed)) {
            cout << "Invalid input! Please enter a whole number between "
                 << minVal << " and " << maxVal;
            if (allowQuit) {
                cout << " (or 'q' to quit)";
            }
            cout << ".\n";
            continue;
        }

        if (parsed < minVal || parsed > maxVal) {
            cout << "Out of range! Enter a number from "
                 << minVal << " to " << maxVal << ".\n";
            continue;
        }

        outValue = parsed;
        return InputStatus::Ok;
    }
}

bool selectDifficulty(Difficulty& mode) {
    const int kPresetCount = 3;
    const Difficulty presets[kPresetCount] = {
        {0, "Easy", 1, 50},
        {1, "Medium", 1, 100},
        {2, "Hard", 1, 500}
    };

    cout << "\nSelect difficulty:\n";
    for (int i = 0; i < kPresetCount; i++) {
        cout << "  " << (i + 1) << ". " << presets[i].name
             << " (" << presets[i].minVal << "-" << presets[i].maxVal << ")\n";
    }
    cout << "  4. Custom range\n";

    int choice = 0;
    InputStatus status = readIntInRange(
        "Choice (1-4, or 'q' to quit): ", 1, 4, choice, true);
    if (status != InputStatus::Ok) {
        return false;
    }

    if (choice <= kPresetCount) {
        mode = presets[choice - 1];
        return true;
    }

    int minVal = 0;
    int maxVal = 0;

    status = readIntInRange(
        "Enter minimum number (-1000000 to 999999, or 'q' to quit): ",
        kCustomMinLimit,
        kCustomMaxLimit - 1,
        minVal,
        true);
    if (status != InputStatus::Ok) {
        return false;
    }

    status = readIntInRange(
        "Enter maximum number (" + to_string(minVal + 1) + " to 1000000, or 'q' to quit): ",
        minVal + 1,
        kCustomMaxLimit,
        maxVal,
        true);
    if (status != InputStatus::Ok) {
        return false;
    }

    mode = {3, "Custom", minVal, maxVal};
    return true;
}

// Exact worst-case guess count for binary search over [minVal, maxVal]
int calculateBinarySearchPar(int minVal, int maxVal) {
    long long span = static_cast<long long>(maxVal) - static_cast<long long>(minVal) + 1;
    int guesses = 0;
    while (span > 0) {
        guesses++;
        span /= 2;
    }
    return guesses;
}

RoundOutcome playRound(const Difficulty& mode, int secret, int& attempts) {
    attempts = 0;
    int lowBound = mode.minVal;
    int highBound = mode.maxVal;
    long long span = static_cast<long long>(mode.maxVal) - static_cast<long long>(mode.minVal) + 1;
    int par = calculateBinarySearchPar(mode.minVal, mode.maxVal);
    long long closeThreshold = (span >= 10) ? (span / 20) : 0;
    if (span >= 10 && closeThreshold < 1) {
        closeThreshold = 1;
    }

    cout << "\nI picked a number between " << mode.minVal
         << " and " << mode.maxVal
         << ". (Binary-search par: " << par
         << (par == 1 ? " attempt" : " attempts") << ")\n";

    while (true) {
        int guess = 0;
        string prompt = "Guess [" + to_string(lowBound) + " to " + to_string(highBound)
                        + "] (or 'q' to quit): ";
        InputStatus status = readIntInRange(
            prompt,
            mode.minVal,
            mode.maxVal,
            guess,
            true);

        if (status == InputStatus::Quit) {
            cout << "Round ended after " << attempts
                 << (attempts == 1 ? " attempt" : " attempts")
                 << ". The secret number was " << secret << ".\n";
            return RoundOutcome::Quit;
        }
        if (status == InputStatus::EndOfInput) {
            return RoundOutcome::EndOfInput;
        }

        attempts++;

        if (guess == secret) {
            cout << "Correct! The secret number was " << secret
                 << ". You got it in " << attempts
                 << (attempts == 1 ? " attempt" : " attempts") << "!\n";
            if (attempts < par) {
                cout << "Awesome! Beat binary-search par (" << par << ").\n";
            } else if (attempts == par) {
                cout << "Nice! Matched binary-search par (" << par << ").\n";
            } else {
                cout << "Binary-search par for this range is " << par
                     << " attempts.\n";
            }
            return RoundOutcome::Won;
        }

        long long diff = static_cast<long long>(secret) - static_cast<long long>(guess);
        if (diff < 0) {
            diff = -diff;
        }

        if (guess < secret) {
            cout << "Go Higher!";
            if (guess < lowBound) {
                cout << " (Tip: already ruled out — try "
                     << lowBound << " to " << highBound << ".)";
            } else {
                lowBound = guess + 1;
            }
        } else {
            cout << "Go Lower!";
            if (guess > highBound) {
                cout << " (Tip: already ruled out — try "
                     << lowBound << " to " << highBound << ".)";
            } else {
                highBound = guess - 1;
            }
        }

        if (closeThreshold > 0 && diff <= closeThreshold) {
            cout << " (Very close!)";
        }
        cout << " [Attempts: " << attempts << "]\n";
    }
}

void displayBestScores(const int bestScores[kModeCount]) {
    const string modeNames[kModeCount] = {"Easy", "Medium", "Hard", "Custom"};
    cout << "Best scores:";
    bool anyRecorded = false;
    for (int i = 0; i < kModeCount; i++) {
        if (bestScores[i] > 0) {
            cout << "  " << modeNames[i] << ": " << bestScores[i];
            anyRecorded = true;
        }
    }
    if (!anyRecorded) {
        cout << "  none yet";
    }
    cout << "\n";
}

void displaySessionSummary(int roundsPlayed,
                           int gamesWon,
                           int gamesQuit,
                           int totalWinningAttempts,
                           const int bestScores[kModeCount]) {
    cout << "\n=== Session Summary ===\n";
    cout << "Rounds played: " << roundsPlayed
         << " | Won: " << gamesWon
         << " | Quit: " << gamesQuit << "\n";
    if (gamesWon > 0) {
        double average = static_cast<double>(totalWinningAttempts) / gamesWon;
        cout << fixed << setprecision(1)
             << "Average winning attempts: " << average << "\n";
    }
    displayBestScores(bestScores);
}

// Ask whether the player wants another round
bool askPlayAgain() {
    string answer;

    while (true) {
        cout << "Play again? (y/n): ";
        if (!getline(cin, answer)) {
            return false;
        }

        answer = trim(answer);
        if (answer == "y" || answer == "Y" || answer == "yes" || answer == "YES") {
            return true;
        }
        if (answer == "n" || answer == "N" || answer == "no" || answer == "NO") {
            return false;
        }

        cout << "Please enter 'y' or 'n'.\n";
    }
}

int main() {
    mt19937 rng = createRng();
    int bestScores[kModeCount] = {0, 0, 0, 0};
    int round = 1;
    int roundsPlayed = 0;
    int gamesWon = 0;
    int gamesQuit = 0;
    int totalWinningAttempts = 0;
    bool playAgain = true;

    cout << "=== Number Guessing Game (C++) ===\n";

    while (playAgain) {
        cout << "\n--- Round " << round << " ---\n";

        Difficulty mode;
        if (!selectDifficulty(mode)) {
            cout << "\nGame exited.\n";
            break;
        }

        int secret = generateSecretNumber(rng, mode.minVal, mode.maxVal);

        cout << "Mode: " << mode.name
             << " | Range: " << mode.minVal << " to " << mode.maxVal;
        if (bestScores[mode.id] > 0) {
            cout << " | Best: " << bestScores[mode.id]
                 << (bestScores[mode.id] == 1 ? " attempt" : " attempts");
        }
        cout << "\n";

        int attempts = 0;
        RoundOutcome outcome = playRound(mode, secret, attempts);

        if (outcome == RoundOutcome::EndOfInput) {
            break;
        }

        roundsPlayed++;

        if (outcome == RoundOutcome::Won) {
            gamesWon++;
            totalWinningAttempts += attempts;
            if (bestScores[mode.id] == 0 || attempts < bestScores[mode.id]) {
                bestScores[mode.id] = attempts;
                cout << "New best score for " << mode.name << " mode!\n";
            }
        } else if (outcome == RoundOutcome::Quit) {
            gamesQuit++;
        }

        displayBestScores(bestScores);

        playAgain = askPlayAgain();
        if (playAgain) {
            round++;
        }
    }

    if (roundsPlayed > 0) {
        displaySessionSummary(
            roundsPlayed, gamesWon, gamesQuit, totalWinningAttempts, bestScores);
    }
    cout << "Thanks for playing!\n";

    return 0;
}
