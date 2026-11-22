cmake_minimum_required(VERSION 3.21)
project(raytracer VERSION 0.1.0 LANGUAGES CXX)

add_library(raytracer_core
    src/greeting.cpp
    src/math/vector.cpp
    src/colour.cpp
    src/ray.cpp
    src/sphere.cpp
    src/camera.cpp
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
    add_test(NAME hello_world COMMAND raytracer)
    set_tests_properties(hello_world PROPERTIES PASS_REGULAR_EXPRESSION "Hello, World!")
endif()
