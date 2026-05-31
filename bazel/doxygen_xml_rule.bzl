"""Custom Bazel rule to run Doxygen and capture XML output as a tree artifact."""

def _doxygen_xml_impl(ctx):
    output_dir = ctx.actions.declare_directory(ctx.attr.name)
    src_files = ctx.files.srcs
    doxygen_tool = ctx.executable._doxygen

    # Build Doxyfile content
    doxyfile_lines = [
        "PROJECT_NAME = \"%s\"" % ctx.attr.project_name,
        "PROJECT_BRIEF = \"%s\"" % ctx.attr.project_brief,
        "OUTPUT_DIRECTORY = %s" % output_dir.path,
        "GENERATE_HTML = NO",
        "GENERATE_LATEX = NO",
        "GENERATE_XML = YES",
        "XML_OUTPUT = .",
        "INPUT = %s" % " ".join([f.path for f in src_files]),
        "RECURSIVE = NO",
        "HAVE_DOT = NO",
        "QUIET = YES",
        "WARNINGS = NO",
    ] + ctx.attr.doxyfile_extra

    doxyfile_content = "\n".join(doxyfile_lines)

    # Write Doxyfile and run doxygen
    doxyfile = ctx.actions.declare_file(ctx.attr.name + ".Doxyfile")
    ctx.actions.write(
        output = doxyfile,
        content = doxyfile_content,
    )

    ctx.actions.run_shell(
        outputs = [output_dir],
        inputs = src_files + [doxyfile],
        tools = [doxygen_tool],
        command = '"{doxygen}" "{doxyfile}"'.format(
            doxygen = doxygen_tool.path,
            doxyfile = doxyfile.path,
        ),
        mnemonic = "DoxygenXML",
        progress_message = "Generating Doxygen XML for %s" % ctx.attr.project_name,
    )

    return [DefaultInfo(files = depset([output_dir]))]

doxygen_xml = rule(
    implementation = _doxygen_xml_impl,
    attrs = {
        "srcs": attr.label_list(allow_files = True, mandatory = True),
        "project_name": attr.string(default = "Project"),
        "project_brief": attr.string(default = ""),
        "doxyfile_extra": attr.string_list(default = []),
        "_doxygen": attr.label(
            default = "@doxygen//:executable",
            executable = True,
            cfg = "exec",
        ),
    },
)
