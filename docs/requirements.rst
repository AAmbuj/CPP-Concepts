Requirements Traceability
=========================

This project uses TRLC (Treat Requirements Like Code) for requirement
management and Lobster for traceability.

Requirement Categories
----------------------

OOP Requirements (REQ_OOP_001 - REQ_OOP_006)
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

- Abstraction via abstract Vehicle base class
- Encapsulation of internal state
- Inheritance hierarchy for vehicle types
- Polymorphism through virtual dispatch
- Composition with Engine class
- Operator overloading

DSA Requirements (REQ_DSA_001 - REQ_DSA_007)
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

- Doubly linked list for fleet storage
- Stack-based command undo/redo
- Priority queue scheduling
- Sorting algorithms
- Search operations
- Iterator patterns
- Graph-based route planning

GUI Requirements (REQ_GUI_001 - REQ_GUI_005)
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

- Real-time simulation display
- Vehicle control panel
- Fleet overview dashboard
- Performance metrics
- Interactive controls

Tracing
-------

Source code contains ``lobster-trace`` tags linking implementation to
requirements. The full interactive traceability report is available at:

:doc:`traceability`

Build tracing reports with:

.. code-block:: bash

   bazel build //OPPS/AutomotiveSimulation/tracing:traceability_report
