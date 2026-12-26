#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

const int kCustomMinLimit = -1000000;
const int kCustomMaxLimit = 1000000;
const int kModeCount = 4;

struct Difficulty {
    int id;
    string name;
    int minVal;
    int maxVal;
};

enum class InputStatus {
    Ok,
    Quit,
    EndOfInput
};

enum class YesNoStatus {
    Yes,
    No,
    Quit,
    EndOfInput
};

enum class RoundOutcome {
    GuessedRight,
    Mismatch,
    Quit,
    EndOfInput
};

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

string toLowerAscii(string text) {
    for (size_t i = 0; i < text.size(); i++) {
        if (text[i] >= 'A' && text[i] <= 'Z') {
            text[i] = static_cast<char>(text[i] - 'A' + 'a');
        }
    }
    return text;
}

// Strictly parse a signed base-10 integer within [kCustomMinLimit, kCustomMaxLimit]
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
        if (allowQuit && toLowerAscii(line) == "q") {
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

YesNoStatus readYesNo(const string& prompt, bool allowQuit) {
    string line;

    while (true) {
        cout << prompt;
        if (!getline(cin, line)) {
            return YesNoStatus::EndOfInput;
        }

        line = toLowerAscii(trim(line));
        if (allowQuit && (line == "q" || line == "quit")) {
            return YesNoStatus::Quit;
        }
        if (line == "y" || line == "yes") {
            return YesNoStatus::Yes;
        }
        if (line == "n" || line == "no") {
            return YesNoStatus::No;
        }

        cout << "Please enter 'y' or 'n'";
        if (allowQuit) {
            cout << " (or 'q' to quit)";
        }
        cout << ".\n";
    }
}

// Exact worst-case yes/no range questions: ceil(log2(maxVal - minVal + 1))
int calculateMaxQuestions(int minVal, int maxVal) {
    long long span = static_cast<long long>(maxVal) - static_cast<long long>(minVal) + 1;
    int questions = 0;
    long long power = 1;
    while (power < span) {
        power *= 2;
        questions++;
    }
    return questions;
}

bool selectDifficulty(Difficulty& mode) {
    const int kPresetCount = 3;
    const Difficulty presets[kPresetCount] = {
        {0, "Easy", 1, 50},
        {1, "Medium", 1, 100},
        {2, "Hard", 1, 500}
    };

    cout << "\nChoose a range for your number:\n";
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

InputStatus waitUntilReady(const Difficulty& mode, int maxQuestions) {
    cout << "\nThink of a number between " << mode.minVal
         << " and " << mode.maxVal << " (keep it secret!).\n";
    cout << "I will find it in at most " << maxQuestions
         << (maxQuestions == 1 ? " question" : " questions") << ".\n";
    cout << "Press Enter when you are ready (or 'q' to quit): ";

    string line;
    if (!getline(cin, line)) {
        return InputStatus::EndOfInput;
    }
    if (toLowerAscii(trim(line)) == "q") {
        return InputStatus::Quit;
    }
    return InputStatus::Ok;
}

RoundOutcome playRound(const Difficulty& mode, int& questionsAsked) {
    int low = mode.minVal;
    int high = mode.maxVal;
    questionsAsked = 0;

    cout << "\n";

    while (low < high) {
        int mid = low + (high - low) / 2;
        questionsAsked++;

        cout << "Q" << questionsAsked
             << " | Current range: " << low << " to " << high << "\n";

        string prompt;
        if (low == mid) {
            prompt = "Is your number " + to_string(low) + "? (y/n, or 'q' to quit): ";
        } else {
            prompt = "Is your number between " + to_string(low) + " and "
                     + to_string(mid) + "? (y/n, or 'q' to quit): ";
        }

        YesNoStatus answer = readYesNo(prompt, true);
        if (answer == YesNoStatus::Quit) {
            cout << "Round cancelled after " << questionsAsked
                 << (questionsAsked == 1 ? " question" : " questions") << ".\n";
            return RoundOutcome::Quit;
        }
        if (answer == YesNoStatus::EndOfInput) {
            return RoundOutcome::EndOfInput;
        }

        if (low == mid && answer == YesNoStatus::Yes) {
            cout << "\nGot it! Your number is " << low << "!\n";
            cout << "Found in " << questionsAsked
                 << (questionsAsked == 1 ? " question" : " questions") << ".\n";
            return RoundOutcome::GuessedRight;
        }

        if (answer == YesNoStatus::Yes) {
            high = mid;
        } else {
            low = mid + 1;
        }

        if (low < high) {
            cout << "Okay! New range: " << low << " to " << high << ".\n\n";
        }
    }

    cout << "\nOnly one number is left in the range: " << low << "!\n";
    YesNoStatus confirm = readYesNo(
        "Is your number " + to_string(low) + "? (y/n): ", false);
    if (confirm == YesNoStatus::EndOfInput) {
        return RoundOutcome::EndOfInput;
    }

    if (confirm == YesNoStatus::Yes) {
        cout << "Got it! Your number is " << low << "!\n";
        cout << "Found in " << questionsAsked
             << (questionsAsked == 1 ? " question" : " questions") << ".\n";
        return RoundOutcome::GuessedRight;
    }

    cout << "Hmm, your answers didn't leave any other number between "
         << mode.minVal << " and " << mode.maxVal << ".\n";
    cout << "Try again and double-check each yes/no answer!\n";
    return RoundOutcome::Mismatch;
}

void displayBestScores(const int bestScores[kModeCount]) {
    const string modeNames[kModeCount] = {"Easy", "Medium", "Hard", "Custom"};
    cout << "Fewest questions:";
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
                           int guessedRight,
                           int mismatches,
                           int roundsQuit,
                           int totalCorrectQuestions,
                           const int bestScores[kModeCount]) {
    cout << "\n=== Session Summary ===\n";
    cout << "Rounds played: " << roundsPlayed
         << " | Guessed right: " << guessedRight
         << " | Mismatches: " << mismatches
         << " | Quit: " << roundsQuit << "\n";
    if (guessedRight > 0) {
        double average = static_cast<double>(totalCorrectQuestions) / guessedRight;
        cout << fixed << setprecision(1)
             << "Average questions: " << average << "\n";
    }
    displayBestScores(bestScores);
}

int main() {
    int bestScores[kModeCount] = {0, 0, 0, 0};
    int round = 1;
    int roundsPlayed = 0;
    int guessedRight = 0;
    int mismatches = 0;
    int roundsQuit = 0;
    int totalCorrectQuestions = 0;
    bool playAgain = true;

    cout << "=== Number Guessing Game (C++) ===\n";
    cout << "Think of a number, and I will narrow the range to find it!\n";

    while (playAgain) {
        cout << "\n--- Round " << round << " ---\n";

        Difficulty mode;
        if (!selectDifficulty(mode)) {
            cout << "\nGame exited.\n";
            break;
        }

        int maxQuestions = calculateMaxQuestions(mode.minVal, mode.maxVal);
        InputStatus ready = waitUntilReady(mode, maxQuestions);
        if (ready != InputStatus::Ok) {
            cout << "\nGame exited.\n";
            break;
        }

        int questionsAsked = 0;
        RoundOutcome outcome = playRound(mode, questionsAsked);
        if (outcome == RoundOutcome::EndOfInput) {
            break;
        }

        roundsPlayed++;

        if (outcome == RoundOutcome::GuessedRight) {
            guessedRight++;
            totalCorrectQuestions += questionsAsked;
            if (bestScores[mode.id] == 0 || questionsAsked < bestScores[mode.id]) {
                bestScores[mode.id] = questionsAsked;
                cout << "New best for " << mode.name << " mode!\n";
            }
        } else if (outcome == RoundOutcome::Mismatch) {
            mismatches++;
        } else if (outcome == RoundOutcome::Quit) {
            roundsQuit++;
        }

        displayBestScores(bestScores);

        YesNoStatus replay = readYesNo("Play again? (y/n): ", false);
        if (replay == YesNoStatus::Yes) {
            round++;
        } else {
            playAgain = false;
        }
    }

    if (roundsPlayed > 0) {
        displaySessionSummary(
            roundsPlayed,
            guessedRight,
            mismatches,
            roundsQuit,
            totalCorrectQuestions,
            bestScores);
    }
    cout << "Thanks for playing!\n";

    return 0;
}
