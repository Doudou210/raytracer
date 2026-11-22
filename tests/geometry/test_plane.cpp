#include <cmath>

#include <doctest/doctest.h>

#include "geometry/plane.h"
#include "test_helpers.h"

TEST_CASE("A ray hits the floor and reports its normal and material") {
    const Plane floor(Vector(0, 0, 0), Vector(0, 1, 0), Material(Colour(0, 1, 0)));
    const Ray ray(Vector(0, 8, 0), Vector(3, -4, 0));

    const auto hit = floor.hit(ray);

    REQUIRE(hit.has_value());
    CHECK(std::abs(hit->t - 2.0) <= tolerance);
    requireVectorsEqual(hit->point, Vector(6, 0, 0));
    requireVectorsEqual(hit->normal, Vector(0, 1, 0));
    requireColoursEqual(hit->material.colour(), Colour(0, 1, 0));
}

TEST_CASE("An angled plane reports a unit normal at the hit") {
    const Plane plane(Vector(8, 0, 0), Vector(3, 4, 0), Material(Colour(0, 1, 0)));
    const Ray ray(Vector(-8, 0, 0), Vector(4, 3, 0));

    const auto hit = plane.hit(ray);

    REQUIRE(hit.has_value());
    CHECK(std::abs(hit->t - 2.0) <= tolerance);
    requireVectorsEqual(hit->point, Vector(0, 6, 0));
    requireVectorsEqual(hit->normal, Vector(0.6, 0.8, 0));
}

TEST_CASE("A ray parallel to the floor returns no hit") {
    const Plane floor(Vector(0, 0, 0), Vector(0, 1, 0), Material(Colour(0, 1, 0)));
    const Ray ray(Vector(0, 8, 0), Vector(5, 0, 0));

    CHECK_FALSE(floor.hit(ray).has_value());
}

TEST_CASE("A ray pointing away from the floor returns no hit") {
    const Plane floor(Vector(0, 0, 0), Vector(0, 1, 0), Material(Colour(0, 1, 0)));
    const Ray ray(Vector(0, 8, 0), Vector(3, 4, 0));

    CHECK_FALSE(floor.hit(ray).has_value());
}
