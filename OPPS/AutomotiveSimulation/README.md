# Automotive OOP & DSA Simulation

A C++ project demonstrating **Object-Oriented Programming** concepts and **Data Structures & Algorithms** using an automotive domain example, visualized with **Dear ImGui**.

## OOP Concepts Demonstrated

| Concept | Implementation |
|---------|---------------|
| **Abstraction** | `Vehicle` abstract base class with pure virtual functions |
| **Encapsulation** | Private members with controlled access (getters/setters) |
| **Inheritance** | `Car`, `Truck`, `Motorcycle` derive from `Vehicle` |
| **Polymorphism** | Same interface (`accelerate`, `brake`), different behavior per type |
| **Composition** | `Engine` class composed into vehicles (HAS-A relationship) |

## DSA Concepts Demonstrated

| Data Structure/Algorithm | Implementation |
|--------------------------|---------------|
| **Doubly Linked List** | `FleetManager` manages vehicles as a doubly linked list |
| **Stack (LIFO)** | Push/Pop operations on the fleet |
| **Queue (FIFO)** | Enqueue/Dequeue operations on the fleet |
| **Bubble Sort** | Sort vehicles by speed - O(n²) |
| **Insertion Sort** | Sort vehicles by fuel level - O(n²) |
| **Linear Search** | Search vehicles by make - O(n) |

## Class Hierarchy

```
Vehicle (Abstract Base)
├── Car
│   ├── DriveType (FWD, RWD, AWD)
│   └── Turbo system
├── Truck
│   ├── Cargo management
│   └── Trailer system
└── Motorcycle
    ├── Style (Sport, Cruiser, Touring, Off-Road)
    └── Engine CC

Engine (Composition - HAS-A)
├── Type (Inline4, V6, V8, V12, Electric, Flat6)
└── RPM, Temperature management

FleetManager (DSA Container)
├── Doubly Linked List operations
├── Sorting algorithms
├── Stack/Queue operations
└── Search functionality
```

## GUI (Dear ImGui)

The simulation uses **Dear ImGui** with GLFW + OpenGL3 backend for real-time visualization:

- **Fleet Manager Window**: Table view of all vehicles with live stats
- **Vehicle Detail Window**: Inspect and control individual vehicles (demonstrates polymorphism with type-specific controls)
- **DSA Operations Window**: Interactive linked list visualization, add/remove nodes, sorting, searching
- **OOP Concepts Window**: Reference panel showing which concepts are demonstrated
- **Control Panel**: Play/pause simulation, adjust speed

## Prerequisites

- [Bazel](https://bazel.build/) (6.0+ or Bzlmod-compatible)
- C++17 compiler (GCC 9+ or Clang 10+)
- OpenGL 3.3+
- X11 development libraries (Linux):
  ```bash
  sudo apt install libgl-dev libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev
  ```

## Build & Run

```bash
cd OPPS/AutomotiveSimulation

# Build the simulation
bazel build //src/gui:automotive_simulation

# Run the simulation
bazel run //src/gui:automotive_simulation
```

## Project Structure

```
AutomotiveSimulation/
├── MODULE.bazel              # Bazel module definition + dependencies
├── .bazelrc                  # C++17 build flags
├── BUILD.bazel               # Root build file
├── third_party/
│   ├── BUILD.bazel
│   ├── imgui.BUILD           # Dear ImGui build rules
│   └── glfw.BUILD            # GLFW build rules
└── src/
    ├── core/
    │   ├── BUILD.bazel       # Core library target
    │   ├── vehicle.h         # Abstract base class (Abstraction + Encapsulation)
    │   ├── car.h             # Derived class (Inheritance + Polymorphism)
    │   ├── truck.h           # Derived class with cargo management
    │   ├── motorcycle.h      # Derived class with unique behavior
    │   ├── engine.h          # Composition example (HAS-A)
    │   └── fleet_manager.h   # DSA: Linked List, Sort, Search, Stack, Queue
    └── gui/
        ├── BUILD.bazel       # GUI binary target
        ├── simulation_gui.h  # Dear ImGui visualization layer
        └── main.cpp          # Entry point
```

## GUI Choice: Why Dear ImGui?

| Feature | Benefit for OOP/DSA |
|---------|---------------------|
| Immediate-mode rendering | Real-time object state inspection |
| Tables & Trees | Perfect for data structure visualization |
| Interactive widgets | Manipulate objects and trigger algorithms live |
| Minimal boilerplate | Focus on concepts, not UI framework |
| Cross-platform | Works on Linux, macOS, Windows |
