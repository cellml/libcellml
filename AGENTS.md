# AGENTS.md

Guidance for anyone contributing to libCellML, whether a person or an AI coding tool.
It points to the project's documentation, where the rules and the process are written down, and adds notes on setting up a local environment for the checks.

## Where things are written down

| Topic | Where |
| --- | --- |
| Setting up a development machine (Git, CMake 3.26 or later, compiler, libxml2, zlib, SWIG) | `docs/setup.rst` |
| Dependency versions | `docs/versions.rst` |
| Configuring and building | `docs/configure_and_build.rst`, with the CMake options in `docs/dev_configuration_options.rst` |
| Running the tests and every CI check locally, and the rules for writing tests | `docs/testing.rst` |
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

## A local environment

The project doesn't ship a container or a virtual environment set-up, so use whichever suits your machine. An isolated environment keeps the tools for the checks in `docs/testing.rst` apart from the rest of your system, and an AI coding tool can create one from the notes below. AI tools should prefer such an environment to installing packages system-wide.

- **Python virtual environment.** For the Python bindings, create and activate the virtual environment before configuring CMake, so the bindings are built for the same Python you test with. Install the packages for Python coverage into the same environment.
- **Linux container** (for example Docker with Ubuntu). This matches the Linux CI jobs, and it is the easiest way to run `memcheck` from Windows or macOS, since Valgrind runs on Linux. The checks need a C++20 compiler, CMake, Ninja, the libxml2 and zlib development files, ClangFormat, Valgrind, and Clang with the LLVM tools `llvm-profdata` and `llvm-cov`.
- **Working from Windows.** Check out with LF line endings (`git config core.autocrlf false`). If the source is mounted into a Linux container from a Windows drive, files can appear there as executable, and `test_clang_format` may then report correctly formatted files. Building from a copy inside the container's own file system avoids this.
