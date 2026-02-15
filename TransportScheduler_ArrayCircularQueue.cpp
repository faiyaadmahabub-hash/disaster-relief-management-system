#include "DisasterReliefSystem.h"

// Array-based Circular Queue Implementation for Vehicle Rotation
// Constructor - initialize empty circular queue
TransportScheduler::TransportScheduler() : front(0), rear(-1), size(0), nextId(1) {}

// Check if circular queue is empty
bool TransportScheduler::isEmpty() const {
    return size == 0;
}

// Check if circular queue is full
bool TransportScheduler::isFull() const {
    return size == MAX_VEHICLES;
}

// Calculate next circular index (wraps around to 0 after MAX_VEHICLES-1)
int TransportScheduler::getNextIndex(int index) const {
    return (index + 1) % MAX_VEHICLES;
}

// Enqueue operation - add vehicle to rear of circular queue
void TransportScheduler::enqueue(const Vehicle& vehicle) {
    if (!isFull()) {
        rear = getNextIndex(rear);
        vehicles[rear] = vehicle;
        size++;
    }
}

// Dequeue operation - remove vehicle from front of circular queue
Vehicle TransportScheduler::dequeue() {
    if (!isEmpty()) {
        Vehicle vehicle = vehicles[front];
        front = getNextIndex(front);
        size--;
        return vehicle;
    }
    return Vehicle();
}

// Convert vehicle status to display symbol
string getStatusSymbol(const string& status) {
    if (status == "Available") return "[A]";
    if (status == "In-Use") return "[U]";
    if (status == "Maintenance") return "[M]";
    return "[?]";
}

// Add new vehicle to rotation schedule
void TransportScheduler::addVehicleToSchedule() {
    displayOperationHeader("ADD VEHICLE TO SCHEDULE");

    if (isFull()) {
        displayError("Vehicle fleet is at maximum capacity!");
        return;
    }

    Vehicle newVehicle;
    newVehicle.id = nextId++;

    cout << "  Vehicle ID: " << newVehicle.id << endl;
    newVehicle.type = getValidString("  Enter vehicle type (Truck/Ambulance/Bus/Helicopter): ");
    newVehicle.plateNumber = getValidString("  Enter plate number: ");

    cout << "\n  Status Options:" << endl;
    cout << "  1 - Available" << endl;
    cout << "  2 - In-Use" << endl;
    cout << "  3 - Maintenance" << endl;

    int statusChoice;
    do {
        statusChoice = getValidInteger("  Select status (1-3): ");
    } while (statusChoice < 1 || statusChoice > 3);

    switch (statusChoice) {
        case 1: newVehicle.status = "Available"; break;
        case 2: newVehicle.status = "In-Use"; break;
        case 3: newVehicle.status = "Maintenance"; break;
    }

    enqueue(newVehicle);
    displaySuccess("Vehicle added to schedule successfully!");

    // Fixed: Use simple status box
    displaySimpleStatusBox("Position in rotation: " + to_string(size),
                          "Fleet capacity: " + to_string(size) + "/" + to_string(MAX_VEHICLES),
                          "");
}

// Rotate vehicle shift - move front vehicle to back of queue
void TransportScheduler::rotateVehicleShift() {
    displayOperationHeader("ROTATE VEHICLE SHIFT");

    if (isEmpty()) {
        displayError("No vehicles in schedule to rotate!");
        return;
    }

    // Remove vehicle from front and prepare for re-insertion
    Vehicle rotatedVehicle = dequeue();

    // Fixed: Use simple info box
    displaySimpleInfoBox("ROTATING VEHICLE:",
                        "ID: " + to_string(rotatedVehicle.id) + " | Type: " + rotatedVehicle.type + " | Plate: " + rotatedVehicle.plateNumber,
                        "Previous Status: " + rotatedVehicle.status,
                        "");

    cout << "\n  Update vehicle status after shift:" << endl;
    cout << "  1 - Available  2 - In-Use  3 - Maintenance" << endl;

    int newStatus;
    do {
        newStatus = getValidInteger("  Enter new status (1-3): ");
    } while (newStatus < 1 || newStatus > 3);

    switch (newStatus) {
        case 1: rotatedVehicle.status = "Available"; break;
        case 2: rotatedVehicle.status = "In-Use"; break;
        case 3: rotatedVehicle.status = "Maintenance"; break;
    }

    // Add vehicle back to rear of queue
    enqueue(rotatedVehicle);
    displaySuccess("Vehicle rotated successfully! Moved to end of queue.");

    cout << "  Vehicle " << rotatedVehicle.plateNumber << " status updated to: "
         << rotatedVehicle.status << endl;

    if (!isEmpty()) {
        cout << "  Next vehicle in rotation: " << vehicles[front].plateNumber
             << " (" << vehicles[front].type << ")" << endl;
    }
}

