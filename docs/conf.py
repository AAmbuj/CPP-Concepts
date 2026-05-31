# Sphinx configuration for Automotive OOP Simulation
# https://www.sphinx-doc.org/en/master/usage/configuration.html

import os

project = "Automotive OOP Simulation"
copyright = "2024, BMW Software Engineering"
author = "BMW Software Engineering"
version = "1.0.0"
release = "1.0.0"

# Extensions
extensions = [
    "breathe",
    "sphinx.ext.todo",
]

# Breathe configuration (connects Doxygen XML output to Sphinx)
_doxy_xml_path = os.environ.get("DOXYGEN_XML_DIR", "../doxygen_xml")
breathe_projects = {"AutomotiveSimulation": _doxy_xml_path}
breathe_default_project = "AutomotiveSimulation"

# General settings
templates_path = ["_templates"]
exclude_patterns = ["_build", "Thumbs.db", ".DS_Store"]

# HTML output
html_theme = "sphinx_rtd_theme"
html_static_path = ["_static"]

# Todo extension
todo_include_todos = True
