"""Wrapper entry point for sphinx-build via Bazel."""
import sys
import os

# Fix namespace packages in Bazel runfiles
import pkgutil

_this_file = os.path.abspath(__file__)
_bazel_dir = os.path.dirname(_this_file)
_runfiles_dir = os.path.dirname(_bazel_dir)

if os.path.isdir(_runfiles_dir):
    for _entry in sorted(os.listdir(_runfiles_dir)):
        _sp = os.path.join(_runfiles_dir, _entry, "site-packages")
        if os.path.isdir(_sp) and _sp not in sys.path:
            sys.path.insert(0, _sp)

from sphinx.cmd.build import main

if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
