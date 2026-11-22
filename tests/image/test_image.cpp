#include <doctest/doctest.h>

#include "image/image.h"
#include "test_helpers.h"

TEST_CASE("An image reports its width and height") {
    const Image image(5, 3);

    CHECK(image.width() == 5);
    CHECK(image.height() == 3);
}

TEST_CASE("Every pixel in a new image is black") {
    const Image image(5, 3);
    const Colour black(0, 0, 0);

    for (int row = 0; row < 3; ++row) {
        for (int column = 0; column < 5; ++column) {
            requireColoursEqual(image.pixel(column, row), black);
        }
    }
}

TEST_CASE("Setting the top right pixel leaves every other pixel black") {
    Image image(5, 3);
    const Colour black(0, 0, 0);
    const Colour red(1, 0, 0);

    image.setPixel(4, 0, red);

    requireColoursEqual(image.pixel(4, 0), red);
    for (int row = 0; row < 3; ++row) {
        for (int column = 0; column < 5; ++column) {
            if (column == 4 && row == 0) {
                continue;
            }
            requireColoursEqual(image.pixel(column, row), black);
        }
    }
}
