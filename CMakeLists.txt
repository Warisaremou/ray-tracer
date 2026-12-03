cmake_minimum_required(VERSION 3.20)
project(raytracer VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Lets editors (clangd) find the include paths, e.g. "math/vector.h".
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Core library: everything except main.cpp, shared by the executable and the tests.
# Add new source files here, once.
add_library(raytracer_core STATIC
            src/math/vector.cpp
            src/geometry/ray.cpp
            src/geometry/plane.cpp
            src/geometry/sphere.cpp
            src/geometry/triangle.cpp
            src/colour/colour.cpp
            src/light/light.cpp
            src/material/flat_shader.cpp
            src/material/lambert_shader.cpp
            src/scene/scene.cpp
            src/render/camera.cpp
            src/render/trace.cpp
            src/render/image.cpp
            src/io/rgb_bytes.cpp
            src/io/png_saver.cpp
            src/io/jpeg_saver.cpp)
target_include_directories(raytracer_core PUBLIC src)

# LodePNG: encodes and saves PNG files. Pinned to a commit because the project has no release tags.
# SOURCE_SUBDIR points at a folder that does not exist, so FetchContent only downloads the
# sources and does not run LodePNG's own CMakeLists.txt. We compile lodepng.cpp ourselves.
include(FetchContent)
FetchContent_Declare(
  lodepng
  GIT_REPOSITORY https://github.com/lvandeve/lodepng.git
  GIT_TAG        7b2893e35891c0c85bee5595caafaf3c2044b409
  SOURCE_SUBDIR  do_not_add_subdirectory
)
FetchContent_MakeAvailable(lodepng)
add_library(lodepng STATIC ${lodepng_SOURCE_DIR}/lodepng.cpp)
target_include_directories(lodepng SYSTEM PUBLIC ${lodepng_SOURCE_DIR})
target_link_libraries(raytracer_core PUBLIC lodepng)

# stb_image_write: encodes and saves JPEG files (see ADR 0007). Pinned to a commit because the
# project has no release tags. stb has no CMakeLists.txt, so FetchContent only downloads it.
FetchContent_Declare(
  stb
  GIT_REPOSITORY https://github.com/nothings/stb.git
  GIT_TAG        6b5799bae8a1fe3792691ef4b72ae26434c3e799
  SOURCE_SUBDIR  do_not_add_subdirectory
)
FetchContent_MakeAvailable(stb)
target_include_directories(raytracer_core SYSTEM PRIVATE ${stb_SOURCE_DIR})

# Main executable
add_executable(raytracer src/main.cpp)
target_link_libraries(raytracer PRIVATE raytracer_core)

# Testing
include(FetchContent)
FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG        v3.7.1
)
FetchContent_MakeAvailable(Catch2)

enable_testing()

add_executable(tests
               tests/test_main.cpp
               tests/test_helpers.cpp
               tests/math/test_vector.cpp
               tests/geometry/test_ray.cpp
               tests/geometry/test_plane.cpp
               tests/geometry/test_sphere.cpp
               tests/geometry/test_triangle.cpp
               tests/colour/test_colour.cpp
               tests/light/test_light.cpp
               tests/material/test_flat_shader.cpp
               tests/material/test_lambert_shader.cpp
               tests/scene/test_scene.cpp
               tests/io/test_jpeg_saver.cpp
               tests/io/test_rgb_bytes.cpp
               tests/render/test_camera.cpp
               tests/render/test_trace.cpp
               tests/render/test_image.cpp)
target_include_directories(tests PRIVATE tests)
target_link_libraries(tests PRIVATE raytracer_core Catch2::Catch2WithMain)

include(CTest)
include(Catch)
catch_discover_tests(tests)
