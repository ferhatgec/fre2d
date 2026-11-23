cmake_minimum_required(VERSION 3.22)

option(FRE2D_WASM "Build fre2d for WebAssembly using Emscripten" OFF)
if (FRE2D_WASM AND NOT EMSCRIPTEN AND NOT DEFINED CMAKE_TOOLCHAIN_FILE)
  find_program(_FRE2D_EMCC NAMES emcc NO_CACHE)
  if (_FRE2D_EMCC)
    file(REAL_PATH "${_FRE2D_EMCC}" _FRE2D_EMCC)
    get_filename_component(_FRE2D_EMCC_DIR "${_FRE2D_EMCC}" DIRECTORY)
  endif ()
  find_file(_FRE2D_EM_TOOLCHAIN Emscripten.cmake NO_CACHE
    HINTS ENV EMSDK ENV EMSCRIPTEN "${_FRE2D_EMCC_DIR}"
    PATH_SUFFIXES "upstream/emscripten/cmake/Modules/Platform" "cmake/Modules/Platform"
  )
  if (NOT _FRE2D_EM_TOOLCHAIN)
    message(FATAL_ERROR "FRE2D_WASM=ON requires Emscripten (set EMSDK, add emcc to PATH, or use emcmake).")
  endif ()
  set(CMAKE_TOOLCHAIN_FILE "${_FRE2D_EM_TOOLCHAIN}" CACHE FILEPATH "Emscripten CMake toolchain" FORCE)
endif ()

project(fre2d_lib)
if (EMSCRIPTEN)
  set(FRE2D_WASM ON CACHE BOOL "Build fre2d for WebAssembly using Emscripten" FORCE)
endif ()
include(FetchContent)
option(FRE2D_BUILD_EXAMPLE "Build example to see if fre2d works correctly" ON)
option(FRE2D_DO_NOT_CHECK_UPDATES_EVERY_TIME "Checks for package updates every build" ON)
option(FRE2D_DO_NOT_CHECK_LIBRARIES "Disable checks for FetchContent packages" OFF)

# do not check updates every time.
set(FETCHCONTENT_UPDATES_DISCONNECTED_FREETYPE ${FRE2D_DO_NOT_CHECK_UPDATES_EVERY_TIME})
set(FETCHCONTENT_UPDATES_DISCONNECTED_GLM ${FRE2D_DO_NOT_CHECK_UPDATES_EVERY_TIME})
set(FETCHCONTENT_UPDATES_DISCONNECTED_STB ${FRE2D_DO_NOT_CHECK_UPDATES_EVERY_TIME})
set(FETCHCONTENT_UPDATES_DISCONNECTED_COLORIZED ${FRE2D_DO_NOT_CHECK_UPDATES_EVERY_TIME})

set(FETCHCONTENT_FULLY_DISCONNECTED_FREETYPE ${FRE2D_DO_NOT_CHECK_LIBRARIES})
set(FETCHCONTENT_FULLY_DISCONNECTED_GLM ${FRE2D_DO_NOT_CHECK_LIBRARIES})
set(FETCHCONTENT_FULLY_DISCONNECTED_STB ${FRE2D_DO_NOT_CHECK_LIBRARIES})
set(FETCHCONTENT_FULLY_DISCONNECTED_COLORIZED ${FRE2D_DO_NOT_CHECK_LIBRARIES})

if (EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/libs/freetype/CMakeLists.txt")
  set(FETCHCONTENT_SOURCE_DIR_FREETYPE "${CMAKE_CURRENT_SOURCE_DIR}/libs/freetype")
endif ()
if (EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/libs/glm/CMakeLists.txt")
  set(FETCHCONTENT_SOURCE_DIR_GLM "${CMAKE_CURRENT_SOURCE_DIR}/libs/glm")
endif ()
if (EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/libs/stb/stb_image.h")
  set(FETCHCONTENT_SOURCE_DIR_STB "${CMAKE_CURRENT_SOURCE_DIR}/libs/stb")
endif ()
if (EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/libs/colorized/CMakeLists.txt")
  set(FETCHCONTENT_SOURCE_DIR_COLORIZED "${CMAKE_CURRENT_SOURCE_DIR}/libs/colorized")
endif ()

FetchContent_Declare(
  freetype
  GIT_REPOSITORY https://gitlab.freedesktop.org/freetype/freetype.git
  GIT_TAG VER-2-13-3
  SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/libs/freetype
)
FetchContent_Declare(
  glm
  GIT_REPOSITORY https://github.com/g-truc/glm.git
  GIT_TAG 1.0.1
  SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/libs/glm
)
FetchContent_Declare(
  stb
  GIT_REPOSITORY https://github.com/nothings/stb.git
  SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/libs/stb
)
FetchContent_Declare(
  colorized
  GIT_REPOSITORY https://github.com/ferhatgec/colorized.git
  SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/libs/colorized
)
FetchContent_MakeAvailable(freetype)
FetchContent_MakeAvailable(stb)
FetchContent_MakeAvailable(glm)
FetchContent_MakeAvailable(colorized)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if (EMSCRIPTEN)
  set(INCLUDE_PATHS
    ${CMAKE_CURRENT_SOURCE_DIR}/include/
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/stb/
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/freetype/include/
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/glm)
else ()
  set(INCLUDE_PATHS
    ${CMAKE_CURRENT_SOURCE_DIR}/include/
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/glad/include/
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/stb/
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/freetype/include/
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/glm)

  # macOS is an exception here, but idc for now.
  find_package(OpenGL 4.5 REQUIRED)
endif ()

file(GLOB_RECURSE SOURCE_FILES
  ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp)

if (EMSCRIPTEN)
  add_library(fre2d_lib ${SOURCE_FILES})
  target_compile_definitions(fre2d_lib PUBLIC FRE2D_EMSCRIPTEN)
  target_include_directories(fre2d_lib PRIVATE ${INCLUDE_PATHS})
  target_link_libraries(fre2d_lib PRIVATE freetype)
else ()
  add_library(fre2d_lib ${SOURCE_FILES}
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/glad/include/glad/glad.h
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/glad/src/glad.c)
  target_include_directories(fre2d_lib PRIVATE ${INCLUDE_PATHS})
  target_link_libraries(fre2d_lib PRIVATE freetype OpenGL::GL)
endif ()

set_property(GLOBAL PROPERTY FRE2D_INCLUDE_PATHS ${INCLUDE_PATHS})
set_property(GLOBAL PROPERTY FRE2D_SOURCE_FILES ${SOURCE_FILES})

if (FRE2D_BUILD_EXAMPLE)
  add_subdirectory("example")
endif ()
