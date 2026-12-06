#include <cmath>
#include <filesystem>
#include <memory>
#include <string>

#include <doctest/doctest.h>

#define STBI_ONLY_JPEG
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

#include "output/jpeg_saver.h"

TEST_CASE("JpegSaver writes a readable JPEG with the correct dimensions and colours") {
    Image image(32, 32);
    for (int row = 0; row < image.height(); ++row) {
        const Colour colour = row < 16 ? Colour(1, 0.5, 0) : Colour(0, 0, 1);
        for (int column = 0; column < image.width(); ++column) {
            image.setPixel(column, row, colour);
        }
    }

    const std::string path = "test_jpeg_saver.jpg";
    const JpegSaver saver;
    saver.save(image, path);

    int width = 0;
    int height = 0;
    int channels = 0;
    const std::unique_ptr<unsigned char, decltype(&stbi_image_free)> bytes(
        stbi_load(path.c_str(), &width, &height, &channels, 3), stbi_image_free);
    std::filesystem::remove(path);

    REQUIRE(bytes != nullptr);
    REQUIRE(width == 32);
    REQUIRE(height == 32);

    const int top = (8 * width + 16) * 3;
    const int bottom = (24 * width + 16) * 3;
    const int byteTolerance = 8;
    CHECK(std::abs(static_cast<int>(bytes.get()[top]) - 255) <= byteTolerance);
    CHECK(std::abs(static_cast<int>(bytes.get()[top + 1]) - 128) <= byteTolerance);
    CHECK(std::abs(static_cast<int>(bytes.get()[top + 2])) <= byteTolerance);
    CHECK(std::abs(static_cast<int>(bytes.get()[bottom])) <= byteTolerance);
    CHECK(std::abs(static_cast<int>(bytes.get()[bottom + 1])) <= byteTolerance);
    CHECK(std::abs(static_cast<int>(bytes.get()[bottom + 2]) - 255) <= byteTolerance);
}
