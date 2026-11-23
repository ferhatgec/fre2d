cmake_minimum_required(VERSION 3.22)
project(example_project)
include(FetchContent)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

get_property(INCLUDE_PATHS GLOBAL PROPERTY "FRE2D_INCLUDE_PATHS")
get_property(SOURCE_FILES GLOBAL PROPERTY "FRE2D_SOURCE_FILES")

if(NOT EMSCRIPTEN)
  set(FETCHCONTENT_UPDATES_DISCONNECTED_GLFW ON)
  set(FETCHCONTENT_FULLY_DISCONNECTED_GLFW OFF)
  if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/glfw/CMakeLists.txt")
    set(FETCHCONTENT_SOURCE_DIR_GLFW "${CMAKE_CURRENT_SOURCE_DIR}/glfw")
  elseif(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/../../glfw/CMakeLists.txt")
    set(FETCHCONTENT_SOURCE_DIR_GLFW "${CMAKE_CURRENT_SOURCE_DIR}/../../glfw")
  endif()

  FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG 3.4
    SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/glfw
  )
  FetchContent_MakeAvailable(glfw)
  set(INCLUDE_PATHS ${INCLUDE_PATHS} ${glfw_SOURCE_DIR}/include/ ${CMAKE_CURRENT_SOURCE_DIR}/glfw/include/)
endif()

add_executable(example_project example.cpp)
target_include_directories(example_project PRIVATE ${INCLUDE_PATHS})

if(EMSCRIPTEN)
  set_target_properties(example_project PROPERTIES SUFFIX ".html")
  target_link_libraries(example_project PRIVATE fre2d_lib)
  target_link_options(example_project PRIVATE
    -sUSE_GLFW=3
    -sMAX_WEBGL_VERSION=2
    -sFULL_ES3=1
    -sALLOW_MEMORY_GROWTH=1
    "SHELL:--shell-file \"${CMAKE_CURRENT_SOURCE_DIR}/shell.html\""
    "SHELL:--preload-file \"${CMAKE_CURRENT_SOURCE_DIR}/gechland.apartment.png@/example/gechland.apartment.png\""
    "SHELL:--preload-file \"${CMAKE_CURRENT_SOURCE_DIR}/gechland.icon.png@/example/gechland.icon.png\""
    "SHELL:--preload-file \"${CMAKE_CURRENT_SOURCE_DIR}/JetBrainsMono-Regular.ttf@/example/JetBrainsMono-Regular.ttf\""
  )
else()
  target_link_libraries(example_project PRIVATE glfw fre2d_lib)
endif()