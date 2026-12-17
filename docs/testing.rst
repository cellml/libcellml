.. _testing:

=================
Testing libCellML
=================

Every pull request against the libCellML prime repository is tested as a matter of course, but there might be times when you'd like to test your own code without making a pull request.
There are two ways you can do this.

On your fork with GitHub Actions
--------------------------------
The CI checks are defined in :code:`.github/workflows/ci.yml` and run on GitHub Actions for every pull request against :code:`main`.
The CI workflow can also be started by hand.
On your fork of libCellML, enable GitHub Actions in the :code:`Actions` tab, select the :code:`CI` workflow, and use :code:`Run workflow` on your topic branch.
The spelling check in :code:`.github/workflows/spell-check.yml` only runs on pull requests to the :term:`prime repository`.

Manually on your local computer
-------------------------------
Every check that CI runs can also be run from a local build, configured as described in :ref:`Building <configure_and_build>`.
The commands below use a build directory called :code:`build`, created with :code:`cmake -G Ninja -S . -B build`.
CMake only creates the target for a check when it finds the tools that the check needs, and the check is then enabled by default.

Unit tests
~~~~~~~~~~
Build with :code:`cmake --build build`, then run all the tests with :code:`ctest --test-dir build --output-on-failure`.
In CI, every test must pass on Windows, Linux, and macOS, with static and shared builds, and with and without the JavaScript and Python bindings.

The C++ tests listed in each :code:`tests.cmake` file are built into an executable named after the test, for example :code:`test_parser` for :code:`tests/parser/`, which can also be run on its own.
The Python tests are registered with CTest under names starting with :code:`python_`, so :code:`ctest --test-dir build -R python_` runs only those.
The JavaScript tests use Jest and need a separate build with Emscripten, described in `JavaScript bindings`_ below.

Formatting
~~~~~~~~~~
:code:`cmake --build build --target test_clang_format` checks that every source file is formatted as :code:`.clang-format` describes.
It needs ClangFormat 11 or later, and Git.
:code:`cmake --build build --target format_code` reformats the files in place.

Coverage
~~~~~~~~
:code:`cmake --build build --target llvm_coverage` runs the C++ tests and prints a coverage summary of the library.
It needs Clang and the LLVM tools :code:`llvm-profdata` and :code:`llvm-cov`.
CI requires full coverage: the :code:`TOTAL` row must show :code:`100.00%` in all four columns, for regions, functions, lines, and branches.

:code:`cmake --build build --target llvm_coverage_report` writes an HTML report that shows the lines and branches no test reaches, and prints where the report is.

The :code:`python_coverage` and :code:`python_coverage_report` targets do the same for the Python bindings.
They need the packages in :code:`tests/bindings/python/requirements.txt`, and CI doesn't run them.

Memory
~~~~~~
:code:`cmake --build build --target memcheck` runs each C++ test executable under Valgrind.
It needs Valgrind and Python.
CI requires no leaks or memory errors.

Documentation
~~~~~~~~~~~~~
:code:`cmake --build build --target docs` builds this documentation with Sphinx and the API documentation with Doxygen.
CI requires the documentation to build.

JavaScript bindings
~~~~~~~~~~~~~~~~~~~
The JavaScript bindings need a separate build with Emscripten, with libxml2 and zlib built for WebAssembly, as described in :doc:`Building libCellML for use in the Browser <dev_building_web_assembly>`.
With that build in :code:`build-wasm`, :code:`cmake --build build-wasm --target jest_test` runs the tests, which needs npm.
The :code:`JavaScript` job in :code:`.github/workflows/ci.yml` shows the configure options CI uses.

Spelling
~~~~~~~~
CI checks the spelling with codespell.
To run it locally, install codespell and use the files to skip and the exclude file listed in :code:`.github/workflows/spell-check.yml`.
Genuine false positives go in :code:`.codespellexclude`.

Writing tests
-------------

- Let the test name say what is covered, following the test naming rules in :ref:`Coding standards <coding_standards>`.
  Comments citing the specification, or repeating what the test name already says, aren't needed.
- Add tests to the existing file for the area, rather than a new file holding a single test.
  A new file must be listed in that folder's :code:`tests.cmake`.
- Generator tests go in :code:`tests/generator/generator.cpp` and compare whole generated files, not fragments: :code:`model.h` and :code:`model.c` for the C profile, and :code:`model.py` for the Python profile, using :code:`EXPECT_EQ_FILE_CONTENTS`.
  The model and its expected files share a folder in :code:`tests/resources/generator/`, for example :code:`tests/resources/generator/cellml_leading_plus_sign/`.
- To create or update the expected generator files, uncomment :code:`#define NEW_GENERATOR` in :code:`tests/test_utils.cpp`, run the tests, comment it out again, and review the changed files before committing them.
- If you change the default C or Python generator profile, update the stored SHA-1 values with the utility described in :doc:`Developer utilities <dev_utilities>`.
  Configure with :code:`-DENABLE_UTILITIES=ON`, then build the :code:`update_generator_profile_sha1_values` target.
- If you add to the public API, update the SWIG interface in :code:`src/bindings/interface/` with a docstring for each new item, the JavaScript bindings in :code:`src/bindings/javascript/`, and the binding tests.
  :code:`test_docstrings.py` fails if a docstring is missing.
- Every branch must be reachable from a test, since CI needs full coverage.
  Branches that the tests for an area don't reach naturally are covered in :code:`tests/coverage/coverage.cpp`.
  Don't add defensive checks that no input can reach.
