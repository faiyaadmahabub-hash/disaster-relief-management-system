#include "DisasterReliefSystem.h"

// Linked List-based Queue Implementation for Volunteer Management
// Constructor - initialize empty queue
VolunteerOfficer::VolunteerOfficer() : front(nullptr), rear(nullptr), size(0), nextId(1) {}

// Destructor - clear all nodes from queue
VolunteerOfficer::~VolunteerOfficer() {
    clearQueue();
}

// Check if queue is empty
bool VolunteerOfficer::isEmpty() const {
    return front == nullptr;
}

// Enqueue operation - add volunteer to rear of queue
void VolunteerOfficer::enqueue(const Volunteer& volunteer) {
    VolunteerNode* newNode = new VolunteerNode(volunteer);

    if (isEmpty()) {
        front = rear = newNode;
    } else {
        rear->next = newNode;
        rear = newNode;
    }
    size++;
}

// Dequeue operation - remove volunteer from front of queue (FIFO)
Volunteer VolunteerOfficer::dequeue() {
    if (isEmpty()) {
        return Volunteer();
    }

    VolunteerNode* temp = front;
    Volunteer volunteer = front->data;

    front = front->next;
    if (front == nullptr) {
        rear = nullptr;
    }

    delete temp;
    size--;
    return volunteer;
}

// Clear all nodes from queue
void VolunteerOfficer::clearQueue() {
    while (!isEmpty()) {
        dequeue();
    }
}

// Register new volunteer and add to queue
void VolunteerOfficer::registerVolunteer() {
    displayOperationHeader("REGISTER VOLUNTEER");

    Volunteer newVolunteer;
    newVolunteer.id = nextId++;

    cout << "  Volunteer ID: " << newVolunteer.id << endl;
    newVolunteer.name = getValidString("  Enter full name: ");
    newVolunteer.contact = getValidString("  Enter contact number: ");
    newVolunteer.skillArea = getValidString("  Enter skill area: ");

    enqueue(newVolunteer);
    displaySuccess("Volunteer registered successfully!");

    // Use simple status box
    displaySimpleStatusBox("Queue position: " + to_string(size),
                          "Total volunteers waiting: " + to_string(size),
                          "");
}

// Deploy first volunteer in queue to field (FIFO order)
void VolunteerOfficer::deployVolunteerToField() {
    displayOperationHeader("DEPLOY VOLUNTEER TO FIELD");

    if (isEmpty()) {
        displayError("No volunteers available for deployment!");
        return;
    }

    Volunteer deployed = dequeue();

    // Use simple info box
    displaySimpleInfoBox("DEPLOYING VOLUNTEER:",
                        "ID: " + to_string(deployed.id) + " | Name: " + deployed.name,
                        "Contact: " + deployed.contact + " | Skill: " + deployed.skillArea,
                        "");

    string deploymentSite = getValidString("  Enter deployment site: ");

    displaySuccess("Volunteer deployed to " + deploymentSite + " successfully!");
    cout << "  Remaining volunteers in queue: " << size << endl;
}

// Display all registered volunteers in queue order
void VolunteerOfficer::viewRegisteredVolunteers() {
    displayOperationHeader("VIEW REGISTERED VOLUNTEERS");

    if (isEmpty()) {
        displayEmptyMessage("volunteers");
        return;
    }

    displayTableHeader("VOLUNTEER QUEUE (First to Last)",
                      "Pos | ID  | Name                | Contact       | Skill Area");

    VolunteerNode* current = front;
    int position = 1;

    // Display from front to rear (FIFO order)
    while (current != nullptr) {
        cout << "  " << setw(2) << position << "  | "
             << setw(3) << current->data.id << " | "
             << setw(19) << left << current->data.name << " | "
             << setw(13) << left << current->data.contact << " | "
             << current->data.skillArea << endl;

        current = current->next;
        position++;
    }

    displayTableFooter(size, "volunteers in queue");

    if (!isEmpty()) {
        cout << "  Next volunteer to deploy: " << front->data.name
             << " (ID: " << front->data.id << ")" << endl;
    }
}

// Display volunteer officer menu
void VolunteerOfficer::displayMenu() {
    displaySubHeader("VOLUNTEER OPERATIONS OFFICER - QUEUE OPERATIONS");
    cout << "\n  Available Operations:" << endl;

    string menuItems[] = {
        "1. Register Volunteer     (Enqueue to Queue)",
        "2. Deploy Volunteer       (Dequeue from Queue)",
        "3. View Registered        (Display Queue)",
        "4. Return to Main Menu"
    };

    int itemCount = 4;
    displayBoxedMenu(menuItems, itemCount, "VOLUNTEER OFFICER MENU");

    cout << "\n  Current Queue Status: " << size << " volunteers waiting";
    if (!isEmpty()) {
        cout << " | Next to deploy: " << front->data.name;
    }
    cout << endl;
}

// Main loop for volunteer officer operations
void VolunteerOfficer::run() {
    int choice;

    do {
        displayHeader("VOLUNTEER OPERATIONS OFFICER");
        displayMenu();
        choice = getValidChoice(1, 4);

        switch (choice) {
            case 1:
                registerVolunteer();
                break;
            case 2:
                deployVolunteerToField();
                break;
            case 3:
                viewRegisteredVolunteers();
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