// Display current vehicle rotation schedule
void TransportScheduler::displayVehicleSchedule() {
    displayOperationHeader("DISPLAY VEHICLE SCHEDULE");

    if (isEmpty()) {
        displayEmptyMessage("vehicles");
        return;
    }

    displayTableHeader("VEHICLE ROTATION SCHEDULE (Circular Queue)",
                      "Pos | ID  | Type        | Plate No.  | Status      | Symbol");

    // Display vehicles in rotation order starting from front
    int currentIndex = front;
    for (int i = 0; i < size; i++) {
        cout << "  " << setw(2) << (i + 1) << "  | "
             << setw(3) << vehicles[currentIndex].id << " | "
             << setw(11) << left << vehicles[currentIndex].type << " | "
             << setw(10) << left << vehicles[currentIndex].plateNumber << " | "
             << setw(11) << left << vehicles[currentIndex].status << " | "
             << getStatusSymbol(vehicles[currentIndex].status) << endl;

        currentIndex = getNextIndex(currentIndex);
    }

    displayTableFooter(size, "vehicles in rotation");

    cout << "  Queue Positions: Front=" << front << " | Rear=" << rear
         << " | Capacity=" << size << "/" << MAX_VEHICLES << endl;

    cout << "\n  Fleet Status Summary:" << endl;
    cout << "  Available: " << countByStatus("Available")
         << " | In-Use: " << countByStatus("In-Use")
         << " | Maintenance: " << countByStatus("Maintenance") << endl;

    if (!isEmpty()) {
        cout << "\n  Next vehicle for deployment: " << vehicles[front].plateNumber
             << " (" << vehicles[front].type << " - " << vehicles[front].status << ")" << endl;
    }
}

// Count vehicles by status type
int TransportScheduler::countByStatus(const string& status) {
    int count = 0;
    int currentIndex = front;

    for (int i = 0; i < size; i++) {
        if (vehicles[currentIndex].status == status) {
            count++;
        }
        currentIndex = getNextIndex(currentIndex);
    }

    return count;
}

// Display transport scheduler menu
void TransportScheduler::displayMenu() {
    displaySubHeader("TRANSPORT UNIT SCHEDULER - CIRCULAR QUEUE OPERATIONS");
    cout << "\n  Available Operations:" << endl;

    // Fixed: Consistent spacing for all menu items
    string menuItems[] = {
        "1. Add Vehicle to Schedule   (Enqueue to Circular Queue)",
        "2. Rotate Vehicle Shift      (Dequeue and Re-enqueue)",
        "3. Display Schedule          (Show Circular Queue)",
        "4. Return to Main Menu"
    };

    int itemCount = 4;
    displayBoxedMenu(menuItems, itemCount, "TRANSPORT SCHEDULER MENU");

    cout << "\n  Fleet Status: " << size << "/" << MAX_VEHICLES << " vehicles";
    if (!isEmpty()) {
        cout << " | Next: " << vehicles[front].plateNumber;
    }
    cout << endl;
}

// Main loop for transport scheduler operations
void TransportScheduler::run() {
    int choice;

    do {
        displayHeader("TRANSPORT UNIT SCHEDULER");
        displayMenu();
        choice = getValidChoice(1, 4);

        switch (choice) {
            case 1:
                addVehicleToSchedule();
                break;
            case 2:
                rotateVehicleShift();
                break;
            case 3:
                displayVehicleSchedule();
                break;
            case 4:
                displaySuccess("Returning to main menu...");
                break;
        }

        if (choice != 4) {
            pauseSystem();
        }

    } while (choice != 4);
}
