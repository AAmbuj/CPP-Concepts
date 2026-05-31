"""Custom Bazel rule for Sphinx HTML documentation output as a directory."""

def _sphinx_html_impl(ctx):
    output_dir = ctx.actions.declare_directory(ctx.attr.out_dir)

    src_files = ctx.files.srcs
    doxygen_files = ctx.files.doxygen
    diagram_files = ctx.files.diagrams
    source_files = ctx.files.source_files
    report_files = ctx.files.reports
    sphinx_build = ctx.executable.sphinx_build

    cmd = """
        set -e
        SRCDIR=$(mktemp -d)
        OUTDIR="{output_dir}"

        # Copy RST sources preserving directory structure
        for f in {src_paths}; do
            REL=$(echo "$f" | sed 's|.*docs/||')
            mkdir -p "$(dirname "$SRCDIR/$REL")"
            cp "$f" "$SRCDIR/$REL"
        done

        # Copy C++ source files for literalinclude
        mkdir -p "$SRCDIR/api/source"
        for f in {source_paths}; do
            cp "$f" "$SRCDIR/api/source/"
        done

        # Copy pre-rendered SVG diagrams
        mkdir -p "$SRCDIR/_static/diagrams"
        for svg_path in {diagram_paths}; do
            if [ -d "$svg_path" ]; then
                find "$svg_path" -name "*.svg" -exec cp {{}} "$SRCDIR/_static/diagrams/" \\;
            fi
        done

        # Copy traceability report HTML files into _static/reports
        mkdir -p "$SRCDIR/_static/reports"
        for report in {report_paths}; do
            cp "$report" "$SRCDIR/_static/reports/"
        done

        # Copy Doxygen XML (flat tree artifact from doxygen_xml rule)
        DOXY_XML_DIR="$SRCDIR/../doxygen_xml"
        mkdir -p "$DOXY_XML_DIR"
        for doxy_path in {doxygen_paths}; do
            if [ -d "$doxy_path" ]; then
                cp "$doxy_path/"* "$DOXY_XML_DIR/" 2>/dev/null || true
            fi
        done

        export DOXYGEN_XML_DIR="$DOXY_XML_DIR"
        "{sphinx}" -b html "$SRCDIR" "$OUTDIR" 2>&1 || true

        # Copy reports to final output (so they survive Sphinx build)
        mkdir -p "$OUTDIR/_static/reports"
        for report in {report_paths}; do
            cp "$report" "$OUTDIR/_static/reports/"
        done

        rm -rf "$SRCDIR"
    """.format(
        output_dir = output_dir.path,
        src_paths = " ".join([f.path for f in src_files]),
        source_paths = " ".join([f.path for f in source_files]),
        doxygen_paths = " ".join([f.path for f in doxygen_files]),
        diagram_paths = " ".join([f.path for f in diagram_files]),
        report_paths = " ".join([f.path for f in report_files]),
        sphinx = sphinx_build.path,
    )

    ctx.actions.run_shell(
        outputs = [output_dir],
        inputs = src_files + doxygen_files + diagram_files + source_files + report_files,
        tools = [sphinx_build],
        command = cmd,
        mnemonic = "SphinxBuild",
        progress_message = "Building Sphinx HTML documentation",
    )

    return [DefaultInfo(files = depset([output_dir]))]

sphinx_html = rule(
    implementation = _sphinx_html_impl,
    attrs = {
        "srcs": attr.label_list(allow_files = True),
        "source_files": attr.label_list(allow_files = True, default = []),
        "reports": attr.label_list(allow_files = True, default = []),
        "doxygen": attr.label_list(allow_files = True),
        "diagrams": attr.label_list(allow_files = True, default = []),
        "sphinx_build": attr.label(
            executable = True,
            cfg = "exec",
        ),
        "out_dir": attr.string(default = "sphinx_html"),
    },
)
