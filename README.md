# Disaster Relief Logistics — Data Structures Demo

A C++ console coursework application that uses four hand-built data structures to model supplies, volunteer deployment, emergency request order and vehicle rotation. It demonstrates how LIFO, FIFO, priority ordering and circular indexing behave through menu-driven operations. It does not connect to emergency services or dispatch real resources.

**Verified status:** the original application compiles and its main menu opens and exits. A deterministic fictional-data harness calls the real four module implementations and verifies supply dispatch order, volunteer deployment order, urgency priority and vehicle rotation.

![Captured real module demonstration](docs/assets/demo-run.png)

*Rendering of actual captured C++ program output on 17 October 2026, not a native terminal screenshot. All people, sites and vehicle identifiers are fictional. [Plain-text transcript](docs/assets/demo-transcript.txt).*

## What the modules demonstrate

| Module | Data structure | Behavior |
|---|---|---|
| Supply base | Array stack, capacity 100 | Dispatch the most recently packed supply first. |
| Volunteer operations | Singly linked queue | Deploy volunteers in registration order. |
| Emergency coordinator | Sorted linked priority queue | Urgency 1 is highest, 4 lowest; equal priorities retain insertion order in the code. |
| Transport scheduler | Array circular queue, capacity 20 | Move the front vehicle to the rear and update its status. |

```mermaid
flowchart TD
    Menu[main.cpp: menu] --> Supply[SupplyManager: stack]
    Menu --> Volunteers[VolunteerOfficer: queue]
    Menu --> Emergencies[EmergencyCoordinator: priority queue]
    Menu --> Vehicles[TransportScheduler: circular queue]
    Supply --> Memory[In-memory records]
    Volunteers --> Memory
    Emergencies --> Memory
    Vehicles --> Memory
```

The header declares the record/node types and module interfaces. Implementation is split across the four structure files; `Display.cpp` and `utilities.cpp` provide tables, menus and input helpers. No third-party library is required.

## Build and run

Use a C++11 compiler. Verification used MinGW GCC 6.3.0 on Windows. From the repository root in PowerShell:

```powershell
New-Item -ItemType Directory -Force bin | Out-Null
g++ -std=c++11 -Wall -Wextra (Get-ChildItem *.cpp).FullName -o bin/relief.exe
./bin/relief.exe
```

Choose a module, add fictional records and exercise its dispatch/rotation option. Return to the main menu and choose 5 to exit. State exists only in the process and is lost on exit.

For the reproducible demonstration, with Python 3.10+ available:

```powershell
python -B scripts/verify.py
```

The helper compiles the unchanged application to a temporary directory, checks menu startup/shutdown, then links `scripts/demo.cpp` with the existing module files. It verifies that Food (packed second) dispatches before Water, Demo A deploys before Demo B, a later critical request precedes an earlier low request, and two vehicle rotations alternate the front vehicle. Captured lines come from the real public operations; repetitive prompts/separators are omitted. [Verification scope and environment](docs/VERIFICATION.md).

## Scope, attribution and limitations

This is Asia Pacific University Data Structures coursework (CT077-3-2-DSTR). The source snapshot does not establish each person's contribution; original assignment context is retained in the [detailed guide](docs/PROJECT_GUIDE.md).

There is no persistence, authentication, network integration, routing optimization or coordination between the four modules. Text/numeric validation is basic; end-of-input handling and capacity boundaries are not comprehensively tested. The public menu loop uses console clearing and pause helpers, so non-interactive scripts must provide complete input. The demonstration verifies selected operations, not every menu/input combination or memory-safety property.

The [preserved guide](docs/PROJECT_GUIDE.md) contains the original module explanations and intended learning outcomes, with fresh status noted at the top. Its academic-purpose notice reserves rights to the respective team members and institution; no standalone license file is present.
