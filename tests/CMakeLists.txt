target_sources(raytracer_tests PRIVATE
    test_main.cpp
    math/test_vector.cpp
    test_helpers.cpp
    colour/test_colour.cpp
    geometry/test_cylinder.cpp
    geometry/test_plane.cpp
    geometry/test_ray.cpp
    geometry/test_sphere.cpp
    geometry/test_triangle.cpp
    image/test_image.cpp
    material/test_material.cpp
    output/test_jpeg_saver.cpp
    output/test_png_saver.cpp
    render/test_camera.cpp
    render/test_trace.cpp
    scene/test_scene.cpp
)
target_include_directories(raytracer_tests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(raytracer_tests PRIVATE lodepng stb_headers)
