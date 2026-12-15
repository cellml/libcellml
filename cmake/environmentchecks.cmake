# Copyright libCellML Contributors
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#    http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

include(CheckCXXCompilerFlag)
include(TestUndefinedSymbolsAllowed)
include(libcellml/ResolveLibXml2)
include(libcellml/ResolveZLIB)

get_property(IS_MULTI_CONFIG GLOBAL PROPERTY GENERATOR_IS_MULTI_CONFIG)

find_program(GIT_EXE NAMES ${PRFERRED_GIT_NAMES} git)

# Need to change a lot of what we would normally do as it doesn't apply to Emscripten.
if (EMSCRIPTEN)
    find_program(NODE_EXE NAMES ${PREFERRED_NODE_NAMES} node)
    find_program(NPM_EXE NAMES ${PREFERRED_NPM_NAMES} npm)
else ()
  test_undefined_symbols_allowed()

  # When building with scikit-build-core (as we do when using cibuildwheel and
  # src/bindings/python/pyproject.toml) we can make use of the variables
  # SKBUILD_SABI_COMPONENT and SKBUILD_SABI_VERSION to build against the stable ABI (Py_LIMITED_API).
  # Otherwise, we build against the full API of the Python that is found.
  set(LIBCELLML_PYTHON_LIMITED_API OFF)
  if(SKBUILD_SABI_COMPONENT)
    find_package(Python ${PREFERRED_PYTHON_VERSION} REQUIRED COMPONENTS Interpreter ${SKBUILD_SABI_COMPONENT})
    set(_PYTHON_LINK_TARGET Python::SABIModule)
    set(LIBCELLML_PYTHON_LIMITED_API ON)

    # Convert the minimum Python version, e.g. 3.10, to a Py_LIMITED_API value, e.g. 0x030A0000.
    string(REPLACE "." ";" _SABI_VERSION_PARTS "${SKBUILD_SABI_VERSION}")
    list(GET _SABI_VERSION_PARTS 0 _SABI_VERSION_MAJOR)
    list(GET _SABI_VERSION_PARTS 1 _SABI_VERSION_MINOR)
    math(EXPR LIBCELLML_PY_LIMITED_API_VALUE "(${_SABI_VERSION_MAJOR} << 24) | (${_SABI_VERSION_MINOR} << 16)" OUTPUT_FORMAT HEXADECIMAL)
    message(STATUS "Building Python bindings against the stable ABI (Py_LIMITED_API=${LIBCELLML_PY_LIMITED_API_VALUE}).")
  else()
    find_package(Python ${PREFERRED_PYTHON_VERSION} COMPONENTS Interpreter Development.Module)
    if(TARGET Python::Module)
      set(_PYTHON_LINK_TARGET Python::Module)
    else()
      message(STATUS "Could not find Python::Module target.")
    endif()
  endif()

  find_program(BUILDCACHE_EXE buildcache)
  if(NOT BUILDCACHE_EXE)
    if(MSVC)
      find_program(CLCACHE_EXE clcache)
    else()
      find_program(CCACHE_EXE ccache)
    endif()
  endif()
  find_program(CLANG_FORMAT_EXE NAMES ${PREFERRED_CLANG_FORMAT_NAMES} clang-format)
  find_program(CLANG_TIDY_EXE NAMES ${PREFERRED_CLANG_TIDY_NAMES} clang-tidy)
  find_program(FIND_EXE NAMES ${PREFERRED_FIND_NAMES} find)
  find_program(GCOV_EXE NAMES ${PREFERRED_GCOV_NAMES} gcov)
  find_program(LLVM_COV_EXE NAMES ${PREFERRED_LLVM_COV_NAMES} llvm-cov HINTS ${LLVM_BIN_DIR} ENV PATH /Library/Developer/CommandLineTools/usr/bin/)
  find_program(LLVM_PROFDATA_EXE NAMES ${PREFERRED_LLVM_PROFDATA_NAMES} llvm-profdata HINTS ${LLVM_BIN_DIR} ENV PATH /Library/Developer/CommandLineTools/usr/bin/)
  find_program(VALGRIND_EXE NAMES ${PREFERRED_VALGRIND_NAMES} valgrind)
  find_program(INSTALL_NAME_TOOL_EXE NAMES ${PREFERRED_INSTALL_NAME_TOOL_NAMES} install_name_tool)

  if(Python_Interpreter_FOUND)
    if(NOT DEFINED TEST_COVERAGE_RESULT OR NOT TEST_COVERAGE_RESULT STREQUAL "0")
      set(TEST_COVERAGE_RESULT "-1" CACHE INTERNAL "Result of testing for Python coverage.")
      message(STATUS "Performing Test HAVE_COVERAGE")
      get_filename_component(PYTHON_DIR ${Python_EXECUTABLE} DIRECTORY)
      execute_process(COMMAND ${Python_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/cmake/python_package_check.py exclude-until-coverage-plugin
        RESULT_VARIABLE TEST_COVERAGE_RESULT OUTPUT_QUIET ERROR_QUIET)
      # Update TEST_COVERAGE_RESULT with test outcome.
      set(TEST_COVERAGE_RESULT ${TEST_COVERAGE_RESULT} CACHE INTERNAL "Result of testing for Python coverage.")
      if(TEST_COVERAGE_RESULT STREQUAL "0")
        set(HAVE_COVERAGE TRUE)
        message(STATUS "Performing Test HAVE_COVERAGE - Success")
      else()
        set(HAVE_COVERAGE FALSE)
        message(STATUS "Performing Test HAVE_COVERAGE - Failed")
      endif()
    endif()
  endif()

  find_package(Doxygen)
  find_package(Sphinx)
  find_package(SWIG 4)

  set(_ORIGINAL_CMAKE_REQUIRED_FLAGS ${CMAKE_REQUIRED_FLAGS})

  set(CMAKE_REQUIRED_FLAGS "-fprofile-instr-generate -fprofile-update=atomic")
  check_cxx_compiler_flag("-fprofile-instr-generate -fcoverage-mapping -fprofile-update=atomic" LLVM_ATOMIC_COVERAGE_COMPILER_FLAGS_OK)

  set(CMAKE_REQUIRED_FLAGS "-fprofile-arcs -ftest-coverage -fprofile-update=atomic")
  check_cxx_compiler_flag("-fprofile-arcs -ftest-coverage -fprofile-update=atomic" GCC_ATOMIC_COVERAGE_COMPILER_FLAGS_OK)

  set(CMAKE_REQUIRED_FLAGS ${_ORIGINAL_CMAKE_REQUIRED_FLAGS})

  if(MSVC)
    mark_as_advanced(CLCACHE_EXE)
  else()
    mark_as_advanced(CCACHE_EXE)
  endif()

  mark_as_advanced(
    BUILDCACHE_EXE
    CLANG_TIDY_EXE
    CLANG_FORMAT_EXE
    FIND_EXE
    GCC_ATOMIC_COVERAGE_COMPILER_FLAGS_OK
    GCOV_EXE
    GIT_EXE
    INSTALL_NAME_TOOL_EXE
    LLVM_ATOMIC_COVERAGE_COMPILER_FLAGS_OK
    LLVM_COV_EXE
    LLVM_PROFDATA_EXE
    SWIG_EXECUTABLE
    VALGRIND_EXE
  )
endif()

resolve_libxml2(LIBXML2_TARGET)
resolve_zlib(${LIBXML2_TARGET} ZLIB_TARGET)

get_target_property(ZLIB_TARGET_TYPE ${ZLIB_TARGET} TYPE)
get_target_property(LIBXML2_TARGET_TYPE ${LIBXML2_TARGET} TYPE)

if(BUILDCACHE_EXE OR CLCACHE_EXE OR CCACHE_EXE)
  set(COMPILER_CACHE_AVAILABLE TRUE CACHE INTERNAL "Executable required to cache compilations.")
endif()

if(CLANG_FORMAT_EXE)
  set(CLANG_FORMAT_VERSION_MINIMUM 11)
  execute_process(COMMAND ${CLANG_FORMAT_EXE} -version
                  OUTPUT_VARIABLE CLANG_FORMAT_VERSION
                  ERROR_QUIET OUTPUT_STRIP_TRAILING_WHITESPACE)
  string(REGEX REPLACE "^.*clang-format version ([.0-9]+).*$" "\\1" CLANG_FORMAT_VERSION "${CLANG_FORMAT_VERSION}")

  if(CLANG_FORMAT_VERSION VERSION_LESS CLANG_FORMAT_VERSION_MINIMUM)
    message(STATUS "ClangFormat ${CLANG_FORMAT_VERSION} was found, but version ${CLANG_FORMAT_VERSION_MINIMUM}+ is needed to use ClangFormat")
  else()
    set(CLANG_FORMAT_AVAILABLE TRUE CACHE INTERNAL "Executable required to use ClangFormat is available.")

    if(GIT_EXE)
      set(CLANG_FORMAT_TESTING_AVAILABLE TRUE CACHE INTERNAL "Executables required to run the ClangFormat test are available.")
    endif()
  endif()
endif()

if(IS_MULTI_CONFIG)
  set(CONFIG_DIR_SUFFIX "/$<CONFIG>")
endif()

if(CLANG_TIDY_EXE)
  set(CLANG_TIDY_AVAILABLE TRUE CACHE INTERNAL "Executable required to perform static analysis is available.")
endif()

if(FIND_EXE AND GCOV_EXE AND Python_Interpreter_FOUND AND GCC_ATOMIC_COVERAGE_COMPILER_FLAGS_OK)
  set(COVERAGE_TESTING_AVAILABLE TRUE CACHE INTERNAL "Executables required to run the coverage testing are available.")
endif()

if(SWIG_EXECUTABLE)
  set(BINDINGS_AVAILABLE TRUE CACHE INTERNAL "Executable required to generate bindings is available.")
endif()

if(BINDINGS_AVAILABLE AND _PYTHON_LINK_TARGET)
  set(PYTHON_BINDINGS_AVAILABLE TRUE CACHE INTERNAL "Requirements for creating Python bindings are available.")
endif()

if(VALGRIND_EXE AND Python_Interpreter_FOUND)
  set(VALGRIND_TESTING_AVAILABLE TRUE CACHE INTERNAL "Executable required to run valgrind testing is available.")
endif()

if(LLVM_PROFDATA_EXE AND LLVM_COV_EXE AND FIND_EXE AND LLVM_ATOMIC_COVERAGE_COMPILER_FLAGS_OK)
  set(LLVM_COVERAGE_TESTING_AVAILABLE TRUE CACHE INTERNAL "Executables required to run the llvm coverage testing are available.")
endif()

if(INSTALL_NAME_TOOL_EXE)
  set(INSTALL_NAME_TOOL_AVAILABLE TRUE CACHE INTERNAL "Executable required for manipulating dynamic library paths is available.")
endif()

if(HAVE_COVERAGE)
  set(PYTHON_COVERAGE_TESTING_AVAILABLE TRUE CACHE INTERNAL "Module required to run Python coverage testing is available.")
endif()

if(WIN32 AND NOT EMSCRIPTEN)
  find_program(MAKENSIS_EXE NAMES ${PREFERRED_NSIS_NAMES} makensis
    HINTS "C:/Program\ Files/NSIS/" "C:/Program\ Files\ (x86)/NSIS/")
  mark_as_advanced(MAKENSIS_EXE)
  if(MAKENSIS_EXE)
    set(NSIS_FOUND TRUE)
  else()
    set(NSIS_FOUND FALSE)
  endif()
endif()

if(EMSCRIPTEN AND NODE_EXE AND NPM_EXE)
    set(JAVASCRIPT_BINDINGS_TESTING_AVAILABLE TRUE CACHE INTERNAL "Executables required to run the javascript bindings tests are available.")
endif()

if(CONST_XMLERROR STREQUAL "CONST")
  set(CONST_ERROR_STRUCTURED_ERROR_CALLBACK_TYPE "const xmlError *")
else()
  set(CONST_ERROR_STRUCTURED_ERROR_CALLBACK_TYPE "xmlErrorPtr")
endif()
