#include <cmath>

#include <doctest/doctest.h>

#include "geometry/cylinder.h"
#include "test_helpers.h"

TEST_CASE("A cylinder returns the nearest side hit and its material") {
    const Cylinder cylinder(Vector(2, 0, 4), 2, Material(Colour(0, 1, 0)));
    const Ray ray(Vector(2, 10, 0), Vector(0, 1, 2));

    const auto hit = cylinder.hit(ray);

    REQUIRE(hit.has_value());
    CHECK(std::abs(hit->t - 1.0) <= tolerance);
    requireVectorsEqual(hit->point, Vector(2, 11, 2));
    requireVectorsEqual(hit->normal, Vector(0, 0, -1));
    requireColoursEqual(hit->material.colour(), Colour(0, 1, 0));
}

TEST_CASE("A ray starting inside a cylinder hits the far side") {
    const Cylinder cylinder(Vector(0, 0, 0), 2, Material(Colour(0, 1, 0)));
    const Ray ray(Vector(0, 0, 0), Vector(1, 0, 0));

    const auto hit = cylinder.hit(ray);

    REQUIRE(hit.has_value());
    CHECK(std::abs(hit->t - 2.0) <= tolerance);
    requireVectorsEqual(hit->point, Vector(2, 0, 0));
    requireVectorsEqual(hit->normal, Vector(1, 0, 0));
}

TEST_CASE("A cylinder returns no hit for rays that miss its side") {
    const Cylinder cylinder(Vector(0, 0, 0), 2, Material(Colour(0, 1, 0)));

    CHECK_FALSE(cylinder.hit(Ray(Vector(3, 0, -4), Vector(0, 0, 1))).has_value());
    CHECK_FALSE(cylinder.hit(Ray(Vector(0, 0, -4), Vector(0, 1, 0))).has_value());
    CHECK_FALSE(cylinder.hit(Ray(Vector(0, 0, -4), Vector(0, 0, -1))).has_value());
}
