#include <memory>

#include <doctest/doctest.h>

#include "colour/colour.h"
#include "geometry/ray.h"
#include "geometry/sphere.h"
#include "math/vector.h"
#include "render/trace.h"
#include "scene/scene.h"
#include "test_helpers.h"

TEST_CASE("Tracing a sphere facing the sun returns full red") {
    const Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    Scene scene(Vector(0, 0, -1));
    scene.add(std::make_unique<Sphere>(Vector(0, 0, 9), 5, Material(Colour(1, 0, 0))));

    const Colour pixel = trace(ray, scene);

    requireColoursEqual(pixel, Colour(1, 0, 0));
}

TEST_CASE("Tracing a centred sphere with angled sunlight returns shaded red") {
    const Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    Scene scene(Vector(0.6, 0, -0.8));
    scene.add(std::make_unique<Sphere>(Vector(0, 0, 9), 5, Material(Colour(1, 0, 0))));

    const Colour pixel = trace(ray, scene);

    requireColoursEqual(pixel, Colour(0.8, 0, 0));
}

TEST_CASE("Tracing an offset sphere with the sun behind the eye returns shaded red") {
    const Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    Scene scene(Vector(0, 0, -1));
    scene.add(std::make_unique<Sphere>(Vector(3, 0, 9), 5, Material(Colour(1, 0, 0))));

    const Colour pixel = trace(ray, scene);

    requireColoursEqual(pixel, Colour(0.8, 0, 0));
}

TEST_CASE("Tracing a ray that misses a sphere returns black") {
    const Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    Scene scene(Vector(0, 0, -1));
    scene.add(std::make_unique<Sphere>(Vector(6, 0, 9), 5, Material(Colour(1, 0, 0))));

    const Colour pixel = trace(ray, scene);

    requireColoursEqual(pixel, Colour(0, 0, 0));
}
