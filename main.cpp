#include "DisasterReliefSystem.h"

// Main disaster relief system class integrating all modules
class DisasterReliefSystem {
private:
    SupplyManager supplyManager;           // Array-based Stack
    VolunteerOfficer volunteerOfficer;     // Linked List-based Queue
    EmergencyCoordinator emergencyCoordinator; // Linked List-based Priority Queue
    TransportScheduler transportScheduler;  // Array-based Circular Queue

public:
    void displayGoodbye();  // Show system shutdown message
    void run();            // Main system loop
};

// Display system shutdown message
void DisasterReliefSystem::displayGoodbye() {
    clearScreen();
    printSeparator('=');

    // Center the "SYSTEM SHUTDOWN" text
    string title = "SYSTEM SHUTDOWN";
    int padding = (SCREEN_WIDTH - title.length()) / 2;
    cout << string(padding, ' ') << title << endl;

    printSeparator('=');
    cout << "\n  Thank you for using Disaster Relief Logistics Management System!" << endl;
    cout << "  Stay safe and continue helping those in need." << endl;
    cout << "\n  [SYSTEM OFFLINE]" << endl;
    printSeparator('=');
}

// Main system execution loop
void DisasterReliefSystem::run() {
    int choice;

    do {
        displayMainMenu();
        choice = getValidChoice(1, 5);

        switch (choice) {
            case 1:
                displaySuccess("Accessing Supply Base Manager...");
                supplyManager.run();
                break;

            case 2:
                displaySuccess("Accessing Volunteer Operations Officer...");
                volunteerOfficer.run();
                break;

            case 3:
                displaySuccess("Accessing Emergency Request Coordinator...");
                emergencyCoordinator.run();
                break;

            case 4:
                displaySuccess("Accessing Transport Unit Scheduler...");
                transportScheduler.run();
                break;

            case 5:
                cout << "\n  Preparing system shutdown..." << endl;
                break;
        }

    } while (choice != 5);

    displayGoodbye();
}

// Main program entry point
int main() {
    DisasterReliefSystem system;
    system.run();
    return 0;
}
