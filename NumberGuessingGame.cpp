/*
 * Number Guessing Game
 * Difficulty levels, attempt tracking, and a
 * high-score leaderboard saved to file.
 *
 * Author: Moratehi Samuel Mahlangu
 */

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <limits>

using namespace std;

// ── Constants ────────────────────────────────────────────────────────
const string SCORES_FILE = "leaderboard.txt";

struct ScoreEntry {
    string name;
    int    attempts;
    string difficulty;
};

// ── Difficulty settings ───────────────────────────────────────────────
struct Difficulty {
    string name;
    int    minNum;
    int    maxNum;
    int    maxAttempts;
};

const Difficulty DIFFICULTIES[] = {
    { "Easy",   1,   50,  10 },
    { "Medium", 1,  100,   7 },
    { "Hard",   1,  200,   5 }
};

// ── Leaderboard helpers ───────────────────────────────────────────────
vector<ScoreEntry> loadScores() {
    vector<ScoreEntry> scores;
    ifstream file(SCORES_FILE);
    if (!file.is_open()) return scores;

    ScoreEntry entry;
    while (file >> entry.name >> entry.attempts >> entry.difficulty) {
        scores.push_back(entry);
    }
    file.close();
    return scores;
}

void saveScore(const string& name, int attempts, const string& difficulty) {
    ofstream file(SCORES_FILE, ios::app);
    if (file.is_open()) {
        file << name << " " << attempts << " " << difficulty << "\n";
        file.close();
    }
}

void showLeaderboard() {
    vector<ScoreEntry> scores = loadScores();
    if (scores.empty()) {
        cout << "  No scores recorded yet.\n";
        return;
    }

    // Sort by fewest attempts
    sort(scores.begin(), scores.end(), [](const ScoreEntry& a, const ScoreEntry& b) {
        return a.attempts < b.attempts;
    });

    string border(48, '=');
    string thin(48, '-');
    cout << "\n" << border << "\n";
    cout << "  LEADERBOARD (Best Scores)\n";
    cout << thin << "\n";
    cout << left
         << setw(16) << "  Name"
         << setw(10) << "Attempts"
         << setw(10) << "Difficulty" << "\n";
    cout << thin << "\n";

    int limit = min((int)scores.size(), 10);
    for (int i = 0; i < limit; i++) {
        cout << "  " << left
             << setw(14) << scores[i].name
             << setw(10) << scores[i].attempts
             << setw(10) << scores[i].difficulty << "\n";
    }
    cout << border << "\n\n";
}

// ── Hint generator ────────────────────────────────────────────────────
string getHint(int guess, int target, int range) {
    int diff = abs(guess - target);
    string direction = (guess < target) ? "higher" : "lower";

    if (diff <= range / 10)      return "You're BURNING HOT! Go " + direction + ".";
    if (diff <= range / 5)       return "Very warm! Go " + direction + ".";
    if (diff <= range / 3)       return "Getting warmer. Go " + direction + ".";
    if (diff <= range / 2)       return "Cold. Go " + direction + ".";
    return "Freezing cold! Go " + direction + ".";
}

// ── Main game loop ────────────────────────────────────────────────────
void playGame(const string& playerName) {
    // Choose difficulty
    cout << "\nChoose difficulty:\n";
    for (int i = 0; i < 3; i++) {
        cout << "  [" << (i + 1) << "] "
             << DIFFICULTIES[i].name
             << "  (1 - " << DIFFICULTIES[i].maxNum
             << ", " << DIFFICULTIES[i].maxAttempts << " attempts)\n";
    }
    cout << "Your choice (1-3): ";

    int choice = 0;
    while (choice < 1 || choice > 3) {
        if (!(cin >> choice) || choice < 1 || choice > 3) {
            cout << "  [!] Enter 1, 2, or 3: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = 0;
        }
    }

    const Difficulty& diff = DIFFICULTIES[choice - 1];
    int range  = diff.maxNum - diff.minNum;
    int target = diff.minNum + rand() % (range + 1);
    int attemptsLeft = diff.maxAttempts;
    int attemptsTaken = 0;

    cout << "\n";
    cout << string(48, '─') << "\n";
    cout << "  Difficulty : " << diff.name << "\n";
    cout << "  Range      : " << diff.minNum << " - " << diff.maxNum << "\n";
    cout << "  Attempts   : " << diff.maxAttempts << "\n";
    cout << string(48, '─') << "\n\n";
    cout << "I'm thinking of a number. Can you guess it?\n\n";

    bool won = false;

    while (attemptsLeft > 0) {
        cout << "  [" << attemptsLeft << " left] Your guess: ";
        int guess;

        if (!(cin >> guess)) {
            cout << "  [!] Invalid input.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (guess < diff.minNum || guess > diff.maxNum) {
            cout << "  [!] Guess must be between "
                 << diff.minNum << " and " << diff.maxNum << ".\n";
            continue;
        }

        attemptsTaken++;
        attemptsLeft--;

        if (guess == target) {
            won = true;
            break;
        }

        cout << "  → " << getHint(guess, target, range) << "\n\n";
    }

    // Result
    cout << "\n" << string(48, '=') << "\n";
    if (won) {
        cout << "  ✔  CORRECT! The number was " << target << ".\n";
        cout << "  You got it in " << attemptsTaken << " attempt"
             << (attemptsTaken == 1 ? "" : "s") << ".\n";
        saveScore(playerName, attemptsTaken, diff.name);
        cout << "  Score saved to leaderboard!\n";
    } else {
        cout << "  ✘  OUT OF ATTEMPTS! The number was " << target << ".\n";
        cout << "  Better luck next time, " << playerName << ".\n";
    }
    cout << string(48, '=') << "\n\n";
}

// ── Entry point ───────────────────────────────────────────────────────
int main() {
    srand(static_cast<unsigned int>(time(0)));

    cout << "╔══════════════════════════════════════╗\n";
    cout << "║      NUMBER GUESSING GAME  v1.0      ║\n";
    cout << "╚══════════════════════════════════════╝\n\n";

    cout << "Enter your name: ";
    cin.ignore();
    string playerName;
    getline(cin, playerName);
    if (playerName.empty()) playerName = "Player";

    cout << "\nWelcome, " << playerName << "!\n";

    bool running = true;
    while (running) {
        cout << "\nMAIN MENU\n";
        cout << "  [1] Play\n";
        cout << "  [2] Leaderboard\n";
        cout << "  [3] Quit\n";
        cout << "Choice: ";

        int option = 0;
        cin >> option;

        switch (option) {
            case 1: playGame(playerName); break;
            case 2: showLeaderboard();    break;
            case 3: running = false;      break;
            default:
                cout << "  [!] Invalid choice.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    cout << "Thanks for playing. Goodbye!\n";
    return 0;
}
