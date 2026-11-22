#include <cmath>

#include <doctest/doctest.h>

#include "colour/colour.h"
#include "geometry/ray.h"
#include "geometry/sphere.h"
#include "math/vector.h"
#include "test_helpers.h"

TEST_CASE("The camera ray hits a centred red sphere") {
    const Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    const Sphere sphere(Vector(0, 0, 9), 5, Material(Colour(1, 0, 0)));

    REQUIRE(sphere.isHitBy(ray));
}

TEST_CASE("The camera ray hits a sphere shifted three units to the right") {
    const Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    const Sphere sphere(Vector(3, 0, 9), 5, Material(Colour(1, 0, 0)));

    REQUIRE(sphere.isHitBy(ray));
}

TEST_CASE("The camera ray misses a sphere shifted six units to the right") {
    const Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    const Sphere sphere(Vector(6, 0, 9), 5, Material(Colour(1, 0, 0)));

    REQUIRE_FALSE(sphere.isHitBy(ray));
}

TEST_CASE("The camera ray misses a sphere behind its origin") {
    const Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    const Sphere sphere(Vector(0, 0, -11), 5, Material(Colour(1, 0, 0)));

    REQUIRE_FALSE(sphere.isHitBy(ray));
}

TEST_CASE("A sphere returns its colour") {
    const Sphere sphere(Vector(0, 0, 9), 5, Material(Colour(1, 0, 0)));
    const Colour colour = sphere.colour();

    requireColoursEqual(colour, Colour(1, 0, 0));
}

TEST_CASE("A centred sphere reports the nearest hit and its material") {
    const Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    const Sphere sphere(Vector(0, 0, 9), 5, Material(Colour(1, 0, 0)));

    const auto hit = sphere.hit(ray);

    REQUIRE(hit.has_value());
    CHECK(std::abs(hit->t - 5.0) <= tolerance);
    requireVectorsEqual(hit->point, Vector(0, 0, 4));
    requireVectorsEqual(hit->normal, Vector(0, 0, -1));
    requireColoursEqual(hit->material.colour(), Colour(1, 0, 0));
}

TEST_CASE("An offset sphere reports the nearest hit and its outward normal") {
    const Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    const Sphere sphere(Vector(3, 0, 9), 5, Material(Colour(1, 0, 0)));

    const auto hit = sphere.hit(ray);

    REQUIRE(hit.has_value());
    CHECK(std::abs(hit->t - 6.0) <= tolerance);
    requireVectorsEqual(hit->point, Vector(0, 0, 5));
    requireVectorsEqual(hit->normal, Vector(-0.6, 0, -0.8));
}

TEST_CASE("A sphere outside the ray returns no hit") {
    const Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    const Sphere sphere(Vector(6, 0, 9), 5, Material(Colour(1, 0, 0)));

    CHECK_FALSE(sphere.hit(ray).has_value());
}

TEST_CASE("A sphere behind the ray's origin returns no hit") {
    const Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    const Sphere sphere(Vector(0, 0, -11), 5, Material(Colour(1, 0, 0)));

    CHECK_FALSE(sphere.hit(ray).has_value());
}
