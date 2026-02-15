#ifndef DISASTER_RELIEF_SYSTEM_H
#define DISASTER_RELIEF_SYSTEM_H

#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

// System Constants
const int MAX_SUPPLIES = 100;
const int MAX_VEHICLES = 20;
const int SCREEN_WIDTH = 80;

// Data Structures
struct Supply {
    int id;
    string type;
    int quantity;
    string description;
};

struct Volunteer {
    int id;
    string name;
    string contact;
    string skillArea;
};

struct EmergencyRequest {
    int id;
    string location;
    string type;
    int urgencyLevel;
    string description;
};

struct Vehicle {
    int id;
    string type;
    string plateNumber;
    string status;
};

// Linked List Nodes
struct VolunteerNode {
    Volunteer data;
    VolunteerNode* next;

    VolunteerNode(const Volunteer& vol) : data(vol), next(nullptr) {}
};

struct EmergencyNode {
    EmergencyRequest data;
    EmergencyNode* next;

    EmergencyNode(const EmergencyRequest& req) : data(req), next(nullptr) {}
};

// Supply Manager Class - Array-based Stack Implementation
class SupplyManager {
private:
    Supply supplies[MAX_SUPPLIES];  // Array-based Stack storage
    int top;                        // Stack top pointer
    int nextId;

public:
    SupplyManager();
    void packSupplyBox();           // Push operation - add supply to stack
    void sendSupplyPackage();       // Pop operation - remove supply from stack
    void viewPackedSupplies();      // Display stack contents
    void displayMenu();
    void run();

private:
    bool isEmpty() const;           // Check if stack is empty
    bool isFull() const;            // Check if stack is full
    void push(const Supply& supply); // Stack push operation
    Supply pop();                   // Stack pop operation
};

// Volunteer Officer Class - Linked List-based Queue Implementation
class VolunteerOfficer {
private:
    VolunteerNode* front;           // Queue front pointer
    VolunteerNode* rear;            // Queue rear pointer
    int size;
    int nextId;

public:
    VolunteerOfficer();
    ~VolunteerOfficer();
    void registerVolunteer();       // Enqueue operation - add volunteer to queue
    void deployVolunteerToField();  // Dequeue operation - remove volunteer from queue
    void viewRegisteredVolunteers(); // Display queue contents
    void displayMenu();
    void run();

private:
    bool isEmpty() const;           // Check if queue is empty
    void enqueue(const Volunteer& volunteer); // Queue enqueue operation
    Volunteer dequeue();            // Queue dequeue operation
    void clearQueue();              // Clear all queue nodes
};

// Emergency Coordinator Class - Linked List-based Priority Queue Implementation
class EmergencyCoordinator {
private:
    EmergencyNode* head;            // Priority queue head pointer
    int size;
    int nextId;

public:
    EmergencyCoordinator();
    ~EmergencyCoordinator();
    void logEmergencyRequest();     // Insert by priority operation
    void processMostCriticalRequest(); // Extract highest priority operation
    void viewPendingRequests();     // Display priority queue contents
    void displayMenu();
    void run();

private:
    bool isEmpty() const;           // Check if priority queue is empty
    void insertByPriority(const EmergencyRequest& request); // Priority insertion
    EmergencyRequest extractMostCritical(); // Extract highest priority element
    void clearQueue();              // Clear all priority queue nodes
    int getCurrentPosition(int urgencyLevel);
    int countByPriority(int priority);
};

// Transport Scheduler Class - Array-based Circular Queue Implementation
class TransportScheduler {
private:
    Vehicle vehicles[MAX_VEHICLES]; // Array-based Circular Queue storage
    int front;                      // Circular queue front pointer
    int rear;                       // Circular queue rear pointer
    int size;
    int nextId;

public:
    TransportScheduler();
    void addVehicleToSchedule();    // Enqueue operation - add vehicle to circular queue
    void rotateVehicleShift();      // Dequeue and re-enqueue - rotate vehicle position
    void displayVehicleSchedule();  // Display circular queue contents
    void displayMenu();
    void run();

private:
    bool isEmpty() const;           // Check if circular queue is empty
    bool isFull() const;            // Check if circular queue is full
    void enqueue(const Vehicle& vehicle); // Circular queue enqueue operation
    Vehicle dequeue();              // Circular queue dequeue operation
    int getNextIndex(int index) const; // Calculate next circular index
    int countByStatus(const string& status);
};

// Display Function Declarations
void clearScreen();
void displayHeader(const string& title);
void displaySubHeader(const string& subtitle);
void printSeparator(char symbol = '=');
void displayMainMenu();
void displayError(const string& message);
void displaySuccess(const string& message);
void displayWarning(const string& message);
void displayTableHeader(const string& title, const string& columns);
void displayTableFooter(int count, const string& item);
void displayEmptyMessage(const string& item);
void displayOperationHeader(const string& operation);
void displayCenteredText(const string& text, int width = SCREEN_WIDTH);
void displayMenuLine(const string& text, int width = 58);
void displayBoxedMenu(const string menuItems[], int itemCount, const string& title);

// Utility Function Declarations
void pauseSystem();
int getValidChoice(int min, int max);
string getValidString(const string& prompt);
int getValidInteger(const string& prompt);
void displayStatusBox(const string statusItems[], int itemCount);
void displayInfoBox(const string& title, const string infoItems[], int itemCount);
void displayTwoColumnStatus(const string& label1, const string& value1,
                           const string& label2, const string& value2);
void displaySingleStatus(const string& label, const string& value);
void displayThreeItemStatus(const string& item1, const string& item2, const string& item3);
void displaySimpleStatusBox(const string& line1, const string& line2, const string& line3);
void displaySimpleInfoBox(const string& title, const string& line1, const string& line2, const string& line3);
#endif
