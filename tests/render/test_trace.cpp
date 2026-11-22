#include <doctest/doctest.h>

#include "colour/colour.h"
#include "geometry/ray.h"
#include "geometry/sphere.h"
#include "math/vector.h"
#include "render/trace.h"

TEST_CASE("Tracing a ray that hits a red sphere returns red") {
    const Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    const Sphere sphere(Vector(0, 0, 9), 5, Colour(1, 0, 0));

    const Colour pixel = trace(ray, sphere);

    CHECK(pixel.r() == 1);
    CHECK(pixel.g() == 0);
    CHECK(pixel.b() == 0);
}

TEST_CASE("Tracing a ray that misses a sphere returns black") {
    const Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    const Sphere sphere(Vector(6, 0, 9), 5, Colour(1, 0, 0));

    const Colour pixel = trace(ray, sphere);

    CHECK(pixel.r() == 0);
    CHECK(pixel.g() == 0);
    CHECK(pixel.b() == 0);
}
