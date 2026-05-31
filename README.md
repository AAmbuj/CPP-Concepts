# Automotive OOP & DSA Simulation

A production-ready C++17 project demonstrating **Object-Oriented Programming**, **Data Structures & Algorithms**, and **software engineering best practices** through an automotive fleet simulation with a real-time **Dear ImGui** GUI.

Built entirely with **Bazel 8+** (bzlmod) — including documentation generation, requirements tracing, and diagram rendering — with zero system-level tool installations required.

## Prerequisites

- **Bazel 8+** ([install guide](https://bazel.build/install))
- **C++17 compiler** (GCC 9+ or Clang 10+)
- **Java runtime** (for PlantUML diagram rendering)
- **Linux/X11** with OpenGL (for GUI; headers: `libgl-dev`, `libx11-dev`, `libxrandr-dev`, `libxinerama-dev`, `libxcursor-dev`, `libxi-dev`)

```bash
# Ubuntu/Debian
sudo apt install build-essential libgl-dev libx11-dev libxrandr-dev \
    libxinerama-dev libxcursor-dev libxi-dev default-jre
```

## Quick Start

```bash
# Clone
git clone <repo-url> && cd CPP-Concepts

# Build and run the simulation GUI
bazel build //OPPS/AutomotiveSimulation/src/gui:automotive_simulation
./bazel-bin/OPPS/AutomotiveSimulation/src/gui/automotive_simulation

# Build documentation (HTML output)
bazel build //docs:sphinx_docs
# Open: bazel-bin/docs/sphinx_html/index.html

# Build traceability report
bazel build //OPPS/AutomotiveSimulation/tracing:traceability_report

# Build everything
bazel build //...
```

## Project Structure

```
CPP-Concepts/
├── MODULE.bazel                  # Workspace dependencies (bzlmod)
├── .bazelrc                      # Build flags & caching
├── requirements_lock.txt         # Python pip deps (TRLC, Lobster, Sphinx)
│
├── OPPS/AutomotiveSimulation/
│   ├── src/core/                 # C++ core library
│   │   ├── vehicle.h            # Abstract base class
│   │   ├── car.h                # Inheritance + Polymorphism
│   │   ├── truck.h              # Inheritance + Polymorphism
│   │   ├── motorcycle.h         # Inheritance + Polymorphism
│   │   ├── engine.h             # Composition (HAS-A)
│   │   └── fleet_manager.h     # DSA: linked list, sort, search, stack, queue
│   ├── src/gui/                  # Dear ImGui GUI application
│   │   ├── main.cpp
│   │   └── simulation_gui.h
│   ├── requirements/             # TRLC requirements specs
│   │   ├── schema/automotive.rsl
│   │   ├── oop_requirements.trlc
│   │   ├── dsa_requirements.trlc
│   │   └── gui_requirements.trlc
│   └── tracing/                  # Lobster traceability configs
│
├── bazel/                        # Custom Starlark rules
│   ├── sphinx_rules.bzl         # Sphinx HTML doc generation
│   ├── doxygen_xml_rule.bzl     # Doxygen XML extraction
│   ├── plantuml_rule.bzl        # PlantUML SVG rendering
│   ├── lobster_rules.bzl        # Traceability rules
│   └── trlc_rules.bzl           # Requirement validation rules
│
├── docs/                         # Sphinx documentation source
│   ├── conf.py
│   ├── index.rst
│   ├── architecture.rst
│   ├── traceability.rst         # Embedded Lobster traceability report
│   ├── requirements.rst
│   ├── api/index.rst            # API reference (Breathe + source code)
│   └── diagrams/*.puml          # PlantUML architecture/flow diagrams
│
└── third_party/                  # ImGui + GLFW build files
```

## Bazel Build Commands

### Build Everything

```bash
bazel build //...
```

### GUI Application

```bash
# Build the simulation binary
bazel build //OPPS/AutomotiveSimulation/src/gui:automotive_simulation

# Run it
./bazel-bin/OPPS/AutomotiveSimulation/src/gui/automotive_simulation
```

### Core Library

```bash
bazel build //OPPS/AutomotiveSimulation/src/core:core
```

### Requirements (TRLC)

```bash
# Build all requirements at once
bazel build //OPPS/AutomotiveSimulation/requirements:all_requirements

# Build individual requirement sets
bazel build //OPPS/AutomotiveSimulation/requirements:oop_requirements
bazel build //OPPS/AutomotiveSimulation/requirements:dsa_requirements
bazel build //OPPS/AutomotiveSimulation/requirements:gui_requirements

# Build the schema/spec
bazel build //OPPS/AutomotiveSimulation/requirements:automotive_spec
```

### Traceability (Lobster)

```bash
# Extract tracing items from C++ source
bazel build //OPPS/AutomotiveSimulation/tracing:lobster_trlc_trace

# Generate full traceability report (HTML)
bazel build //OPPS/AutomotiveSimulation/tracing:traceability_report
```

### Documentation (Sphinx + Doxygen + PlantUML + Traceability)

```bash
# Build unified HTML documentation (includes API docs, diagrams, source code, traceability report)
bazel build //docs:sphinx_docs
# Output: bazel-bin/docs/sphinx_html/index.html
# Traceability report: bazel-bin/docs/sphinx_html/traceability.html

# Build Doxygen XML only (intermediate artifact)
bazel build //docs:doxygen_xml

# Build PlantUML diagrams only (SVG output)
bazel build //docs:diagrams_svg

# Build Sphinx runner (Python binary)
bazel build //docs:sphinx_build
```

### Bazel Utility Targets

```bash
# Lobster wrapper tools (used internally by tracing rules)
bazel build //bazel:lobster_trlc_wrapper
bazel build //bazel:lobster_report_wrapper
```

### All Targets Summary

| Module | Command | Description |
|--------|---------|-------------|
| GUI | `bazel build //OPPS/AutomotiveSimulation/src/gui:automotive_simulation` | Dear ImGui simulation binary |
| Core | `bazel build //OPPS/AutomotiveSimulation/src/core:core` | C++ core library (OOP + DSA) |
| Requirements | `bazel build //OPPS/AutomotiveSimulation/requirements:all_requirements` | All TRLC requirement specs |
| Requirements | `bazel build //OPPS/AutomotiveSimulation/requirements:oop_requirements` | OOP requirements only |
| Requirements | `bazel build //OPPS/AutomotiveSimulation/requirements:dsa_requirements` | DSA requirements only |
| Requirements | `bazel build //OPPS/AutomotiveSimulation/requirements:gui_requirements` | GUI requirements only |
| Tracing | `bazel build //OPPS/AutomotiveSimulation/tracing:lobster_trlc_trace` | Extract tracing items |
| Tracing | `bazel build //OPPS/AutomotiveSimulation/tracing:traceability_report` | HTML traceability report |
| Docs | `bazel build //docs:sphinx_docs` | Full HTML documentation |
| Docs | `bazel build //docs:doxygen_xml` | Doxygen XML output |
| Docs | `bazel build //docs:diagrams_svg` | PlantUML SVG diagrams |

## OOP Concepts Demonstrated

| Concept | Implementation |
|---------|---------------|
| **Abstraction** | `Vehicle` abstract base class with pure virtual functions |
| **Encapsulation** | Protected/private members with controlled access |
| **Inheritance** | `Car`, `Truck`, `Motorcycle` derive from `Vehicle` |
| **Polymorphism** | Virtual dispatch for `accelerate()`, `brake()`, `getType()` |
| **Composition** | `Engine` composed into vehicles (HAS-A) |
| **Operator Overloading** | Custom operators on vehicle types |

## DSA Concepts Demonstrated

| Data Structure / Algorithm | Implementation | Complexity |
|---------------------------|---------------|------------|
| **Doubly Linked List** | `FleetManager` node-based storage | O(1) insert |
| **Stack (LIFO)** | Push/Pop on fleet | O(1) |
| **Queue (FIFO)** | Enqueue/Dequeue on fleet | O(1) |
| **Bubble Sort** | Sort vehicles by speed | O(n²) |
| **Insertion Sort** | Sort vehicles by fuel level | O(n²) |
| **Linear Search** | Search vehicles by make | O(n) |

## How to Extend This Project

### Adding a New Vehicle Type

1. Create a new header in `OPPS/AutomotiveSimulation/src/core/`:

```cpp
// src/core/bus.h
#pragma once
#include "vehicle.h"

namespace automotive {

class Bus : public Vehicle {
public:
    Bus(const std::string& make, const std::string& model, int year,
        double max_speed, FuelType fuel_type, int passenger_capacity)
        : Vehicle(make, model, year, max_speed, fuel_type),
          passenger_capacity_(passenger_capacity) {}

    void accelerate(double amount) override { /* your logic */ }
    void brake(double amount) override { /* your logic */ }
    double getFuelConsumptionRate() const override { return 0.15; }
    std::string getType() const override { return "Bus"; }

private:
    int passenger_capacity_;
};

} // namespace automotive
```

2. Add the header to `src/core/BUILD.bazel`:
```python
cc_library(
    name = "core",
    hdrs = [
        # ... existing headers ...
        "bus.h",
    ],
)
```

3. Add to `docs/BUILD.bazel` `doxygen_xml` srcs for API docs.

### Adding a New DSA Algorithm

Add the algorithm as a method in `fleet_manager.h`:

```cpp
// Example: Binary search (requires sorted list)
std::shared_ptr<Vehicle> binarySearchBySpeed(double target_speed) {
    // Convert to vector for random access, then binary search
    std::vector<std::shared_ptr<Vehicle>> vec;
    auto* current = head_;
    while (current) {
        vec.push_back(current->vehicle);
        current = current->next;
    }
    // Standard binary search...
}
```

### Adding New Requirements

1. Add requirements in `.trlc` format:

```
// requirements/new_feature.trlc
package AutomotiveRequirements

REQ_NEW_001 Requirement {
    description = "Description of the requirement"
    status      = Status_Type.Draft
    priority    = Priority_Type.Medium
}
```

2. Create a BUILD target:
```python
trlc_requirements(
    name = "new_requirements",
    srcs = ["new_feature.trlc"],
    spec = [":automotive_spec"],
    visibility = ["//visibility:public"],
)
```

3. Add `lobster-trace: REQ_NEW_001` comments in your C++ source.

### Adding New Documentation Pages

1. Create `docs/new_page.rst`
2. Add to `docs/index.rst` toctree
3. Add to `docs/BUILD.bazel` `sphinx_docs` srcs list

### Adding New PlantUML Diagrams

1. Create `docs/diagrams/new_diagram.puml`
2. Add to `docs/BUILD.bazel` `diagrams_svg` srcs
3. Reference in RST: `.. image:: _static/diagrams/new_diagram.svg`

## Toolchain

| Tool | Purpose | Managed By |
|------|---------|-----------|
| Bazel 8+ | Build system | User install |
| rules_cc | C++ compilation | MODULE.bazel |
| rules_python | Python tooling | MODULE.bazel |
| rules_doxygen | Doxygen binary | MODULE.bazel |
| PlantUML | Diagram rendering | MODULE.bazel (http_file) |
| Dear ImGui 1.90.4 | GUI framework | MODULE.bazel (http_archive) |
| GLFW 3.3.9 | Window/input | MODULE.bazel (http_archive) |
| TRLC 2.0.4 | Requirements management | pip (requirements_lock.txt) |
| Lobster 1.0.3 | Traceability | pip (requirements_lock.txt) |
| Sphinx 8.1.3 | Documentation | pip (requirements_lock.txt) |
| Breathe 4.35.0 | Doxygen↔Sphinx bridge | pip (requirements_lock.txt) |

## License

See [LICENSE](LICENSE) file.
