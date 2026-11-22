target_sources(raytracer_tests PRIVATE
    test_main.cpp
    math/test_vector.cpp
    test_helpers.cpp
    colour/test_colour.cpp
    geometry/test_ray.cpp
    geometry/test_sphere.cpp
    image/test_image.cpp
    render/test_camera.cpp
    render/test_trace.cpp
)
target_include_directories(raytracer_tests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
