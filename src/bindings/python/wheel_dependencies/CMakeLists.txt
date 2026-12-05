cmake_minimum_required(VERSION 3.21)

project(prepare_dependencies)

include(ExternalProject)

if(WIN32)
  # Windows wheels: build static libraries.
  ExternalProject_Add(zlib_library
    GIT_REPOSITORY "https://github.com/CMLibs-Dependencies/zlib"
    GIT_TAG "e2ed2cb"
    CMAKE_GENERATOR Ninja
    CMAKE_ARGS -DBUILD_SHARED_LIBS=FALSE -DCMAKE_BUILD_TYPE=Release
  )

  set(ZLIB_DIR_DEFINE "-DZLIB_DIR=C:/Program Files (x86)/ZLIB/ZLIB-1.2.12/CMake/")
  ExternalProject_Add(libxml2_library
    GIT_REPOSITORY "https://github.com/CMLibs-Dependencies/libxml2"
    GIT_TAG "1f98b29"
    CMAKE_GENERATOR Ninja
    CMAKE_ARGS -DCMAKE_BUILD_TYPE=Release \\"-DZLIB_DIR=C:/Program Files (x86)/ZLIB/ZLIB-1.2.12/CMake/\\" -DBUILD_SHARED_LIBS=OFF -DLIBXML2_WITH_ICONV=OFF -DLIBXML2_WITH_LZMA=OFF -DLIBXML2_WITH_PYTHON=OFF -DLIBXML2_WITH_TESTS=OFF -DLIBXML2_WITH_PROGRAMS=OFF
    DEPENDS zlib_library
  )
else()
  # Linux (manylinux/musllinux) wheels: build static, position independent libraries.
  set(_COMMON_ARGS
    -DCMAKE_BUILD_TYPE=Release
    -DCMAKE_INSTALL_PREFIX=${CMAKE_INSTALL_PREFIX}
    -DCMAKE_POSITION_INDEPENDENT_CODE=ON
    -DBUILD_SHARED_LIBS=OFF
  )

  ExternalProject_Add(zlib_library
    GIT_REPOSITORY "https://github.com/CMLibs-Dependencies/zlib"
    GIT_TAG "e2ed2cb"
    CMAKE_GENERATOR Ninja
    CMAKE_ARGS ${_COMMON_ARGS}
  )

  ExternalProject_Add(libxml2_library
    GIT_REPOSITORY "https://github.com/CMLibs-Dependencies/libxml2"
    GIT_TAG "1f98b29"
    CMAKE_GENERATOR Ninja
    CMAKE_ARGS ${_COMMON_ARGS}
      -DLIBXML2_WITH_C14N=OFF
      -DLIBXML2_WITH_CATALOG=OFF
      -DLIBXML2_WITH_DEBUG=OFF
      -DLIBXML2_WITH_DOCB=OFF
      -DLIBXML2_WITH_FTP=OFF
      -DLIBXML2_WITH_HTML=OFF
      -DLIBXML2_WITH_HTTP=OFF
      -DLIBXML2_WITH_ICONV=OFF
      -DLIBXML2_WITH_ICU=OFF
      -DLIBXML2_WITH_LEGACY=OFF
      -DLIBXML2_WITH_LZMA=OFF
      -DLIBXML2_WITH_MODULES=OFF
      -DLIBXML2_WITH_PATTERN=OFF
      -DLIBXML2_WITH_PROGRAMS=OFF
      -DLIBXML2_WITH_PYTHON=OFF
      -DLIBXML2_WITH_READER=OFF
      -DLIBXML2_WITH_SCHEMAS=OFF
      -DLIBXML2_WITH_SCHEMATRON=OFF
      -DLIBXML2_WITH_TESTS=OFF
      -DLIBXML2_WITH_WRITER=OFF
      -DLIBXML2_WITH_XINCLUDE=OFF
      -DLIBXML2_WITH_XPATH=OFF
      -DLIBXML2_WITH_XPTR=OFF
      -DLIBXML2_WITH_ZLIB=OFF
  )
endif()
