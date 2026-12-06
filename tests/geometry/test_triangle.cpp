#include <cmath>

#include <doctest/doctest.h>

#include "geometry/triangle.h"
#include "test_helpers.h"

TEST_CASE("A ray hits a triangle and reports its point, normal and material") {
    const Triangle triangle(Vector(0, 0, 5), Vector(0, 4, 5), Vector(4, 0, 5),
                            Material(Colour(0, 1, 0)));
    const Ray ray(Vector(1, 1, -1), Vector(0, 0, 2));

    const auto hit = triangle.hit(ray);

    REQUIRE(hit.has_value());
    CHECK(std::abs(hit->t - 3.0) <= tolerance);
    requireVectorsEqual(hit->point, Vector(1, 1, 5));
    requireVectorsEqual(hit->normal, Vector(0, 0, -1));
    requireColoursEqual(hit->material.colour(), Colour(0, 1, 0));
}

TEST_CASE("A ray hitting the triangle's plane outside its edges misses") {
    const Triangle triangle(Vector(0, 0, 5), Vector(0, 4, 5), Vector(4, 0, 5),
                            Material(Colour(0, 1, 0)));
    const Ray ray(Vector(3, 3, -1), Vector(0, 0, 1));

    CHECK_FALSE(triangle.hit(ray).has_value());
}

TEST_CASE("A triangle behind the ray returns no hit") {
    const Triangle triangle(Vector(0, 0, 5), Vector(0, 4, 5), Vector(4, 0, 5),
                            Material(Colour(0, 1, 0)));
    const Ray ray(Vector(1, 1, -1), Vector(0, 0, -1));

    CHECK_FALSE(triangle.hit(ray).has_value());
}

TEST_CASE("A ray parallel to the triangle returns no hit") {
    const Triangle triangle(Vector(0, 0, 5), Vector(0, 4, 5), Vector(4, 0, 5),
                            Material(Colour(0, 1, 0)));
    const Ray ray(Vector(1, 1, -1), Vector(1, 0, 0));

    CHECK_FALSE(triangle.hit(ray).has_value());
}

TEST_CASE("A triangle in the yz plane reports a normal along x") {
    const Triangle triangle(Vector(0, 0, 0), Vector(0, 0, 4), Vector(0, 4, 0),
                            Material(Colour(0, 1, 0)));
    const Ray ray(Vector(-2, 1, 1), Vector(1, 0, 0));

    const auto hit = triangle.hit(ray);

    REQUIRE(hit.has_value());
    CHECK(std::abs(hit->t - 2.0) <= tolerance);
    requireVectorsEqual(hit->point, Vector(0, 1, 1));
    requireVectorsEqual(hit->normal, Vector(-1, 0, 0));
}
