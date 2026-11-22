#include "test_helpers.h"

#include <cmath>
#include <doctest/doctest.h>

const double tolerance = 1e-9;

void requireVectorsEqual(const Vector& actual, const Vector& expected) {
    REQUIRE(std::abs(actual.x() - expected.x()) <= tolerance);
    REQUIRE(std::abs(actual.y() - expected.y()) <= tolerance);
    REQUIRE(std::abs(actual.z() - expected.z()) <= tolerance);
}

void requireColoursEqual(const Colour& actual, const Colour& expected) {
    REQUIRE(actual.r() == expected.r());
    REQUIRE(actual.g() == expected.g());
    REQUIRE(actual.b() == expected.b());
}
