# Disaster Relief Logistics Management System

[![C++](https://img.shields.io/badge/C++-11+-blue.svg)](https://isocpp.org/)
[![License](https://img.shields.io/badge/license-Academic-green.svg)](LICENSE)
[![Data Structures](https://img.shields.io/badge/Data_Structures-Stack%20|%20Queue%20|%20Priority%20Queue%20|%20Circular%20Queue-orange.svg)](README.md)

> A comprehensive disaster relief logistics management system built using core data structures in C++, simulating real-world emergency response operations.

## Table of Contents
- [Overview](#overview)
- [Assignment Context](#assignment-context)
- [Features](#features)
- [Data Structures Implementation](#data-structures-implementation)
- [System Architecture](#system-architecture)
- [Installation & Usage](#installation--usage)
- [Module Details](#module-details)
- [Team Members](#team-members)
- [Screenshots](#screenshots)
- [Technical Specifications](#technical-specifications)
- [Learning Outcomes](#learning-outcomes)

---

## Overview

The **Disaster Relief Logistics Management System** is a C++ console application designed to simulate and manage critical operations during disaster relief scenarios. The system efficiently handles:

- **Emergency Supply Movement** - Managing supply packages from base to field
- **Volunteer Dispatch Coordination** - Orderly registration and deployment of volunteers
- **Emergency Request Prioritization** - Processing urgent aid requests by priority
- **Transportation Scheduling** - Rotating vehicle assignments for continuous operations

This project demonstrates practical application of fundamental data structures (Stack, Queue, Priority Queue, and Circular Queue) in solving real-world problems without relying on STL containers.

---

## Assignment Context

**Course**: CT077-3-2-DSTR (Data Structures)
**Institution**: Asia Pacific University of Technology and Innovation
**Assignment**: Lab Evaluation Work #2 (30 Marks)
**Duration**: Week 10 - Week 14
**Academic Period**: 202504

### Objectives
- Develop a disaster relief logistics operation model in C++
- Implement core data structures from scratch (no third-party libraries)
- Create a menu-driven, user-friendly interface
- Apply appropriate data structures to solve specific challenges
- Demonstrate modular programming and team integration

---

## Features

### Core Functionalities

#### 1. Supply Base Manager (Stack Operations)
- **Pack Supply Box**: Add new supply packages to inventory
- **Send Supply Package**: Dispatch supplies using LIFO (Last-In-First-Out) principle
- **View Packed Supplies**: Display all supplies awaiting dispatch
- Real-time stack capacity monitoring

#### 2. Volunteer Operations Officer (Queue Operations)
- **Register Volunteer**: Accept new volunteer registrations
- **Deploy Volunteer to Field**: Assign volunteers using FIFO (First-In-First-Out) principle
- **View Registered Volunteers**: Display volunteer queue with detailed information
- Skill-based volunteer tracking

#### 3. Emergency Request Coordinator (Priority Queue)
- **Log Emergency Request**: Record emergencies with urgency levels (Critical/High/Medium/Low)
- **Process Most Critical Request**: Handle highest priority emergencies first
- **View Pending Requests**: Display all requests sorted by priority
- Priority-based statistics and reporting

#### 4. Transport Unit Scheduler (Circular Queue)
- **Add Vehicle to Schedule**: Register vehicles into rotation schedule
- **Rotate Vehicle Shift**: Implement fair vehicle rotation
- **Display Vehicle Schedule**: Show current rotation order and status
- Fleet status monitoring (Available/In-Use/Maintenance)

---

## Data Structures Implementation

### 1. Array-Based Stack
**Implementation**: `SupplyManager_ArrayStack.cpp`
**Use Case**: Supply package management
**Rationale**: LIFO behavior suits emergency supply dispatch where most recently packed items (often most urgently needed) are sent first.

```cpp
class SupplyManager {
private:
    Supply supplies[MAX_SUPPLIES];  // Array-based storage
    int top;                        // Stack top pointer

    void push(const Supply& supply);
    Supply pop();
    bool isEmpty() const;
    bool isFull() const;
};
```

### 2. Linked List-Based Queue
**Implementation**: `VolunteerOfficer_LinkedListQueue.cpp`
**Use Case**: Volunteer registration and deployment
**Rationale**: FIFO ensures fair volunteer deployment in registration order, with dynamic memory for variable volunteer numbers.

```cpp
class VolunteerOfficer {
private:
    VolunteerNode* front;  // Queue front pointer
    VolunteerNode* rear;   // Queue rear pointer

    void enqueue(const Volunteer& volunteer);
    Volunteer dequeue();
    bool isEmpty() const;
};
```

### 3. Linked List-Based Priority Queue
**Implementation**: `EmergencyCoordinator_LinkedListPriorityQueue.cpp`
**Use Case**: Emergency request management
**Rationale**: Critical emergencies must be processed first, regardless of arrival time. Priority queue ensures life-threatening situations receive immediate attention.

```cpp
class EmergencyCoordinator {
private:
    EmergencyNode* head;  // Sorted by priority

    void insertByPriority(const EmergencyRequest& request);
    EmergencyRequest extractMostCritical();
    int countByPriority(int priority);
};
```

### 4. Array-Based Circular Queue
**Implementation**: `TransportScheduler_ArrayCircularQueue.cpp`
**Use Case**: Vehicle rotation scheduling
**Rationale**: Circular queue enables continuous vehicle rotation for fair usage distribution, maximizing transport efficiency.

```cpp
class TransportScheduler {
private:
    Vehicle vehicles[MAX_VEHICLES];
    int front, rear, size;

    void enqueue(const Vehicle& vehicle);
    Vehicle dequeue();
    int getNextIndex(int index) const;  // Circular wrapping
};
```

---

## System Architecture

### Project Structure
```
G10_DataStructure_Part_2/
│
├── DisasterReliefSystem.h                          # Main header file
├── main.cpp                                        # System integration & entry point
│
├── SupplyManager_ArrayStack.cpp                    # Stack implementation
├── VolunteerOfficer_LinkedListQueue.cpp            # Queue implementation
├── EmergencyCoordinator_LinkedListPriorityQueue.cpp # Priority Queue implementation
├── TransportScheduler_ArrayCircularQueue.cpp       # Circular Queue implementation
│
├── Display.cpp                                     # UI/Display functions
├── utilities.cpp                                   # Input validation utilities
│
├── bin/                                            # Compiled executables
└── obj/                                            # Object files
```

### Class Hierarchy
```
DisasterReliefSystem
├── SupplyManager (Array-based Stack)
├── VolunteerOfficer (Linked List Queue)
├── EmergencyCoordinator (Linked List Priority Queue)
└── TransportScheduler (Array-based Circular Queue)
```

### Integration Approach
- **Modular Design**: Each role implemented as independent class
- **Unified Interface**: Main system class integrates all modules
- **Shared Utilities**: Common display and input validation functions
- **Memory Management**: Proper destructors for dynamic memory cleanup

---

## Installation & Usage

### Prerequisites
- C++ Compiler (GCC 4.8+ or MSVC)
- Code::Blocks IDE (optional, .cbp project file included)
- Windows/Linux/macOS compatible

### Compilation

#### Using Code::Blocks
1. Open `G10_TP077983_TP078574_TP078931_DataStructure_Part_2.cbp`
2. Build and Run (F9)

#### Using G++ Command Line
```bash
# Compile all source files
g++ -std=c++11 main.cpp SupplyManager_ArrayStack.cpp \
    VolunteerOfficer_LinkedListQueue.cpp \
    EmergencyCoordinator_LinkedListPriorityQueue.cpp \
    TransportScheduler_ArrayCircularQueue.cpp \
    Display.cpp utilities.cpp -o DisasterReliefSystem

# Run the program
./DisasterReliefSystem
```

#### Using MSVC (Windows)
```cmd
cl /EHsc main.cpp SupplyManager_ArrayStack.cpp ^
   VolunteerOfficer_LinkedListQueue.cpp ^
   EmergencyCoordinator_LinkedListPriorityQueue.cpp ^
   TransportScheduler_ArrayCircularQueue.cpp ^
   Display.cpp utilities.cpp /Fe:DisasterReliefSystem.exe

DisasterReliefSystem.exe
```

### Running the System
1. Launch the application
2. Select a role from the main menu (1-4)
3. Perform operations within each module
4. Return to main menu to access other roles
5. Exit system when complete (option 5)

---

## Module Details

### Supply Base Manager
**Data Structure**: Array-based Stack
**Max Capacity**: 100 supplies

**Operations**:
- `packSupplyBox()`: O(1) - Add supply to top of stack
- `sendSupplyPackage()`: O(1) - Remove and dispatch from top
- `viewPackedSupplies()`: O(n) - Display all supplies

**Key Features**:
- Auto-incrementing supply IDs
- Stack capacity monitoring
- LIFO dispatch strategy
- Detailed supply tracking (ID, type, quantity, description)

### Volunteer Operations Officer
**Data Structure**: Linked List-based Queue
**Capacity**: Dynamic (memory-limited)

**Operations**:
- `registerVolunteer()`: O(1) - Enqueue volunteer to rear
- `deployVolunteerToField()`: O(1) - Dequeue from front
- `viewRegisteredVolunteers()`: O(n) - Display queue

**Key Features**:
- FIFO deployment fairness
- Skill area categorization
- Contact information management
- Dynamic memory allocation

### Emergency Request Coordinator
**Data Structure**: Linked List-based Priority Queue
**Priority Levels**: 1 (Critical) to 4 (Low)

**Operations**:
- `logEmergencyRequest()`: O(n) - Insert by priority
- `processMostCriticalRequest()`: O(1) - Extract highest priority
- `viewPendingRequests()`: O(n) - Display sorted by urgency

**Key Features**:
- Priority-based processing (life-saving first)
- Emergency type classification (Medical/Fire/Rescue/Food)
- Location tracking
- Priority statistics (count by urgency level)

### Transport Unit Scheduler
**Data Structure**: Array-based Circular Queue
**Max Capacity**: 20 vehicles

**Operations**:
- `addVehicleToSchedule()`: O(1) - Enqueue vehicle
- `rotateVehicleShift()`: O(1) - Dequeue and re-enqueue
- `displayVehicleSchedule()`: O(n) - Display rotation

**Key Features**:
- Fair rotation mechanism
- Vehicle status management (Available/In-Use/Maintenance)
- Circular index calculation
- Fleet statistics by status

---

## Team Members

**Group**: G10
**Team Members**:
- TP077983
- TP078574
- TP078931

**Contributions**:
Each member implemented one module with complete integration, following pair programming and code review practices to ensure consistency and quality.

---

## Screenshots

### Main Menu
```
================================================================================
              DISASTER RELIEF LOGISTICS MANAGEMENT SYSTEM
================================================================================

  +----------------------------------------------------------+
  |                    SYSTEM ROLES                          |
  +----------------------------------------------------------+
  | 1. Supply Base Manager           (Stack Operations)     |
  | 2. Volunteer Operations Officer  (Queue Operations)     |
  | 3. Emergency Request Coordinator (Priority Queue)       |
  | 4. Transport Unit Scheduler      (Circular Queue)       |
  | 5. Exit System                                           |
  +----------------------------------------------------------+
```

### Supply Manager - View Packed Supplies
```
  >>> VIEW PACKED SUPPLIES <<<
  ----------------------------------

  SUPPLY STACK (Top to Bottom)
  --------------------------------------------------------------------------------
  Pos | ID  | Type            | Qty  | Description
  --------------------------------------------------------------------------------
   3  | 003 | Medical Kit     |   50 | First aid supplies
   2  | 002 | Water Bottles   |  200 | Emergency drinking water
   1  | 001 | Food Packages   |  100 | Ready-to-eat meals
  --------------------------------------------------------------------------------
  Total supplies in stack: 3

  Stack Status: 3/100 (3% full)
```

---

## Technical Specifications

### Programming Language
- **C++11** (pure implementation, no STL containers)

### Design Patterns
- Object-Oriented Programming (OOP)
- Modular Architecture
- Separation of Concerns

### Key Features
- **Input Validation**: Robust error handling and data validation
- **Memory Management**: Manual memory allocation/deallocation for linked structures
- **User Interface**: Clean, formatted console output
- **Extensibility**: Easy to add new modules or modify existing ones

### Constants
```cpp
const int MAX_SUPPLIES = 100;   // Stack capacity
const int MAX_VEHICLES = 20;    // Circular queue capacity
const int SCREEN_WIDTH = 80;    // Display formatting
```

### Data Types
```cpp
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
```

---

## Learning Outcomes

### Data Structures Mastery
- Implemented Stack, Queue, Priority Queue, and Circular Queue from scratch
- Understood trade-offs between array-based and linked list-based implementations
- Applied appropriate data structures to real-world scenarios

### Problem-Solving Skills
- Analyzed requirements to select optimal data structures
- Designed algorithms for efficient disaster relief operations
- Implemented priority-based decision making

### Software Engineering Practices
- Modular code organization
- Header file management
- Memory leak prevention
- Input validation and error handling
- Code documentation and comments

### Real-World Application
- Simulated emergency response logistics
- Understood importance of data structure selection in critical systems
- Learned how LIFO, FIFO, and priority-based processing apply to real scenarios

---

## Future Enhancements

- File persistence (save/load system state)
- Advanced reporting and analytics
- Multi-threaded emergency processing
- GUI implementation using Qt or similar framework
- Network integration for distributed relief coordination
- Database integration for historical data tracking
- Geographic mapping integration
- Real-time dashboard with statistics

---

## Code Quality Features

- **Comments**: Comprehensive inline documentation
- **Naming Conventions**: Meaningful variable and function names
- **Indentation**: Consistent code formatting
- **Error Handling**: Validation for all user inputs
- **Memory Safety**: Proper destructors and cleanup
- **Modularity**: Separation of display, logic, and utilities

---

## References

- Assignment Brief: *CT077-3-2-DSTR Lab Evaluation Work #2*
- Course: Data Structures (CT077-3-2-DSTR)
- Institution: Asia Pacific University of Technology and Innovation

---

## License

This project is developed for academic purposes as part of the Data Structures course at APU. All rights reserved to the respective team members and the institution.

---

## Contact

For questions or collaboration opportunities, please contact the team members through the university portal.

---

**Built with dedication by Group 10**
*Making disaster relief operations more efficient through data structures*
