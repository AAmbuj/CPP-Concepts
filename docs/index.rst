Automotive OOP Simulation
=========================

A C++ automotive simulation demonstrating OOP concepts, DSA patterns,
and Dear ImGui GUI integration, built with Bazel.

.. toctree::
   :maxdepth: 2
   :caption: Contents:

   architecture
   api/index
   requirements
   traceability

Architecture Overview
---------------------

The system demonstrates core Object-Oriented Programming concepts through
an automotive simulation:

- **Abstraction**: Abstract ``Vehicle`` base class with pure virtual functions
- **Encapsulation**: Private/protected members with controlled access
- **Inheritance**: ``Car``, ``Truck``, ``Motorcycle`` derived from ``Vehicle``
- **Polymorphism**: Virtual function overrides and dynamic dispatch
- **Composition**: ``Engine`` class composed within vehicles

Data Structures & Algorithms
----------------------------

- Doubly linked list for fleet vehicle storage
- Stack-based undo/redo for simulation commands
- Priority queue for vehicle scheduling
- Sorting algorithms for fleet organization

Indices and tables
==================

* :ref:`genindex`
* :ref:`search`
