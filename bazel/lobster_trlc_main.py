"""Wrapper entry point for lobster-trlc tool via Bazel.

Handles split namespace packages by using pkgutil to extend package paths.
"""
import sys
import os
import pkgutil

# Find all site-packages dirs in the runfiles
# The bootstrap may have already set up paths, but we need to ensure
# all namespace package portions are discoverable
_this_file = os.path.abspath(__file__)
_bazel_dir = os.path.dirname(_this_file)
_runfiles_dir = os.path.dirname(_bazel_dir)

_site_packages = []
if os.path.isdir(_runfiles_dir):
    for _entry in sorted(os.listdir(_runfiles_dir)):
        _sp = os.path.join(_runfiles_dir, _entry, "site-packages")
        if os.path.isdir(_sp):
            _site_packages.append(_sp)
            if _sp not in sys.path:
                sys.path.insert(0, _sp)

# Use pkgutil.extend_path to handle the split namespace
import lobster
lobster.__path__ = pkgutil.extend_path(lobster.__path__, lobster.__name__)
# Manually add missing paths
for _sp in _site_packages:
    _lp = os.path.join(_sp, "lobster")
    if os.path.isdir(_lp) and _lp not in lobster.__path__:
        lobster.__path__.append(_lp)

# Handle lobster.tools namespace
import lobster.tools
lobster.tools.__path__ = pkgutil.extend_path(lobster.tools.__path__, lobster.tools.__name__)
for _sp in _site_packages:
    _tp = os.path.join(_sp, "lobster", "tools")
    if os.path.isdir(_tp) and _tp not in lobster.tools.__path__:
        lobster.tools.__path__.append(_tp)

from lobster.tools.trlc.trlc_tool import main

if __name__ == "__main__":
    sys.exit(main())
