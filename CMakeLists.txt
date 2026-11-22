cmake_minimum_required(VERSION 3.21)
project(raytracer VERSION 0.1.0 LANGUAGES CXX)

add_library(raytracer_core
    src/greeting.cpp
    src/math/vector.cpp
    src/colour/colour.cpp
    src/geometry/ray.cpp
    src/geometry/sphere.cpp
    src/render/camera.cpp
    src/render/trace.cpp
)
target_include_directories(raytracer_core PUBLIC include src)
target_compile_features(raytracer_core PUBLIC cxx_std_17)
set_target_properties(raytracer_core PROPERTIES CXX_EXTENSIONS OFF)

add_executable(raytracer src/main.cpp)
target_link_libraries(raytracer PRIVATE raytracer_core)

include(CTest)
if(BUILD_TESTING)
    include(FetchContent)
    FetchContent_Declare(doctest
        GIT_REPOSITORY https://github.com/doctest/doctest.git
        GIT_TAG v2.4.12
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(doctest)

    add_executable(raytracer_tests tests/greeting_test.cpp)
    add_subdirectory(tests)
    target_link_libraries(raytracer_tests PRIVATE raytracer_core doctest::doctest)
    add_test(NAME unit_tests COMMAND raytracer_tests)
    add_test(NAME pinhole_pixel COMMAND raytracer)
    set_tests_properties(pinhole_pixel PROPERTIES PASS_REGULAR_EXPRESSION "[(]1, 0, 0[)]")
endif()
