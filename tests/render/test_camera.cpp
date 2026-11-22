#include <memory>

#include <doctest/doctest.h>

#include "geometry/sphere.h"
#include "render/camera.h"
#include "scene/scene.h"
#include "test_helpers.h"

TEST_CASE("A camera looking straight ahead sends a ray along positive z") {
    const Camera camera(Vector(0, 0, -1), Vector(0, 0, 0), 2);
    const Ray ray = camera.rayThroughPixel(0, 0, 1, 1);

    requireVectorsEqual(ray.origin(), Vector(0, 0, -1));
    requireVectorsEqual(ray.direction(), Vector(0, 0, 1));
}

TEST_CASE("A camera sends a ray from its eye towards an offset screen centre") {
    const Camera camera(Vector(1, 2, -1), Vector(4, 6, -1), 2);
    const Ray ray = camera.rayThroughPixel(0, 0, 1, 1);

    requireVectorsEqual(ray.origin(), Vector(1, 2, -1));
    requireVectorsEqual(ray.direction(), Vector(3, 4, 0));
}

TEST_CASE("The centre pixel sends a ray along positive z") {
    const Camera camera(Vector(0, 0, -1), Vector(0, 0, 0), 5);
    const Ray ray = camera.rayThroughPixel(2, 1, 5, 3);

    requireVectorsEqual(ray.origin(), Vector(0, 0, -1));
    requireVectorsEqual(ray.direction(), Vector(0, 0, 1));
}

TEST_CASE("The top right pixel sends a ray right and up") {
    const Camera camera(Vector(0, 0, -1), Vector(0, 0, 0), 5);
    const Ray ray = camera.rayThroughPixel(4, 0, 5, 3);

    requireVectorsEqual(ray.origin(), Vector(0, 0, -1));
    requireVectorsEqual(ray.direction(), Vector(2, 1, 1));
}

TEST_CASE("The bottom left pixel sends a ray left and down") {
    const Camera camera(Vector(0, 0, -1), Vector(0, 0, 0), 5);
    const Ray ray = camera.rayThroughPixel(0, 2, 5, 3);

    requireVectorsEqual(ray.origin(), Vector(0, 0, -1));
    requireVectorsEqual(ray.direction(), Vector(-2, -1, 1));
}

TEST_CASE("Rendering a red sphere on a 5 by 3 image makes a shaded red plus") {
    const Camera camera(Vector(0, 0, -1), Vector(0, 0, 0), 5);
    const Colour red(1, 0, 0);
    const Colour shadedRed(0.8, 0, 0);
    const Colour black(0, 0, 0);
    Scene scene(Vector(0, 0, -1));
    scene.add(std::make_unique<Sphere>(Vector(0, 0, 6), 5, Material(red)));
    const Image image = camera.render(scene, 5, 3);

    REQUIRE(image.width() == 5);
    REQUIRE(image.height() == 3);

    const Colour expected[3][5] = {
        {black, black,     shadedRed, black,     black},
        {black, shadedRed, red,       shadedRed, black},
        {black, black,     shadedRed, black,     black},
    };
    for (int row = 0; row < 3; ++row) {
        for (int column = 0; column < 5; ++column) {
            requireColoursEqual(image.pixel(column, row), expected[row][column]);
        }
    }
}
