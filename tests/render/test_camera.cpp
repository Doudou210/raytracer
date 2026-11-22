#include <doctest/doctest.h>

#include "render/camera.h"
#include "test_helpers.h"

TEST_CASE("A camera looking straight ahead sends a ray along positive z") {
    const Camera camera(Vector(0, 0, -1), Vector(0, 0, 0));
    const Ray ray = camera.rayThroughCentre();

    requireVectorsEqual(ray.origin(), Vector(0, 0, -1));
    requireVectorsEqual(ray.direction(), Vector(0, 0, 1));
}

TEST_CASE("A camera sends a ray from its eye towards an offset screen centre") {
    const Camera camera(Vector(1, 2, -1), Vector(4, 6, -1));
    const Ray ray = camera.rayThroughCentre();

    requireVectorsEqual(ray.origin(), Vector(1, 2, -1));
    requireVectorsEqual(ray.direction(), Vector(3, 4, 0));
}
