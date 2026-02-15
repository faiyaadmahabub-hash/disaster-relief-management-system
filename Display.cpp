#include "DisasterReliefSystem.h"

// Clear console screen for better user interface
void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

// Print horizontal separator line
void printSeparator(char symbol) {
    cout << string(SCREEN_WIDTH, symbol) << endl;
}

// Display text centered within specified width
void displayCenteredText(const string& text, int width) {
    int padding = (width - text.length()) / 2;
    cout << string(padding, ' ') << text << endl;
}

// Display menu item with proper formatting
void displayMenuLine(const string& text, int width) {
    cout << "  | " << setw(width-4) << left << text << " |" << endl;
}

// Display boxed menu with title and items
void displayBoxedMenu(const string menuItems[], int itemCount, const string& title) {
    int boxWidth = 58;
    cout << "  +" << string(boxWidth, '-') << "+" << endl;

    // Center the title
    int titlePadding = (boxWidth - title.length()) / 2;
    cout << "  |" << string(titlePadding, ' ') << title
         << string(boxWidth - titlePadding - title.length(), ' ') << "|" << endl;

    cout << "  +" << string(boxWidth, '-') << "+" << endl;

    // Display menu items
    for(int i = 0; i < itemCount; i++) {
        displayMenuLine(menuItems[i], boxWidth);
    }

    cout << "  +" << string(boxWidth, '-') << "+" << endl;
}

// Display main system header with title
void displayHeader(const string& title) {
    clearScreen();
    printSeparator('=');
    int padding = (SCREEN_WIDTH - title.length()) / 2;
    cout << string(padding, ' ') << title << endl;
    printSeparator('=');
}

// Display subsection header
void displaySubHeader(const string& subtitle) {
    cout << endl;
    printSeparator('-');
    cout << "  " << subtitle << endl;
    printSeparator('-');
}

// Display main system menu with all roles
void displayMainMenu() {
    displayHeader("DISASTER RELIEF LOGISTICS MANAGEMENT SYSTEM");
    cout << endl;

    // Using array instead of vector
    string menuItems[] = {
        "1. Supply Base Manager           (Stack Operations)",
        "2. Volunteer Operations Officer  (Queue Operations)",
        "3. Emergency Request Coordinator (Priority Queue)",
        "4. Transport Unit Scheduler      (Circular Queue)",
        "5. Exit System"
    };

    int itemCount = 5;
    displayBoxedMenu(menuItems, itemCount, "SYSTEM ROLES");
    cout << endl;
}

// Display error message with formatting
void displayError(const string& message) {
    cout << "\n  [ERROR] " << message << endl;
}

// Display success message with formatting
void displaySuccess(const string& message) {
    cout << "\n  [SUCCESS] " << message << endl;
}

// Display warning message with formatting
void displayWarning(const string& message) {
    cout << "\n  [WARNING] " << message << endl;
}

// Display message when no data is available
void displayEmptyMessage(const string& item) {
    cout << "\n  +------------------------------------------+" << endl;
    cout << "  |  No " << setw(10) << left << item << " available currently.  |" << endl;
    cout << "  +------------------------------------------+" << endl;
}

// Display table header with title and column names
void displayTableHeader(const string& title, const string& columns) {
    cout << "\n  " << title << endl;
    printSeparator('-');
    cout << "  " << columns << endl;
    printSeparator('-');
}

// Display table footer with item count
void displayTableFooter(int count, const string& item) {
    printSeparator('-');
    cout << "  Total " << item << ": " << count << endl << endl;
}

// Display operation header for specific actions
void displayOperationHeader(const string& operation) {
    cout << "\n  >>> " << operation << " <<<" << endl;
    cout << "  " << string(operation.length() + 10, '-') << endl;
}
