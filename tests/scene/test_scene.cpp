#include <cmath>
#include <memory>

#include <doctest/doctest.h>

#include "geometry/plane.h"
#include "geometry/sphere.h"
#include "scene/scene.h"
#include "test_helpers.h"

TEST_CASE("A scene returns the nearer plane when it is added after the sphere") {
    const Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    Scene scene(Vector(0, 0, -1));
    scene.add(std::make_unique<Sphere>(Vector(0, 0, 9), 5, Material(Colour(1, 0, 0))));
    scene.add(std::make_unique<Plane>(Vector(0, 0, 2), Vector(0, 0, -1), Material(Colour(0, 0, 1))));

    const auto hit = scene.nearestHit(ray);

    REQUIRE(hit.has_value());
    CHECK(std::abs(hit->t - 3.0) <= tolerance);
    requireColoursEqual(hit->material.colour(), Colour(0, 0, 1));
}

TEST_CASE("A scene returns the nearer sphere when it is added before the plane") {
    const Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    Scene scene(Vector(0, 0, -1));
    scene.add(std::make_unique<Sphere>(Vector(0, 0, 9), 5, Material(Colour(1, 0, 0))));
    scene.add(std::make_unique<Plane>(Vector(0, 0, 20), Vector(0, 0, -1), Material(Colour(0, 0, 1))));

    const auto hit = scene.nearestHit(ray);

    REQUIRE(hit.has_value());
    CHECK(std::abs(hit->t - 5.0) <= tolerance);
    requireColoursEqual(hit->material.colour(), Colour(1, 0, 0));
}

TEST_CASE("A scene returns no hit when the ray misses its only sphere") {
    const Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    Scene scene(Vector(0, 0, -1));
    scene.add(std::make_unique<Sphere>(Vector(6, 0, 9), 5, Material(Colour(1, 0, 0))));

    CHECK_FALSE(scene.nearestHit(ray).has_value());
}

TEST_CASE("A scene stores a unit direction towards the light") {
    const Scene scene(Vector(0, 3, -4));

    requireVectorsEqual(scene.toLight(), Vector(0, 0.6, -0.8));
}
