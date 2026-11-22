#include <array>
#include <filesystem>
#include <string>
#include <vector>

#include <doctest/doctest.h>
#include <lodepng.h>

#include "colour/colour.h"
#include "image/image.h"
#include "output/png_saver.h"

TEST_CASE("PngSaver writes RGB pixels in row order") {
    Image image(2, 2);
    image.setPixel(1, 0, Colour(1, 0.5, 0));

    const std::string path = "test_png_saver_rgb.png";
    const PngSaver saver;
    saver.save(image, path);

    std::vector<unsigned char> bytes;
    unsigned width = 0;
    unsigned height = 0;
    const unsigned error = lodepng::decode(bytes, width, height, path, LCT_RGB, 8);
    std::filesystem::remove(path);

    REQUIRE(error == 0);
    CHECK(width == 2);
    CHECK(height == 2);

    const std::array<int, 12> expected = {
        0, 0, 0, 255, 128, 0,
        0, 0, 0, 0, 0, 0,
    };
    REQUIRE(bytes.size() == expected.size());
    for (std::size_t index = 0; index < expected.size(); ++index) {
        CAPTURE(index);
        CHECK(static_cast<int>(bytes[index]) == expected[index]);
    }
}
