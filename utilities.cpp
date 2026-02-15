#include "DisasterReliefSystem.h"

// Pause system execution and wait for user input
void pauseSystem() {
    cout << "\nPress Enter to continue...";
    cin.ignore();
    cin.get();
}

// Get valid menu choice within specified range
int getValidChoice(int min, int max) {
    int choice;
    do {
        cout << "Enter your choice (" << min << "-" << max << "): ";
        cin >> choice;

        if (cin.fail() || choice < min || choice > max) {
            cin.clear();
            cin.ignore(1000, '\n');
            displayError("Invalid choice. Please try again.");
        } else {
            cin.ignore();
            break;
        }
    } while (true);

    return choice;
}

// Get valid non-empty string input
string getValidString(const string& prompt) {
    string input;
    do {
        cout << prompt;
        getline(cin, input);

        if (input.empty()) {
            displayError("Input cannot be empty. Please try again.");
        } else {
            break;
        }
    } while (true);

    return input;
}

// Get valid positive integer input
int getValidInteger(const string& prompt) {
    int value;
    do {
        cout << prompt;
        cin >> value;

        if (cin.fail() || value < 0) {
            cin.clear();
            cin.ignore(1000, '\n');
            displayError("Please enter a valid positive number.");
        } else {
            cin.ignore();
            break;
        }
    } while (true);

    return value;
}

// Create a simple status box with proper formatting
void displaySimpleStatusBox(const string& line1, const string& line2, const string& line3) {
    cout << "\n  +----------------------------------------------------------+" << endl;
    if (!line1.empty()) {
        cout << "  | " << setw(56) << left << line1 << " |" << endl;
    }
    if (!line2.empty()) {
        cout << "  | " << setw(56) << left << line2 << " |" << endl;
    }
    if (!line3.empty()) {
        cout << "  | " << setw(56) << left << line3 << " |" << endl;
    }
    cout << "  +----------------------------------------------------------+" << endl;
}

// Create a simple info box with title
void displaySimpleInfoBox(const string& title, const string& line1, const string& line2, const string& line3) {
    cout << "\n  " << title << endl;
    cout << "  +----------------------------------------------------------+" << endl;
    if (!line1.empty()) {
        cout << "  | " << setw(56) << left << line1 << " |" << endl;
    }
    if (!line2.empty()) {
        cout << "  | " << setw(56) << left << line2 << " |" << endl;
    }
    if (!line3.empty()) {
        cout << "  | " << setw(56) << left << line3 << " |" << endl;
    }
    cout << "  +----------------------------------------------------------+" << endl;
}

// Legacy function implementations for compatibility
void displayStatusBox(const string statusItems[], int itemCount) {
    cout << "\n  +----------------------------------------------------------+" << endl;
    for(int i = 0; i < itemCount; i++) {
        cout << "  | " << setw(56) << left << statusItems[i] << " |" << endl;
    }
    cout << "  +----------------------------------------------------------+" << endl;
}

// Display info box with array of items
void displayInfoBox(const string& title, const string infoItems[], int itemCount) {
    cout << "\n  " << title << endl;
    cout << "  +----------------------------------------------------------+" << endl;
    for(int i = 0; i < itemCount; i++) {
        cout << "  | " << setw(56) << left << infoItems[i] << " |" << endl;
    }
    cout << "  +----------------------------------------------------------+" << endl;
}

// Display two-column status information
void displayTwoColumnStatus(const string& label1, const string& value1,
                           const string& label2, const string& value2) {
    displaySimpleStatusBox(label1 + value1, label2 + value2, "");
}

// Display single status line
void displaySingleStatus(const string& label, const string& value) {
    displaySimpleStatusBox(label + value, "", "");
}

// Display three status items
void displayThreeItemStatus(const string& item1, const string& item2, const string& item3) {
    displaySimpleStatusBox(item1, item2, item3);
}
