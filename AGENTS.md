# AGENTS.md

Guidance for anyone contributing to libCellML, whether a person or an AI coding tool.
It points to the project's documentation for what is already written down, and spells out the rules that are followed in practice but not documented yet.

## Where things are written down

| Topic | Where |
| --- | --- |
| Setting up a development machine (Git, CMake 3.26 or later, compiler, libxml2, zlib, SWIG) | `docs/setup.rst` |
| Dependency versions | `docs/versions.rst` |
| Configuring and building | `docs/configure_and_build.rst`, with the CMake options in `docs/dev_configuration_options.rst` |
| Running tests, coverage and formatting checks | `docs/testing.rst` |
| The contribution process: issues, topic branches, test-driven development, pull requests, commit messages, review feedback, approvals | `docs/contributing.rst` |
| What reviewers check before merging | `docs/review_process.rst` |
| Coding standards: naming, indentation, spelling, compiler warnings, comments, Doxygen comments, test names, rules checked by the tests | `docs/coding_standards.rst` |
| Developer utilities, such as updating the generator profile SHA-1 values | `docs/dev_utilities.rst` |
| Code formatting | `.clang-format` |
| What CI runs on every pull request | `.github/workflows/ci.yml` and `.github/workflows/spell-check.yml` |
| Code of conduct | `CODE_OF_CONDUCT.rst` |

## The project

libCellML is a C++20 library for reading, validating, analysing and generating code from CellML 2.0 models, with Python bindings (SWIG) and JavaScript bindings (Emscripten).

- `src/`: the library. Public headers are in `src/api/libcellml/`.
- `src/bindings/interface/`: SWIG interface files for the Python bindings.
- `src/bindings/javascript/`: the JavaScript bindings.
- `tests/<area>/`: GoogleTest tests, one folder per area (`parser`, `validator`, `generator`, ...). Each folder lists its source files in `tests.cmake`.
- `tests/resources/`: CellML models and expected output used by the tests.
- `tests/bindings/python/` and `tests/bindings/javascript/`: tests for the bindings.

## Tests

- In tests, let the test name say what is covered. Comments citing the specification, or repeating what the test name already says, aren't needed.
- Add tests to the existing file for the area. Prefer that to a new file holding a single test. A new file must be listed in that folder's `tests.cmake`.
- Generator tests go in `tests/generator/generator.cpp` and compare whole generated files, not fragments: `model.h` and `model.c` for the C profile, and `model.py` for the Python profile, using `EXPECT_EQ_FILE_CONTENTS`. The model and its expected files share a folder in `tests/resources/generator/`, for example `tests/resources/generator/cellml_leading_plus_sign/`.
- To create or update expected generator files, uncomment `#define NEW_GENERATOR` in `tests/test_utils.cpp`, run the tests, comment it out again, and review the changed files before committing them.
- If you change the default C or Python generator profile, update the stored SHA-1 values with the utility described in `docs/dev_utilities.rst` (configure with `-DENABLE_UTILITIES=ON`, then build `update_generator_profile_sha1_values`).
- If you add to the public API, update the SWIG interface in `src/bindings/interface/` with a docstring for each new item (`test_docstrings.py` fails on a missing one), the JavaScript bindings in `src/bindings/javascript/`, and the binding tests.
- CI needs 100% branch coverage, so every branch must be reachable from a test. Branches that the tests for an area don't reach naturally are covered in `tests/coverage/coverage.cpp`. Don't add defensive checks that no input can reach.

## Checks

CI runs all of these on every pull request. Run what you can locally before pushing, on your own machine, in a Python virtual environment or in a container (see "A local environment" below).

| Check | Command | Passes when |
| --- | --- | --- |
| Build and unit tests | `cmake -G Ninja -S . -B build`, then `cmake --build build` and `ctest --test-dir build --output-on-failure` | Every test passes on Windows, Linux and macOS, static and shared, with and without the Python bindings |
| Formatting | `cmake --build build --target test_clang_format` (the `format_code` target fixes it) | No file needs reformatting |
| Coverage | `cmake --build build --target llvm_coverage` (Clang and LLVM tools needed) | The `TOTAL` row shows `100.00%` in all four columns: regions, functions, lines and branches |
| Memory | `cmake --build build --target memcheck` (Valgrind needed) | No leaks or memory errors |
| Documentation | `cmake --build build --target docs` (Doxygen and Sphinx needed) | The documentation builds |
| JavaScript | Build with Emscripten (`emcmake cmake ...`), then the `jest_test` target | Every test passes |
| Spelling | codespell, run by CI | No misspellings; genuine false positives go in `.codespellexclude` |

To find lines or branches that coverage misses, build the `llvm_coverage_report` target for an HTML report.

## A local environment

The project doesn't ship a container or a virtual environment set-up, so use whichever suits your machine. An isolated environment keeps the tools for these checks apart from the rest of your system, and an AI coding tool can create one from the notes below. AI tools should prefer such an environment to installing packages system-wide.

- **Python virtual environment.** For the Python bindings, create and activate the virtual environment before configuring CMake, so the bindings are built for the same Python you test with. Python coverage also needs `pip install -r tests/bindings/python/requirements.txt`.
- **Linux container** (for example Docker with Ubuntu). This matches the Linux CI jobs, and it is the easiest way to run `memcheck` from Windows or macOS, since Valgrind runs on Linux. The checks above need a C++20 compiler, CMake, Ninja, the libxml2 and zlib development files, ClangFormat, Valgrind, and Clang with the LLVM tools `llvm-profdata` and `llvm-cov`.
- **Working from Windows.** Check out with LF line endings (`git config core.autocrlf false`). If the source is mounted into a Linux container from a Windows drive, files can appear there as executable, and `test_clang_format` may then report correctly formatted files. Building from a copy inside the container's own file system avoids this.
