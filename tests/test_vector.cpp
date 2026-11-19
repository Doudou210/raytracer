#include <doctest/doctest.h>

#include "../src/vector.h"

TEST_CASE("Adding vectors with nonzero z coordinates") {
    const Vector first(3, 4, 1);
    const Vector second(4, -3, 2);
    const Vector result = first + second;

    CHECK(result.x() == 7);
    CHECK(result.y() == 1);
    CHECK(result.z() == 3);
}

TEST_CASE("Vectors can be added with operator+") {
    const Vector a(3, 4, 0);
    const Vector b(4, -3, 0);
    const Vector result = a + b;

    CHECK(result.x() == 7);
    CHECK(result.y() == 1);
    CHECK(result.z() == 0);
}

TEST_CASE("Subtracting two vectors subtracts their coordinates") {
    const Vector first(4, 5, 0);
    const Vector second(1, 1, 0);
    const Vector result = first - second;

    CHECK(result.x() == 3);
    CHECK(result.y() == 4);
    CHECK(result.z() == 0);
}

TEST_CASE("Subtracting vectors with nonzero z coordinates") {
    const Vector first(4, 5, 6);
    const Vector second(1, 1, 2);
    const Vector result = first - second;

    CHECK(result.x() == 3);
    CHECK(result.y() == 4);
    CHECK(result.z() == 4);
}

TEST_CASE("A number on the left scales all vector coordinates") {
    const Vector direction(3, -4, 1);
    const Vector result = 2.0 * direction;

    CHECK(result.x() == 6);
    CHECK(result.y() == -8);
    CHECK(result.z() == 2);
}

TEST_CASE("The ray equation gives the point on the ray") {
    const Vector O(0, 8, 0);
    const Vector D(3, -4, 0);
    const double t = 2;
    const Vector result = O + t * D;

    CHECK(result.x() == 6);
    CHECK(result.y() == 0);
    CHECK(result.z() == 0);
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
