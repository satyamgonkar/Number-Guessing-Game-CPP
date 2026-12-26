#include <chrono>
#include <ctime>
#include <iostream>
#include <random>
#include <string>

using namespace std;

const int kCustomMinLimit = -1000000;
const int kCustomMaxLimit = 1000000;

struct Difficulty {
    string name;
    int minVal;
    int maxVal;
};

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
        {"Easy", 1, 50},
        {"Medium", 1, 100},
        {"Hard", 1, 500}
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

    mode = {"Custom", minVal, maxVal};
    return true;
}

RoundOutcome playRound(const Difficulty& mode, int secret) {
    cout << "\nI picked a number between " << mode.minVal
         << " and " << mode.maxVal << ". Can you guess it?\n";

    while (true) {
        int guess = 0;
        InputStatus status = readIntInRange(
            "Enter your guess (or 'q' to quit): ",
            mode.minVal,
            mode.maxVal,
            guess,
            true);

        if (status == InputStatus::Quit) {
            cout << "Round ended. The secret number was " << secret << ".\n";
            return RoundOutcome::Quit;
        }
        if (status == InputStatus::EndOfInput) {
            return RoundOutcome::EndOfInput;
        }

        if (guess < secret) {
            cout << "Go Higher!\n";
        } else if (guess > secret) {
            cout << "Go Lower!\n";
        } else {
            cout << "Correct! The secret number was " << secret << ".\n";
            return RoundOutcome::Won;
        }
    }
}

int main() {
    mt19937 rng = createRng();

    cout << "=== Number Guessing Game (C++) ===\n";

    Difficulty mode;
    if (!selectDifficulty(mode)) {
        cout << "\nGame exited. Thanks for playing!\n";
        return 0;
    }

    int secret = generateSecretNumber(rng, mode.minVal, mode.maxVal);

    cout << "Mode: " << mode.name
         << " | Range: " << mode.minVal << " to " << mode.maxVal << "\n";

    RoundOutcome outcome = playRound(mode, secret);
    if (outcome == RoundOutcome::Quit) {
        cout << "Thanks for playing!\n";
    }

    return 0;
}
