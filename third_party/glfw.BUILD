load("@rules_cc//cc:defs.bzl", "cc_library")

cc_library(
    name = "glfw",
    srcs = glob(
        [
            "src/*.c",
            "src/*.h",
        ],
        exclude = [
            "src/cocoa_*",
            "src/nsgl_*",
            "src/win32_*",
            "src/wgl_*",
            "src/wl_*",
            "src/null_*",
            "src/x11_*",
            "src/glx_*",
            "src/linux_*",
            "src/posix_*",
            "src/xkb_*",
        ],
    ) + glob([
        "src/x11_*",
        "src/glx_*",
        "src/linux_*",
        "src/posix_*",
        "src/xkb_*",
    ]),
    hdrs = glob(["include/GLFW/*.h"]),
    includes = ["include"],
    linkopts = [
        "-lX11",
        "-lpthread",
        "-ldl",
    ],
    local_defines = ["_GLFW_X11"],
    visibility = ["//visibility:public"],
)
