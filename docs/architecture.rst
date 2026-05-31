Architecture
============

System Components
-----------------

.. image:: _static/diagrams/system_components.svg
   :alt: System Components Diagram
   :width: 100%

Class Architecture
------------------

.. image:: _static/diagrams/class_architecture.svg
   :alt: Class Architecture Diagram
   :width: 100%

Simulation Flow
---------------

.. image:: _static/diagrams/simulation_flow.svg
   :alt: Simulation Flow Diagram
   :width: 100%

Data Structure Operations
-------------------------

.. image:: _static/diagrams/data_structures_flow.svg
   :alt: Data Structure Operations Flow
   :width: 100%

Layered Design
--------------

The Automotive Simulation follows a layered architecture:

.. code-block:: text

   ┌─────────────────────────────────────────┐
   │           GUI Layer (Dear ImGui)         │
   ├─────────────────────────────────────────┤
   │         Fleet Manager (DSA)             │
   ├─────────────────────────────────────────┤
   │    Vehicle Hierarchy (OOP Core)         │
   │  ┌───────┐ ┌───────┐ ┌────────────┐   │
   │  │  Car  │ │ Truck │ │ Motorcycle │   │
   │  └───┬───┘ └───┬───┘ └─────┬──────┘   │
   │      └─────────┴───────────┘           │
   │              Vehicle (ABC)              │
   ├─────────────────────────────────────────┤
   │           Engine (Composition)          │
   └─────────────────────────────────────────┘

OOP Design Patterns
-------------------

Abstract Factory
~~~~~~~~~~~~~~~~

The ``Vehicle`` abstract base class serves as the interface for all
vehicle types. Each concrete class implements its own behavior.

Composition
~~~~~~~~~~~

``Engine`` is composed within vehicles rather than inherited,
demonstrating HAS-A relationships vs IS-A.

Build System
------------

The project uses Bazel 8+ with:

- ``rules_cc`` for C++ compilation
- ``rules_python`` for Python tooling
- ``rules_doxygen`` for API documentation
- Sphinx + Breathe for documentation site
- TRLC for requirements management
- Lobster for traceability
