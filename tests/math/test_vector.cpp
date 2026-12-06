#include <doctest/doctest.h>

#include <cmath>

#include "math/vector.h"
#include "test_helpers.h"

TEST_CASE("Adding vectors with nonzero z coordinates") {
    const Vector first(3, 4, 1);
    const Vector second(4, -3, 2);
    const Vector result = first + second;

    requireVectorsEqual(result, Vector(7, 1, 3));
}

TEST_CASE("Vectors can be added with operator+") {
    const Vector a(3, 4, 0);
    const Vector b(4, -3, 0);
    const Vector result = a + b;

    requireVectorsEqual(result, Vector(7, 1, 0));
}

TEST_CASE("Subtracting two vectors subtracts their coordinates") {
    const Vector first(4, 5, 0);
    const Vector second(1, 1, 0);
    const Vector result = first - second;

    requireVectorsEqual(result, Vector(3, 4, 0));
}

TEST_CASE("Subtracting vectors with nonzero z coordinates") {
    const Vector first(4, 5, 6);
    const Vector second(1, 1, 2);
    const Vector result = first - second;

    requireVectorsEqual(result, Vector(3, 4, 4));
}

TEST_CASE("A number on the left scales all vector coordinates") {
    const Vector direction(3, -4, 1);
    const Vector result = 2.0 * direction;

    requireVectorsEqual(result, Vector(6, -8, 2));
}

TEST_CASE("The ray equation gives the point on the ray") {
    const Vector O(0, 8, 0);
    const Vector D(3, -4, 0);
    const double t = 2;
    const Vector result = O + t * D;

    requireVectorsEqual(result, Vector(6, 0, 0));
}

TEST_CASE("The dot product multiplies and sums matching coordinates") {
    CHECK(Vector(3, 4, 0).dot(Vector(4, 3, 0)) == 24);
    CHECK(Vector(3, 4, 0).dot(Vector(4, -3, 0)) == 0);
    CHECK(Vector(3, 4, 12).dot(Vector(4, 3, 1)) == 36);
}

TEST_CASE("The vector length includes all three coordinates") {
    CHECK(Vector(3, -4, 0).length() == 5);
    CHECK(Vector(3, 4, 12).length() == 13);
}

TEST_CASE("The cross product of perpendicular axes gives the third axis") {
    requireVectorsEqual(Vector(1, 0, 0).cross(Vector(0, 1, 0)), Vector(0, 0, 1));
    requireVectorsEqual(Vector(0, 1, 0).cross(Vector(1, 0, 0)), Vector(0, 0, -1));
}

TEST_CASE("The cross product uses all three coordinates") {
    requireVectorsEqual(Vector(1, 2, 3).cross(Vector(4, 5, 6)), Vector(-3, 6, -3));
}

TEST_CASE("The cross product of parallel vectors is zero") {
    requireVectorsEqual(Vector(1, 2, 3).cross(Vector(2, 4, 6)), Vector(0, 0, 0));
}

TEST_CASE("Normalising a vector preserves its direction") {
    const Vector result = Vector(3, -4, 0).normalised();

    requireVectorsEqual(result, Vector(0.6, -0.8, 0));
}

TEST_CASE("A normalised vector has length one") {
    const Vector result = Vector(3, 4, 12).normalised();

    CHECK(std::abs(result.length() - 1.0) <= tolerance);
}
