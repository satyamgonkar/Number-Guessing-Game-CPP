#include <chrono>
#include <ctime>
#include <iostream>
#include <random>
#include <string>

using namespace std;

struct Difficulty {
    string name;
    int minVal;
    int maxVal;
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

Difficulty selectDifficulty() {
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
    cout << "Choice (1-4): ";

    int choice = 2;
    cin >> choice;

    if (choice >= 1 && choice <= kPresetCount) {
        return presets[choice - 1];
    }

    if (choice == 4) {
        int minVal = 1;
        int maxVal = 100;
        cout << "Enter minimum number: ";
        cin >> minVal;
        cout << "Enter maximum number: ";
        cin >> maxVal;
        if (maxVal > minVal) {
            return {"Custom", minVal, maxVal};
        }
    }

    return presets[1];
}

bool playRound(const Difficulty& mode, int secret) {
    cout << "\nI picked a number between " << mode.minVal
         << " and " << mode.maxVal << ". Can you guess it?\n";

    while (true) {
        int guess = 0;
        cout << "Enter your guess: ";
        if (!(cin >> guess)) {
            return false;
        }

        if (guess < secret) {
            cout << "Go Higher!\n";
        } else if (guess > secret) {
            cout << "Go Lower!\n";
        } else {
            cout << "Correct! The secret number was " << secret << ".\n";
            return true;
        }
    }
}

int main() {
    mt19937 rng = createRng();

    cout << "=== Number Guessing Game (C++) ===\n";

    Difficulty mode = selectDifficulty();
    int secret = generateSecretNumber(rng, mode.minVal, mode.maxVal);

    cout << "Mode: " << mode.name
         << " | Range: " << mode.minVal << " to " << mode.maxVal << "\n";

    playRound(mode, secret);

    return 0;
}
