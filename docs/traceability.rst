Traceability Report
===================

This page embeds the Lobster traceability report showing the full
requirements-to-implementation trace matrix.

Traceability Flow
-----------------

.. code-block:: text

   TRLC Requirements (.trlc)
         │
         ▼
   lobster-trlc (extract tracing items)
         │
         ▼
   lobster-report (generate trace matrix)
         │
         ▼
   HTML Report (embedded below)

How Tracing Works
-----------------

1. **Requirements** are defined in ``.trlc`` files under
   ``OPPS/AutomotiveSimulation/requirements/``

2. **Source code** references requirements via ``lobster-trace`` comments:

   .. code-block:: cpp

      // lobster-trace: REQ_OOP_001
      class Vehicle {
          virtual void accelerate(double amount) = 0;
      };

3. **Lobster** connects the dots, producing a report showing which
   requirements are implemented, partially implemented, or missing.

Trace Status Legend
-------------------

- **OK** — Requirement fully traced to implementation
- **MISSING** — Requirement has no matching source trace tag
- **PARTIAL** — Some but not all expected traces found
- **JUSTIFIED** — Not implemented, with documented justification

Interactive Report
------------------

.. raw:: html

   <iframe
       src="_static/reports/traceability_report_report.html"
       width="100%"
       height="800px"
       style="border: 1px solid #ccc; border-radius: 4px;"
       title="Lobster Traceability Report">
   </iframe>

.. note::

   If the embedded report does not display, you can open it directly at
   ``_static/reports/traceability_report_report.html`` in the built
   documentation output.
