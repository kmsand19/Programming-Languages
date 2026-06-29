/*
 * GroceryTracker.cpp
 * CS-210 Project Three - Corner Grocer Item-Tracking Program
 * Author: Kyle Sandford
 *
*/

#include <iostream>
#include <fstream>
#include <map>
#include <string>
#include <iomanip>
#include <limits>
#include <algorithm>

// ─────────────────────────────────────────────────────────────────────────────
// Class: GroceryTracker
//
// Encapsulates all frequency data and the operations that act on it.
// Public interface exposes menu-driven queries; the underlying map is private.
// ─────────────────────────────────────────────────────────────────────────────
class GroceryTracker {
public:
    // Constructor: loads the input file and writes the backup .dat file
    GroceryTracker(const std::string& inputFile, const std::string& outputFile);

    // Option 1 – return the purchase count for a single item (case-insensitive)
    int  GetFrequency(const std::string& item) const;

    // Option 2 – print every item with its numeric frequency
    void PrintFrequencyList() const;

    // Option 3 – print every item with an asterisk histogram
    void PrintHistogram() const;

private:
    // Stores <item name, purchase count> pairs
    std::map<std::string, int> m_frequencyMap;

    // Reads each word from the input file and increments the map counter
    void LoadInputFile(const std::string& filename);

    // Writes the frequency map to a backup .dat file
    void WriteBackupFile(const std::string& filename) const;

    // Utility: normalise a string to Title Case so lookups are case-insensitive
    std::string Normalise(const std::string& raw) const;
};

// ─── Constructor ─────────────────────────────────────────────────────────────
GroceryTracker::GroceryTracker(const std::string& inputFile,
                               const std::string& outputFile) {
    LoadInputFile(inputFile);   // populate the map
    WriteBackupFile(outputFile); // persist backup immediately
}

// ─── LoadInputFile ────────────────────────────────────────────────────────────
// Opens the purchase-log text file and counts each item.
void GroceryTracker::LoadInputFile(const std::string& filename) {
    std::ifstream inFile(filename);

    // Graceful error if the file cannot be opened
    if (!inFile.is_open()) {
        std::cerr << "ERROR: Could not open input file: " << filename << std::endl;
        return;
    }

    std::string word;
    while (inFile >> word) {                  // read one token at a time
        std::string key = Normalise(word);    // normalise to Title Case
        m_frequencyMap[key]++;                // default-insert as 0, then increment
    }

    inFile.close();
}

// ─── WriteBackupFile ──────────────────────────────────────────────────────────
// Creates / overwrites frequency.dat with "Item Count" pairs for backup.
void GroceryTracker::WriteBackupFile(const std::string& filename) const {
    std::ofstream outFile(filename);

    if (!outFile.is_open()) {
        std::cerr << "ERROR: Could not write backup file: " << filename << std::endl;
        return;
    }

    // Iterate the map (already sorted alphabetically by key)
    for (const auto& pair : m_frequencyMap) {
        outFile << pair.first << " " << pair.second << "\n";
    }

    outFile.close();
}

// ─── Normalise ────────────────────────────────────────────────────────────────
// Converts "APPLES", "apples", or "Apples" → "Apples" for consistent map keys.
std::string GroceryTracker::Normalise(const std::string& raw) const {
    if (raw.empty()) return raw;

    std::string result = raw;
    // Lowercase the whole string first
    std::transform(result.begin(), result.end(), result.begin(), ::tolower);
    // Capitalise the first character
    result[0] = static_cast<char>(::toupper(static_cast<unsigned char>(result[0])));
    return result;
}

// ─── GetFrequency ─────────────────────────────────────────────────────────────
// Returns the count for a given item, or 0 if not found.
int GroceryTracker::GetFrequency(const std::string& item) const {
    std::string key = Normalise(item);
    auto it = m_frequencyMap.find(key);
    if (it != m_frequencyMap.end()) {
        return it->second;
    }
    return 0; // item was never purchased today
}

