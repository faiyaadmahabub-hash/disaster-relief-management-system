#include "DisasterReliefSystem.h"

// Linked List-based Priority Queue Implementation for Emergency Requests
// Constructor - initialize empty priority queue
EmergencyCoordinator::EmergencyCoordinator() : head(nullptr), size(0), nextId(1) {}

// Destructor - clear all nodes from priority queue
EmergencyCoordinator::~EmergencyCoordinator() {
    clearQueue();
}

// Check if priority queue is empty
bool EmergencyCoordinator::isEmpty() const {
    return head == nullptr;
}

// Insert emergency request by priority (1=highest, 4=lowest)
void EmergencyCoordinator::insertByPriority(const EmergencyRequest& request) {
    EmergencyNode* newNode = new EmergencyNode(request);

    // Insert at head if empty or highest priority
    if (isEmpty() || request.urgencyLevel < head->data.urgencyLevel) {
        newNode->next = head;
        head = newNode;
    } else {
        // Find correct position to maintain priority order
        EmergencyNode* current = head;
        while (current->next != nullptr &&
               current->next->data.urgencyLevel <= request.urgencyLevel) {
            current = current->next;
        }
        newNode->next = current->next;
        current->next = newNode;
    }
    size++;
}

// Extract most critical (highest priority) emergency request
EmergencyRequest EmergencyCoordinator::extractMostCritical() {
    if (isEmpty()) {
        return EmergencyRequest();
    }

    EmergencyNode* temp = head;
    EmergencyRequest request = head->data;

    head = head->next;
    delete temp;
    size--;

    return request;
}

// Clear all nodes from priority queue
void EmergencyCoordinator::clearQueue() {
    while (!isEmpty()) {
        extractMostCritical();
    }
}

// Convert urgency level number to text
string getUrgencyText(int level) {
    switch (level) {
        case 1: return "CRITICAL";
        case 2: return "HIGH";
        case 3: return "MEDIUM";
        case 4: return "LOW";
        default: return "UNKNOWN";
    }
}

// Add new emergency request to priority queue
void EmergencyCoordinator::logEmergencyRequest() {
    displayOperationHeader("LOG EMERGENCY REQUEST");

    EmergencyRequest newRequest;
    newRequest.id = nextId++;

    cout << "  Emergency ID: " << newRequest.id << endl;
    newRequest.location = getValidString("  Enter location: ");
    newRequest.type = getValidString("  Enter emergency type (Medical/Fire/Rescue/Food): ");

    cout << "\n  Urgency Levels:" << endl;
    cout << "  1 - CRITICAL (Life threatening)" << endl;
    cout << "  2 - HIGH     (Serious injury/damage)" << endl;
    cout << "  3 - MEDIUM   (Moderate assistance needed)" << endl;
    cout << "  4 - LOW      (Non-urgent support)" << endl;

    do {
        newRequest.urgencyLevel = getValidInteger("  Enter urgency level (1-4): ");
    } while (newRequest.urgencyLevel < 1 || newRequest.urgencyLevel > 4);

    newRequest.description = getValidString("  Enter description: ");

    insertByPriority(newRequest);
    displaySuccess("Emergency request logged successfully!");

    // Fixed: Use the simple status box for three separate lines
    displaySimpleStatusBox("Priority: " + getUrgencyText(newRequest.urgencyLevel),
                          "Queue Position: " + to_string(getCurrentPosition(newRequest.urgencyLevel)),
                          "Total pending requests: " + to_string(size));
}

// Calculate position of request in priority queue
int EmergencyCoordinator::getCurrentPosition(int urgencyLevel) {
    int position = 1;
    EmergencyNode* current = head;

    while (current != nullptr && current->data.urgencyLevel < urgencyLevel) {
        current = current->next;
        position++;
    }

    return position;
}

// Process the most critical emergency request
void EmergencyCoordinator::processMostCriticalRequest() {
    displayOperationHeader("PROCESS MOST CRITICAL REQUEST");

    if (isEmpty()) {
        displayError("No emergency requests pending!");
        return;
    }

    EmergencyRequest critical = extractMostCritical();

    // Fixed: Use the simple info box
    displaySimpleInfoBox("PROCESSING CRITICAL EMERGENCY:",
                        "ID: " + to_string(critical.id) + " | Priority: " + getUrgencyText(critical.urgencyLevel),
                        "Location: " + critical.location,
                        "Type: " + critical.type + " | Desc: " + critical.description);

    string responseTeam = getValidString("  Assign response team: ");
    string estimatedTime = getValidString("  Estimated response time: ");

    displaySuccess("Emergency dispatched to " + responseTeam + " (ETA: " + estimatedTime + ")");
    cout << "  Remaining requests in queue: " << size << endl;

    if (!isEmpty()) {
        cout << "  Next critical request: Priority " << getUrgencyText(head->data.urgencyLevel)
             << " at " << head->data.location << endl;
    }
}

// Display all pending emergency requests in priority order
void EmergencyCoordinator::viewPendingRequests() {
    displayOperationHeader("VIEW PENDING REQUESTS");

    if (isEmpty()) {
        displayEmptyMessage("emergency requests");
        return;
    }

    displayTableHeader("EMERGENCY PRIORITY QUEUE (Most Critical First)",
                      "Pri | ID  | Priority | Location            | Type      | Description");

    EmergencyNode* current = head;
    int position = 1;

    while (current != nullptr) {
        cout << "  " << setw(2) << position << "  | "
             << setw(3) << current->data.id << " | "
             << setw(8) << left << getUrgencyText(current->data.urgencyLevel) << " | "
             << setw(19) << left << current->data.location << " | "
             << setw(9) << left << current->data.type << " | "
             << current->data.description << endl;

        current = current->next;
        position++;
    }

    displayTableFooter(size, "emergency requests pending");

    cout << "  Critical Requests: " << countByPriority(1) << " | "
         << "High Priority: " << countByPriority(2) << " | "
         << "Medium: " << countByPriority(3) << " | "
         << "Low: " << countByPriority(4) << endl;
}

// Count requests by priority level
int EmergencyCoordinator::countByPriority(int priority) {
    int count = 0;
    EmergencyNode* current = head;

    while (current != nullptr) {
        if (current->data.urgencyLevel == priority) {
            count++;
        }
        current = current->next;
    }

    return count;
}

// Display emergency coordinator menu
void EmergencyCoordinator::displayMenu() {
    displaySubHeader("EMERGENCY REQUEST COORDINATOR - PRIORITY QUEUE OPERATIONS");
    cout << "\n  Available Operations:" << endl;

    string menuItems[] = {
        "1. Log Emergency Request    (Insert by Priority)",
        "2. Process Critical Request (Extract Highest Priority)",
        "3. View Pending Requests    (Display Priority Queue)",
        "4. Return to Main Menu"
    };

    int itemCount = 4;
    displayBoxedMenu(menuItems, itemCount, "EMERGENCY COORDINATOR MENU");

    cout << "\n  Current Queue Status: " << size << " requests pending";
    if (!isEmpty()) {
        cout << " | Next: " << getUrgencyText(head->data.urgencyLevel) << " priority";
    }
    cout << endl;
}

// Main loop for emergency coordinator operations
void EmergencyCoordinator::run() {
    int choice;

    do {
        displayHeader("EMERGENCY REQUEST COORDINATOR");
        displayMenu();
        choice = getValidChoice(1, 4);

        switch (choice) {
            case 1:
                logEmergencyRequest();
                break;
            case 2:
                processMostCriticalRequest();
                break;
            case 3:
                viewPendingRequests();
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
