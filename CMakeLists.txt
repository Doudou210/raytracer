cmake_minimum_required(VERSION 3.21)
project(raytracer VERSION 0.1.0 LANGUAGES CXX)

include(FetchContent)
FetchContent_Declare(lodepng
    GIT_REPOSITORY https://github.com/lvandeve/lodepng.git
    GIT_TAG 7b2893e35891c0c85bee5595caafaf3c2044b409
)
FetchContent_MakeAvailable(lodepng)

add_library(lodepng STATIC "${lodepng_SOURCE_DIR}/lodepng.cpp")
target_include_directories(lodepng PUBLIC "${lodepng_SOURCE_DIR}")

add_library(raytracer_core
    src/math/vector.cpp
    src/colour/colour.cpp
    src/geometry/ray.cpp
    src/geometry/sphere.cpp
    src/image/image.cpp
    src/output/png_saver.cpp
    src/render/camera.cpp
    src/render/trace.cpp
)
target_include_directories(raytracer_core PUBLIC include src)
target_compile_features(raytracer_core PUBLIC cxx_std_17)
target_link_libraries(raytracer_core PRIVATE lodepng)
set_target_properties(raytracer_core PROPERTIES CXX_EXTENSIONS OFF)

add_executable(raytracer src/main.cpp)
target_link_libraries(raytracer PRIVATE raytracer_core)

include(CTest)
if(BUILD_TESTING)
    FetchContent_Declare(doctest
        GIT_REPOSITORY https://github.com/doctest/doctest.git
        GIT_TAG v2.4.12
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(doctest)

    add_executable(raytracer_tests)
    add_subdirectory(tests)
    target_link_libraries(raytracer_tests PRIVATE raytracer_core doctest::doctest)
    add_test(NAME unit_tests COMMAND raytracer_tests)
    add_test(NAME pinhole_pixel COMMAND raytracer)
    set_tests_properties(pinhole_pixel PROPERTIES PASS_REGULAR_EXPRESSION "[(]1, 0, 0[)]")
endif()