// ─── PrintFrequencyList ───────────────────────────────────────────────────────
// Displays each item and its purchase count, aligned for readability.
void GroceryTracker::PrintFrequencyList() const {
    std::cout << "\n";
    std::cout << "  " << std::left << std::setw(16) << "Item"
              << "Frequency\n";
    std::cout << "  " << std::string(25, '-') << "\n";

    for (const auto& pair : m_frequencyMap) {
        std::cout << "  " << std::left  << std::setw(16) << pair.first
                  << std::right << std::setw(4) << pair.second << "\n";
    }
    std::cout << "\n";
}

// ─── PrintHistogram ───────────────────────────────────────────────────────────
// Displays each item followed by a bar of '*' equal to its purchase count.
void GroceryTracker::PrintHistogram() const {
    std::cout << "\n";

    for (const auto& pair : m_frequencyMap) {
        // Print item name left-aligned in a 16-char field
        std::cout << "  " << std::left << std::setw(16) << pair.first;
        // Print one '*' per purchase
        std::cout << std::string(pair.second, '*') << "\n";
    }
    std::cout << "\n";
}

// ─────────────────────────────────────────────────────────────────────────────
// Helper: display the main menu and return the validated user choice (1-4).
// Input validation ensures only integers 1-4 are accepted.
// ─────────────────────────────────────────────────────────────────────────────
int GetMenuChoice() {
    int choice = 0;

    std::cout << "╔══════════════════════════════════════╗\n";
    std::cout << "║        Corner Grocer Tracker         ║\n";
    std::cout << "╠══════════════════════════════════════╣\n";
    std::cout << "║  1. Search item frequency            ║\n";
    std::cout << "║  2. Display all frequencies          ║\n";
    std::cout << "║  3. Display histogram                ║\n";
    std::cout << "║  4. Exit                             ║\n";
    std::cout << "╚══════════════════════════════════════╝\n";
    std::cout << "  Enter choice: ";

    while (!(std::cin >> choice) || choice < 1 || choice > 4) {
        // Clear bad-input state and flush the buffer
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "  Invalid input. Please enter 1, 2, 3, or 4: ";
    }
    // Flush any trailing newline left in the buffer before getline calls
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    return choice;
}

// ─────────────────────────────────────────────────────────────────────────────
// main()
// ─────────────────────────────────────────────────────────────────────────────
int main() {
    // File path constants
    const std::string INPUT_FILE  = "CS210_Project_Three_Input_File.txt";
    const std::string BACKUP_FILE = "frequency.dat";

    // Construct the tracker: loads data and writes backup automatically
    GroceryTracker tracker(INPUT_FILE, BACKUP_FILE);

    std::cout << "\n  Data loaded. Backup written to " << BACKUP_FILE << ".\n\n";

    int choice = 0;

    // Main program loop – runs until the user chooses option 4
    do {
        choice = GetMenuChoice();

        switch (choice) {
            // ── Option 1: Look up a single item ─────────────────────────────
            case 1: {
                std::string searchItem;
                std::cout << "\n  Enter item name to search: ";
                std::getline(std::cin, searchItem);

                int freq = tracker.GetFrequency(searchItem);

                if (freq > 0) {
                    std::cout << "\n  \"" << searchItem << "\" was purchased "
                              << freq << " time(s) today.\n\n";
                } else {
                    std::cout << "\n  \"" << searchItem
                              << "\" was not found in today's records.\n\n";
                }
                break;
            }

            // ── Option 2: Print full frequency list ─────────────────────────
            case 2:
                tracker.PrintFrequencyList();
                break;

            // ── Option 3: Print histogram ────────────────────────────────────
            case 3:
                tracker.PrintHistogram();
                break;

            // ── Option 4: Exit ───────────────────────────────────────────────
            case 4:
                std::cout << "\n  Exiting Corner Grocer Tracker. Goodbye!\n\n";
                break;

            // Should never reach here due to input validation
            default:
                std::cout << "\n  Unexpected error. Please restart.\n\n";
                break;
        }

    } while (choice != 4);

    return 0;
}
