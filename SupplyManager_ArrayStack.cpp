#include "DisasterReliefSystem.h"

// Array-based Stack Implementation for Supply Management
// Constructor - initialize empty stack
SupplyManager::SupplyManager() : top(-1), nextId(1) {}

// Check if stack is empty
bool SupplyManager::isEmpty() const {
    return top == -1;
}

// Check if stack is full
bool SupplyManager::isFull() const {
    return top == MAX_SUPPLIES - 1;
}

// Push operation - add supply to top of stack
void SupplyManager::push(const Supply& supply) {
    if (!isFull()) {
        supplies[++top] = supply;
    }
}

// Pop operation - remove and return supply from top of stack
Supply SupplyManager::pop() {
    if (!isEmpty()) {
        return supplies[top--];
    }
    return Supply();
}

// Add new supply box to stack (LIFO - Last In First Out)
void SupplyManager::packSupplyBox() {
    displayOperationHeader("PACK SUPPLY BOX");

    if (isFull()) {
        displayError("Supply storage is full! Cannot pack more supplies.");
        return;
    }

    Supply newSupply;
    newSupply.id = nextId++;

    cout << "  Supply ID: " << newSupply.id << endl;
    newSupply.type = getValidString("  Enter supply type: ");
    newSupply.quantity = getValidInteger("  Enter quantity: ");
    newSupply.description = getValidString("  Enter description: ");

    push(newSupply);
    displaySuccess("Supply box packed successfully!");

    // Fixed: Use simple status box
    displaySimpleStatusBox("Supply packed at position: " + to_string(top + 1),
                          "Available space: " + to_string(MAX_SUPPLIES - top - 1),
                          "");
}

// Remove and dispatch supply from top of stack
void SupplyManager::sendSupplyPackage() {
    displayOperationHeader("SEND SUPPLY PACKAGE");

    if (isEmpty()) {
        displayError("No supplies available for dispatch!");
        return;
    }

    Supply dispatched = pop();

    // Fixed: Use simple info box
    displaySimpleInfoBox("DISPATCHING SUPPLY PACKAGE:",
                        "ID: " + to_string(dispatched.id) + " | Type: " + dispatched.type + " | Qty: " + to_string(dispatched.quantity),
                        "Description: " + dispatched.description,
                        "");

    displaySuccess("Supply package dispatched successfully!");
    cout << "  Remaining supplies in stack: " << (top + 1) << endl;
}

// Display all supplies in stack from top to bottom
void SupplyManager::viewPackedSupplies() {
    displayOperationHeader("VIEW PACKED SUPPLIES");

    if (isEmpty()) {
        displayEmptyMessage("supplies");
        return;
    }

    displayTableHeader("SUPPLY STACK (Top to Bottom)",
                      "Pos | ID  | Type            | Qty  | Description");

    // Display from top to bottom (LIFO order)
    for (int i = top; i >= 0; i--) {
        cout << "  " << setw(2) << (i + 1) << "  | "
             << setw(3) << supplies[i].id << " | "
             << setw(15) << left << supplies[i].type << " | "
             << setw(4) << right << supplies[i].quantity << " | "
             << supplies[i].description << endl;
    }

    displayTableFooter(top + 1, "supplies in stack");

    cout << "  Stack Status: " << (top + 1) << "/" << MAX_SUPPLIES
         << " (" << ((top + 1) * 100 / MAX_SUPPLIES) << "% full)" << endl;
}

// Display supply manager menu
void SupplyManager::displayMenu() {
    displaySubHeader("SUPPLY BASE MANAGER - STACK OPERATIONS");
    cout << "\n  Available Operations:" << endl;

    string menuItems[] = {
        "1. Pack Supply Box      (Push to Stack)",
        "2. Send Supply Package  (Pop from Stack)",
        "3. View Packed Supplies (Display Stack)",
        "4. Return to Main Menu"
    };

    int itemCount = 4;
    displayBoxedMenu(menuItems, itemCount, "SUPPLY MANAGER MENU");

    cout << "\n  Current Stack Status: " << (top + 1) << "/" << MAX_SUPPLIES << " supplies";
    if (!isEmpty()) {
        cout << " | Next to send: " << supplies[top].type;
    }
    cout << endl;
}

// Main loop for supply manager operations
void SupplyManager::run() {
    int choice;

    do {
        displayHeader("SUPPLY BASE MANAGER");
        displayMenu();
        choice = getValidChoice(1, 4);

        switch (choice) {
            case 1:
                packSupplyBox();
                break;
            case 2:
                sendSupplyPackage();
                break;
            case 3:
                viewPackedSupplies();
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
