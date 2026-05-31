"""Bazel rule to render PlantUML diagrams to SVG using the PlantUML jar."""

def _plantuml_impl(ctx):
    output_dir = ctx.actions.declare_directory(ctx.attr.name)
    puml_files = ctx.files.srcs
    plantuml_jar = ctx.file._plantuml_jar

    # Render all .puml files to SVG in output directory
    cmd = """
        set -e
        OUTDIR="{output_dir}"
        mkdir -p "$OUTDIR"
        java -jar "{jar}" -tsvg -o "$PWD/$OUTDIR" {inputs}
    """.format(
        output_dir = output_dir.path,
        jar = plantuml_jar.path,
        inputs = " ".join([f.path for f in puml_files]),
    )

    ctx.actions.run_shell(
        outputs = [output_dir],
        inputs = puml_files + [plantuml_jar],
        command = cmd,
        mnemonic = "PlantUML",
        progress_message = "Rendering PlantUML diagrams to SVG",
    )

    return [DefaultInfo(files = depset([output_dir]))]

plantuml = rule(
    implementation = _plantuml_impl,
    attrs = {
        "srcs": attr.label_list(allow_files = [".puml"], mandatory = True),
        "_plantuml_jar": attr.label(
            default = "@plantuml_jar//file:plantuml.jar",
            allow_single_file = True,
        ),
    },
)
