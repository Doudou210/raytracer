#include <doctest/doctest.h>

#include "material/material.h"
#include "test_helpers.h"

TEST_CASE("A material facing the light reflects its full colour") {
    const Material material(Colour(1, 0.5, 0));
    const Vector normal(0, 0, -1);

    requireColoursEqual(material.shade(normal, Vector(0, 0, -1)), Colour(1, 0.5, 0));
}

TEST_CASE("A tilted material reflects part of its colour") {
    const Material material(Colour(1, 0.5, 0));
    const Vector normal(0, 0, -1);

    requireColoursEqual(material.shade(normal, Vector(0.6, 0, -0.8)), Colour(0.8, 0.4, 0));
}

TEST_CASE("A material at right angles to the light receives no light") {
    const Material material(Colour(1, 0.5, 0));
    const Vector normal(0, 0, -1);

    requireColoursEqual(material.shade(normal, Vector(1, 0, 0)), Colour(0, 0, 0));
}

TEST_CASE("A material facing away from the light is black") {
    const Material material(Colour(1, 0.5, 0));
    const Vector normal(0, 0, -1);

    requireColoursEqual(material.shade(normal, Vector(0, 0, 1)), Colour(0, 0, 0));
}
