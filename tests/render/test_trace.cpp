#include <doctest/doctest.h>

#include "colour/colour.h"
#include "geometry/ray.h"
#include "geometry/sphere.h"
#include "math/vector.h"
#include "render/trace.h"
#include "test_helpers.h"

TEST_CASE("Tracing a sphere facing the sun returns full red") {
    const Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    const Sphere sphere(Vector(0, 0, 9), 5, Material(Colour(1, 0, 0)));

    const Colour pixel = trace(ray, sphere, Vector(0, 0, -1));

    requireColoursEqual(pixel, Colour(1, 0, 0));
}

TEST_CASE("Tracing a centred sphere with angled sunlight returns shaded red") {
    const Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    const Sphere sphere(Vector(0, 0, 9), 5, Material(Colour(1, 0, 0)));

    const Colour pixel = trace(ray, sphere, Vector(0.6, 0, -0.8));

    requireColoursEqual(pixel, Colour(0.8, 0, 0));
}

TEST_CASE("Tracing an offset sphere with the sun behind the eye returns shaded red") {
    const Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    const Sphere sphere(Vector(3, 0, 9), 5, Material(Colour(1, 0, 0)));

    const Colour pixel = trace(ray, sphere, Vector(0, 0, -1));

    requireColoursEqual(pixel, Colour(0.8, 0, 0));
}

TEST_CASE("Tracing a ray that misses a sphere returns black") {
    const Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    const Sphere sphere(Vector(6, 0, 9), 5, Material(Colour(1, 0, 0)));

    const Colour pixel = trace(ray, sphere, Vector(0, 0, -1));

    requireColoursEqual(pixel, Colour(0, 0, 0));
}
