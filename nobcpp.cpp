// Build script of lix (https://github.com/FelixKimmerle/nobcpp):
//
//     c++ -std=c++20 -o nobcpp nobcpp.cpp           once, it rebuilds itself afterwards
//     ./nobcpp release                              build/release/lix
//     ./nobcpp release run                          start the REPL
//     ./nobcpp release run -- examples/tour.lix     run a file
//     ./nobcpp asan                                 build/asan/lix, with ASan and UBSan
//
// Options of this script (./nobcpp help lists them):
//     --no-readline    the REPL without line editing and history, even if GNU readline
//                      is installed
//
// Tests: python3 tests/run_tests.py build/release/lix [--gc-stress] [filter]
#include "nobcpp.hpp"

int main(int argc, char** argv)
{
    nob::rebuild_self(__FILE__, argc, argv, {"nobcpp.hpp"});

    nob::Build b(argc, argv);
    b.flags.std = 20;
    b.flags.warnings = nob::Warnings::Extra;

    // Everything except main() is a library, includes are relative to src/.
    auto lib = b.static_lib("lix");
    lib->add_sources("src", {.exclude = {"main.cpp"}});
    lib->include_dir("src");

    if (b.flag("readline", true, "line editing and history in the REPL with GNU readline"))
    {
        if (b.has_pkg_config("readline"))
        {
            lib->link(b.pkg_config("readline"));
            lib->define("LIX_HAVE_READLINE");
        }
        else
        {
            nob::console().println("note: GNU readline not found, the REPL has no line editing. "
                                   "Install it: libreadline-dev (apt), readline-devel (dnf), "
                                   "readline (pacman).");
        }
    }

    auto app = b.executable("lix");
    app->add_source("src/main.cpp");
    app->link(lib);

    return b.run();
}
