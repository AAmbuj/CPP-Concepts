"""
Local Lobster Bazel rules compatible with Bazel 8+.
Wraps the Lobster provider pattern from https://github.com/bmw-software-engineering/lobster
Tools accessed via pip packages declared in requirements_lock.txt.
"""

# Provider for Lobster data flow
LobsterProvider = provider(
    fields = {
        "lobster_input": "Dict mapping lobster file basename to its path",
    },
)

def _lobster_trlc_impl(ctx):
    """Extracts tracing items from TRLC requirements into lobster format."""
    lobster_trace = ctx.actions.declare_file(ctx.label.name + ".lobster")

    # Collect all requirement files, deduplicating by path
    all_inputs_depset = depset(transitive = [
        req[DefaultInfo].files for req in ctx.attr.requirements
    ])
    all_inputs = all_inputs_depset.to_list()

    # Find directories containing requirement files
    dirs_seen = {}
    for f in all_inputs:
        d = f.path.rsplit("/", 1)[0] if "/" in f.path else "."
        dirs_seen[d] = True

    # Remove subdirectories - only keep topmost directories
    # to avoid lobster-trlc scanning files twice
    top_dirs = []
    for d in sorted(dirs_seen.keys()):
        is_subdir = False
        for td in top_dirs:
            if d.startswith(td + "/"):
                is_subdir = True
                break
        if not is_subdir:
            top_dirs.append(d)

    args = ctx.actions.args()
    args.add("--config", ctx.file.config.path)
    args.add("--out", lobster_trace.path)
    for d in top_dirs:
        args.add(d)

    ctx.actions.run(
        executable = ctx.executable._tool,
        inputs = all_inputs + [ctx.file.config],
        outputs = [lobster_trace],
        arguments = [args],
        progress_message = "lobster-trlc: extracting from TRLC requirements",
    )

    return [
        DefaultInfo(files = depset([lobster_trace])),
        LobsterProvider(lobster_input = {lobster_trace.basename: lobster_trace.path}),
    ]

lobster_trlc = rule(
    implementation = _lobster_trlc_impl,
    attrs = {
        "requirements": attr.label_list(
            doc = "trlc_requirements targets to extract traces from.",
            mandatory = True,
        ),
        "config": attr.label(
            allow_single_file = True,
            mandatory = True,
        ),
        "_tool": attr.label(
            default = "//bazel:lobster_trlc_wrapper",
            executable = True,
            cfg = "exec",
        ),
    },
)

def _lobster_report_impl(ctx):
    """Generates a lobster traceability report."""
    report_html = ctx.actions.declare_file(ctx.label.name + "_report.html")

    # Collect all lobster input files
    all_inputs = []
    for inp in ctx.attr.inputs:
        all_inputs.extend(inp[DefaultInfo].files.to_list())

    # Generate a dynamic lobster.conf that references actual sandbox paths
    generated_conf = ctx.actions.declare_file(ctx.label.name + "_lobster.conf")
    conf_content = ""
    for i, inp in enumerate(ctx.attr.inputs):
        level_name = ctx.attr.input_names[i] if i < len(ctx.attr.input_names) else "level_%d" % i
        level_kind = ctx.attr.input_kinds[i] if i < len(ctx.attr.input_kinds) else "requirements"
        for f in inp[DefaultInfo].files.to_list():
            conf_content += '%s "%s" {\n    source: "%s";\n}\n' % (level_kind, level_name, f.path)

    ctx.actions.write(
        output = generated_conf,
        content = conf_content,
    )

    args = ctx.actions.args()
    args.add("--lobster-config", generated_conf.path)
    args.add("--out", report_html.path)

    ctx.actions.run(
        executable = ctx.executable._tool,
        inputs = all_inputs + [generated_conf],
        outputs = [report_html],
        arguments = [args],
        progress_message = "lobster-report: generating traceability report",
    )

    return [
        DefaultInfo(files = depset([report_html])),
    ]

lobster_report = rule(
    implementation = _lobster_report_impl,
    attrs = {
        "inputs": attr.label_list(
            mandatory = True,
        ),
        "input_names": attr.string_list(
            default = ["Requirements"],
            doc = "Level names for each input (must match inputs count).",
        ),
        "input_kinds": attr.string_list(
            default = ["requirements"],
            doc = "Level kinds for each input: requirements, implementation, or activity.",
        ),
        "_tool": attr.label(
            default = "//bazel:lobster_report_wrapper",
            executable = True,
            cfg = "exec",
        ),
    },
)
