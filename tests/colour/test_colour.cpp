#include <doctest/doctest.h>

#include "colour/colour.h"
#include "test_helpers.h"

TEST_CASE("A colour returns its red, green and blue components") {
    const Colour colour(1, 0.5, 0);

    CHECK(colour.r() == 1);
    CHECK(colour.g() == 0.5);
    CHECK(colour.b() == 0);
}

TEST_CASE("A number scales the components of a colour") {
    const Colour colour(1, 0.5, 0);

    requireColoursEqual(0.5 * colour, Colour(0.5, 0.25, 0));
}
